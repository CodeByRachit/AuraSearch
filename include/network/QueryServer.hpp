#pragma once

#include "ranker/BM25Scorer.hpp"
#include "ranker/VectorMatcher.hpp"
#include <string>
#include <unordered_map>

namespace aurasearch {
namespace network {

class QueryServer {
public:
    // The server now takes the raw text store so it can return snippets to the UI
    QueryServer(const ranker::BM25Scorer& bm25, 
                const ranker::VectorMatcher& vector_matcher,
                const std::unordered_map<index::DocID, std::string>& document_store);

    void start(int port);

private:
    const ranker::BM25Scorer& bm25_;
    const ranker::VectorMatcher& vector_matcher_;
    const std::unordered_map<index::DocID, std::string>& document_store_;
    
    std::string processQuery(const std::string& query) const;
    ranker::Embedding getDummyEmbedding(const std::string& query) const;
};

} // namespace network
} // namespace aurasearch