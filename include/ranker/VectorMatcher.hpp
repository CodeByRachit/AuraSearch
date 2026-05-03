#pragma once

#include "index/DocumentStore.hpp"
#include <vector>
#include <unordered_map>
#include <utility>

namespace aurasearch {
namespace ranker {

using Embedding = std::vector<double>;

// NEW: A struct to hold both the vector and its pre-calculated math
struct StoredEmbedding {
    Embedding vector;
    double norm; 
};

class VectorMatcher {
public:
    VectorMatcher() = default;

    void addDocumentEmbedding(index::DocID doc_id, const Embedding& embedding);
    std::vector<std::pair<index::DocID, double>> search(const Embedding& query_embedding) const;

private:
    std::unordered_map<index::DocID, StoredEmbedding> document_embeddings_;
};

} // namespace ranker
} // namespace aurasearch