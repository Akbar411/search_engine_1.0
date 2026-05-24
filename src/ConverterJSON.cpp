#include "ConverterJSON.h"
#include <nlohmann/json.hpp>
#include <filesystem>

using json = nlohmann::json;
namespace fs = std::filesystem;

// Вспомогательная функция для поиска файла в корне или на уровень выше
std::string find_file(const std::string& filename) {
    if (fs::exists(filename)) return filename;
    if (fs::exists("../" + filename)) return "../" + filename;
    return filename; 
}

std::vector<std::string> ConverterJSON::GetTextDocuments() {
    std::string configPath = find_file("config.json");
    std::ifstream configFile(configPath);
    if (!configFile.is_open()) {
        throw std::runtime_error("config file is missing");
    }

    json configData;
    configFile >> configData;
    configFile.close();

    if (!configData.contains("config")) {
        throw std::runtime_error("config file is empty");
    }

    std::cout << "Starting. Engine: " << configData["config"]["name"].get<std::string>() << std::endl;

    std::vector<std::string> textDocuments;
    for (const auto& filePath : configData["files"]) {
        std::string pathStr = filePath.get<std::string>();
        std::ifstream file(find_file(pathStr)); // Ищем файл с учетом путей VS Code
        if (!file.is_open()) {
            std::cerr << "Error: file " << pathStr << " is missing but execution continues." << std::endl;
            continue;
        }
        
        std::string content((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
        textDocuments.push_back(content);
        file.close();
    }

    return textDocuments;
}

int ConverterJSON::GetResponsesLimit() {
    std::ifstream configFile(find_file("config.json"));
    if (!configFile.is_open()) return 5;

    json configData;
    configFile >> configData;
    configFile.close();

    if (configData.contains("config") && configData["config"].contains("max_responses")) {
        return configData["config"]["max_responses"].get<int>();
    }
    return 5;
}

std::vector<std::string> ConverterJSON::GetRequests() {
    std::ifstream requestsFile(find_file("requests.json"));
    if (!requestsFile.is_open()) {
        std::cerr << "requests.json is missing" << std::endl;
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

    // Записываем ответы в корень проекта, чтобы их было легко найти в VS Code
    std::string outputPath = fs::exists("config.json") ? "answers.json" : "../answers.json";
    std::ofstream outputFile(outputPath, std::ios::trunc);
    if (outputFile.is_open()) {
        outputFile << outputData.dump(4);
        outputFile.close();
    }
}