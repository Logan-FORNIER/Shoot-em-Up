#pragma once
#include <string>
#include <unordered_map>

class Config
{
private:
    std::unordered_map<std::string, std::string> m_values;

    static std::string Trim(const std::string& str);

public:
    bool Load(const std::string& filepath);

    bool Has(const std::string& key) const;
    std::string GetString(const std::string& key, const std::string& defaultValue = "") const;
    int GetInt(const std::string& key, int defaultValue = 0) const;
    float GetFloat(const std::string& key, float defaultValue = 0.0f) const;
    bool GetBool(const std::string& key, bool defaultValue = false) const;
};