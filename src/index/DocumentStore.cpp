#include "index/DocumentStore.hpp"
#include <stdexcept>
#include <utility>

namespace aurasearch {
namespace index {

void DocumentStore::addDocument(DocID id, std::string content) {
    // std::move transfers memory ownership in O(1) time.
    // This prevents massive heap allocations when storing large documents.
    store_.emplace(id, Document{id, std::move(content)});
}

Document DocumentStore::getDocument(DocID id) const {
    auto it = store_.find(id);
    if (it != store_.end()) {
        return it->second;
    }
    throw std::out_of_range("Document ID not found in store.");
}

size_t DocumentStore::size() const {
    return store_.size();
}

} // namespace index
} // namespace aurasearch