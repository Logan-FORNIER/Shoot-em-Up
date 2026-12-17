#include "Level.h"
#include <string>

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
		if (!line.empty() && line.back() == '\r') { line.pop_back(); } //si c vide et derniere


		if (m_columns.empty()) { m_columns.resize(line.size()); }

		for (std::size_t i = 0; i < line.size(); i++)
		{
			m_columns[i].push_back(CharToTile(line[i]));
		}
	}

}
