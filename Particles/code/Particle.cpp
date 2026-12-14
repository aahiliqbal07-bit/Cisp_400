#include "Particle.h"
#include <cstdlib>

Particle::Particle(RenderTarget& target, int numPoints, Vector2i mouseClickPosition)
    : m_ttl(TTL), m_numPoints(numPoints), m_A(2, numPoints) 
{
    m_cartesianPlane.setCenter(0, 0);

    //Y on pixel coord system goes downward, in cartesian y goes up, so...
    //flipping y value of target flips makes y go up
    m_cartesianPlane.setSize(target.getSize().x, (-1.0) * target.getSize().y);

    //converts pixel coord of mouse clock to cartesian via built in function
    m_centerCoordinate = target.mapPixelToCoords(mouseClickPosition, m_cartesianPlane);

    //gives angular velocity rad/s
    m_radiansPerSec = (float)rand() / RAND_MAX * M_PI;

    //x and y components of velocity
    m_vx = rand() % 401 + 100;
    m_vy = rand() % 401 + 100;
    //randomizes x direction of velcoity -> y excluded cause based on gravity
    if (rand() % 2 != 0)
    {
        m_vx *= -1;
    }
    //center color
    m_color1 = Color::White;
    //outer vertices color, automatically gradient by SFML when constructing triangles
    m_color2 = Color(rand() % 256,
        rand() % 256,
        rand() % 256);
    //random starting angle relative to 90 degrees
    double theta = (float)rand() / RAND_MAX * (M_PI / 2);
    //angular displacement possible in between 2 points
    double dtheta = 2 * M_PI / (m_numPoints - 1);

    for (int j = 0; j < m_numPoints - 1; ++j)
    {
        //random radius
        double r = rand() % 61 + 20;
        //vertical and hrizonal components of radius vector
        //magnitude of radius time cos and sin of angle
        double dx = r * cos(theta);
        double dy = r * sin(theta);
        m_A(0, j) = m_centerCoordinate.x + dx;
        m_A(1, j) = m_centerCoordinate.y + dy;

        //moves theta over angluar displacement to next 'r to point' vector
        theta += dtheta;
    }
    //extra code to match last vector with start of next vector i
    m_A(0, m_numPoints - 1) = m_A(0, 0);
    m_A(1, m_numPoints - 1) = m_A(1, 0);
}
void Particle::translate(double xShift, double yShift)
{
    TranslationMatrix T(xShift, yShift, m_numPoints);

    m_A = T + m_A;

    m_centerCoordinate.x += xShift;
    m_centerCoordinate.y += yShift;
}

void Particle::rotate(double theta)
{
    Vector2f temp = { m_centerCoordinate.x, m_centerCoordinate.y };

    translate(-m_centerCoordinate.x, -m_centerCoordinate.y);

    RotationMatrix R(theta);

    m_A = R * m_A;

    translate(temp.x, temp.y);
}
void Particle::scale(double c)
{
    Vector2f temp = { m_centerCoordinate.x, m_centerCoordinate.y };

    translate(-m_centerCoordinate.x, -m_centerCoordinate.y);

    ScalingMatrix S(c);

    m_A = S * m_A;

    translate(temp.x, temp.y);
}

void Particle::draw(RenderTarget& target, RenderStates states) const
{
    VertexArray lines(TriangleFan, m_numPoints + 1);

    Vector2f center(target.mapCoordsToPixel(m_centerCoordinate, m_cartesianPlane));

    lines[0].position = center;
    lines[0].color = m_color1;

    for (size_t j = 1; j <= m_numPoints; ++j)
    {
       
        Vector2f cart_point = {(float)m_A(0, j - 1), (float)m_A(1, j - 1)};

        Vector2f pixel_point(target.mapCoordsToPixel(cart_point, m_cartesianPlane));

        lines[j].position = pixel_point;
        lines[j].color = m_color2;

    }
    target.draw(lines);
}
void Particle::update(float dt)
{
    //elapsed time
    m_ttl -= dt;
    
    //multiplies seconds passed * angular velocity to get angular displacement -> rotates
    rotate(dt * m_radiansPerSec);

    //shrinks the radius of the vertices on a particle
    scale(SCALE);

    //change in x position = x-component of velocity (Vx) * change in time (dt)
    float dx = m_vx * dt;
    
    //using final velocity eq: Vy = Voy - gdt -> find final m_vy due to gravity over time
    m_vy -= G * dt;
    //change in y = Vy * dt
    float dy = m_vy * dt;

    //translate change in x and y
    translate(dx, dy); 
}
bool Particle::almostEqual(double a, double b, double eps)
{
	return fabs(a - b) < eps;
}

void Particle::unitTests()
{
    int score = 0;

    cout << "Testing RotationMatrix constructor...";
    double theta = M_PI / 4.0;
    RotationMatrix r(M_PI / 4);
    if (r.getRows() == 2 && r.getCols() == 2 && almostEqual(r(0, 0), cos(theta))
        && almostEqual(r(0, 1), -sin(theta))
        && almostEqual(r(1, 0), sin(theta))
        && almostEqual(r(1, 1), cos(theta)))
    {
        cout << "Passed.  +1" << endl;
        score++;
    }
    else
    {
        cout << "Failed." << endl;
    }

    cout << "Testing ScalingMatrix constructor...";
    ScalingMatrix s(1.5);
    if (s.getRows() == 2 && s.getCols() == 2
        && almostEqual(s(0, 0), 1.5)
        && almostEqual(s(0, 1), 0)
        && almostEqual(s(1, 0), 0)
        && almostEqual(s(1, 1), 1.5))
    {
        cout << "Passed.  +1" << endl;
        score++;
    }
    else
    {
        cout << "Failed." << endl;
    }

    cout << "Testing TranslationMatrix constructor...";
    TranslationMatrix t(5, -5, 3);
    if (t.getRows() == 2 && t.getCols() == 3
        && almostEqual(t(0, 0), 5)
        && almostEqual(t(1, 0), -5)
        && almostEqual(t(0, 1), 5)
        && almostEqual(t(1, 1), -5)
        && almostEqual(t(0, 2), 5)
        && almostEqual(t(1, 2), -5))
    {
        cout << "Passed.  +1" << endl;
        score++;
    }
    else
    {
        cout << "Failed." << endl;
    }

    
    cout << "Testing Particles..." << endl;
    cout << "Testing Particle mapping to Cartesian origin..." << endl;
    if (m_centerCoordinate.x != 0 || m_centerCoordinate.y != 0)
    {
        cout << "Failed.  Expected (0,0).  Received: (" << m_centerCoordinate.x << "," << m_centerCoordinate.y << ")" << endl;
    }
    else
    {
        cout << "Passed.  +1" << endl;
        score++;
    }

    cout << "Applying one rotation of 90 degrees about the origin..." << endl;
    Matrix initialCoords = m_A;
    rotate(M_PI / 2.0);
    bool rotationPassed = true;
    for (int j = 0; j < initialCoords.getCols(); j++)
    {
        if (!almostEqual(m_A(0, j), -initialCoords(1, j)) || !almostEqual(m_A(1, j), initialCoords(0, j)))
        {
            cout << "Failed mapping: ";
            cout << "(" << initialCoords(0, j) << ", " << initialCoords(1, j) << ") ==> (" << m_A(0, j) << ", " << m_A(1, j) << ")" << endl;
            rotationPassed = false;
        }
    }
    if (rotationPassed)
    {
        cout << "Passed.  +1" << endl;
        score++;
    }
    else
    {
        cout << "Failed." << endl;
    }

    cout << "Applying a scale of 0.5..." << endl;
    initialCoords = m_A;
    scale(0.5);
    bool scalePassed = true;
    for (int j = 0; j < initialCoords.getCols(); j++)
    {
        if (!almostEqual(m_A(0, j), 0.5 * initialCoords(0,j)) || !almostEqual(m_A(1, j), 0.5 * initialCoords(1, j)))
        {
            cout << "Failed mapping: ";
            cout << "(" << initialCoords(0, j) << ", " << initialCoords(1, j) << ") ==> (" << m_A(0, j) << ", " << m_A(1, j) << ")" << endl;
            scalePassed = false;
        }
    }
    if (scalePassed)
    {
        cout << "Passed.  +1" << endl;
        score++;
    }
    else
    {
        cout << "Failed." << endl;
    }

    cout << "Applying a translation of (10, 5)..." << endl;
    initialCoords = m_A;
    translate(10, 5);
    bool translatePassed = true;
    for (int j = 0; j < initialCoords.getCols(); j++)
    {
        if (!almostEqual(m_A(0, j), 10 + initialCoords(0, j)) || !almostEqual(m_A(1, j), 5 + initialCoords(1, j)))
        {
            cout << "Failed mapping: ";
            cout << "(" << initialCoords(0, j) << ", " << initialCoords(1, j) << ") ==> (" << m_A(0, j) << ", " << m_A(1, j) << ")" << endl;
            translatePassed = false;
        }
    }
    if (translatePassed)
    {
        cout << "Passed.  +1" << endl;
        score++;
    }
    else
    {
        cout << "Failed." << endl;
    }

    cout << "Score: " << score << " / 7" << endl;
}
