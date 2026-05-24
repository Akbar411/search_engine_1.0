#pragma once

#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <exception>

class ConverterJSON {
public:
    ConverterJSON() = default;
    std::vector<std::string> GetTextDocuments();
    int GetResponsesLimit();
    std::vector<std::string> GetRequests();
    void putAnswers(std::vector<std::vector<std::pair<int, float>>> answers);
};