#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include "TextureManager.h"
#include "DrawRequest.h"

class GraphicsSystem
{
public:
	GraphicsSystem(sf::RenderWindow* window, TextureManager* textureManager);

	void BeginFrame();

	void Draw(const DrawRequest& drawRequest);

	void EndFrame();

private:
	sf::RenderWindow* m_renderWindow = nullptr;

	TextureManager* m_textureManager = nullptr;
};

