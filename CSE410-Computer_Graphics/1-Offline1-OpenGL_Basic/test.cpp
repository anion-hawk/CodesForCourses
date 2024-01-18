#include <iostream>
#include <bits/stdc++.h>

#ifdef __linux__
#include <GL/glut.h>
#elif WIN32
#include <glut.h>
#include <windows.h>
#endif

using namespace std;

int counter = 0;

void init()
{
    glClearColor(0, 0, 0, 1); // sets the colour buffers are reset to when cleared
}

void display()
{
    cout << "Display function call: " << counter++ << endl;
    glClear(GL_COLOR_BUFFER_BIT);

    glBegin(GL_LINES);
    glColor3d(0, 0, 1);
    glVertex2d(-1, 0);
    glVertex2d(1, 0);

    glColor3d(1, 0, 0);
    glVertex2d(0, -1);
    glVertex2d(0, 1);
    glEnd();

    glFlush();
}

int main(int argc, char **argv)
{
    cout << "test" << endl;

    glutInit(&argc, argv);
    glutInitWindowPosition(400, 400);
    glutInitWindowSize(400, 400);
    glutCreateWindow("Test Window");

    init();

    glutDisplayFunc(display);

    glutMainLoop();
    return EXIT_SUCCESS;
}