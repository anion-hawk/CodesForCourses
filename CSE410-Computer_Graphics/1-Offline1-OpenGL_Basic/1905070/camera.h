#ifndef __GL_CAMERA_H__
#define __GL_CAMERA_H__

#ifdef __linux__
#include <GL/glut.h>
#elif WIN32
#include <glut.h>
#include <windows.h>
#endif

struct Vector3D
{
    double X, Y, Z;
};

class CameraGl
{
private:
    Vector3D eye, center, up, angle;

    double translationSpeed;
    double rotationSpeed;

public:
    CameraGl()
    {
        eye.X = 0;
        eye.Y = 0;
        eye.Z = 0;

        center.X = 0;
        center.Y = 0;
        center.Z = -5;

        up.X = 0;
        up.Y = 1;
        up.Z = 0;

        angle.X = 0;
        angle.Y = 0;
        angle.Z = 0;

        translationSpeed = 0.5;
        rotationSpeed = 5.0;
    }

    Vector3D getEye()
    {
        return eye;
    }

    Vector3D getCenter()
    {
        return center;
    }

    Vector3D getUp()
    {
        return up;
    }

    Vector3D getAngle()
    {
        return angle;
    }

    double getTranslationSpeed()
    {
        return translationSpeed;
    }

    double getRotationSpeed()
    {
        return rotationSpeed;
    }

    void setEye(double x, double y, double z)
    {
        eye.X = x;
        eye.Y = y;
        eye.Z = z;
    }

    void setCenter(double x, double y, double z)
    {
        center.X = x;
        center.Y = y;
        center.Z = z;
    }

    void setUp(double x, double y, double z)
    {
        up.X = x;
        up.Y = y;
        up.Z = z;
    }

    void setAngle(double x, double y, double z)
    {
        angle.X = x;
        angle.Y = y;
        angle.Z = z;
    }

    void setTranslationSpeed(double tspeed)
    {
        translationSpeed = tspeed;
    }

    void setRotationSpeed(double rspeed)
    {
        rotationSpeed = rspeed;
    }

    void look()
    {
        glRotated(angle.X, 1, 0, 0);
        glRotated(angle.Y, 0, 1, 0);
        glRotated(angle.Z, 0, 0, 1);

        gluLookAt(eye.X, eye.Y, eye.Z,
                  center.X, center.Y, center.Z,
                  up.X, up.Y, up.Z);
    }

    void moveLeft(bool changeFocus = true)
    {
        eye.X -= translationSpeed;
        if (changeFocus)
            center.X -= translationSpeed;
    }

    void moveRight(bool changeFocus = true)
    {
        eye.X += translationSpeed;
        if (changeFocus)
            center.X += translationSpeed;
    }

    void moveUp(bool changeFocus = true)
    {
        eye.Y += translationSpeed;
        if (changeFocus)
            center.Y += translationSpeed;
    }

    void moveDown(bool changeFocus = true)
    {
        eye.Y -= translationSpeed;
        if (changeFocus)
            center.Y -= translationSpeed;
    }

    void moveFront(bool changeFocus = true)
    {
        eye.Z -= translationSpeed;
        if (changeFocus)
            center.Z -= translationSpeed;
    }

    void moveBack(bool changeFocus = true)
    {
        eye.Z += translationSpeed;
        if (changeFocus)
            center.Z += translationSpeed;
    }

    void rotateLeft()
    {
        angle.Y -= rotationSpeed;
        if (angle.Y == -360)
            angle.Y = 0;
    }

    void rotateRight()
    {
        angle.Y += rotationSpeed;
        if (angle.Y == 360)
            angle.Y = 0;
    }

    void lookUp()
    {
        angle.X -= rotationSpeed;
        if (angle.X == -360)
            angle.X = 0;
    }

    void lookDown()
    {
        angle.X += rotationSpeed;
        if (angle.X == 360)
            angle.X = 0;
    }

    void tiltCounterClock()
    {
        angle.Z += rotationSpeed;
        if (angle.Z == -360)
            angle.Z = 0;
    }

    void tiltClock()
    {
        angle.Z -= rotationSpeed;
        if (angle.Z == 360)
            angle.Z = 0;
    }
};

#endif