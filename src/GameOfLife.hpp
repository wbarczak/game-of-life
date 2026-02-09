#pragma once

#include <bitset>
#include "stdint.h"
#include <iostream>
#include <SFML/Graphics.hpp>

class GameOfLife
{
public:

	GameOfLife() = default;
	~GameOfLife() = default;

	static constexpr sf::Vector2u k_sides{ 72, 72 };

	void setActivity(sf::Vector2i point, bool activity)
	{
		assert(point.x < k_sides.x && point.x >= 0 && point.y < k_sides.y && point.y >= 0);
		m_tiles.set(point.y * k_sides.x + point.x, activity);
	}

	void clear()
	{
		m_tiles.reset();
	}

	void update();
	void draw(sf::RenderWindow& window) const;

private:

	uint32_t aliveNeighbours(sf::Vector2i point) const;

	bool isActive(sf::Vector2i point) const
	{
		assert(point.x < k_sides.x && point.x >=0 && point.y < k_sides.y && point.y >= 0);
		return m_tiles[point.y * k_sides.x + point.x];
	}

	std::bitset<k_sides.x * k_sides.y> m_tiles;
};