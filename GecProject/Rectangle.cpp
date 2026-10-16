#include "Rectangle.h"

Rectangle::Rectangle(sf::Vector2f size, sf::Vector2f position)
{
	m_rectangleWidth = size.x;
	m_rectangleHeight = size.y;

	m_rectanglePositionX = position.x;
	m_rectanglePositionY = position.y;
}
