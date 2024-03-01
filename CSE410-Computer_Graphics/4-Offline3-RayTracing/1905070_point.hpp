#ifndef __POINT_HPP__
#define __POINT_HPP__

#include <bits/stdc++.h>

using namespace std;

class Point
{
private:
	int dim;
	vector<double> coord;
	bool isHomogeneous;

public:
	static const int X = 0;
	static const int Y = 1;
	static const int Z = 2;
	static const int W = 3;

	// constructors and destructor
	Point(int dim = 3, bool isHomogeneous = false)
	{
		this->dim = dim;
		coord.resize(dim);
		this->isHomogeneous = isHomogeneous;
	}

	Point(const vector<double> &coordinates, const bool isHomogeneous = false)
	{
		dim = coordinates.size();
		coord = coordinates;
		this->isHomogeneous = isHomogeneous;
	}

	Point(const Point &p)
	{
		dim = p.dim;
		coord = p.coord;
		isHomogeneous = p.isHomogeneous;
	}

	~Point() { coord.clear(); }

	// getters
	int getDim() const { return dim; }

	vector<double> getCoordinates() const { return coord; }

	double getCoordinate(int axis) const
	{
		if (axis >= dim || axis < 0)
			return 0;
		return coord[axis];
	}

	bool getIsHomogeneous() const { return isHomogeneous; }

	// setters
	void setDim(int dim)
	{
		this->dim = dim;
		coord.resize(dim, 0.0);
	}

	void setHomogeneous(bool isHomogeneous) { this->isHomogeneous = isHomogeneous; }

	bool setCoordinate(int axis, double value)
	{
		if (axis >= dim || axis < 0)
			return false;
		coord[axis] = value;
		return true;
	}

	// helpers
	bool operator==(const Point &p) const
	{
		if (dim != p.dim)
			return false;
		for (int i = 0; i < dim; i++)
			if (coord[i] != p.coord[i])
				return false;
		return true;
	}

	void print(ostream &stream_out = cout) const
	{
		int n = isHomogeneous ? dim - 1 : dim;
		for (int i = 0; i < n; i++)
			stream_out << coord[i] << " ";
		stream_out << endl;
	}

	double operator[](int axis) const
	{
		if (axis >= dim || axis < 0)
			return 0;
		return coord[axis];
	}

	// methods
	double magnitude() const
	{
		double sum = 0;
		for (int i = 0; i < dim; i++)
			sum += coord[i] * coord[i];
		return sqrt(sum);
	}

	double distance(const Point &p) const
	{
		if (dim != p.dim)
			return -1;
		double sum = 0;
		for (int i = 0; i < dim; i++)
			sum += (coord[i] - p.coord[i]) * (coord[i] - p.coord[i]);
		return sqrt(sum);
	}

	Point normalize() const
	{
		double mag = magnitude();
		Point res(dim, isHomogeneous);
		for (int i = 0; i < dim; i++)
			res.coord[i] = coord[i] / mag;
		return res;
	}

	Point operator+(const Point &p) const
	{
		Point res(dim, isHomogeneous);
		for (int i = 0; i < dim; i++)
			res.coord[i] = coord[i] + p.coord[i];
		return res;
	}

	Point operator-(const Point &p) const
	{
		Point res(dim, isHomogeneous);
		for (int i = 0; i < dim; i++)
			res.coord[i] = coord[i] - p.coord[i];
		return res;
	}

	Point operator*(const double &k) const
	{
		Point res(dim, isHomogeneous);
		for (int i = 0; i < dim; i++)
			res.coord[i] = coord[i] * k;
		return res;
	}

	double dot(const Point &p) const
	{
		double res = 0;
		for (int i = 0; i < dim; i++)
			res += coord[i] * p.coord[i];
		return res;
	}

	Point cross(const Point &p) const
	{
		if (dim != 3 || p.dim != 3)
			return Point(dim, isHomogeneous);
		Point res(dim, isHomogeneous);
		res.coord[X] = coord[Y] * p.coord[Z] - coord[Z] * p.coord[Y];
		res.coord[Y] = coord[Z] * p.coord[X] - coord[X] * p.coord[Z];
		res.coord[Z] = coord[X] * p.coord[Y] - coord[Y] * p.coord[X];
		return res;
	}
};

class Ray
{
private:
	Point origin;
	Point direction;

public:
	// constructors and destructor
	Ray() {}

	Ray(Point origin, Point direction)
	{
		this->origin = origin;
		this->direction = direction.normalize();
	}

	Ray(const Ray &ray)
	{
		origin = ray.origin;
		direction = ray.direction;
	}

	~Ray() {}

	// getters
	Point getOrigin() const { return origin; }

	Point getDirection() const { return direction; }

	// setters
	void setOrigin(Point origin) { this->origin = origin; }

	void setDirection(Point direction) { this->direction = direction.normalize(); }

	// methods
	Point getPoint(double t) const { return origin + direction * t; }
};

#endif // __POINT_HPP__