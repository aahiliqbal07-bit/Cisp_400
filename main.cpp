// ConsoleApplication1.cpp : This file contains the 'main' function. Program execution begins and ends there.
//
#include <SFML/Graphics.hpp>
#include "ComplexPlane.h"
#include <iostream>


using namespace sf;
using namespace std;

int main()

{

	int pixelWidth = (VideoMode::getDesktopMode().width) / 2;

	int pixelHeight = (VideoMode::getDesktopMode().height) / 2;

	VideoMode vm(pixelWidth, pixelHeight);

	RenderWindow window(vm, "Rainbow Screen", Style::Default);
	ComplexPlane plane(pixelWidth, pixelHeight);
	Font font;
	Text text;
	font.loadFromFile("C:/Windows/Fonts/consola.ttf"); //Choosing a font 
	text.setFont(font); //Applying font
	text.setCharacterSize(24); 
	text.setFillColor(Color::White); 
	
	//frame loop
	while (window.isOpen())
	{
		///Input
		if (Keyboard::isKeyPressed(Keyboard::Escape))
		{
			window.close();
		}
		Event event; //gives events of the last frame
		while (window.pollEvent(event))
		{
			if (event.type == sf::Event::Closed) window.close();
			if (event.type == sf::Event::MouseButtonPressed)
			{
				if (event.mouseButton.button == sf::Mouse::Left)
				{
					cout << "Mouse Button Pressed" << endl;
					cout << "x: " << event.mouseButton.x << endl;
					cout << "y: " << event.mouseButton.y << endl;
					Vector2i mouseLoc(event.mouseButton.x, event.mouseButton.y);
					plane.zoomIn();
					plane.setCenter(mouseLoc);
				}
				if (event.mouseButton.button == sf::Mouse::Right)
				{
					cout << "Right Mouse Button Pressed" << endl;
					cout << "x: " << event.mouseButton.x << endl;
					cout << "y: " << event.mouseButton.y << endl;
					Vector2i mouseLoc(event.mouseButton.x, event.mouseButton.y);
					plane.zoomOut();
					plane.setCenter(mouseLoc);
				}
			}
			if (event.type == event.MouseMoved)
			{
				Vector2i mouseLoc(event.mouseMove.x, event.mouseMove.y);
				plane.setMouseLocation(mouseLoc);
			}
			if (Keyboard::isKeyPressed(Keyboard::Escape))
			{
				window.close();
			}
		}

		///Update
		plane.updateRender();
		plane.loadText(text);

		///Draw

		window.clear();
		window.draw(plane);
		window.draw(text);
		window.display();
	}
}

