#include <iostream>
#include <bits/stdc++.h>

#ifdef __linux__
#include <GL/glut.h>
#elif WIN32
#include <glut.h>
#include <windows.h>
#endif

// #include "camera.h"

using namespace std;

struct
{
    int width, height;
    int xPos, yPos;
} window;

double fps;
double cameraSpeed;
double rotationSpeed;

struct
{
    double fov;
    double z_near, z_far;
} perspective;

struct Coordinate
{
    double X, Y, Z;
} eye, center, up, angle;

void init();
void initGl();
void display();
void reshape(int w, int h);
void timer(int);
void keyHandler(unsigned char key, int x, int y);
void specialKeyHandler(int key, int x, int y);

int main(int argc, char **argv)
{
    cout << "Cube to test camera motion" << endl;

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE | GLUT_DEPTH);

    init();

    glutInitWindowPosition(window.xPos, window.yPos);
    glutInitWindowSize(window.width, window.height);
    glutCreateWindow("Basic Cube To Test Camera Motion");

    initGl();

    glutMainLoop();
    return EXIT_SUCCESS;
}

void init()
{
    window.width = 800;
    window.height = 800;
    window.xPos = 400;
    window.yPos = 400;

    fps = 60;

    perspective.fov = 60;
    perspective.z_near = 1;
    perspective.z_far = 201;

    // camera initialization

    eye.X = 0;
    eye.Y = 0;
    eye.Z = 0;

    center.X = 0;
    center.Y = 0;
    center.Z = -5 * perspective.z_near;

    up.X = 0;
    up.Y = 1;
    up.Z = 0;

    angle.X = 0;
    angle.Y = 0;
    angle.Z = 0;

    cameraSpeed = 0.5;
    rotationSpeed = 5;
}

void initGl()
{
    // Set "clearing" or background color
    glClearColor(0.0, 0.0, 0.0, 1); // Black and opaque
    glEnable(GL_DEPTH_TEST);

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutTimerFunc(0, timer, 0);
    glutKeyboardFunc(keyHandler);
    glutSpecialFunc(specialKeyHandler);
}

// callback functions

void reshape(int w, int h)
{
    window.width = w;
    window.height = h;
    glViewport(0, 0, window.width, window.height);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(perspective.fov, w / h, perspective.z_near, perspective.z_far);
    glMatrixMode(GL_MODELVIEW);

    cout << "reshape window \t width: " << w << ", height: " << h << endl;
}

void timer(int)
{

    glutPostRedisplay();                        // redraw frame
    glutTimerFunc((int)(1000 / fps), timer, 0); // schedule this function again
}

void keyHandler(unsigned char key, int x, int y)
{
    // cout << key << " pressed" << endl;
    switch (key)
    {
    case '1':
        angle.Y -= rotationSpeed;
        if (angle.Y == -360)
            angle.Y = 0;
        break;
    case '2':
        angle.Y += rotationSpeed;
        if (angle.Y == 360)
            angle.Y = 0;
        break;
    case '3':
        angle.X -= rotationSpeed;
        if (angle.X == -360)
            angle.X = 0;
        break;
    case '4':
        angle.X += rotationSpeed;
        if (angle.X == 360)
            angle.X = 0;
        break;
    case '5':
        angle.Z += rotationSpeed;
        if (angle.Z == -360)
            angle.Z = 0;
        break;
    case '6':
        angle.Z -= rotationSpeed;
        if (angle.Z == 360)
            angle.Z = 0;
        break;
    case 'w':
        eye.Y += cameraSpeed;
        break;
    case 's':
        eye.Y -= cameraSpeed;
        break;
    case 27:
        exit(0);
        break;
    default:
        cout << "undefined key" << endl;
        break;
    }
}

void specialKeyHandler(int key, int x, int y)
{
    switch (key)
    {
    case GLUT_KEY_UP:
        eye.Z -= cameraSpeed;
        // center.Z -= cameraSpeed;
        break;
    case GLUT_KEY_DOWN:
        eye.Z += cameraSpeed;
        // center.Z += cameraSpeed;
        break;
    case GLUT_KEY_LEFT:
        eye.X -= cameraSpeed;
        center.X -= cameraSpeed;
        break;
    case GLUT_KEY_RIGHT:
        eye.X += cameraSpeed;
        center.X += cameraSpeed;
        break;
    case GLUT_KEY_PAGE_UP:
        eye.Y += cameraSpeed;
        center.Y += cameraSpeed;
        break;
    case GLUT_KEY_PAGE_DOWN:
        eye.Y -= cameraSpeed;
        center.Y -= cameraSpeed;
        break;

    default:
        cout << "undefined key" << endl;
        break;
    }
}

void drawCubeGl(double size);
void draw3DAxesGl(double size);

int displayCounter = 0;

void display()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity(); // resets any transformations from the previous frame

    glRotated(angle.X, 1, 0, 0);
    glRotated(angle.Y, 0, 1, 0);
    glRotated(angle.Z, 0, 0, 1);

    gluLookAt(eye.X, eye.Y, eye.Z,
              center.X, center.Y, center.Z,
              up.X, up.Y, up.Z);

    glTranslated(0, 0, center.Z); // translate origin to the place object in view frustrum

    glRotated(-60, 0, 1, 0);
    glRotated(10, 1, 0, 0);

    // draw axes
    draw3DAxesGl(5.0);

    // draw cube
    drawCubeGl(0.5);

    glutSwapBuffers();
    // cout << "display call: " << ++displayCounter << endl;
}

void draw3DAxesGl(double size)
{
    glPushMatrix();
    glScaled(size, size, size);

    glBegin(GL_LINES);

    // x-axis
    glColor3d(1, 0, 0);
    glVertex3d(-1, 0, 0);
    glVertex3d(1, 0, 0);
    // y-axis
    glColor3d(0, 1, 0);
    glVertex3d(0, -1, 0);
    glVertex3d(0, 1, 0);
    // z-axis
    glColor3d(0, 0, 1);
    glVertex3d(0, 0, -1);
    glVertex3d(0, 0, 1);

    glEnd();

    glPopMatrix();
}

void drawCubeGl(double size)
{
    glPushMatrix();
    glScaled(size, size, size);

    glBegin(GL_QUADS);

    // front
    glColor3f(1.0, 0.0, 0.0);
    glVertex3f(-1.0, 1.0, 1.0);
    glVertex3f(-1.0, -1.0, 1.0);
    glVertex3f(1.0, -1.0, 1.0);
    glVertex3f(1.0, 1.0, 1.0);
    // back
    glColor3f(0.0, 1.0, 0.0);
    glVertex3f(1.0, 1.0, -1.0);
    glVertex3f(1.0, -1.0, -1.0);
    glVertex3f(-1.0, -1.0, -1.0);
    glVertex3f(-1.0, 1.0, -1.0);
    // right
    glColor3f(0.0, 0.0, 1.0);
    glVertex3f(1.0, 1.0, 1.0);
    glVertex3f(1.0, -1.0, 1.0);
    glVertex3f(1.0, -1.0, -1.0);
    glVertex3f(1.0, 1.0, -1.0);
    // left
    glColor3f(1.0, 1.0, 0.0);
    glVertex3f(-1.0, 1.0, -1.0);
    glVertex3f(-1.0, -1.0, -1.0);
    glVertex3f(-1.0, -1.0, 1.0);
    glVertex3f(-1.0, 1.0, 1.0);
    // top
    glColor3f(0.0, 1.0, 1.0);
    glVertex3f(-1.0, 1.0, -1.0);
    glVertex3f(-1.0, 1.0, 1.0);
    glVertex3f(1.0, 1.0, 1.0);
    glVertex3f(1.0, 1.0, -1.0);
    // bottom
    glColor3f(1.0, 0.0, 1.0);
    glVertex3f(-1.0, -1.0, -1.0);
    glVertex3f(-1.0, -1.0, 1.0);
    glVertex3f(1.0, -1.0, 1.0);
    glVertex3f(1.0, -1.0, -1.0);

    glEnd();
    glPopMatrix();
}