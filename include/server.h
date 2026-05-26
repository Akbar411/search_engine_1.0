#pragma once

#include "inverted_index.h"
#include <vector>
#include <string>
#include <cmath>

struct RelativeIndex {
    size_t doc_id;
    float rank;

    bool operator==(const RelativeIndex& other) const {
        return (doc_id == other.doc_id && std::abs(rank - other.rank) < 1e-5);
    }
};

class SearchServer {
public:
    SearchServer(InvertedIndex& idx) : _index(idx) {};

    std::vector<std::vector<RelativeIndex>> search(const std::vector<std::string>& queries_input, size_t responses_limit = 5) const;

private:
    InvertedIndex& _index;
};