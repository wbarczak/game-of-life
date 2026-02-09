#include <algorithm>
#include "assert.h"
#include "GameOfLife.hpp"

void GameOfLife::update()
{
	std::bitset<k_sides.x* k_sides.y> updatedMap;
	for (int32_t y = 0; y < k_sides.y; ++y) for (int32_t x = 0; x < k_sides.x; ++x)
	{
		uint32_t neighbours = GameOfLife::aliveNeighbours(sf::Vector2i{ x, y });
		updatedMap[y * k_sides.y + x] = neighbours == 3 || neighbours == 2 && GameOfLife::isActive(sf::Vector2i{ x,y });
	}

	m_tiles = updatedMap;
}

void GameOfLife::draw(sf::RenderWindow& window) const
{
	float tileSide = static_cast<float>(window.getSize().x) / static_cast<float>(k_sides.x);

	sf::RectangleShape rectangle(sf::Vector2f{ tileSide, tileSide });
	rectangle.setFillColor(sf::Color::White);
	rectangle.setOutlineColor(sf::Color{255, 255, 255, 20});
	rectangle.setOutlineThickness(window.getSize().x * 0.002);

	for (int32_t y = 0; y < k_sides.y; ++y) for (int32_t x = 0; x < k_sides.x; ++x)
	{
		rectangle.setPosition(sf::Vector2f{ x * tileSide, y * tileSide });

		if (GameOfLife::isActive(sf::Vector2i{ x, y }))
		{
			rectangle.setFillColor(sf::Color::White);
		}
		else
		{
			rectangle.setFillColor(sf::Color::Black);
		}

		window.draw(rectangle);
	}
}

uint32_t GameOfLife::aliveNeighbours(sf::Vector2i point) const
{
	int32_t top = std::max(point.y - 1, 0);
	int32_t bottom = std::min(point.y + 1, (int32_t)k_sides.y - 1);
	int32_t left = std::max(point.x - 1, 0);
	int32_t right = std::min(point.x + 1, (int32_t)k_sides.x - 1);

	uint32_t neighbours = 0;
	for (int32_t y = top; y <= bottom; ++y) for (int32_t x = left; x <= right; ++x)
	{
		neighbours += GameOfLife::isActive(sf::Vector2i{ x, y });
	}

	if (GameOfLife::isActive(sf::Vector2i(point)))
	{
		--neighbours;
	}

	return neighbours;
}