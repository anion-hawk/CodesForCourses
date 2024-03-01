#ifndef __CAMERA_GL_HPP__
#define __CAMERA_GL_HPP__

#include <bits/stdc++.h>
#include "1905070_point.hpp"

#ifdef __linux__
#include <GL/glut.h>
#elif WIN32
#include <glut.h>
#include <windows.h>
#endif

using namespace std;

class CameraGL
{
private:
	Point eye, center, up, angle;
	double translateSpeed, rotateSpeed;

	Point l, r, u; // front, right and up directions, normalized and coperpendicular

	void updateDirectionVectors()
	{
		l = (center - eye).normalize();
		r = l.cross(up).normalize();
		u = r.cross(l).normalize();
	}

public:
	// constructors and destructor
	CameraGL()
	{
		eye = Point(vector<double>{0, 0, 0});
		center = Point(vector<double>{0, 0, -5});
		up = Point(vector<double>{0, 1, 0});
		angle = Point(vector<double>{0, 0, 0});
		translateSpeed = 2;
		rotateSpeed = 10.0;
		updateDirectionVectors();
	}

	CameraGL(const CameraGL &c)
	{
		eye = c.eye;
		center = c.center;
		up = c.up;
		angle = c.angle;
		translateSpeed = c.translateSpeed;
		rotateSpeed = c.rotateSpeed;
		updateDirectionVectors();
	}

	~CameraGL() {}

	// getters
	Point getEye() const { return eye; }

	Point getCenter() const { return center; }

	Point getUp() const { return up; }

	Point getAngle() const { return angle; }

	Point getLook() const { return l; }
	Point getRight() const { return r; }
	Point getUpDirection() const { return u; }

	double getTranslateSpeed() const { return translateSpeed; }

	double getRotateSpeed() const { return rotateSpeed; }

	// setters
	void setEye(double x, double y, double z)
	{
		eye = Point(vector<double>{x, y, z});
		updateDirectionVectors();
	}

	void setEye(const Point &eye)
	{
		this->eye = eye;
		updateDirectionVectors();
	}

	void setCenter(double x, double y, double z)
	{
		center = Point(vector<double>{x, y, z});
		updateDirectionVectors();
	}

	void setCenter(const Point &center)
	{
		this->center = center;
		updateDirectionVectors();
	}

	void setUp(double x, double y, double z)
	{
		up = Point(vector<double>{x, y, z});
		updateDirectionVectors();
	}

	void setUp(const Point &up)
	{
		this->up = up;
		updateDirectionVectors();
	}

	void setAngle(double pitch, double yaw, double roll)
	{
		angle = Point(vector<double>{pitch, yaw, roll});
	}

	void setTranslateSpeed(double translateSpeed)
	{
		this->translateSpeed = translateSpeed;
	}

	void setRotateSpeed(double rotateSpeed)
	{
		this->rotateSpeed = rotateSpeed;
	}

	// helpers
	void print(bool verbose = false, ostream &stream_out = cout) const
	{
		stream_out << "Eye: ";
		eye.print(stream_out);
		stream_out << "Center: ";
		center.print(stream_out);
		stream_out << "Up: ";
		up.print(stream_out);
		stream_out << "Angle: ";
		angle.print(stream_out);
		stream_out << "Translate speed: " << translateSpeed << endl;
		stream_out << "Rotate speed: " << rotateSpeed << endl;
		if (verbose)
		{
			stream_out << "---Direction vectors---" << endl;
			stream_out << "Front: ";
			l.print(stream_out);
			stream_out << "Right: ";
			r.print(stream_out);
			stream_out << "Up: ";
			u.print(stream_out);
		}
	}

	// camera movement
	void moveForward(bool direction = true, bool changeFocus = true)
	{
		double delta = translateSpeed * (direction ? 1 : -1);
		eye = eye + l * delta;
		if (changeFocus)
			center = center + l * delta;
		updateDirectionVectors();
	}

	void moveRight(bool direction = true, bool changeFocus = true)
	{
		double delta = translateSpeed * (direction ? 1 : -1);
		eye = eye + r * delta;
		if (changeFocus)
			center = center + r * delta;
		updateDirectionVectors();
	}

	void moveUp(bool direction = true, bool changeFocus = true)
	{
		double delta = translateSpeed * (direction ? 1 : -1);
		eye = eye + up.normalize() * delta;
		if (changeFocus)
			center = center + up.normalize() * delta;
		updateDirectionVectors();
	}

	bool rotate(int axis, bool clockwise) // X: up/down (pitch), Y: left/right (yaw), Z: roll
	{
		double theta = rotateSpeed * (clockwise ? 1 : -1);
		if (axis < 0 || axis > 2)
			return false;

		angle.setCoordinate(axis, angle[axis] + theta);
		if (angle[axis] >= 360)
			angle.setCoordinate(axis, angle[axis] - 720);
		if (angle[axis] <= -360)
			angle.setCoordinate(axis, angle[axis] + 720);
		updateDirectionVectors();
		return true;
	}

	// look
	void look()
	{
		glRotated(angle[Point::X], 1, 0, 0);
		glRotated(angle[Point::Y], 0, 1, 0);
		glRotated(angle[Point::Z], 0, 0, 1);

		gluLookAt(eye[Point::X], eye[Point::Y], eye[Point::Z],
				  center[Point::X], center[Point::Y], center[Point::Z],
				  up[Point::X], up[Point::Y], up[Point::Z]);
	}

	void revolve(int axis, bool clockwise)
	{
		double theta = 15 * (M_PI / 180) * (clockwise ? 1 : -1);
		if (axis < 0 || axis > 2)
			return;

		Point oldEye = eye - center;
		Point newEye = oldEye;
		newEye.setCoordinate((axis + 1) % 3, oldEye[(axis + 1) % 3] * cos(theta) -
												 oldEye[(axis + 2) % 3] * sin(theta));
		newEye.setCoordinate((axis + 2) % 3, oldEye[(axis + 1) % 3] * sin(theta) +
												 oldEye[(axis + 2) % 3] * cos(theta));
		eye = center + newEye;
		updateDirectionVectors();
	}
};

#endif // __CAMERA_GL_HPP__