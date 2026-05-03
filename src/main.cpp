#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include "index/InvertedIndex.hpp"
#include "ranker/BM25Scorer.hpp"
#include "ranker/VectorMatcher.hpp"
#include "network/QueryServer.hpp"

int main() {
    std::cout << "\n==================================================\n";
    std::cout << "        AuraSearch: Big Data Stress Test\n";
    std::cout << "==================================================\n\n";

    aurasearch::index::InvertedIndex sparse_index;
    aurasearch::ranker::VectorMatcher dense_index;
    
    // We will keep the raw text in memory to send to the UI
    std::unordered_map<aurasearch::index::DocID, std::string> raw_documents;

    std::cout << "[SYSTEM] Generating and indexing 10,000 synthetic documents...\n";
    
    std::vector<std::string> topics = {
        "High-frequency trading architectures require ultra-low latency C++ logic.",
        "Electronics and Communication Engineering focuses on advanced signal processing.",
        "VLSI design involves complex RTL to GDSII backend physical flows.",
        "The BM25 algorithm is the industry standard for exact keyword matching.",
        "AuraSearch utilizes Cosine Similarity to achieve semantic AI understanding.",
        "Quantitative trading systems analyze market data at microsecond speeds.",
        "Python is great for prototyping, but C++ gives ultimate hardware control."
    };

    // Bulk Ingestion Loop (10,000 Docs)
    for (aurasearch::index::DocID i = 1; i <= 10000; ++i) {
        // Create a unique document string
        std::string content = topics[i % topics.size()] + " (System Record ID: " + std::to_string(i) + ")";
        
        // 1. Store raw text
        raw_documents[i] = content;
        
        // 2. Add to Sparse Index
        sparse_index.addDocument(i, content);
        
        // 3. Add to Dense AI Index (Give every 10th document a 'Speed' vector)
        if (i % 10 == 0) {
            dense_index.addDocumentEmbedding(i, {0.1, 0.95, 0.0}); 
        } else if (i % 7 == 0) {
            dense_index.addDocumentEmbedding(i, {0.3, 0.1, 0.9}); // 'Code/Python' vector
        } else {
            dense_index.addDocumentEmbedding(i, {0.1, 0.1, 0.1}); // Generic vector
        }
    }

    std::cout << "[SYSTEM] Ingestion complete. Engine contains 10,000 documents.\n";

    // Boot the architecture
    aurasearch::ranker::BM25Scorer bm25(sparse_index);
    aurasearch::network::QueryServer server(bm25, dense_index, raw_documents);

    server.start(8080);
    return 0;
}