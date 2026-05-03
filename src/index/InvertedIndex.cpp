#include "index/InvertedIndex.hpp"
#include <cctype>
#include <algorithm>

namespace aurasearch {
namespace index {

// Highly optimized tokenizer designed to minimize memory reallocations
std::vector<std::string> InvertedIndex::tokenize(const std::string& text) const {
    std::vector<std::string> tokens;
    // Heuristic: Assume an average word length of 5 characters to pre-allocate memory
    tokens.reserve(text.length() / 5); 

    std::string current_token;
    current_token.reserve(32); // Max expected word size

    for (char ch : text) {
        if (std::isalnum(static_cast<unsigned char>(ch))) {
            current_token += std::tolower(static_cast<unsigned char>(ch));
        } else if (!current_token.empty()) {
            tokens.push_back(current_token);
            current_token.clear();
        }
    }
    // Catch the last token if the string doesn't end with punctuation/space
    if (!current_token.empty()) {
        tokens.push_back(current_token);
    }
    
    return tokens;
}

void InvertedIndex::addDocument(DocID doc_id, const std::string& text) {
    total_docs_++;
    std::vector<std::string> tokens = tokenize(text);

    for (const auto& token : tokens) {
        auto& postings = index_[token];
        
        // Fast-path O(1) update: 
        // If the last document in the list is the current one, just increment TF.
        if (!postings.empty() && postings.back().doc_id == doc_id) {
            postings.back().term_frequency++;
        } else {
            // Otherwise, this is the first time this document has seen this word.
            postings.push_back({doc_id, 1});
        }
    }
}

PostingList InvertedIndex::getPostings(const std::string& term) const {
    auto it = index_.find(term);
    if (it != index_.end()) {
        return it->second;
    }
    return {}; // Return empty list if term is not in the index
}

size_t InvertedIndex::getDocumentFrequency(const std::string& term) const {
    auto it = index_.find(term);
    if (it != index_.end()) {
        return it->second.size(); // Number of unique documents containing the term
    }
    return 0;
}

size_t InvertedIndex::getTotalDocuments() const {
    return total_docs_;
}

} // namespace index
} // namespace aurasearch