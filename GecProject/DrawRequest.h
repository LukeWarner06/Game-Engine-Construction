#pragma once
#include <string>

struct DrawRequest
{
	std::string m_textureIdentifier;

	int m_horizontalOffset = 0;
	int m_verticalOffset = 0;

	int m_rectWidth = 0;
	int m_rectHeight = 0;

	float m_rectPositionX = 0.0f;
	float m_rectPositionY = 0.0f;

	float m_rectHorizontalScale = 1.0f;
	float m_rectVerticalScale = 1.0f;

	float m_rectOriginX = 0.0f;
	float m_rectOriginY = 0.0f;
};
