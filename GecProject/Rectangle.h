#pragma once

#include <SFML/Graphics.hpp>

class Rectangle
{
public:
	Rectangle(sf::Vector2f size, sf::Vector2f position);

private:
    float m_rectangleWidth = 0.0f;
	float m_rectangleHeight = 0.0f;

	float m_rectanglePositionX = 0.0f;
	float m_rectanglePositionY = 0.0f;
};

