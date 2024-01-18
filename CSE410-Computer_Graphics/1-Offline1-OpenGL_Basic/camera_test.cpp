#include <iostream>
#include <bits/stdc++.h>

#ifdef __linux__
#include <GL/glut.h>
#elif WIN32
#include <glut.h>
#include <windows.h>
#endif

#include "camera.h"

using namespace std;

struct
{
    int width, height;
    int xPos, yPos;
} window;

double fps;

double obj_angle;
double obj_rotationSpeed;

struct
{
    double fov;
    double z_near, z_far;
} perspective;

Vector3D origin;
CameraGl camera;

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

    obj_angle = 0;
    obj_rotationSpeed = 15;

    // camera initialization

    origin.X = 0;
    origin.Y = 0;
    origin.Z = 0;
    camera.setCenter(origin.X, origin.Y, origin.Z);
    camera.setEye(0, 4, 10);
    camera.setUp(0, 1, 0);
    camera.setTranslationSpeed(0.5);
    camera.setRotationSpeed(5.0);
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
    int dimension = min(w, h);
    glViewport(0, 0, dimension, dimension);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(perspective.fov, 1, perspective.z_near, perspective.z_far);
    glMatrixMode(GL_MODELVIEW);

    cout << "window \t width: " << w << ", height: " << h << endl;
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
        camera.rotateLeft();
        break;
    case '2':
        camera.rotateRight();
        break;
    case '3':
        camera.lookUp();
        break;
    case '4':
        camera.lookDown();
        break;
    case '5':
        camera.tiltCounterClock();
        break;
    case '6':
        camera.tiltClock();
        break;
    case 'w':
        camera.moveUp(false);
        break;
    case 's':
        camera.moveDown(false);
        break;
    case 'a':
        obj_angle -= obj_rotationSpeed;
        if (obj_angle == -360)
            obj_angle = 0;
        break;
    case 'd':
        obj_angle += obj_rotationSpeed;
        if (obj_angle == 360)
            obj_angle = 0;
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
        camera.moveFront();
        break;
    case GLUT_KEY_DOWN:
        camera.moveBack();
        break;
    case GLUT_KEY_LEFT:
        camera.moveLeft();
        break;
    case GLUT_KEY_RIGHT:
        camera.moveRight();
        break;
    case GLUT_KEY_PAGE_UP:
        camera.moveUp();
        break;
    case GLUT_KEY_PAGE_DOWN:
        camera.moveDown();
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

    camera.look();

    glTranslated(origin.X, origin.Y, origin.Z); // translate origin to its rightful place

    glRotated(obj_angle, 0, 1, 0);

    // draw axes
    draw3DAxesGl(100.0);

    // draw cube
    drawCubeGl(2);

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