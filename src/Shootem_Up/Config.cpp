#include "Config.h"
#include <fstream>

std::string Config::Delete_Space(const std::string& str)
{
	int start = 0;
	while (start < str.size() && (str[start] == ' ' || str[start] == '\t')) {
		start++;
	}

	size_t end = str.size();
	while (end > start && (str[end - 1] == ' ' || str[end - 1] == '\t')) {
		end--;
	}

	size_t length = end - start;
	std::string result = str.substr(start, length);
	return result;
}

bool Config::Load(const std::string& filepath)
{
	std::ifstream file(filepath);
	if (!file.is_open()) {
		return false;
	}

	m_values.clear();
	std::string line;

	while (std::getline(file, line)) {
		if (!line.empty() && line.back() == '\r') {
			line.pop_back();
		}

		std::string lineClean = Delete_Space(line);
		if (lineClean.empty() || lineClean[0] == '#') {
			continue;
		}

		size_t equal = lineClean.find('=');
		if (equal == -1) {
			continue;
		}

		std::string delEqualKey = lineClean.substr(0, equal);
		std::string delEqualValue = lineClean.substr(equal + 1);

		std::string key = Delete_Space(delEqualKey);
		std::string value = Delete_Space(delEqualValue);

		if (!key.empty()) {
			m_values[key] = value;
		}
	}

	return true;
}

std::string Config::GetString(const std::string& key, const std::string& defaultValue) const
{
	if (m_values.find(key) == m_values.end()) {
		return defaultValue;
	}

	std::string value = m_values.at(key);
	return value;
}

int Config::GetInt(const std::string& key, int defaultValue) const
{
	if (m_values.find(key) == m_values.end()) {
		return defaultValue;
	}

	std::string text = m_values.at(key);
	int value = std::stoi(text);
	return value;
}

float Config::GetFloat(const std::string& key, float defaultValue) const
{
	if (m_values.find(key) == m_values.end()) {
		return defaultValue;
	}

	std::string text = m_values.at(key);
	float value = std::stof(text);
	return value;
}
