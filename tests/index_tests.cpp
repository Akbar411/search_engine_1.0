#include <gtest/gtest.h>
#include <vector>
#include <string>
#include "../include/inverted_index.h"

TEST(TestCaseInvertedIndex, TestBasicList) {
    const std::vector<std::string> docs = {
        "london is the capital of great britain",
        "big ben is the brock for trip to london"
    };
    InvertedIndex idx;
    idx.UpdateDocumentBase(docs);

    std::vector<Entry> result = idx.GetWordCount("london");
    ASSERT_EQ(result.size(), 2);
    ASSERT_EQ(result[0].doc_id, 0);
    ASSERT_EQ(result[1].doc_id, 1);
}