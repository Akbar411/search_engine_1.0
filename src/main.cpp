#include <iostream>
#include <vector>
#include <string>
#include "converter.h"
#include "inverted_index.h"
#include "server.h"

int main() {
    std::cout << "=== ЗАПУСК ПОИСКОВОГО ДВИЖКА ===" << std::endl;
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
            // Если сервер ничего не нашел, мы всё равно пушим пустой query_pairs,
            // чтобы putAnswers записал "result": "false"
            output_answers.push_back(query_pairs);
        }
        
        // Передаем заполненный вектор на запись
        converter.putAnswers(output_answers);
        std::cout << "Успех! Результаты сохранены в файл config/answer.json." << std::endl;
        
    } catch (const std::exception& e) {
        std::cerr << "Критическая ошибка: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}