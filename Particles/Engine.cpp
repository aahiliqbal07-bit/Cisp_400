#include "Engine.h"

using namespace sf;
using namespace std;

Engine::Engine()
{
	m_Window.create(VideoMode(1280, 720), "Particles");
}

void Engine::run()
{
	Clock clock;
	cout << "Starting Particle unit tests..." << endl;
	Particle p(m_Window, 4, { (int)m_Window.getSize().x / 2, (int)m_Window.getSize().y / 2 });
	p.unitTests();
	cout << "Unit tests complete.  Starting engine..." << endl;
	while (m_Window.isOpen())
	{
		Time time1 = clock.restart();
		float dt = time1.asSeconds();
		input();
		update(dt);
		draw();
	}
}
void Engine::input() 
{
	Event event;
	while (m_Window.pollEvent(event))
	{
		if (event.type == Event::Closed)
		{
			m_Window.close();
		}
		if (Keyboard::isKeyPressed(Keyboard::Escape))
		{
			m_Window.close();
		}
		if (event.type == sf::Event::MouseButtonPressed)
		{
			if (event.mouseButton.button == Mouse::Left)
			{
				for (int i = 0; i < 5; i++)
				{
					Vector2i mousePos(event.mouseButton.x, event.mouseButton.y);
					int n = (rand() % 25 + 1) / 2;
					Particle p(m_Window, n, mousePos);
					m_particles.push_back(p);
				}
			}
		}
	}
}
void Engine::update(float dtAsSeconds) 
{
	for (auto p : m_particles)
	{
		
		for (auto i = m_particles.begin(); i != m_particles.end();)
		{
			if (i->getTTL() > 0.0)
			{
				i->update(dtAsSeconds);
				++i;
			}
			else 
			{
				i = m_particles.erase(i);
			}
		}
	}
}
void Engine::draw()
{
	m_Window.clear();
	for (Particle& p : m_particles)
	{
		m_Window.draw(p);
	}
	m_Window.display();
}
