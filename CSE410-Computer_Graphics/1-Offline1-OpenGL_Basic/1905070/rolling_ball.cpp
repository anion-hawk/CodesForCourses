#include <iostream>
#include <bits/stdc++.h>
#include <math.h>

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

bool simulation;
int halt;
Vector3D velocity;
double roll_angle;
double velocity_delTheta;
double nextCollisionTime;
int nextCollisionWall;
vector<vector<double>> walls;

void init();
void initGl();
void display();
void reshape(int w, int h);
void timer(int);
void keyHandler(unsigned char key, int x, int y);
void specialKeyHandler(int key, int x, int y);

int main(int argc, char **argv)
{
    cout << "Rolling Ball" << endl;

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE | GLUT_DEPTH);

    init();

    glutInitWindowPosition(window.xPos, window.yPos);
    glutInitWindowSize(window.width, window.height);
    glutCreateWindow("Rolling Ball");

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

    origin = {0, -20, -25};
    camera.setEye(0, 0, 0);
    camera.setCenter(origin.X, origin.Y, origin.Z);
    camera.setUp(0, 1, 0);
    camera.setTranslationSpeed(0.5);
    camera.setRotationSpeed(5.0);

    // ball motion
    simulation = false;
    halt = false;
    velocity = {1, 0, -1};
    roll_angle = 0;
    velocity_delTheta = 15 * M_PI / 180.0;
    nextCollisionTime = 1000000000000000000;
    nextCollisionWall = -1;

    // walls
    walls.push_back({-15, -15});
    walls.push_back({-15, 10});
    walls.push_back({10, 10});
    walls.push_back({10, -15});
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

void velocityChange(bool clockwise);
void stepThrough(bool forward = true);
void checkCollision(bool forward = true);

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
    case ' ':
        simulation = !simulation;
        if (simulation)
            checkCollision();
        break;
    case 'j':
        velocityChange(false);
        break;
    case 'l':
        velocityChange(true);
        break;
    case 'i':
        if (!simulation)
            stepThrough();
        break;
    case 'k':
        if (!simulation)
            stepThrough(false);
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

void timer(int)
{
    if (simulation)
        stepThrough();
    glutPostRedisplay();                        // redraw frame
    glutTimerFunc((int)(1000 / fps), timer, 0); // schedule this function again
}

void draw3DAxesGl(double size);
void drawCheckerboardGl(double size, int n);
void drawSphereGl(double radius, Vector3D center, int sectorCount, int stackCount);
void drawWallsGl(double height);
void drawArrowGl();

double sphereColors[2][3] = {{0.25, 0.75, 1},
                             {0, 0.25, 1}};

double radius = 1;
Vector3D sphereCenter = {0, radius, 0};
double sectorCount = 20;
double stackCount = 50;

int displayCounter = 0;

void display()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity(); // resets any transformations from the previous frame

    camera.look();

    glTranslated(origin.X, origin.Y, origin.Z); // translate origin to its rightful place

    glRotated(-45, 0, 1, 0);

    glRotated(obj_angle, 0, 1, 0);

    // draw axes
    // glLineWidth(2);
    // draw3DAxesGl(500);

    // draw checkerboard
    drawCheckerboardGl(1, 500);

    drawWallsGl(4);

    // arrow
    drawArrowGl();

    drawSphereGl(radius, sphereCenter, sectorCount, stackCount);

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

void drawCheckerboardGl(double size, int n)
{
    double color = 1.0;
    glPushMatrix();
    glScaled(size, 1, size);
    glTranslated(-0.5 * size * n, 0, -0.5 * size * n);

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

void drawWallsGl(double height)
{
    glPushMatrix();

    glColor3f(1.0, 0, 0);

    glBegin(GL_QUADS);
    for (int i = 0; i < walls.size(); i++)
    {
        glVertex3d(walls[i][0], 0, walls[i][1]);
        glVertex3d(walls[i][0], height, walls[i][1]);
        glVertex3d(walls[(i + 1) % walls.size()][0], height, walls[(i + 1) % walls.size()][1]);
        glVertex3d(walls[(i + 1) % walls.size()][0], 0, walls[(i + 1) % walls.size()][1]);
    }
    glEnd();

    glPopMatrix();
}

void drawSphereGl(double radius, Vector3D center, int sectorCount, int stackCount)
{

    stackCount += stackCount % 2;

    double sectorStep = 2 * M_PI / sectorCount;
    double stackStep = M_PI / stackCount;
    double x, y, z, xz;
    double sectorAngle, stackAngle;

    // generate coordinates for one sector and half a stack
    vector<Vector3D> vertices;
    for (int i = 0; i <= stackCount / 2 + 1; i++)
    {
        stackAngle = 0.5 * M_PI - i * stackStep; // starting from PI/2 to -PI/2
        xz = 1 * cos(stackAngle);                // r * cos(u)
        y = 1 * sin(stackAngle);                 // r * sin(u)

        // add (sectorCount+1) vertices per stack
        // first and last vertices have same position and normal, but different tex coords
        for (int j = 0; j <= 1; j++)
        {
            sectorAngle = j * sectorStep; // starting from 0 to 2pi

            // vertex position (x, y, z)
            x = xz * cos(sectorAngle); // r * cos(u) * cos(v)
            z = xz * sin(sectorAngle); // r * cos(u) * sin(v)
            vertices.push_back({x, y, z});
        }
    }

    // drawing sphere
    glPushMatrix();
    glTranslated(center.X, center.Y, center.Z);
    glScaled(radius, radius, radius);

    glRotated(roll_angle, velocity.Z, 0, -velocity.X); // rolling effect of ball

    // loop over sectors
    for (int i = 0; i < sectorCount; i++)
    {
        glRotated(360.0 / sectorCount, 0, 1, 0);
        // loop over stacks
        for (int j = 0; j < 2; j++)
        {
            glColor3d(sphereColors[(i + j) % 2][0], sphereColors[(i + j) % 2][1], sphereColors[(i + j) % 2][2]);
            // draw half of the stacks for one sector
            glBegin(GL_TRIANGLES);
            for (int k = 0; k < vertices.size() - 4; k++)
            {
                glVertex3d(vertices[k].X, vertices[k].Y, vertices[k].Z);
                glVertex3d(vertices[k + 1].X, vertices[k + 1].Y, vertices[k + 1].Z);
                glVertex3d(vertices[k + 2].X, vertices[k + 2].Y, vertices[k + 2].Z);
            }
            glEnd();

            glScaled(1, -1, 1);
        }
    }
    glPopMatrix();
}

void drawArrowGl()
{
    glPushMatrix();

    glColor3d(0, 1, 0);
    glLineWidth(5);

    Vector3D arrowShaftTip = {sphereCenter.X + 4 * velocity.X,
                              sphereCenter.Y + 4 * velocity.Y,
                              sphereCenter.Z + 4 * velocity.Z};
    glBegin(GL_LINES);
    glVertex3d(sphereCenter.X, sphereCenter.Y, sphereCenter.Z);
    glVertex3d(arrowShaftTip.X, arrowShaftTip.Y, arrowShaftTip.Z);
    glEnd();

    glBegin(GL_TRIANGLES);
    glVertex3d(arrowShaftTip.X + 0.5 * velocity.X, arrowShaftTip.Y + 0.5 * velocity.Y, arrowShaftTip.Z + 0.5 * velocity.Z);
    glVertex3d(arrowShaftTip.X + 0.5 * velocity.Z, arrowShaftTip.Y, arrowShaftTip.Z - 0.5 * velocity.X);
    glVertex3d(arrowShaftTip.X - 0.5 * velocity.Z, arrowShaftTip.Y, arrowShaftTip.Z + 0.5 * velocity.X);
    glEnd();

    glPopMatrix();
}

void collision(int wall);

void stepThrough(bool forward)
{

    if (forward)
    {
        if (!simulation && halt == 1)
        {
            stepThrough(false);
            return;
        }
        sphereCenter.X += velocity.X;
        sphereCenter.Y += velocity.Y;
        sphereCenter.Z += velocity.Z;
        roll_angle = (roll_angle + 60);
        while (roll_angle >= 360)
            roll_angle -= 360;
        if (simulation)
        {
            nextCollisionTime -= 1;
            if (nextCollisionTime < 1)
            {
                nextCollisionTime = 1000000000;
                collision(nextCollisionWall);
            }
        }
    }
    else
    {
        if (!simulation && halt == -1)
        {
            stepThrough();
            return;
        }
        sphereCenter.X -= velocity.X;
        sphereCenter.Y -= velocity.Y;
        sphereCenter.Z -= velocity.Z;
        roll_angle = (roll_angle - 60);
        while (roll_angle <= -360)
            roll_angle += 360;
    }
    if (!simulation)
        checkCollision(forward);
}

void velocityChange(bool clockwise)
{
    double theta = velocity_delTheta * (clockwise ? 1 : -1);
    double old_x = velocity.X;
    double old_z = velocity.Z;
    velocity.X = old_x * cos(theta) - old_z * sin(theta);
    velocity.Z = old_x * sin(theta) + old_z * cos(theta);
    if (simulation)
        checkCollision();
}

void checkCollision(bool forward)
{
    halt = false;
    double min_time = 100000;
    int collisionWall = -1;
    for (int i = 0; i < walls.size(); i++)
    {
        double time = 0;
        int a = i;
        int b = (i + 1) % walls.size();

        if (walls[a][0] == walls[b][0])
        {
            if (velocity.X == 0)
                continue;
            time = (walls[a][0] - sphereCenter.X - radius) / velocity.X;
        }
        else
        {
            double m = (walls[b][1] - walls[a][1]) / (walls[b][0] - walls[a][0]);
            double denom = velocity.Z - m * velocity.X;
            if (denom == 0)
                continue;
            double numer = m * sphereCenter.X + walls[a][1] - sphereCenter.Z + (m - 1) * radius;
            time = numer / denom;
        }
        if (!forward)
            time = -time;
        if (time < 0)
            continue;
        if (time < min_time)
        {
            min_time = time;
            collisionWall = a;

            // cout << min_time << endl;
        }
    }
    if (simulation)
    {
        nextCollisionTime = min_time;
        nextCollisionWall = collisionWall;
    }
    else
    {
        if (min_time < 1)
            halt = forward ? 1 : -1;
    }
}

void collision(int wall)
{
    // cout << "collision entered" << endl;
    int a = wall;
    int b = (wall + 1) % walls.size();
    Vector3D direction = {(walls[b][0] - walls[a][0]),
                          0,
                          (walls[b][1] - walls[a][1])};
    double dot = (direction.X * velocity.X + direction.Z * velocity.Z);
    double modulus = sqrt(direction.X * direction.X + direction.Z * direction.Z);
    double speed = sqrt(velocity.X * velocity.X + velocity.Z * velocity.Z);
    double factor = dot / (modulus * modulus);

    Vector3D velocityPara = {direction.X * factor, 0, direction.Z * factor};
    Vector3D velocityPerp = {velocity.X - velocityPara.X, 0, velocity.Z - velocityPara.Z};

    velocity.X = velocityPara.X - velocityPerp.X;
    velocity.Z = velocityPara.Z - velocityPerp.Z;
    double newSpeed = sqrt(velocity.X * velocity.X + velocity.Z * velocity.Z);
    // velocity.X *= (speed / newSpeed);
    // velocity.Z *= (speed / newSpeed);
    stepThrough();
    glutPostRedisplay();
    checkCollision();
}