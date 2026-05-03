#include "ranker/VectorMatcher.hpp"
#include <cmath>
#include <algorithm>
#include <future>
#include <thread>

namespace aurasearch {
namespace ranker {

void VectorMatcher::addDocumentEmbedding(index::DocID doc_id, const Embedding& embedding) {
    float norm = 0.0f;
    for (float val : embedding) {
        norm += val * val;
    }
    float final_norm = std::sqrt(norm);
    
    document_embeddings_.push_back({doc_id, embedding, final_norm});
}

std::vector<std::pair<index::DocID, double>> VectorMatcher::search(const Embedding& query_embedding) const {
    using ScorePair = std::pair<index::DocID, double>;
    
    float query_norm_sq = 0.0f;
    for (float val : query_embedding) {
        query_norm_sq += val * val;
    }
    float query_norm = std::sqrt(query_norm_sq);

    if (query_norm == 0.0f) return {};

    const float threshold_base = 0.1f * query_norm;
    size_t total_docs = document_embeddings_.size();

    // -------------------------------------------------------------
    // DATA PARALLELISM: The "Map" Phase
    // Ask the OS how many CPU cores we have (usually 8 on Mac M-series)
    // -------------------------------------------------------------
    size_t num_threads = std::thread::hardware_concurrency();
    if (num_threads == 0) num_threads = 4; // Fallback
    
    // Don't spawn threads if the dataset is small
    if (total_docs < 10000) {
        num_threads = 1; 
    }

    size_t chunk_size = total_docs / num_threads;
    std::vector<std::future<std::vector<ScorePair>>> futures;

    // Slice the 1,000,000 documents into chunks and assign to CPU cores
    for (size_t t = 0; t < num_threads; ++t) {
        size_t start_idx = t * chunk_size;
        size_t end_idx = (t == num_threads - 1) ? total_docs : start_idx + chunk_size;

        futures.push_back(std::async(std::launch::async, [this, start_idx, end_idx, &query_embedding, threshold_base, query_norm]() {
            std::vector<ScorePair> local_scores;
            // Pre-allocate a small buffer to avoid memory reallocations
            local_scores.reserve(100); 

            for (size_t i = start_idx; i < end_idx; ++i) {
                const auto& doc_data = document_embeddings_[i];
                const float doc_norm = doc_data.norm;
                if (doc_norm == 0.0f) continue;

                float dot_product = 0.0f;
                
                #pragma clang loop vectorize(enable) interleave(enable)
                for (size_t j = 0; j < query_embedding.size(); ++j) {
                    dot_product += query_embedding[j] * doc_data.vector[j];
                }

                if (dot_product > threshold_base * doc_norm) {
                    local_scores.push_back({doc_data.id, static_cast<double>(dot_product / (query_norm * doc_norm))});
                }
            }

            // Each CPU core finds its own Top 10 before sending data back
            size_t local_k = std::min<size_t>(10, local_scores.size());
            if (local_k > 0) {
                std::partial_sort(local_scores.begin(), local_scores.begin() + local_k, local_scores.end(), 
                    [](const ScorePair& a, const ScorePair& b) {
                        return a.second > b.second; 
                    });
                local_scores.resize(local_k);
            }
            return local_scores;
        }));
    }

    // -------------------------------------------------------------
    // REDUCE PHASE: Merge the results from all CPU cores
    // -------------------------------------------------------------
    std::vector<ScorePair> global_scores;
    for (auto& f : futures) {
        auto local_res = f.get();
        global_scores.insert(global_scores.end(), local_res.begin(), local_res.end());
    }

    // Sort the final merged list to get the absolute top 10
    size_t final_k = std::min<size_t>(10, global_scores.size());
    if (final_k > 0) {
        std::partial_sort(global_scores.begin(), global_scores.begin() + final_k, global_scores.end(), 
            [](const ScorePair& a, const ScorePair& b) {
                return a.second > b.second; 
            });
        global_scores.resize(final_k);
    }

    return global_scores;
}

} // namespace ranker
} // namespace aurasearch