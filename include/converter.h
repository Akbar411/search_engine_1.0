#pragma once

#include <vector>
#include <string>

class ConverterJSON {
public:
    ConverterJSON() = default;
    
    std::vector<std::string> GetTextDocuments() const;
    int GetResponsesLimit() const;
    std::vector<std::string> GetRequests() const;
    void putAnswers(std::vector<std::vector<std::pair<int, float>>> answers);
};