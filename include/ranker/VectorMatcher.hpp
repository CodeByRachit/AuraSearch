#pragma once

#include "index/DocumentStore.hpp"
#include <vector>
#include <utility>

namespace aurasearch {
namespace ranker {

using Embedding = std::vector<float>;

class VectorMatcher {
public:
    void addDocumentEmbedding(index::DocID doc_id, const Embedding& embedding);
    std::vector<std::pair<index::DocID, double>> search(const Embedding& query_embedding) const;

private:
    // Tightly packed for L1 Cache perfection
    struct DocData {
        index::DocID id;
        Embedding vector;
        float norm;
    };
    
    std::vector<DocData> document_embeddings_;
};

} // namespace ranker
} // namespace aurasearch