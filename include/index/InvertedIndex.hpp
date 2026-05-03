#pragma once

#include "DocumentStore.hpp"
#include <string>
#include <unordered_map>
#include <vector>

namespace aurasearch {
namespace index {

// A "Posting" records a single document that contains a specific word
struct Posting {
    DocID doc_id;
    std::uint32_t term_frequency; 
};

// A list of postings for a specific term
using PostingList = std::vector<Posting>;

class InvertedIndex {
public:
    InvertedIndex() = default;
    ~InvertedIndex() = default;

    // Core indexing function
    void addDocument(DocID doc_id, const std::string& text);

    // O(1) Retrieval function for a specific word
    PostingList getPostings(const std::string& term) const;
    
    // Stats required for the BM25 Scorer later
    size_t getDocumentFrequency(const std::string& term) const;
    size_t getTotalDocuments() const;

private:
    // The actual Inverted Index: maps a string to an array of Postings
    std::unordered_map<std::string, PostingList> index_;
    size_t total_docs_ = 0;
    
    // Helper function for tokenization
    std::vector<std::string> tokenize(const std::string& text) const;
};

} // namespace index
} // namespace aurasearch