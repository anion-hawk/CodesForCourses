#include <iostream>
#include <bits/stdc++.h>
#include "1905070_classes.hpp"

#ifdef __linux__
#include <GL/glut.h>
#elif WIN32
#include <glut.h>
#include <windows.h>
#endif

using namespace std;

struct
{
	int width, height;
	int xPos, yPos;
} window;

double fps;

Point origin(3);
CameraGL camera;
Scene scene;

struct
{
	double fov;
	double z_near, z_far;
} perspective;

vector<Object *> objects;

bool init();
bool loadData(string filename);
void initGl();
void display();
void reshape(int w, int h);
void timer(int);
void keyHandler(unsigned char key, int x, int y);
void specialKeyHandler(int key, int x, int y);

int main(int argc, char **argv)
{
	cout << "Ray Tracing" << endl;
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE | GLUT_DEPTH);

	if (!init())
		return EXIT_FAILURE;

	glutInitWindowPosition(window.xPos, window.yPos);
	glutInitWindowSize(window.width, window.height);
	glutCreateWindow("Ray Tracing");

	initGl();

	glutMainLoop();

	return EXIT_SUCCESS;
}

bool init()
{
	if (!loadData("scene.txt"))
		return false;
	window.xPos = 400;
	window.yPos = 400;

	fps = 60;

	perspective.fov = 70;
	perspective.z_near = 1;
	perspective.z_far = 500;

	scene.setPerspective(perspective.fov, perspective.z_near, perspective.z_far);

	origin.setCoordinate(Point::X, 0);
	origin.setCoordinate(Point::Y, 0);
	origin.setCoordinate(Point::Z, 0);

	// camera initialization
	camera.setCenter(origin);
	camera.setEye(-40, 20, -30);
	camera.setUp(0, 1, 0);

	scene.setCamera(camera);

	return true;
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

bool loadData(string filename)
{
	ifstream fin(filename);
	if (!fin)
	{
		cout << "File not found" << endl;
		return false;
	}

	Object *floor = new Floor(1000, 10);
	scene.addObject(floor);

	int recursion, dim;
	fin >> recursion;
	scene.setRecursionLevel(recursion);

	fin >> dim;
	window.width = dim;
	window.height = dim;
	scene.setWindowDimensions(dim, dim);
	scene.setImageDimensions(dim, dim);

	int n;
	double x, y, z;
	double r, g, b;
	double amb, diff, spec, refl;
	int shine;
	double cutoff;
	double dir_x, dir_y, dir_z;
	string shape;
	fin >> n;
	Object *obj;
	for (int i = 0; i < n; i++)
	{
		fin >> shape;
		if (shape == "sphere")
		{
			double radius;
			fin >> x >> z >> y;
			fin >> radius;
			obj = new Sphere(radius, Point({x, y, z}));
		}
		else if (shape == "triangle")
		{
			Point p1, p2, p3;
			fin >> x >> z >> y;
			p1 = Point({x, y, z});
			fin >> x >> z >> y;
			p2 = Point({x, y, z});
			fin >> x >> z >> y;
			p3 = Point({x, y, z});
			obj = new Triangle(p1, p2, p3);
		}
		else if (shape == "general")
		{
			double l, w, h;
			vector<double> coefficients(10);
			for (int i = 0; i < 10; i++)
				fin >> coefficients[i];
			fin >> x >> z >> y;
			fin >> l >> w >> h;
			obj = new GeneralQuadric(coefficients, Point({x, y, z}));
			((GeneralQuadric *)obj)->setDimensions(l, w, h);
		}
		else
		{
			cout << "Invalid shape" << endl;
			return false;
		}
		fin >> r >> g >> b;
		fin >> amb >> diff >> spec >> refl;
		fin >> shine;
		obj->setColor(r, g, b);
		obj->setCoefficients(amb, diff, spec, refl, shine);
		scene.addObject(obj);
	}

	fin >> n;
	for (int i = 0; i < n; i++)
	{
		fin >> x >> z >> y;
		fin >> r >> g >> b;
		scene.addPointLight(new PointLight(Point({x, y, z}), {r, g, b}));
	}

	fin >> n;
	for (int i = 0; i < n; i++)
	{
		fin >> x >> z >> y;
		fin >> r >> g >> b;
		fin >> dir_x >> dir_z >> dir_y;
		fin >> cutoff;
		scene.addSpotLight(new SpotLight(Point({x, y, z}), {r, g, b},
										 Point({dir_x, dir_y, dir_z}), cutoff));
	}

	fin.close();
	return true;
}

// callback functions

void reshape(int w, int h)
{
	window.width = w;
	window.height = h;
	int dimension = min(w, h);
	scene.setWindowDimensions(dimension, dimension);

	glViewport(0, 0, dimension, dimension);

	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluPerspective(perspective.fov, 1, perspective.z_near, perspective.z_far);
	glMatrixMode(GL_MODELVIEW);

	cout << "window \t width: " << w << ", height: " << h << endl;
}

void timer(int)
{

	glutPostRedisplay();						// redraw frame
	glutTimerFunc((int)(1000 / fps), timer, 0); // schedule this function again
}

void keyHandler(unsigned char key, int x, int y)
{
	switch (key)
	{
	case '0':
		scene.capture();
		break;
	case '1':
		camera.rotate(Point::Y, false);
		break;
	case '2':
		camera.rotate(Point::Y, true);
		break;
	case '3':
		camera.rotate(Point::X, false);
		break;
	case '4':
		camera.rotate(Point::X, true);
		break;
	case '5':
		camera.rotate(Point::Z, true);
		break;
	case '6':
		camera.rotate(Point::Z, false);
		break;
	case 'w':
		camera.moveUp(true, false);
		break;
	case 's':
		camera.moveUp(false, false);
		break;
	case 'a':
		camera.revolve(Point::Y, false);
		break;
	case 'd':
		camera.revolve(Point::Y, true);
		break;
	case 27:
		exit(EXIT_SUCCESS);
		break;
	default:
		cout << "key: " << key << " pressed" << endl;
		cout << "undefined key" << endl;
		break;
	}
	scene.setCamera(camera);
}

void specialKeyHandler(int key, int x, int y)
{
	switch (key)
	{
	case GLUT_KEY_UP:
		camera.moveForward();
		break;
	case GLUT_KEY_DOWN:
		camera.moveForward(false);
		break;
	case GLUT_KEY_LEFT:
		camera.moveRight(false);
		break;
	case GLUT_KEY_RIGHT:
		camera.moveRight();
		break;
	case GLUT_KEY_PAGE_UP:
		camera.moveUp();
		break;
	case GLUT_KEY_PAGE_DOWN:
		camera.moveUp(false);
		break;
	default:
		cout << "undefined key" << endl;
		break;
	}
	scene.setCamera(camera);
}

// drawing code
void draw3DAxesGl(double size);

int displayCounter = 0;

void display()
{
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glLoadIdentity(); // resets any transformations from the previous frame

	camera.look();

	glTranslated(origin[Point::X], origin[Point::Y], origin[Point::Z]); // translate origin to its rightful place

	// draw axes
	draw3DAxesGl(100.0);

	scene.draw_objects();

	glutSwapBuffers();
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
