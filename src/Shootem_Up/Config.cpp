#include "Config.h"
#include <algorithm>
#include <fstream>
#include <string>
#include <SDL3/SDL.h>

std::string Config::Delete_Space(const std::string& str) {
    size_t start = 0;
    while (start < str.size() && std::isspace(static_cast<unsigned char>(str[start]))) {
        ++start;
    }

    size_t end = str.size();
    while (end > start && std::isspace(static_cast<unsigned char>(str[end - 1]))) {
        --end;
    }

    return str.substr(start, end - start);
}

bool Config::Load(const std::string& filepath)
{
    std::ifstream file(filepath);

    m_values.clear();
    std::string line;
    bool isFirstLine = true;

    while (std::getline(file, line)) {
        if (isFirstLine) {
            isFirstLine = false;
            if (line.size() >= 3 &&
                static_cast<unsigned char>(line[0]) == 0xEF &&
                static_cast<unsigned char>(line[1]) == 0xBB &&
                static_cast<unsigned char>(line[2]) == 0xBF) {
                line.erase(0, 3);
            }
        }

        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }

        std::string lineClean = Delete_Space(line);
        if (lineClean.empty()) {
            continue;
        }

        size_t equal = lineClean.find('=');
        if (equal >= line.size()) {
            continue;
        }

        std::string key = Delete_Space(lineClean.substr(0, equal));
        std::string value = Delete_Space(lineClean.substr(equal + 1));

        if (value.size() >= 2 &&
            ((value.front() == '"' && value.back() == '"') ||
                (value.front() == '\'' && value.back() == '\''))) {
            value = value.substr(1, value.size() - 2);
        }

        if (!key.empty()) {
            m_values[key] = value;
        }
    }

    return true;
}

bool Config::Has(const std::string& key) const
{
    return m_values.find(key) != m_values.end();
}

std::string Config::GetString(const std::string& key, const std::string& defaultValue) const
{
    auto it = m_values.find(key);
    return (it != m_values.end()) ? it->second : defaultValue;
}

int Config::GetInt(const std::string& key, int defaultValue) const
{
    auto it = m_values.find(key);
    if (it == m_values.end()) {
        return defaultValue;
    }
    try {
        return std::stoi(it->second);
    }
    catch (...) {
        return defaultValue;
    }
}

float Config::GetFloat(const std::string& key, float defaultValue) const
{
    auto it = m_values.find(key);
    if (it == m_values.end()) {
        return defaultValue;
    }
    try {
        return std::stof(it->second);
    }
    catch (...) {
        return defaultValue;
    }
}

bool Config::GetBool(const std::string& key, bool defaultValue) const
{
    auto it = m_values.find(key);
    if (it == m_values.end()) {
        return defaultValue;
    }

    std::string val = it->second;
    std::transform(val.begin(), val.end(), val.begin(), [](unsigned char c) {
        return static_cast<char>(std::tolower(c));
        });

    if (val == "1" || val == "true" || val == "yes" || val == "on") {
        return true;
    }
    if (val == "0" || val == "false" || val == "no" || val == "off") {
        return false;
    }
    return defaultValue;
}