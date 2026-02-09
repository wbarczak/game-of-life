#include "stdio.h"
#include <SFML/Graphics.hpp>
#include "GameOfLife.hpp"

int main()
{
	GameOfLife game;

	bool pause = true;

	constexpr sf::Vector2u windowDimensions{720, 720};

	sf::RenderWindow window(sf::VideoMode(windowDimensions), "My window");
	window.setFramerateLimit(60);
	
	while (window.isOpen())
	{
		while (const auto event = window.pollEvent())
		{
			if (event->is<sf::Event::Closed>())
			{
				window.close();
			}
			else if (event->is<sf::Event::KeyPressed>())
			{
				const auto& key = event->getIf<sf::Event::KeyPressed>();
				switch (key->code)
				{
				case sf::Keyboard::Key::P:
					pause = !pause;
					break;
				case sf::Keyboard::Key::C:
					game.clear();
					pause = true;
					break;
				}
			}
		}

		if (!pause)
		{
			game.update();
		}
		else
		{
			sf::Vector2i tilePosition = static_cast<sf::Vector2i>(static_cast<sf::Vector2f>(sf::Mouse::getPosition(window))
				/ (static_cast<float>(window.getSize().x) / static_cast<float>(game.k_sides.x)));

			if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left) && window.hasFocus())
			{
				game.setActivity(tilePosition, true);
			}
			else if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Right) && window.hasFocus())
			{
				game.setActivity(tilePosition, false);
			}
		}

		window.clear(sf::Color::Black);

		game.draw(window);

		window.display();
	}
}