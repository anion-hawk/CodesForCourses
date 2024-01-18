#include <iostream>
#include <math.h>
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

double maxOctDim, octDim, maxRadius, radius;
int steps;

void init();
void initGl();
void display();
void reshape(int w, int h);
void timer(int);
void keyHandler(unsigned char key, int x, int y);
void specialKeyHandler(int key, int x, int y);

int main(int argc, char **argv)
{
    cout << "Magic Cube" << endl;

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE | GLUT_DEPTH);

    init();

    glutInitWindowPosition(window.xPos, window.yPos);
    glutInitWindowSize(window.width, window.height);
    glutCreateWindow("Magic Cube");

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
    perspective.z_far = 101;

    obj_angle = 0;
    obj_rotationSpeed = 15;

    // camera initialization

    origin = {0, -8, -16};
    camera.setEye(0, 0, 0);
    camera.setCenter(origin.X, origin.Y, origin.Z);
    camera.setUp(0, 1, 0);
    camera.setTranslationSpeed(0.5);
    camera.setRotationSpeed(5.0);

    // object state
    maxOctDim = 1;
    maxRadius = maxOctDim / sqrt(3);
    octDim = maxOctDim;
    radius = 0;
    steps = 16;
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
    case '.':
        if (radius > 0)
        {
            radius -= maxRadius / steps;
            octDim += maxOctDim / steps;
        }
        break;
    case ',':
        if (octDim > 0)
        {
            radius += maxRadius / steps;
            octDim -= maxOctDim / steps;
        }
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

void draw3DAxesGl(double size);
void drawOctahedronGl(double size);
void drawCubeSphereFaceGl(int subdivision);
void drawCubeSphereGl(double radius, int subdivision);
void drawCylinderGl(double radius, double length, int segments);
void drawCylindersGl(int segments);

int displayCounter = 0;

void display()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity(); // resets any transformations from the previous frame

    camera.look();

    glTranslated(origin.X, origin.Y, origin.Z); // translate origin to its rightful place
    glRotated(-45, 0, 1, 0);
    glRotated(obj_angle, 0, 1, 0);

    glScaled(5, 5, 5);

    // draw axes
    // draw3DAxesGl(10);

    drawOctahedronGl(octDim);
    drawCubeSphereGl(radius, 6);
    // drawCylindersGl(10);

    glutSwapBuffers();
    // cout << "display call: " << ++displayCounter << endl;
}

double cylinderColor[3] = {1.0, 1.0, 0};
double octahedronColor[2][3] = {{0, 1.0, 1.0},
                                {1.0, 0, 1.0}};
double sphereColor[3][3] = {{1, 0, 0},
                            {0, 1, 0},
                            {0, 0, 1}};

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

void drawOctahedronGl(double size)
{
    double shift = (maxOctDim - octDim) / 3.0;

    glPushMatrix();

    for (int i = 0; i < 2; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            glPushMatrix();

            glTranslated(shift, shift, shift);
            glScaled(size, size, size);

            glColor3d(octahedronColor[j % 2][0], octahedronColor[j % 2][1], octahedronColor[j % 2][2]);
            glBegin(GL_TRIANGLES);
            glVertex3d(1, 0, 0);
            glVertex3d(0, 1, 0);
            glVertex3d(0, 0, 1);
            glEnd();

            glPopMatrix();
            glRotated(90, 0, 1, 0);
        }
        glScaled(1, -1, 1);
        glRotated(90, 0, 1, 0);
    }

    glPopMatrix();
}

void drawCubeSphereFaceGl(int subdivision)
{
    int dimension = (int)pow(2, subdivision);
    double interval = 2.0 / dimension;
    // cout << dimension << " " << interval << endl;
    vector<vector<Vector3D>> vertices;

    for (int i = 0; i <= dimension; i++)
    {
        vector<Vector3D> row;
        for (int j = 0; j <= dimension; j++)
        {
            double x = -1.0 + i * interval;
            double y = 1.0;
            double z = -1.0 + j * interval;
            double modulus = sqrt(x * x + y * y + z * z);
            row.push_back({x / modulus, y / modulus, z / modulus});
            // cout << modulus << " " << x / modulus << " " << y / modulus << " " << z / modulus << endl;
        }
        vertices.push_back(row);
    }

    for (int i = 0; i < dimension; i++)
    {
        for (int j = 0; j < dimension; j++)
        {
            glBegin(GL_QUADS);
            glVertex3d(vertices[i][j].X, vertices[i][j].Y, vertices[i][j].Z);
            glVertex3d(vertices[i][j + 1].X, vertices[i][j + 1].Y, vertices[i][j + 1].Z);
            glVertex3d(vertices[i + 1][j + 1].X, vertices[i + 1][j + 1].Y, vertices[i + 1][j + 1].Z);
            glVertex3d(vertices[i + 1][j].X, vertices[i + 1][j].Y, vertices[i + 1][j].Z);
            glEnd();
        }
    }
}

void drawCubeSphereGl(double radius, int subdivision)
{
    glPushMatrix();

    for (int i = 0; i < 3; i++)
    {
        glColor3d(sphereColor[i][0], sphereColor[i][1], sphereColor[i][2]);
        for (int j = 0; j < 2; j++)
        {
            glPushMatrix();
            glTranslated(0, octDim, 0);
            glScaled(radius, radius, radius);
            drawCubeSphereFaceGl(subdivision);
            glPopMatrix();
            glScaled(1, -1, 1);
        }
        if (i == 0)
            glRotated(90, 0, 0, 1);
        if (i == 1)
            glRotated(90, 1, 0, 0);
    }

    glPopMatrix();
}

void drawCylinderGl(double radius, double length, int segments)
{
    vector<vector<Vector3D>> vertices;
    double angle = 70.5287794 * M_PI / 180.0;
    double theta = -0.5 * angle;
    for (int i = 0; i <= segments; i++)
    {

        vector<Vector3D> row;
        for (int j = 0; j <= 1; j++)
        {
            double x = radius * cos(theta);
            double y = length / 2 * (j == 0 ? -1 : 1);
            double z = radius * sin(theta);
            row.push_back({x, y, z});
            // cout << modulus << " " << x / modulus << " " << y / modulus << " " << z / modulus << endl;
        }
        theta += angle / segments;
        vertices.push_back(row);
    }
    glPushMatrix();

    glColor3d(cylinderColor[0], cylinderColor[1], cylinderColor[2]);

    for (int i = 0; i < segments; i++)
    {
        glBegin(GL_QUADS);
        glVertex3d(vertices[i][0].X, vertices[i][0].Y, vertices[i][0].Z);
        glVertex3d(vertices[i + 1][0].X, vertices[i + 1][0].Y, vertices[i + 1][0].Z);
        glVertex3d(vertices[i + 1][1].X, vertices[i + 1][1].Y, vertices[i + 1][1].Z);
        glVertex3d(vertices[i][1].X, vertices[i][1].Y, vertices[i][1].Z);
        glEnd();
    }

    glPopMatrix();
}

void drawCylindersGl(int segments)
{
    glPushMatrix();
    glRotated(90, 1, 0, 1);
    glTranslated(0, 0, octDim);
    drawCylinderGl(radius, octDim, segments);

    glPopMatrix();
}