#include "../include/inverted_index.h"
#include <sstream>
#include <thread>

void InvertedIndex::UpdateDocumentBase(std::vector<std::string> input_docs) {
    // УДАЛЕНО: std::lock_guard<std::mutex> lock(mutex_); 
    // Больше никакой блокировки на входе! Лишний замок убран.

    docs = input_docs;
    freq_dictionary.clear();

    std::vector<std::thread> threads;
    for (size_t i = 0; i < docs.size(); ++i) {
        threads.emplace_back(&InvertedIndex::IndexDocument, this, i, docs[i]);
    }

    for (auto& th : threads) {
        if (th.joinable()) th.join();
    }
}

void InvertedIndex::IndexDocument(size_t doc_id, const std::string& content) {
    std::stringstream ss(content);
    std::string word;
    std::map<std::string, size_t> local_word_count;

    // Сначала спокойно собираем слова внутри потока в локальную карту без блокировок
    while (ss >> word) {
        local_word_count[word]++;
    }

    // Блокируем мьютекс ОДИН РАЗ только на момент записи в общий словарь проекта
    std::lock_guard<std::mutex> lock(mutex_);
    for (const auto& [w, count] : local_word_count) {
        freq_dictionary[w].push_back(Entry{ doc_id, count });
    }
}

std::vector<Entry> InvertedIndex::GetWordCount(const std::string& word) {
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = freq_dictionary.find(word);
    if (it != freq_dictionary.end()) {
        return it->second;
    }
    return {};
}