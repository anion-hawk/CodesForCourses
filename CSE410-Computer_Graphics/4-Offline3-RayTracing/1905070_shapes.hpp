#ifndef __SHAPES_HPP__
#define __SHAPES_HPP__

#include <bits/stdc++.h>
#include "1905070_point.hpp"
#include "1905070_lighting.hpp"

using namespace std;

class Object
{
protected:
	Point position;
	vector<double> color;
	double ambient, diffuse, specular, reflection;
	int shine;

public:
	// constructors and destructor
	Object(const Point &position, const vector<double> &color)
	{
		this->position = position;
		this->color = color;
	}

	Object(const Object &o)
	{
		position = o.position;
		color = o.color;
		ambient = o.ambient;
		diffuse = o.diffuse;
		specular = o.specular;
		reflection = o.reflection;
		shine = o.shine;
	}

	virtual ~Object() {}

	// getters
	Point getPosition() const { return position; }

	virtual vector<double> getColor(Point intersection) const { return color; }

	double getAmbient() const { return ambient; }

	double getDiffuse() const { return diffuse; }

	double getSpecular() const { return specular; }

	double getReflection() const { return reflection; }

	int getShine() const { return shine; }

	// setters
	void setPosition(const Point &position) { this->position = position; }

	void setColor(double r, double g, double b) { color = {r, g, b}; }

	void setCoefficients(double ambient, double diffuse, double specular, double reflection, int shine)
	{
		this->ambient = ambient;
		this->diffuse = diffuse;
		this->specular = specular;
		this->reflection = reflection;
		this->shine = shine;
	}

	void setAmbient(double ambient) { this->ambient = ambient; }

	void setDiffuse(double diffuse) { this->diffuse = diffuse; }

	void setSpecular(double specular) { this->specular = specular; }

	void setReflection(double reflection) { this->reflection = reflection; }

	void setShine(int shine) { this->shine = shine; }

	// helpers
	void print_details(ostream &stream_out = cout) const
	{
		stream_out << "Position: ";
		position.print(stream_out);
		stream_out << "Color: ";
		for (int i = 0; i < color.size(); i++)
			stream_out << color[i] << " ";
		stream_out << endl;
		stream_out << "Ambient: " << ambient << endl;
		stream_out << "Diffuse: " << diffuse << endl;
		stream_out << "Specular: " << specular << endl;
		stream_out << "Reflection: " << reflection << endl;
		stream_out << "Shine: " << shine << endl;
	}

	// other methods
	virtual void draw() = 0;
	virtual double intersect(Ray ray) = 0;
	virtual Point getNormal(Point point) const = 0;
	virtual void print(ostream &stream_out = cout) const = 0;
};

class Sphere : public Object
{
	double radius;

public:
	// constructors and destructor
	Sphere() : Object(Point({0, 0, 0}), vector<double>{1, 1, 1})
	{
		radius = 1;
	}

	Sphere(const double radius, const Point &center) : Object(center, vector<double>{1, 1, 1})
	{
		this->radius = radius;
	}

	Sphere(const Sphere &s) : Object(s)
	{
		radius = s.radius;
	}

	~Sphere() {}

	// getters
	double getRadius() const { return radius; }

	// setters
	void setRadius(double radius) { this->radius = radius; }

	// helpers
	void print(ostream &stream_out = cout) const
	{
		stream_out << "Sphere" << endl;
		stream_out << "Radius: " << radius << endl;
		Object::print_details(stream_out);
	}

	// other methods
	void draw()
	{
		glPushMatrix();
		glTranslated(position[Point::X], position[Point::Y], position[Point::Z]);
		glColor3d(color[0], color[1], color[2]);
		glutSolidSphere(radius, 100, 100);
		glPopMatrix();
	}

	double intersect(Ray ray)
	{
		Point o = ray.getOrigin() - position;
		double b = 2 * ray.getDirection().dot(o);
		double c = o.dot(o) - radius * radius;

		double discriminant = b * b - 4 * c;
		if (discriminant < 0)
			return -1;
		return (-b - sqrt(discriminant)) / 2;
	}

	Point getNormal(Point point) const
	{
		return (point - position).normalize();
	}
};

class Triangle : public Object
{
	Point p1, p2, p3;

public:
	// constructors and destructor
	Triangle() : Object(Point({0, 0, 0}), vector<double>{1, 1, 1})
	{
		p1 = Point({0, 0, 0});
		p2 = Point({1, 0, 0});
		p3 = Point({0, 1, 0});
	}

	Triangle(const Point &p1, const Point &p2, const Point &p3)
		: Object(Point({0, 0, 0}), vector<double>{1, 1, 1})
	{
		this->p1 = p1;
		this->p2 = p2;
		this->p3 = p3;
	}

	Triangle(const Triangle &t) : Object(t)
	{
		p1 = t.p1;
		p2 = t.p2;
		p3 = t.p3;
	}

	~Triangle() {}

	// getters
	Point getP1() const { return p1; }

	Point getP2() const { return p2; }

	Point getP3() const { return p3; }

	// setters
	void setP1(const Point &p1) { this->p1 = p1; }

	void setP2(const Point &p2) { this->p2 = p2; }

	void setP3(const Point &p3) { this->p3 = p3; }

	// helpers
	void print(ostream &stream_out = cout) const
	{
		stream_out << "Triangle" << endl;
		stream_out << "Points: ";
		p1.print(stream_out);
		p2.print(stream_out);
		p3.print(stream_out);
		Object::print_details(stream_out);
	}

	// other methods
	void draw()
	{
		glPushMatrix();
		glTranslated(position[Point::X], position[Point::Y], position[Point::Z]);
		glColor3d(color[0], color[1], color[2]);
		glBegin(GL_TRIANGLES);
		glVertex3d(p1[Point::X], p1[Point::Y], p1[Point::Z]);
		glVertex3d(p2[Point::X], p2[Point::Y], p2[Point::Z]);
		glVertex3d(p3[Point::X], p3[Point::Y], p3[Point::Z]);
		glEnd();
		glPopMatrix();
	}

	double intersect(Ray ray)
	{
		Point e1 = p2 - p1;
		Point e2 = p3 - p1;
		Point h = ray.getDirection().cross(e2);
		double det = e1.dot(h);
		if (det > -0.000001 && det < 0.000001)
			return -1;

		double inv_det = 1 / det;
		Point s = ray.getOrigin() - p1;
		double u = s.dot(h) * inv_det;

		if (u < 0 || u > 1)
			return -1;

		Point q = s.cross(e1);
		double v = ray.getDirection().dot(q) * inv_det;

		if (v < 0 || u + v > 1)
			return -1;

		double t = e2.dot(q) * inv_det;
		return t;
	}

	Point getNormal(Point point) const
	{
		return ((p2 - p1).cross(p3 - p1)).normalize();
	}
};

class GeneralQuadric : public Object
{
private:
	vector<double> coefficients;
	double l, w, h;

	bool isBounded(Point p)
	{
		if (l != 0 && p[Point::X] > l)
			return false;
		if (w != 0 && p[Point::Z] > w)
			return false;
		if (h != 0 && p[Point::Y] > h)
			return false;
		return true;
	}

public:
	GeneralQuadric(const vector<double> &coefficients, const Point &position)
		: Object(position, vector<double>{1, 1, 1})
	{
		this->coefficients = coefficients;
		this->coefficients.resize(10, 0);
	}

	GeneralQuadric(const GeneralQuadric &gq) : Object(gq)
	{
		coefficients = gq.coefficients;
	}

	~GeneralQuadric() {}

	// getters

	vector<double> getCoefficients() const { return coefficients; }
	double getCoefficient(int i) const
	{
		if (i < 0 || i >= 10)
			return 0;
		return coefficients[i];
	}

	// setters
	bool setCoefficient(int i, double value)
	{
		if (i < 0 || i >= 10)
			return false;
		coefficients[i] = value;
		return true;
	}

	void setDimensions(double l, double w, double h)
	{
		this->l = l;
		this->w = w;
		this->h = h;
	}

	// helpers
	void print(ostream &stream_out = cout) const
	{
		stream_out << "General Quadric" << endl;
		stream_out << "Coefficients: ";
		for (int i = 0; i < coefficients.size(); i++)
			stream_out << coefficients[i] << " ";
		stream_out << endl;
		stream_out << "Length: " << l << endl;
		stream_out << "Width: " << w << endl;
		stream_out << "Height: " << h << endl;
		Object::print_details(stream_out);
	}

	// other methods
	void draw() {}

	double intersect(Ray ray)
	{
		vector<vector<double>> terms = vector<vector<double>>(10, vector<double>(3, 0));
		Point o = ray.getOrigin() - position;
		Point d = ray.getDirection();

		// calculating the coefficients of the quadratic equation from the ray and the quadric
		terms[0] = {d[Point::X] * d[Point::X], 2 * d[Point::X] * o[Point::X], o[Point::X] * o[Point::X]};
		terms[2] = {d[Point::Y] * d[Point::Y], 2 * d[Point::Y] * o[Point::Y], o[Point::Y] * o[Point::Y]};
		terms[1] = {d[Point::Z] * d[Point::Z], 2 * d[Point::Z] * o[Point::Z], o[Point::Z] * o[Point::Z]};
		terms[5] = {d[Point::X] * d[Point::Y], d[Point::X] * o[Point::Y] + d[Point::Y] * o[Point::X], o[Point::X] * o[Point::Y]};
		terms[4] = {d[Point::Y] * d[Point::Z], d[Point::Y] * o[Point::Z] + d[Point::Z] * o[Point::Y], o[Point::Y] * o[Point::Z]};
		terms[3] = {d[Point::Z] * d[Point::X], d[Point::Z] * o[Point::X] + d[Point::X] * o[Point::Z], o[Point::Z] * o[Point::X]};
		terms[6] = {0, d[Point::X], o[Point::X]};
		terms[8] = {0, d[Point::Y], o[Point::Y]};
		terms[7] = {0, d[Point::Z], o[Point::Z]};
		terms[9] = {0, 0, 1};

		double alpha = 0, beta = 0, gamma = 0;
		for (int i = 0; i < 10; i++)
		{
			alpha += coefficients[i] * terms[i][0];
			beta += coefficients[i] * terms[i][1];
			gamma += coefficients[i] * terms[i][2];
		}

		double discriminant = beta * beta - 4 * alpha * gamma;
		if (discriminant < 0)
			return -1;
		double t1 = (-beta - sqrt(discriminant)) / (2 * alpha);
		double t2 = (-beta + sqrt(discriminant)) / (2 * alpha);

		if (!isBounded(ray.getPoint(t1)))
			t1 = -1;
		if (!isBounded(ray.getPoint(t2)))
			t2 = -1;

		if (t2 < 0)
			return t1;
		if (t1 < 0)
			return t2;
		if (t1 < t2)
			return t1;
		return t2;
	}

	Point getNormal(Point point) const
	{
		vector<double> normal = vector<double>(3, 0);
		Point p = point - position;
		normal[0] = 2 * coefficients[0] * p[Point::X] + coefficients[3] * p[Point::Z] +
					coefficients[5] * p[Point::Y] + coefficients[6];
		normal[1] = 2 * coefficients[2] * p[Point::Y] + coefficients[4] * p[Point::Z] +
					coefficients[5] * p[Point::X] + coefficients[8];
		normal[2] = 2 * coefficients[1] * p[Point::Z] + coefficients[3] * p[Point::X] +
					coefficients[4] * p[Point::Y] + coefficients[7];
		return Point(normal).normalize();
	}
};

class Floor : public Object
{
private:
	double floorSize, tileSize;

public:
	// constructors and destructor
	Floor(double floorSize, double tileSize)
		: Object(Point({-0.5 * floorSize, 0, -0.5 * floorSize}), vector<double>{1, 0, 0})
	{
		this->floorSize = floorSize;
		this->tileSize = tileSize;
		ambient = 0.5;
		diffuse = 0.3;
		specular = 0.3;
		reflection = 0.4;
		shine = 3;
	}

	Floor(const Floor &f) : Object(f)
	{
		floorSize = f.floorSize;
		tileSize = f.tileSize;
	}

	~Floor() {}

	// getters
	double getFloorSize() const { return floorSize; }

	double getTileSize() const { return tileSize; }

	vector<double> getColor(Point intersection) const
	{
		intersection = (intersection - position) * (1 / tileSize);
		int x = (int)intersection[Point::X];
		int z = (int)intersection[Point::Z];
		if ((x + z) % 2 == 0)
			return {1, 1, 1};
		return {0, 0, 0};
	}

	// helpers
	void print(ostream &stream_out = cout) const
	{
		stream_out << "Floor" << endl;
		stream_out << "Floor Size: " << floorSize << endl;
		stream_out << "Tile Size: " << tileSize << endl;
	}

	// other methods
	void draw()
	{
		double color = 1.0;
		int n = floorSize / tileSize;
		glPushMatrix();
		glTranslated(position[Point::X], position[Point::Y], position[Point::Z]);
		glScaled(tileSize, 1, tileSize);
		for (int i = 0; i < n; i++)
		{

			double color = (double)(i % 2);
			for (int j = 0; j < n; j++)
			{
				color = 1 - color;
				glColor3d(color, color, color);
				glBegin(GL_QUADS);
				glVertex3d(0, 0, 0);
				glVertex3d(0, 0, 1);
				glVertex3d(1, 0, 1);
				glVertex3d(1, 0, 0);
				glEnd();
				glTranslated(1, 0, 0);
			}
			glTranslated(-n, 0, 1);
		}
		glPopMatrix();
	}

	double intersect(Ray ray)
	{
		return -((ray.getOrigin()[Point::Y] - position[Point::Y]) / ray.getDirection()[Point::Y]);
	}

	Point getNormal(Point point) const
	{
		return Point({0, 1, 0});
	}
};

#endif // __SHAPES_HPP__