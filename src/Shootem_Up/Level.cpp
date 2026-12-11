#include "Level.h"

Tile Level::CharToTile(char c)
{
	switch (c) {
	case '-': return Tile::Empty;
	case '#': return Tile::Obstacle;
	case 'H': return Tile::EnemyHover;
	case 'K': return Tile::EnemyKamikaze;
	case 'T': return Tile::EnemyTurret;
	case 'B': return Tile::Boss;
	}
	return Tile();
}

Level::Level(std::istream& input)
{
	std::string line;
	while (std::getline(input, line))
	{
		if (line.empty() && line.back() == '\r') { line.pop_back(); } //si c vide et derniere

		if (line.empty()) { throw std::invalid_argument("Empty level row"); } //si c vide

		if (m_columns.empty()) { m_columns.resize(line.size()); }
		else if (line.size() != m_columns.size()) { throw std::invalid_argument("Invalid level row width"); }

		for (std::size_t i = 0; i < line.size() - 1; i++)
		{
			m_columns[i].push_back(CharToTile(line[i]));
		}
	}

} 