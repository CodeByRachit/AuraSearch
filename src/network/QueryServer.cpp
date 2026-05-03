#include "network/QueryServer.hpp"
#include "../../third_party/httplib.h"
#include <iostream>
#include <sstream>
#include <chrono>
#include <algorithm>
#include <future> // NEW: Required for multithreading

namespace aurasearch {
namespace network {

QueryServer::QueryServer(const ranker::BM25Scorer& bm25, 
                         const ranker::VectorMatcher& vector_matcher,
                         const std::unordered_map<index::DocID, std::string>& document_store) 
    : bm25_(bm25), vector_matcher_(vector_matcher), document_store_(document_store) {}

ranker::Embedding QueryServer::getDummyEmbedding(const std::string& query) const {
    std::string lower_query = query;
    std::transform(lower_query.begin(), lower_query.end(), lower_query.begin(), ::tolower);

    if (lower_query.find("fast") != std::string::npos || lower_query.find("speed") != std::string::npos) {
        return {0.2, 0.9, 0.0};
    }
    if (lower_query.find("code") != std::string::npos || lower_query.find("python") != std::string::npos) {
        return {0.3, 0.1, 0.9};
    }
    return {0.0, 0.0, 0.0}; 
}

std::string QueryServer::processQuery(const std::string& query) const {
    auto start_time = std::chrono::high_resolution_clock::now();
    
    // Get the dummy vector for the AI search
    ranker::Embedding query_vector = getDummyEmbedding(query);
    
    // NEW: MULTITHREADING
    // Fire off both the exact keyword search and the AI search on separate CPU cores simultaneously
    auto future_bm25 = std::async(std::launch::async, [&]() { 
        return bm25_.search(query); 
    });
    
    auto future_vector = std::async(std::launch::async, [&]() { 
        return vector_matcher_.search(query_vector); 
    });
    
    // Wait for both cores to finish their calculations and grab the results
    auto bm25_results = future_bm25.get();
    auto vector_results = future_vector.get();
    
    auto end_time = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end_time - start_time);

    std::ostringstream json;
    json << "{\n";
    json << "  \"latency_microseconds\": " << duration.count() << ",\n";
    json << "  \"results\": [\n";
    
    bool first = true;
    
    // Helper lambda to construct JSON objects with actual text snippets
    auto add_to_json = [&](index::DocID id, double score, const std::string& type) {
        if (!first) json << ",\n";
        
        // Retrieve the actual text safely
        std::string snippet = "Snippet unavailable.";
        auto it = document_store_.find(id);
        if (it != document_store_.end()) {
            snippet = it->second;
        }

        json << "    { \"doc_id\": " << id << ", \"score\": " << score 
             << ", \"type\": \"" << type << "\", \"snippet\": \"" << snippet << "\" }";
        first = false;
    };

    // 1. Add Exact Matches (Max 10 results to keep UI clean)
    size_t count = 0;
    for (const auto& r : bm25_results) {
        if (count++ >= 10) break; 
        add_to_json(r.first, r.second, "Exact Match");
    }
    
    // 2. Add Semantic Matches (Max 10 results)
    count = 0;
    for (const auto& r : vector_results) {
        if (count >= 10) break;
        // Check for duplicates so we don't show the same document twice
        bool exists = std::any_of(bm25_results.begin(), bm25_results.end(), [&](auto& b){ return b.first == r.first; });
        if (!exists) {
            add_to_json(r.first, r.second, "AI Semantic Match");
            count++;
        }
    }
    
    json << "\n  ]\n}\n";
    return json.str();
}

void QueryServer::start(int port) {
    httplib::Server svr;

    svr.Get("/", [](const httplib::Request& req, httplib::Response& res) {
        std::string html = R"(<html><body style="background-color: #1a1a1a; color: #00ffcc; font-family: monospace; padding: 50px;"><h1>AuraSearch API Gateway is Online</h1><p>Status: All systems nominal.</p></body></html>)";
        res.set_content(html, "text/html");
    });

    svr.Get("/search", [this](const httplib::Request& req, httplib::Response& res) {
        if (req.has_param("q")) {
            std::string query = req.get_param_value("q");
            std::cout << "[GATEWAY] Hybrid routing query: \"" << query << "\"\n";
            std::string json_response = processQuery(query);
            res.set_content(json_response, "application/json");
            res.set_header("Access-Control-Allow-Origin", "*");
        } else {
            res.status = 400;
            res.set_content("{\"error\": \"Missing 'q' parameter\"}", "application/json");
        }
    });

    std::cout << "[NETWORK] AuraSearch Hybrid Engine listening on http://localhost:" << port << "\n";
    svr.listen("0.0.0.0", port);
}

} // namespace network
} // namespace aurasearch