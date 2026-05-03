#include "index/DocumentStore.hpp"
#include "index/InvertedIndex.hpp" // NEW: We need the actual Index!
#include "ranker/BM25Scorer.hpp"
#include "ranker/VectorMatcher.hpp"
#include "network/QueryServer.hpp"
#include <iostream>
#include <vector>
#include <string>
#include <random>
#include <chrono>

const std::vector<std::string> WORD_POOL = {
    "high", "performance", "cpp", "search", "engine", "latency", "vector",
    "hft", "quant", "trading", "algorithm", "data", "science", "machine",
    "learning", "ai", "cloud", "server", "network", "system", "memory",
    "cache", "simd", "optimization", "parallel", "thread", "database",
    "index", "bm25", "semantic", "model", "inference", "gpu", "cpu",
    "architecture", "distributed", "node", "cluster", "api", "json",
    "finance", "stock", "market", "linux", "kernel", "router", "switch",
    "tcp", "udp", "socket", "backend", "frontend", "react", "cplusplus"
};

std::string generateRandomDocument(std::mt19937& gen) {
    std::uniform_int_distribution<> size_dist(10, 30); 
    std::uniform_int_distribution<> word_dist(0, WORD_POOL.size() - 1);
    
    int num_words = size_dist(gen);
    std::string doc = "";
    for(int i = 0; i < num_words; ++i) {
        doc += WORD_POOL[word_dist(gen)] + " ";
    }
    return doc;
}

std::vector<float> generateRandomEmbedding(std::mt19937& gen) {
    std::uniform_real_distribution<float> val_dist(-1.0f, 1.0f);
    std::vector<float> emb(384);
    for(int i = 0; i < 384; ++i) {
        emb[i] = val_dist(gen);
    }
    return emb;
}

int main() {
    std::unordered_map<aurasearch::index::DocID, std::string> document_store;
    
    // FIX 1: Create the Inverted Index to hold the vocabulary
    aurasearch::index::InvertedIndex inverted_index;
    aurasearch::ranker::VectorMatcher vector_matcher;

    std::cout << "=================================================\n";
    std::cout << "[INIT] Booting AuraSearch Engine...\n";
    std::cout << "[INIT] Goal: 1,000,000 synthetic documents.\n";
    std::cout << "=================================================\n";

    auto start_gen = std::chrono::high_resolution_clock::now();

    std::random_device rd;
    std::mt19937 gen(rd());

    const aurasearch::index::DocID TOTAL_DOCS = 1000000;
    
    for (aurasearch::index::DocID i = 1; i <= TOTAL_DOCS; ++i) {
        std::string text = generateRandomDocument(gen);
        document_store[i] = text;
        
        // FIX 2: Add documents to the Inverted Index, NOT the Scorer
        inverted_index.addDocument(i, text);
        vector_matcher.addDocumentEmbedding(i, generateRandomEmbedding(gen));

        if (i % 100000 == 0) {
            std::cout << "[INGESTION] Loaded " << i << " / " << TOTAL_DOCS << " documents...\n";
        }
    }
    
    // FIX 3: Now that the index is full, pass it into the BM25 Scorer
    aurasearch::ranker::BM25Scorer bm25(inverted_index);

    auto end_gen = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::seconds>(end_gen - start_gen).count();
    
    std::cout << "=================================================\n";
    std::cout << "[READY] 1 Million Documents generated in " << duration << " seconds.\n";
    
    aurasearch::network::QueryServer server(bm25, vector_matcher, document_store);
    server.start(8080);

    return 0;
}