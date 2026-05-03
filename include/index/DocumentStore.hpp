#pragma once

#include <string>
#include <unordered_map>
#include <cstdint>
#include <stdexcept>

namespace aurasearch {
namespace index {

// Define a strict, memory-efficient type for Document IDs
using DocID = std::uint32_t;

// The core document structure
struct Document {
    DocID id;
    std::string content;
};

class DocumentStore {
public:
    DocumentStore() = default;
    ~DocumentStore() = default;

    // Delete copy constructors to prevent accidental massive memory copies
    DocumentStore(const DocumentStore&) = delete;
    DocumentStore& operator=(const DocumentStore&) = delete;

    // Signature matches the .cpp file exactly (pass by value for std::move)
    void addDocument(DocID id, std::string content);
    Document getDocument(DocID id) const;
    size_t size() const;

private:
    // Hash map for O(1) document retrieval by ID
    std::unordered_map<DocID, Document> store_;
};

} // namespace index
} // namespace aurasearch