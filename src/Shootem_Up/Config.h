#pragma once
#include <iostream>
#include <unordered_map>

class Config {
private:
    std::unordered_map<std::string, std::string> m_values; // unordered_map pour les clé = valeurs

    static std::string Delete_Space(const std::string& str); // Fonction pour enlever les espace avant et après le égal

public:
    bool Load(const std::string& filepath); // Fonction pour Load le config dans le main

    bool Has(const std::string& key) const; // Fonction qui vérifie si la clée a une valeurs

    // Fonction qui permet de Récupéré les valeurs selon leur types
    std::string GetString(const std::string& key, const std::string& defaultValue = "") const;
    int GetInt(const std::string& key, int defaultValue = 0) const;
    float GetFloat(const std::string& key, float defaultValue = 0.0f) const;
    bool GetBool(const std::string& key, bool defaultValue = false) const;
};