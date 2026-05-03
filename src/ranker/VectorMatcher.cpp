#include "ranker/VectorMatcher.hpp"
#include <cmath>
#include <algorithm>

namespace aurasearch {
namespace ranker {

void VectorMatcher::addDocumentEmbedding(index::DocID doc_id, const Embedding& embedding) {
    // PRE-COMPUTE THE MATH HERE (Happens during ingestion, NOT during search)
    double norm = 0.0;
    for (double val : embedding) {
        norm += val * val;
    }
    double final_norm = std::sqrt(norm);
    
    document_embeddings_[doc_id] = {embedding, final_norm};
}

std::vector<std::pair<index::DocID, double>> VectorMatcher::search(const Embedding& query_embedding) const {
    std::vector<std::pair<index::DocID, double>> scores;
    scores.reserve(document_embeddings_.size());

    // Pre-calculate the Query's norm so we only do it once per search
    double query_norm_sq = 0.0;
    for (double val : query_embedding) {
        query_norm_sq += val * val;
    }
    double query_norm = std::sqrt(query_norm_sq);

    if (query_norm == 0.0) return scores;

    // THE HIGH-SPEED LOOP
    for (const auto& [doc_id, stored_data] : document_embeddings_) {
        const auto& doc_vector = stored_data.vector;
        const double doc_norm = stored_data.norm;

        if (doc_norm == 0.0) continue;

        double dot_product = 0.0;
        // This loop is now so simple the CPU will auto-vectorize it (SIMD)
        for (size_t i = 0; i < query_embedding.size(); ++i) {
            dot_product += query_embedding[i] * doc_vector[i];
        }

        // No expensive std::sqrt() calls in this loop anymore!
        double similarity = dot_product / (query_norm * doc_norm);

        if (similarity > 0.1) {
            scores.push_back({doc_id, similarity});
        }
    }

    std::sort(scores.begin(), scores.end(), [](const auto& a, const auto& b) {
        return a.second > b.second;
    });

    return scores;
}

} // namespace ranker
} // namespace aurasearch