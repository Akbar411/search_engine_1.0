#include "converter.h"
#include <nlohmann/json.hpp>
#include <iostream>
#include <fstream>
#include <exception>
#include <filesystem>

using json = nlohmann::json;
namespace fs = std::filesystem;

std::string find_config_file(const std::string& filename) {
    if (fs::exists("config/" + filename)) return "config/" + filename;
    if (fs::exists("../config/" + filename)) return "../config/" + filename;
    if (fs::exists("../../config/" + filename)) return "../../config/" + filename;
    return filename;
}

std::string find_resource_file(const std::string& filename) {
    if (fs::exists("resources/" + filename)) return "resources/" + filename;
    if (fs::exists("../resources/" + filename)) return "../resources/" + filename;
    if (fs::exists("../../resources/" + filename)) return "../../resources/" + filename;
    return filename;
}

std::vector<std::string> ConverterJSON::GetTextDocuments() const {
    std::string configPath = find_config_file("config.json");
    std::ifstream configFile(configPath);
    if (!configFile.is_open()) {
        throw std::runtime_error("config file is missing or cannot be opened");
    }

    json configData;
    configFile >> configData;
    configFile.close();

    if (!configData.contains("config")) {
        throw std::runtime_error("config file is empty or invalid");
    }

    std::cout << "Starting. Engine: " << configData["config"]["name"].get<std::string>() << std::endl;

    std::vector<std::string> textDocuments;
    for (const auto& filePath : configData["files"]) {
        std::string pathStr = filePath.get<std::string>();
        // Извлекаем чистое имя файла, если в json был прописан путь
        std::string cleanName = fs::path(pathStr).filename().string();
        std::ifstream file(find_resource_file(cleanName));
        
        if (!file.is_open()) {
            std::cerr << "Error: file " << cleanName << " is missing from resources." << std::endl;
            continue;
        }
        
        std::string content((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
        textDocuments.push_back(content);
        file.close();
    }

    return textDocuments;
}

int ConverterJSON::GetResponsesLimit() const {
    std::ifstream configFile(find_config_file("config.json"));
    if (!configFile.is_open()) return 5;

    json configData;
    configFile >> configData;
    configFile.close();

    if (configData.contains("config") && configData["config"].contains("max_responses")) {
        return configData["config"]["max_responses"].get<int>();
    }
    return 5;
}

std::vector<std::string> ConverterJSON::GetRequests() const {
    std::ifstream requestsFile(find_config_file("request.json"));
    if (!requestsFile.is_open()) {
        std::cerr << "request.json is missing" << std::endl;
        return {};
    }

    json requestsData;
    requestsFile >> requestsData;
    requestsFile.close();

    std::vector<std::string> requests;
    if (requestsData.contains("requests")) {
        for (const auto& request : requestsData["requests"]) {
            requests.push_back(request.get<std::string>());
        }
    }
    return requests;
}

void ConverterJSON::putAnswers(std::vector<std::vector<std::pair<int, float>>> answers) {
    json outputData;
    json answersNode = json::object();

    //
    for (size_t i = 0; i < answers.size(); ++i) {
        std::string requestId = "request" + std::string(3 - std::to_string(i + 1).length(), '0') + std::to_string(i + 1);
        json requestNode;
        if (answers[i].empty()) {
            requestNode["result"] = "false";
        } else {
            requestNode["result"] = "true";
            if (answers[i].size() == 1) {
                requestNode["docid"] = answers[i][0].first;
                requestNode["rank"] = answers[i][0].second;
            } else {
                json relevanceArray = json::array();
                for (const auto& p : answers[i]) {
                    json item;
                    item["docid"] = p.first;
                    item["rank"] = p.second;
                    relevanceArray.push_back(item);
                }
                requestNode["relevance"] = relevanceArray;
            }
        }
        answersNode[requestId] = requestNode;
    }
    outputData["answers"] = answersNode;

    // Автоматически определяем путь к папке config
    std::string outputPath = "config/answer.json";
    if (!fs::exists("config") && fs::exists("../config")) {
        outputPath = "../config/answer.json";
    } else if (!fs::exists("config") && fs::exists("../../config")) {
        outputPath = "../../config/answer.json";
    }

    // Открываем файл в режиме очистки и явной записи текстового потока
    std::ofstream outputFile(outputPath, std::ios::out | std::ios::trunc);
    if (outputFile.is_open()) {
        // dump(4) форматирует JSON с отступами в 4 пробела
        outputFile << outputData.dump(4);
        
        // КРИТИЧЕСКИ ВАЖНО: Принудительно выталкиваем данные из буфера памяти на жесткий диск
        outputFile.flush(); 
        outputFile.close();
        
        std::cout << "=== ЗАПИСЬ В ФАЙЛ ===" << std::endl;
        std::cout << "Файл успешно сохранен! Размер: " << fs::file_size(outputPath) << " байт." << std::endl;
        std::cout << "Путь: " << fs::absolute(outputPath) << std::endl;
    } else {
        std::cerr << "Критическая ошибка: Не удалось открыть файл для записи по пути: " << outputPath << std::endl;
    }
}