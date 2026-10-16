#include "AnimationClass.h"

AnimationClass::AnimationClass(sf::Texture* texture, int width, int height, SpriteLayout spriteLayout)
{
	m_texture = texture;

	// Null texture pointers and zero/negative frame dimensions are rejected in order to prevent invalid calculations and sprite creation.
	if (m_texture == nullptr || width <= 0 || height <= 0)
	{
		//it failed to load, or was an invalid width or height.
	}

	else
	{
		sf::Vector2u textureXY = m_texture->getSize();

		// Frame dimensions are compared against the textures actual size in order to prevent frames from extending beyond the texture image.
		if (width > textureXY.x || height > textureXY.y)
		{
			return;
		}

		m_frameWidth = width;
		m_frameHeight = height;

		m_spriteOrientation = spriteLayout;

		switch (m_spriteOrientation)
		{
		case SpriteLayout::Horizontal:
			// The modulo checks whether the texture width divides evenly into complete frames, if not it returns early.
			if (textureXY.x % m_frameWidth != 0)
			{
				return;
			}
			m_frameCount = textureXY.x / m_frameWidth;
			break;
		case SpriteLayout::Vertical:
			// The modulo checks whether the texture height divides evenly into complete frames, if not it returns early.
			if (textureXY.y % m_frameHeight != 0)
			{
				return;
			}
			// The number of animation frames is a result of the texture dimensions, individual frame size and its orientation.
			m_frameCount = textureXY.y / m_frameHeight;
			break;
		}

		sf::IntRect rect({ 0, 0 }, { m_frameWidth, m_frameHeight });

		m_animatedRect = rect;

		// The sprite uses the supplied texture and displays the first frame, initially.
		m_animatedSprite = new sf::Sprite(*m_texture);
		m_animatedSprite->setScale({ m_dinosaurScale, m_dinosaurScale });
		m_animatedSprite->setTextureRect(m_animatedRect);
	}
}

AnimationClass::AnimationClass(sf::Texture* texture, std::string textureName, const AnimationConfig& animationConfig)
{
	if (texture == nullptr || animationConfig.m_frameCount <= 0 || animationConfig.cycleDuration <= sf::Time::Zero)
	{
		return;
	}

	else
	{
		m_texture = texture;

		m_textureName = textureName;

		m_frameCount = animationConfig.m_frameCount;

		m_spriteOrientation = animationConfig.orientation;

		m_looping = animationConfig.looping;

		sf::Vector2u textureSize = m_texture->getSize();

		switch (m_spriteOrientation)
		{
		case SpriteLayout::Horizontal:
			if (textureSize.x % m_frameCount != 0)
			{
				return;
			}
			m_frameWidth = textureSize.x / m_frameCount;

			m_frameHeight = textureSize.y;
			break;
		case SpriteLayout::Vertical:
			if (textureSize.y % m_frameCount != 0)
			{
				return;
			}
			m_frameWidth = textureSize.x;

			m_frameHeight = textureSize.y / m_frameCount;
			break;
		}

		m_frameDuration = animationConfig.cycleDuration / static_cast<std::int64_t>(m_frameCount);

		if (m_frameWidth <= 0 || m_frameHeight <= 0 || m_frameDuration <= sf::Time::Zero)
		{
			return;
		}

		sf::IntRect rect({ 0, 0 }, { m_frameWidth, m_frameHeight });

		m_animatedRect = rect;

		// The sprite uses the supplied texture and displays the first frame, initially.
		m_animatedSprite = new sf::Sprite(*m_texture);
		m_animatedSprite->setTextureRect(m_animatedRect);

		m_animatedSprite->setOrigin(sf::Vector2f({ m_frameWidth / 3.0f, m_frameHeight / 2.0f }));
		m_animatedSprite->setScale({ m_dinosaurScale, m_dinosaurScale });
	}
}

// Releases the allocated sprite.
AnimationClass::~AnimationClass()
{
	delete(m_animatedSprite);
}

void AnimationClass::SetFrameDuration(sf::Time frameDuration)
{
	if (frameDuration > sf::Time::Zero)
	{
		m_frameDuration = frameDuration;
	}
}

// The frames advance if the current frame is greater than or equal to the frame count. It then returns to zero at the end and updates the displayed TextureRect.
void AnimationClass::NextFrame()
{
	if (m_animatedSprite == nullptr)
	{
		return;
	}

	m_currentFrame++;

	if (m_currentFrame >= m_frameCount)
	{
		if (m_looping)
		{
			m_currentFrame = 0;
		}

		else
		{
			m_currentFrame = m_frameCount - 1;
		}
	}

	switch (m_spriteOrientation)
	{
	case SpriteLayout::Horizontal:
		m_animatedRect.position.x = m_currentFrame * m_frameWidth;
		break;
	case SpriteLayout::Vertical:
		m_animatedRect.position.y = m_currentFrame * m_frameHeight;
		break;
	}

	m_animatedSprite->setScale({ m_dinosaurScale, m_dinosaurScale });
	m_animatedSprite->setTextureRect(m_animatedRect);
}

void AnimationClass::update(sf::Time dt)
{
	if (!m_looping && m_currentFrame >= m_frameCount - 1)
	{
		return;
	}

	m_spriteTimer += dt;
	// Elapsed time accumulates and multiple frames can be advanced when necessary. This compensates for slower updates.
	while (m_spriteTimer >= m_frameDuration)
	{
		m_spriteTimer -= m_frameDuration;
		m_animatedSprite->setScale({ m_dinosaurScale, m_dinosaurScale });
		NextFrame();

		if (!m_looping && m_currentFrame >= m_frameCount - 1)
		{
			break;
		}
	}
}

void AnimationClass::draw(sf::RenderWindow* window)
{
	// The drawing of the sprite is skipped if the sprite was not successfully created.
	if (m_animatedSprite == nullptr)
	{
		return;
	}
	m_animatedSprite->setScale({ m_dinosaurScale, m_dinosaurScale });
	window->draw(*m_animatedSprite);
}

void AnimationClass::ResetFrameCount()
{
	m_currentFrame = 0;
	m_spriteTimer = sf::Time::Zero;

	m_animatedRect.position.x = 0;
	m_animatedRect.position.y = 0;

	m_animatedSprite->setScale({ m_dinosaurScale, m_dinosaurScale });

	m_animatedSprite->setTextureRect(m_animatedRect);
}

void AnimationClass::SetPosition(sf::Vector2f position)
{
	// The movement of the sprite is skipped if the sprite was not successfully created.
	if (m_animatedSprite == nullptr)
	{
		return;
	}

	m_animatedSprite->setScale({ m_dinosaurScale, m_dinosaurScale });
	m_animatedSprite->setPosition(position);
}

void AnimationClass::SetFacingDirection(bool facingLeft)
{
	// The facing direction of the sprite is skipped if the sprite was not successfully created.
	if (m_animatedSprite == nullptr)
	{
		return;
	}

	if (facingLeft)
	{
		m_animatedSprite->setScale({ -0.5, 0.5 });
	}

	else
	{
		m_animatedSprite->setScale({ 0.5, 0.5 });
	}
}

DrawRequest AnimationClass::GetDrawRequest() const
{
	DrawRequest drawRequest;

	if (m_animatedSprite == nullptr)
	{
		return drawRequest;
	}

	drawRequest.m_textureIdentifier = m_textureName;

	drawRequest.m_horizontalOffset = m_animatedRect.position.x;
	drawRequest.m_verticalOffset = m_animatedRect.position.y;

	drawRequest.m_rectWidth = m_animatedRect.size.x;
	drawRequest.m_rectHeight = m_animatedRect.size.y;

	drawRequest.m_rectPositionX = m_animatedSprite->getPosition().x;
	drawRequest.m_rectPositionY = m_animatedSprite->getPosition().y;

	drawRequest.m_rectHorizontalScale = m_animatedSprite->getScale().x;
	drawRequest.m_rectVerticalScale = m_animatedSprite->getScale().y;

	drawRequest.m_rectOriginX = m_animatedSprite->getOrigin().x;
	drawRequest.m_rectOriginY = m_animatedSprite->getOrigin().y;

	return drawRequest;
}

