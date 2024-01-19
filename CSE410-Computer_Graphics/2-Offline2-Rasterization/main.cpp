#include <iostream>
#include <iomanip>
#include <bits/stdc++.h>
#include <sys/stat.h>

#include "point.hpp"
#include "matrix.hpp"
#include "triangle.hpp"
#include "bitmap_image.hpp"

using namespace std;

unsigned long int Triangle::g_seed = 1;

// global variables
int print_precision = 7;
ofstream fout;
string scene_file, config_file, out_dir;

// scene variables
stack<Matrix> transformation_stack;
Matrix current(4, 4);
vector<Triangle> triangles;
Point eye(3);
Point look(3);
Point up(3);
double fov_y, aspect_ratio, near, far;

// config variables
int screen_width, screen_height;

// z-buffer variables
vector<vector<double>> z_buffer;
vector<vector<vector<int>>> frame_buffer;
double x_min = -1.0, x_max = 1.0;
double y_min = -1.0, y_max = 1.0;
double z_min = -1.0, z_max = 1.0;

// function prototypes
void create_dir(const string dir_name);
bool read_scene();
bool read_config();
bool apply_view_transform();
bool apply_projection_transform();
bool clip_and_scan();
void print_triangles(string filename);

int main(int argc, char **argv)
{
    if (argc < 3 || argc > 4)
    {
        cout << "Usage: ./main <scene.txt> <config.txt> <optional: out_dir>" << endl;
        return EXIT_FAILURE;
    }

    // setup
    scene_file = argv[1];
    config_file = argv[2];

    out_dir = ((argc == 4) ? argv[3] : "out");
    out_dir += "/";
    cout << "Scene file       :  " << scene_file << endl;
    cout << "Config file      :  " << config_file << endl;
    cout << "Output directory :  " << out_dir << endl;
    cout << endl;

    create_dir(out_dir);

    fout << setprecision(print_precision) << fixed;

    current = Matrix::identity(4);

    // stage 1: modelling transformation
    if (!read_scene())
    {
        cout << "Failed to read scene file." << endl;
        return EXIT_FAILURE;
    }
    cout << "Stage 1: Modelling Transformation" << endl;
    print_triangles("stage1.txt");

    // stage 2: view transformation
    if (!apply_view_transform())
    {
        cout << "Failed to apply view transformation." << endl;
        return EXIT_FAILURE;
    }
    cout << "Stage 2: View Transformation" << endl;
    print_triangles("stage2.txt");

    // stage 3: projection transformation
    if (!apply_projection_transform())
    {
        cout << "Failed to apply projection transformation." << endl;
        return EXIT_FAILURE;
    }
    cout << "Stage 3: Projection Transformation" << endl;
    print_triangles("stage3.txt");

    // stage 4: clipping and scan conversion
    if (!read_config())
    {
        cout << "Failed to read config file." << endl;
        return EXIT_FAILURE;
    }

    // initialize buffers
    z_buffer = vector<vector<double>>(screen_height, vector<double>(screen_width, z_max));
    frame_buffer = vector<vector<vector<int>>>(screen_height,
                                               vector<vector<int>>(screen_width,
                                                                   vector<int>(3, 0)));
    clip_and_scan();

    fout.open(out_dir + "z_buffer.txt");
    fout << setprecision(print_precision - 1) << fixed;
    for (int i = 0; i < screen_height; i++)
    {
        for (int j = 0; j < screen_width; j++)
            if (z_buffer[i][j] < z_max)
                fout << z_buffer[i][j] << "\t";
        fout << endl;
    }
    fout.close();

    // image generation
    bitmap_image image(screen_width, screen_height);
    for (int i = 0; i < screen_height; i++)
    {
        for (int j = 0; j < screen_width; j++)
        {
            image.set_pixel(j, i, frame_buffer[i][j][0], frame_buffer[i][j][1], frame_buffer[i][j][2]);
        }
    }
    image.save_image(out_dir + "out.bmp");

    // cleanup
    while (!transformation_stack.empty())
        transformation_stack.pop();

    triangles.clear();

    for (int i = 0; i < screen_height; i++)
    {
        for (int j = 0; j < screen_width; j++)
            frame_buffer[i][j].clear();
        frame_buffer[i].clear();
        z_buffer[i].clear();
    }
    frame_buffer.clear();
    z_buffer.clear();

    return EXIT_SUCCESS;
}

Point Rodrigues(Point direction, Point axis, double angle)
{
    Point result = direction * cos(angle * M_PI / 180);
    result = result + (axis.cross(direction) * sin(angle * M_PI / 180));
    result = result + (axis * axis.dot(direction) * (1 - cos(angle * M_PI / 180)));
    return result;
}

Matrix getRotationMatrix(Point axis, double angle)
{
    axis = axis.normalize();
    Point c1 = Rodrigues(Point({1, 0, 0}), axis, angle);
    Point c2 = Rodrigues(Point({0, 1, 0}), axis, angle);
    Point c3 = Rodrigues(Point({0, 0, 1}), axis, angle);

    vector<vector<double>> mat;
    mat.push_back(c1.getCoordinates());
    mat.push_back(c2.getCoordinates());
    mat.push_back(c3.getCoordinates());
    mat.push_back(vector<double>({0, 0, 0, 1}));
    mat[0].push_back(0);
    mat[1].push_back(0);
    mat[2].push_back(0);
    Matrix result = Matrix(mat);
    result = result.transpose();
    return result;
}

bool read_scene()
{
    ifstream fin;
    fin.open(scene_file);
    if (!fin.is_open())
        return false;

    string command;
    double x, y, z;

    fin >> x >> y >> z;
    eye = Point({x, y, z});
    fin >> x >> y >> z;
    look = Point({x, y, z});
    fin >> x >> y >> z;
    up = Point({x, y, z});
    fin >> fov_y >> aspect_ratio >> near >> far;

    while (true)
    {
        fin >> command;
        if (command == "end")
            break;
        else if (command == "push")
            transformation_stack.push(current);
        else if (command == "pop")
        {
            if (transformation_stack.empty())
            {
                cout << "Bad scene file: pop called when stack is empty" << endl;
                fin.close();
                return false;
            }
            else
            {
                current = transformation_stack.top();
                transformation_stack.pop();
            }
        }
        else if (command == "triangle")
        {
            vector<Point> points;
            for (int i = 0; i < 3; i++)
            {
                fin >> x >> y >> z;
                points.push_back(Point({x, y, z, 1}, true));
            }
            Triangle triangle = Triangle(points, true);
            triangle.transform(current);
            triangles.push_back(triangle);
        }
        else
        {
            Matrix temp = Matrix::identity(4);
            if (command == "translate")
            {
                fin >> x >> y >> z;
                temp.setElement(X, W, x);
                temp.setElement(Y, W, y);
                temp.setElement(Z, W, z);
            }
            else if (command == "scale")
            {
                fin >> x >> y >> z;
                temp.setElement(X, X, x);
                temp.setElement(Y, Y, y);
                temp.setElement(Z, Z, z);
            }
            else if (command == "rotate")
            {
                double angle;
                fin >> angle >> x >> y >> z;
                Point axis = Point({x, y, z}, false);
                temp = getRotationMatrix(axis, angle);
            }
            else
            {
                cout << "Bad scene file: unknown command" << endl;
                fin.close();
                return false;
            }
            current = current * temp;
        }
    }

    fin.close();
    cout << "Scene file read successfully." << endl;
    return true;
}

bool read_config()
{
    ifstream fin;
    fin.open(config_file);
    if (!fin.is_open())
        return false;

    fin >> screen_width >> screen_height;

    fin.close();
    cout << "Config file read successfully." << endl;
    return true;
}

bool apply_view_transform()
{
    Point l = (look - eye).normalize();
    Point r = l.cross(up).normalize();
    Point u = r.cross(l).normalize();

    Matrix T = Matrix::identity(4);
    T.setElement(X, W, -eye.getCoordinate(X));
    T.setElement(Y, W, -eye.getCoordinate(Y));
    T.setElement(Z, W, -eye.getCoordinate(Z));

    vector<vector<double>> mat;
    mat.push_back(r.getCoordinates());
    mat.push_back(u.getCoordinates());
    mat.push_back((l * -1).getCoordinates());
    mat[0].push_back(0);
    mat[1].push_back(0);
    mat[2].push_back(0);
    mat.push_back(vector<double>({0, 0, 0, 1}));

    Matrix R = Matrix(mat);
    Matrix V = R * T;
    for (int i = 0; i < triangles.size(); i++)
        triangles[i].transform(V);

    return true;
}

bool apply_projection_transform()
{
    double fov_x = fov_y * aspect_ratio;
    double t = near * tan(fov_y * M_PI / 360);
    double r = near * tan(fov_x * M_PI / 360);
    double depth = far - near;

    vector<vector<double>> mat;
    mat.push_back(vector<double>({near / r, 0, 0, 0}));
    mat.push_back(vector<double>({0, near / t, 0, 0}));
    mat.push_back(vector<double>({0, 0, -(far + near) / depth, -(2 * far * near) / depth}));
    mat.push_back(vector<double>({0, 0, -1, 0}));

    Matrix P = Matrix(mat);
    for (int i = 0; i < triangles.size(); i++)
        triangles[i].transform(P);
    return true;
}

bool clip_and_scan()
{
    double dx = (x_max - x_min) / screen_width;
    double dy = (y_max - y_min) / screen_height;
    double top_Y = y_max - dy / 2;
    double bottom_Y = y_min + dy / 2;
    double left_X = x_min + dx / 2;
    double right_X = x_max - dx / 2;

    for (int i = 0; i < triangles.size(); i++)
    {
        vector<Point> points = triangles[i].getPoints();
        // find top and bottom scanline
        double top_point = max(points[0].getCoordinate(Y),
                               max(points[1].getCoordinate(Y), points[2].getCoordinate(Y)));
        double bottom_point = min(points[0].getCoordinate(Y),
                                  min(points[1].getCoordinate(Y), points[2].getCoordinate(Y)));
        top_point = min(top_point, y_max);
        bottom_point = max(bottom_point, y_min);

        // repeat for each scanline
        for (double y = bottom_point - dy * 20; y <= top_point; y += dy)
        {
            // find left and right endpoints
            double left_point = 2;
            double right_point = -2;
            double z1, z2;
            for (int j = 0; j < 3; j++)
            {
                if (points[j].getCoordinate(Y) < y && points[(j + 1) % 3].getCoordinate(Y) < y)
                    continue;
                else if (points[j].getCoordinate(Y) > y && points[(j + 1) % 3].getCoordinate(Y) > y)
                    continue;
                else if (points[j].getCoordinate(Y) == y && points[(j + 1) % 3].getCoordinate(Y) == y)
                {
                    if (points[j].getCoordinate(X) < points[(j + 1) % 3].getCoordinate(X))
                    {
                        left_point = points[j].getCoordinate(X);
                        right_point = points[(j + 1) % 3].getCoordinate(X);
                        z1 = points[j].getCoordinate(Z);
                        z2 = points[(j + 1) % 3].getCoordinate(Z);
                    }
                    else
                    {
                        left_point = points[(j + 1) % 3].getCoordinate(X);
                        right_point = points[j].getCoordinate(X);
                        z1 = points[(j + 1) % 3].getCoordinate(Z);
                        z2 = points[j].getCoordinate(Z);
                    }
                }
                else
                {
                    double x = points[j].getCoordinate(X);
                    double slope = (y - points[j].getCoordinate(Y)) /
                                   (points[(j + 1) % 3].getCoordinate(Y) - points[j].getCoordinate(Y));
                    x += slope * (points[(j + 1) % 3].getCoordinate(X) - x);
                    if (left_point > x)
                    {
                        left_point = x;
                        z1 = points[j].getCoordinate(Z);
                        z1 += slope * (points[(j + 1) % 3].getCoordinate(Z) - z1);
                    }
                    if (right_point < x)
                    {
                        right_point = x;
                        z2 = points[j].getCoordinate(Z);
                        z2 += slope * (points[(j + 1) % 3].getCoordinate(Z) - z2);
                    }
                }
            }
            if (left_point < x_min)
            {
                z1 += (z2 - z1) * (x_min - left_point) / (right_point - left_point);
                left_point = x_min;
            }
            if (right_point > x_max)
            {
                z2 += (z1 - z2) * (x_max - right_point) / (left_point - right_point);
                right_point = x_max;
            }

            // repeat for each pixel in the scanline
            for (double x = left_point; x <= right_point; x += dx)
            {
                if (right_point == left_point)
                    continue;

                // find z value
                double z = z1 + (z2 - z1) * (x - left_point) / (right_point - left_point);
                // if z value is less than z-buffer value, update z-buffer and frame buffer
                int py = (top_Y - y) / dy;
                int px = (x - left_X) / dx;
                if (z < z_buffer[py][px] && z > z_min)
                {
                    z_buffer[py][px] = z;
                    // for(int k = 0; k<3; k++)
                    frame_buffer[py][px] = triangles[i].getRGB();
                }
            }
        }
    }

    return true;
}

void print_triangles(string filename)
{
    fout.open(out_dir + filename);
    for (int i = 0; i < triangles.size(); i++)
    {
        triangles[i].print(fout);
    }
    fout.close();
}

void create_dir(const string dir_name)
{
    // Check if the output directory already exists
    struct stat buffer;
    if (stat(dir_name.c_str(), &buffer) == 0)
        cout << "Directory already exists." << endl;
    else
    {
        // Create parent directories iteratively if they do not exist
        string parent_dir = dir_name.substr(0, dir_name.find_last_of("/"));
        for (size_t i = 0; i < parent_dir.size(); i++)
        {
            if (parent_dir[i] == '/')
            {
                string sub_dir = parent_dir.substr(0, i);
                mkdir(sub_dir.c_str(), 0777);
            }
        }
        // Create the directory
        int result = mkdir(dir_name.c_str(), 0777);

        if (result == 0)
            cout << "Directory created successfully." << endl;
        else
        {
            cout << "Failed to create directory." << endl;
            exit(EXIT_FAILURE);
        }
    }
}
