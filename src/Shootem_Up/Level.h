#pragma once
#include <istream>
#include <stdexcept>
#include <string>
#include <vector>


enum class Tile { //types d'Entités
    Empty,
    Obstacle,
    EnemyHover,
    EnemyKamikaze,
    EnemyTurret,
    Boss
};

class Level 
{
private:
    std::vector<std::vector<Tile>> m_columns; //stocke toutes les lignes de chaque colone

    static Tile CharToTile(char c);

public:
    explicit Level(std::istream& input);

    std::size_t GetWidth() const { return m_columns.size(); }
    std::size_t GetHeight() const { return m_columns.front().size(); }
    Tile GetCell(std::size_t x, std::size_t y) const { return m_columns[x][y]; }
};