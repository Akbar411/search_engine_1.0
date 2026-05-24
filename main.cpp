#include <iostream>
#include <vector>
#include <string>
#include <gtest/gtest.h>

#include "ConverterJSON.h"
#include "InvertedIndex.h"
#include "SearchServer.h"

void RunMainEngine() {
    std::cout << "\n=== ЗАПУСК ПОИСКОВОГО ДВИЖКА ===" << std::endl;
    try {
        ConverterJSON converter;
        std::vector<std::string> documents = converter.GetTextDocuments();
        
        InvertedIndex index;
        index.UpdateDocumentBase(documents);
        
        std::vector<std::string> requests = converter.GetRequests();
        
        SearchServer server(index);
        int limit = converter.GetResponsesLimit();
        auto search_results = server.search(requests, limit);
        
        std::vector<std::vector<std::pair<int, float>>> output_answers;
        for (const auto& res : search_results) {
            std::vector<std::pair<int, float>> query_pairs;
            for (const auto& item : res) {
                query_pairs.push_back({static_cast<int>(item.doc_id), item.rank});
            }
            output_answers.push_back(query_pairs);
        }
        
        converter.putAnswers(output_answers);
        std::cout << "Успех! Результаты сохранены в файл answers.json." << std::endl;
        
    } catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << std::endl;
    }
    std::cout << "=================================\n" << std::endl;
}

// ЮНИТ-ТЕСТЫ
void TestInvertedIndexFunctionality(const std::vector<std::string>& docs, const std::vector<std::string>& requests, const std::vector<std::vector<Entry>>& expected) {
    InvertedIndex idx;
    idx.UpdateDocumentBase(docs);
    for (size_t i = 0; i < requests.size(); ++i) {
        std::vector<Entry> result = idx.GetWordCount(requests[i]);
        ASSERT_EQ(result.size(), expected[i].size());
        for (size_t j = 0; j < result.size(); ++j) {
            ASSERT_EQ(result[j], expected[i][j]);
        }
    }
}

TEST(TestCaseInvertedIndex, TestBasicList) {
    const std::vector<std::string> docs = {"london is the capital of great britain", "big ben is the brock for trip to london"};
    const std::vector<std::string> requests = {"london", "capital"};
    const std::vector<std::vector<Entry>> expected = {{ {0, 1}, {1, 1} }, { {0, 1} }};
    TestInvertedIndexFunctionality(docs, requests, expected);
}

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    
    // Сначала запускаем тесты Google Test
    int test_result = RUN_ALL_TESTS();
    
    // Если тесты прошли, запускаем основную логику генерации answers.json
    if (test_result == 0) {
        RunMainEngine();
    }
    
    return test_result;
}