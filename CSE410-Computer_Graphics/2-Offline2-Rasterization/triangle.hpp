#ifndef __TRIANGLE_HPP__
#define __TRIANGLE_HPP__

#include <bits/stdc++.h>

#include "point.hpp"
#include "matrix.hpp"

using namespace std;

class Triangle
{
private:
    int dim;
    vector<Point> points;
    bool isHomogeneous;
    vector<int> rgb;

    void fix_triangle()
    {
        points.resize(3, Point(dim, isHomogeneous));
        for (int i = 0; i < 3; i++)
        {
            points[i].setHomogeneous(isHomogeneous);
            points[i].setDim(dim);
        }
    }

    // random color generation
    inline int random()
    {
        g_seed = (214013 * g_seed + 2531011);
        return (g_seed >> 16) & 0x7FFF;
    }

    void setRGB()
    {
        rgb.resize(3);
        for (int i = 0; i < 3; i++)
            rgb[i] = random() % 256;
    }

public:
    static unsigned long int g_seed;
    Triangle(int dim, bool isHomogeneous = true)
    {
        this->dim = dim;
        points.resize(3, Point(dim, isHomogeneous));
        this->isHomogeneous = isHomogeneous;
        setRGB();
    }

    Triangle(const vector<Point> &points, bool isHomogeneous = true)
    {
        dim = points[0].getDim();
        this->points = points;
        this->isHomogeneous = isHomogeneous;
        fix_triangle();
        setRGB();
    }

    Triangle(const Triangle &triangle)
    {
        dim = triangle.dim;
        points = triangle.points;
        isHomogeneous = triangle.isHomogeneous;
        rgb = triangle.rgb;
    }

    ~Triangle()
    {
        points.clear();
    }

    int getDim() const { return dim; }

    bool getHomogeneous() const { return isHomogeneous; }

    void setHomogeneous(bool isHomogeneous)
    {
        this->isHomogeneous = isHomogeneous;
        for (int i = 0; i < points.size(); i++)
            points[i].setHomogeneous(isHomogeneous);
    }

    vector<Point> getPoints() const { return points; }

    void setPoints(const vector<Point> &points)
    {
        dim = points[0].getDim();
        this->points = points;
        fix_triangle();
    }

    bool setCoordinate(int point, int axis, double value)
    {
        if (point >= 3 || axis >= dim)
            return false;
        points[point].setCoordinate(axis, value);
        return true;
    }

    vector<int> getRGB() const { return rgb; }

    bool operator==(const Triangle &triangle) const
    {
        for (int i = 0; i < points.size(); i++)
            if (!(points[i] == triangle.points[i]))
                return false;
        return true;
    }

    void transform(const Matrix &matrix)
    {
        for (int i = 0; i < points.size(); i++)
        {
            points[i] = points[i].transform(matrix);
        }
        // if (isHomogeneous)
        //     for (int i = 0; i < points.size(); i++)
        //         points[i].setCoordinate(dim - 1, 1.0);
    }

    void print(ostream &stream_out = cout) const
    {
        for (int i = 0; i < points.size(); i++)
            points[i].print(stream_out);
        stream_out << endl;
    }
};

#endif // __TRIANGLE_HPP__