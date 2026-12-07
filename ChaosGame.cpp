// Include important C++ libraries here
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include <sstream>
#include <vector>
#include <cstdlib>

//Make the code easier to type with "using namespace"
using namespace sf;
using namespace std;

int main()
{
	// Create a video mode object
	VideoMode vm(1920, 1080);
	// Create and open a window for the game
	RenderWindow window(vm, "Chaos Game!!", Style::Default);
	
	vector<Vector2f> vertices;
	vector<Vector2f> points;
	//Text Declaration							- Aahil
	//This whole thing was just a copy from the Text and Font link he gave us
		String instr = "Click on 3 Random Points, these will be the Verteces"; //Text on screen
		Text text; 
		sf::Font font;
		font.loadFromFile("C:/Windows/Fonts/consola.ttf"); //Choosing a font 
		text.setFont(font); //Applying font
		text.setString(instr); //Set string
		text.setCharacterSize(24); //Char size
		text.setFillColor(sf::Color::Red); // Color
		text.setStyle(sf::Text::Bold | sf::Text::Underlined); //Style choices
		text.setPosition(Vector2f(750, 0)); //Position
	///End of Text Declaration
	while (window.isOpen())
	{
		/*
		****************************************
		Handle the players input
		****************************************
		*/
		Event event;
		
		while (window.pollEvent(event))
		{
		    if (event.type == Event::Closed)
		    {
					// Quit the game when the window is closed
					window.close();
		    }
		    if (event.type == sf::Event::MouseButtonPressed)
		    {
			if (event.mouseButton.button == sf::Mouse::Left)
			{
			    std::cout << "the left button was pressed" << std::endl;
			    std::cout << "mouse x: " << event.mouseButton.x << std::endl;
			    std::cout << "mouse y: " << event.mouseButton.y << std::endl;
	
				if (vertices.size() < 3)
				{
					vertices.push_back(Vector2f(event.mouseButton.x, event.mouseButton.y));
				}
			    else if(points.size() == 0)
			    {
					//Creates 4th point that starts program			- Aahil
					points.push_back(Vector2f(event.mouseButton.x, event.mouseButton.y)); 
			    }
				//Did this for fun
				if (vertices.size() == 3) { text.setString("Click a 4th point to get started"); }
			}
		    }
		}
		if (Keyboard::isKeyPressed(Keyboard::Escape))
		{
			window.close();
		}
		/*
		****************************************
		Update
		****************************************
		*/
		/*	This statement makes the program automatic
			Since a new point is being put in the middle of a random vertici and the most recently put point, 
			we need to use the midpoint formula M = ((x1 + x2) / 2, (y1 + y2) / 2). 
			Use rand() % 3 to pick a random vertici, get the x/y point for that, use .back() to get the most recent
			point places, get the x/y for that, add the 2, half it, and push_back that new point.
		*/
		if(points.size() > 0)
		{
			int num = rand() % 3;
			points.push_back(Vector2f((vertices.at(num).x + points.back().x) / 2, (vertices.at(num).y + points.back().y) / 2));
			num = rand() % 3;
			points.push_back(Vector2f((vertices.at(num).x + points.back().x) / 2, (vertices.at(num).y + points.back().y) / 2));
		}
	
		/*
		****************************************
		Draw
		****************************************
		*/
		window.clear();
		window.draw(text);
		for(int i = 0; i < vertices.size(); i++)
		{
		    RectangleShape rect(Vector2f(10,10));
		    rect.setPosition(Vector2f(vertices[i].x, vertices[i].y));
		    rect.setFillColor(Color::Blue);
		    window.draw(rect);
		}
		for (int i = 0; i < points.size(); i++)
		{
			RectangleShape rect(Vector2f(10, 10));
			rect.setPosition(Vector2f(points[i].x, points[i].y));
			rect.setFillColor(Color::Magenta);
			window.draw(rect);
		}
		///TODO:  Draw points
		window.display();
	}
}
