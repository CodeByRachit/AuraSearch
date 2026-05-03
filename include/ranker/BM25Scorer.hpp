#pragma once

#include "index/InvertedIndex.hpp"
#include <string>
#include <vector>
#include <utility>

namespace aurasearch {
namespace ranker {

class BM25Scorer {
public:
    // Pass the index by constant reference for zero-copy access
    explicit BM25Scorer(const index::InvertedIndex& index);

    // Returns a list of pairs: <DocID, Score>, sorted from highest to lowest score
    std::vector<std::pair<index::DocID, double>> search(const std::string& query) const;

private:
    const index::InvertedIndex& index_;
    
    // Helper function to tokenize the user's search query
    std::vector<std::string> tokenizeQuery(const std::string& query) const;
};

} // namespace ranker
} // namespace aurasearch