#include "stdio.h"
#include <SFML/Graphics.hpp>
#include "Input.hpp"
#include "GameOfLife.hpp"

int main()
{
	GameOfLife game;
	sfu::Input input;

	bool pause = true;

	constexpr sf::Vector2u windowDimensions{720, 720};

	sf::RenderWindow window(sf::VideoMode(windowDimensions), "Game of life");
	window.setFramerateLimit(60);
	
	while (window.isOpen())
	{
		input.registerFrameStart();

		while (const auto event = window.pollEvent())
		{
			if (event->is<sf::Event::Closed>())
			{
				window.close();
			}
			else if (event->is<sf::Event::KeyPressed>())
			{
				const auto scan = event->getIf<sf::Event::KeyPressed>();
				input.registerPress(scan);
			}
			else if (event->is<sf::Event::KeyReleased>())
			{
				const auto scan = event->getIf<sf::Event::KeyReleased>();
				input.registerRelease(scan);
			}
			else if (event->is<sf::Event::MouseButtonPressed>())
			{
				const auto button = event->getIf<sf::Event::MouseButtonPressed>();
				input.registerPress(button);
			}
			else if (event->is<sf::Event::MouseButtonReleased>())
			{
				const auto button = event->getIf<sf::Event::MouseButtonReleased>();
				input.registerRelease(button);
			}
			else if (event->is<sf::Event::MouseMoved>())
			{
				const auto move = event->getIf<sf::Event::MouseMoved>();
				input.registerMove(move);
			}
			else if (event->is<sf::Event::MouseEntered>())
			{
				input.registerMouseInWindow(true);
			}
			else if (event->is<sf::Event::MouseLeft>())
			{
				input.registerMouseInWindow(false);
			}
		}

		if (input.isPressed(sf::Keyboard::Scan::P))
		{
			pause = !pause;
		}
		if (input.isPressed(sf::Keyboard::Scan::C))
		{
			game.clear();
			pause = true;
		}

		if (!pause)
		{
			game.update();
		}
		else if (input.isMouseInWindow())
		{
			sf::Vector2i tilePosition = static_cast<sf::Vector2i>(static_cast<sf::Vector2f>(input.getMousePosition())
				/ (static_cast<float>(window.getSize().x) / static_cast<float>(game.k_sides.x)));

			tilePosition.x = std::max(tilePosition.x, 0);
			tilePosition.x = std::min(tilePosition.x, static_cast<int32_t>(game.k_sides.x));
			tilePosition.y = std::max(tilePosition.y, 0);
			tilePosition.y = std::min(tilePosition.y, static_cast<int32_t>(game.k_sides.y));

			if (input.isHeld(sf::Mouse::Button::Left))
			{
				game.setActivity(tilePosition, true);
			}
			else if (input.isHeld(sf::Mouse::Button::Right))
			{
				game.setActivity(tilePosition, false);
			}
		}

		window.clear(sf::Color::Black);

		game.draw(window);

		window.display();
	}
}