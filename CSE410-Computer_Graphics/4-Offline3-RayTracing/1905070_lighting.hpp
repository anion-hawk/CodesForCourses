#ifndef __LIGHTING_HPP__
#define __LIGHTING_HPP__

#include <bits/stdc++.h>
#include "1905070_point.hpp"

using namespace std;

class PointLight
{
protected:
	Point position;
	vector<double> color;

public:
	// constructors and destructor
	PointLight(const Point &position, const vector<double> &color)
	{
		this->position = position;
		this->color = color;
	}

	PointLight(const PointLight &pl)
	{
		position = pl.position;
		color = pl.color;
	}

	~PointLight() {}

	// getters
	Point getPosition() const { return position; }

	vector<double> getColor() const { return color; }

	// setters
	void setPosition(const Point &position) { this->position = position; }

	void setColor(double r, double g, double b) { color = {r, g, b}; }

	// other methods
	void draw()
	{
		glPushMatrix();
		glTranslated(position[Point::X], position[Point::Y], position[Point::Z]);
		glColor3d(0.8 * color[0], 0.8 * color[1], 0.8 * color[2]);
		glutSolidSphere(1, 100, 100);
		glPopMatrix();
	}
};

class SpotLight : public PointLight
{
protected:
	Point direction;
	double cutoff;

public:
	// constructors and destructor
	SpotLight(const Point &position, const vector<double> &color, const Point &direction, double cutoff)
		: PointLight(position, color)
	{
		this->direction = direction.normalize();
		this->cutoff = cutoff;
	}

	SpotLight(const SpotLight &sl)
		: PointLight(sl.position, sl.color)
	{
		direction = sl.direction;
		cutoff = sl.cutoff;
	}

	~SpotLight() {}

	// getters
	Point getDirection() const { return direction; }

	double getCutoff() const { return cutoff; }

	// setters
	void setDirection(const Point &direction) { this->direction = direction.normalize(); }

	void setCutoff(double cutoff) { this->cutoff = cutoff; }
};

#endif // __LIGHTING_HPP__