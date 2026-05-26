#include "server.h"
#include <sstream>
#include <set>
#include <algorithm>
#include <map>

std::vector<std::vector<RelativeIndex>> SearchServer::search(const std::vector<std::string>& queries_input, size_t responses_limit) const {
    std::vector<std::vector<RelativeIndex>> result;

    for (const auto& query : queries_input) {
        std::stringstream ss(query);
        std::string word;
        std::set<std::string> unique_words;

        while (ss >> word) {
            unique_words.insert(word);
        }

        if (unique_words.empty()) {
            result.push_back({});
            continue;
        }

        std::map<size_t, size_t> absolute_relevance;
        size_t max_absolute_rank = 0;

        for (const auto& w : unique_words) {
            auto entries = _index.GetWordCount(w);
            for (const auto& entry : entries) {
                absolute_relevance[entry.doc_id] += entry.count;
                if (absolute_relevance[entry.doc_id] > max_absolute_rank) {
                    max_absolute_rank = absolute_relevance[entry.doc_id];
                }
            }
        }

        if (absolute_relevance.empty()) {
            result.push_back({});
            continue;
        }

        std::vector<RelativeIndex> query_result;
        for (const auto& [doc_id, abs_rank] : absolute_relevance) {
            float rank = static_cast<float>(abs_rank) / max_absolute_rank;
            query_result.push_back({ doc_id, rank });
        }

        std::sort(query_result.begin(), query_result.end(), [](const RelativeIndex& a, const RelativeIndex& b) {
            if (std::abs(a.rank - b.rank) > 1e-5) {
                return a.rank > b.rank;
            }
            return a.doc_id < b.doc_id;
        });

        if (query_result.size() > responses_limit) {
            query_result.resize(responses_limit);
        }

        result.push_back(query_result);
    }

    return result;
}