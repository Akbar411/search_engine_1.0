#include <gtest/gtest.h>
#include <vector>
#include <string>
#include "../include/inverted_index.h"
#include "../include/server.h"

TEST(TestCaseSearchServer, TestTopFunctional) {
    const std::vector<std::string> docs = {
        "london is the capital of great britain",
        "milk water juice fruit ice",
        "water water water milk"
    };
    InvertedIndex idx;
    idx.UpdateDocumentBase(docs);
    SearchServer server(idx);

    std::vector<std::string> requests = {"water"};
    auto result = server.search(requests, 5);

    ASSERT_EQ(result.size(), 1);
    ASSERT_EQ(result[0][0].doc_id, 2); // Воды больше всего в последнем документе
}