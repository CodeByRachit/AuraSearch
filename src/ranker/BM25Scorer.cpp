#include "ranker/BM25Scorer.hpp"
#include <cmath>
#include <algorithm>
#include <unordered_map>
#include <cctype>

namespace aurasearch {
namespace ranker {

BM25Scorer::BM25Scorer(const index::InvertedIndex& index) : index_(index) {}

std::vector<std::string> BM25Scorer::tokenizeQuery(const std::string& query) const {
    std::vector<std::string> tokens;
    std::string current_token;
    
    for (char ch : query) {
        if (std::isalnum(static_cast<unsigned char>(ch))) {
            current_token += std::tolower(static_cast<unsigned char>(ch));
        } else if (!current_token.empty()) {
            tokens.push_back(current_token);
            current_token.clear();
        }
    }
    if (!current_token.empty()) {
        tokens.push_back(current_token);
    }
    return tokens;
}

std::vector<std::pair<index::DocID, double>> BM25Scorer::search(const std::string& query) const {
    std::vector<std::string> query_tokens = tokenizeQuery(query);
    
    // Hash map to temporarily accumulate scores for each document
    std::unordered_map<index::DocID, double> scores;
    size_t total_docs = index_.getTotalDocuments();

    for (const auto& token : query_tokens) {
        size_t doc_freq = index_.getDocumentFrequency(token);
        if (doc_freq == 0) continue; // Skip words that don't exist in our database

        // Calculate Inverse Document Frequency (IDF)
        double idf = std::log(static_cast<double>(total_docs) / (1.0 + doc_freq));

        // Retrieve the O(1) posting list for this word from the Inverted Index
        index::PostingList postings = index_.getPostings(token);

        // Accumulate scores for each document that contains this word
        for (const auto& posting : postings) {
            scores[posting.doc_id] += posting.term_frequency * idf;
        }
    }

    // Convert the scores map to a vector so we can apply a high-speed sort
    std::vector<std::pair<index::DocID, double>> ranked_results(scores.begin(), scores.end());

    // Sort by score in descending order (highest score at index 0)
    std::sort(ranked_results.begin(), ranked_results.end(), 
        [](const auto& a, const auto& b) {
            return a.second > b.second; 
        });

    return ranked_results;
}

} // namespace ranker
} // namespace aurasearch