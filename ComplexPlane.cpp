#include <SFML/Graphics.hpp>
#include "ComplexPlane.h"
#include <iostream>
#include <cmath>
#include <sstream>
#include <complex>

using namespace sf;

using namespace std;

ComplexPlane::ComplexPlane(int pixelWidth, int pixelHeight)
{
	//pixel_size.x = pixelWidth;
	//pixel_size.y = pixelHeight;
	m_pixel_size = { pixelWidth, pixelHeight };

	m_aspectRatio = static_cast<float>(pixelHeight) / pixelWidth;

	m_plane_center = { (float)0.0, (float)0.0 };
	m_plane_size = { BASE_WIDTH, BASE_HEIGHT * m_aspectRatio };
	m_zoomCount = 0;
	m_state = State::CALCULATING;

	m_vArray.setPrimitiveType(Points);
	m_vArray.resize(pixelWidth * pixelHeight);


}

void ComplexPlane::draw(RenderTarget& target, RenderStates states) const
{
	target.draw(m_vArray); //taregt has a draw function thats overrided
}

void ComplexPlane::updateRender()
{
	int pixelHeight = m_pixel_size.y;
	int pixelWidth = m_pixel_size.x;

	if (m_state == State::CALCULATING)
	{
		for (int i = 0; i < pixelHeight; i++)
		{
			for (int j = 0; j < pixelWidth; j++)
			{
				m_vArray[i * pixelWidth + j].position = { (float)j, (float)i };

				Vector2f coord = mapPixelToCoords({ j, i });

				size_t count = countIterations(coord);

				Uint8 r, g, b;

				iterationsToRGB(count, r, g, b);

				m_vArray[i * pixelWidth + j].color = { r, g, b };
			}
		}

		m_state = State::DISPLAYING;
	}

} //edited

Vector2f ComplexPlane::mapPixelToCoords(Vector2i mousePixel)
{
	// equation: ((n  - a) / (b - a)) * (d - c) + c
	//n = mouse coord -> mousePixel
	//a = screen range starting value (NOT complex coord range) -> 0 or m_pixel_size.y
	//b = screen range ending value -> m_pixel_size.x or 0
	//d = ending value of complex coord range (max) 
	//c = starting value of complex coord range (min)
	
	//how far along j or i: (n  - a) / (b - a)
	float j_percent = static_cast<float>(mousePixel.x) / m_pixel_size.x;//a = 0
	float i_percent = (static_cast<float>(mousePixel.y) - m_pixel_size.y) / (0 - m_pixel_size.y);//b = 0


	float j_min = m_plane_center.x - m_plane_size.x / (float)2.0;
	float i_min = m_plane_center.y - m_plane_size.y / (float)2.0;

	//NOTE: d - c = current width or height = m_plane_size.x or .y
	float x = j_percent * m_plane_size.x + j_min;
	float y = i_percent * m_plane_size.y + i_min;

	Vector2f complex_coord;
	complex_coord.x = x;
	complex_coord.y = y;

	return complex_coord;
}

size_t ComplexPlane::countIterations(Vector2f coord)
{
	complex<double> c(coord.x, coord.y);
	complex<double> z(0.0, 0.0);

	size_t count = 0;

	while ((z.real() * z.real() + z.imag() * z.imag()) <= 4.0 && count < MAX_ITER)
	{
		z = z * z + c;
		count += 1;
	}

	return count;
} //added

void ComplexPlane::zoomIn() //Done
{
	m_zoomCount++;
	float x = BASE_WIDTH * pow(BASE_ZOOM, m_zoomCount);
	float y = BASE_HEIGHT * m_aspectRatio * pow(BASE_ZOOM, m_zoomCount);
	m_plane_size = Vector2f(x, y);
	m_state = State::CALCULATING;
}
void ComplexPlane::zoomOut() //Done
{
	m_zoomCount--;
	float x = BASE_WIDTH * pow(BASE_ZOOM, m_zoomCount);
	float y = BASE_HEIGHT * m_aspectRatio * pow(BASE_ZOOM, m_zoomCount);
	m_plane_size = Vector2f(x, y);
	m_state = State::CALCULATING;
}
void ComplexPlane::setCenter(Vector2i mousePixel) //Done
{
	m_plane_center = mapPixelToCoords(mousePixel);
	m_state = State::CALCULATING;
}
void ComplexPlane::setMouseLocation(Vector2i mousePixel) //Done
{
	m_mouseLocation = mapPixelToCoords(mousePixel);
}
void ComplexPlane::loadText(Text& text) //DOne
{
	stringstream ss;
	ss << "Mandelbrot Set" << endl;
	ss << "Center: (" << m_plane_center.x << ", " << m_plane_center.y << ")" << endl;
	ss << "Cursor: (" << m_mouseLocation.x << ", " << m_mouseLocation.y << ")" << endl;
	ss << "Left-click to zoom in" << endl;
	ss << "Right click to zoom out" << endl;

	text.setString(ss.str());
	text.setColor(Color::White);
} 
void ComplexPlane::iterationsToRGB(size_t count, Uint8& r, Uint8& g, Uint8& b) // Done
{
	if (count == MAX_ITER) { r = 0; g = 0; b = 0; }
	else
	{
		if (count < 12) 
		{
			g = 0; b = 255;
			r = count * 21;
		}
		else if (count < 24)
		{
			r = 0; b = 255;
			g = (count - 12) * 21;
		}
		else if (count < 36)
		{
			r = 0; g = 255;
			b = (count - 24) * 21;
		}
		else if (count < 48)
		{
			b = 0; g = 255;
			r = (count - 36) * 21;
		}
		else if (count < 60)
		{
			r = 255; b = 0;
			g = (count - 48) * 21;
		}
		else { r = 255; g = 0; b = 0; }
	}
	

}

