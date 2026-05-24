#include "InvertedIndex.h"
#include <sstream>
#include <thread>

void InvertedIndex::UpdateDocumentBase(std::vector<std::string> input_docs) {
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

    while (ss >> word) {
        local_word_count[word]++;
    }

    std::lock_guard<std::mutex> lock(mutex_);
    for (const auto& [word, count] : local_word_count) {
        Entry entry{ doc_id, count };
        freq_dictionary[word].push_back(entry);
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