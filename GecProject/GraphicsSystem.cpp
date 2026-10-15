#include "GraphicsSystem.h"

GraphicsSystem::GraphicsSystem(sf::RenderWindow* window, TextureManager* textureManager) : m_renderWindow{window}, m_textureManager{textureManager}
{
	
}

void GraphicsSystem::BeginFrame()
{
	if (m_renderWindow == nullptr)
	{
		return;
	}

	m_renderWindow->clear();
}

void GraphicsSystem::Draw(const DrawRequest& drawRequest)
{
	if (m_renderWindow == nullptr || m_textureManager == nullptr)
	{
		return;
	}

	sf::Texture* texture = m_textureManager->GetTexture(drawRequest.m_textureIdentifier);

	if (texture == nullptr)
	{
		return;
	}

	sf::Sprite sprite(*texture);

	sf::IntRect rect({ drawRequest.m_horizontalOffset, drawRequest.m_verticalOffset }, { drawRequest.m_rectWidth, drawRequest.m_rectHeight });

	sprite.setTextureRect(rect);
	sprite.setPosition({ drawRequest.m_rectPositionX, drawRequest.m_rectPositionY });
	sprite.setScale({ drawRequest.m_rectHorizontalScale, drawRequest.m_rectVerticalScale });
	sprite.setOrigin({ drawRequest.m_rectOriginX, drawRequest.m_rectOriginY });

	m_renderWindow->draw(sprite);
}

void GraphicsSystem::EndFrame()
{
	if (m_renderWindow == nullptr)
	{
		return;
	}

	m_renderWindow->display();
}




