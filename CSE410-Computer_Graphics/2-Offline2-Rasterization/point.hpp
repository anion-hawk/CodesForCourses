#ifndef __POINT_HPP__
#define __POINT_HPP__

#include <bits/stdc++.h>

#include "matrix.hpp"

#define X 0
#define Y 1
#define Z 2
#define W 3

using namespace std;

class Point
{
private:
    int dim;              // Number of axes
    vector<double> coord; // Coordinates of the point
    bool isHomogeneous;   // Whether the point is in homogeneous coordinates

public:
    Point(int dim = 4, bool isHomogeneous = false)
    {
        this->dim = dim;
        coord.resize(dim);
        this->isHomogeneous = isHomogeneous;
    }

    Point(const vector<double> &coordinates, bool isHomogeneous = false)
    {
        dim = coordinates.size();
        coord = coordinates;
        this->isHomogeneous = isHomogeneous;
    }

    Point(const Point &p)
    {
        dim = p.dim;
        coord = p.coord;
        isHomogeneous = p.isHomogeneous;
    }

    ~Point()
    {
        coord.clear();
    }

    bool setCoordinate(int axis, double value)
    {
        if (axis >= dim)
            return false;
        coord[axis] = value;
        return true;
    }

    vector<double> getCoordinates() const
    {
        return coord;
    }

    double getCoordinate(int axis) const
    {
        if (axis >= dim)
            return 0;
        return coord[axis];
    }

    int getDim() const
    {
        return dim;
    }

    void setDim(int dim)
    {
        this->dim = dim;
        coord.resize(dim, 0.0);
    }

    bool getHomogeneous() const
    {
        return isHomogeneous;
    }

    void setHomogeneous(bool isHomogeneous)
    {
        this->isHomogeneous = isHomogeneous;
    }

    double magnitude() const
    {
        double sum = 0;
        for (int i = 0; i < dim; i++)
            sum += coord[i] * coord[i];
        return sqrt(sum);
    }

    bool operator==(const Point &p) const
    {
        for (int i = 0; i < dim; i++)
            if (coord[i] != p.coord[i])
                return false;
        return true;
    }

    Point operator+(const Point &p) const
    {
        Point res(dim, isHomogeneous);
        for (int i = 0; i < dim; i++)
            res.coord[i] = coord[i] + p.coord[i];
        return res;
    }

    Point operator-(const Point &p) const
    {
        Point res(dim, isHomogeneous);
        for (int i = 0; i < dim; i++)
            res.coord[i] = coord[i] - p.coord[i];
        return res;
    }

    Point operator*(const double &k) const
    {
        Point res(dim, isHomogeneous);
        for (int i = 0; i < dim; i++)
            res.coord[i] = coord[i] * k;
        return res;
    }

    double dot(const Point &p) const
    {
        double res = 0;
        for (int i = 0; i < dim; i++)
            res += coord[i] * p.coord[i];
        return res;
    }

    Point cross(const Point &p) const
    {
        if (dim != 3 || p.dim != 3)
            return Point(dim, isHomogeneous);
        Point res(dim, isHomogeneous);
        res.coord[X] = coord[Y] * p.coord[Z] - coord[Z] * p.coord[Y];
        res.coord[Y] = coord[Z] * p.coord[X] - coord[X] * p.coord[Z];
        res.coord[Z] = coord[X] * p.coord[Y] - coord[Y] * p.coord[X];
        return res;
    }

    Point normalize() const
    {
        double mag = magnitude();
        Point res(dim, isHomogeneous);
        for (int i = 0; i < dim; i++)
            res.coord[i] = coord[i] / mag;
        return res;
    }

    Point transform(const Matrix &matrix) const
    {
        if (dim != matrix.getColumnDim())
            return Point(matrix.getRowDim());
        Point res(dim, isHomogeneous);
        for (int i = 0; i < dim; i++)
            res.coord[i] = dot(Point(matrix.getMatrix()[i]));
        if (isHomogeneous)
            res = res * (1 / res.coord[dim - 1]);
        return res;
    }

    void print(ostream &stream_out = cout) const
    {
        int n = isHomogeneous ? dim - 1 : dim;
        for (int i = 0; i < n; i++)
            stream_out << coord[i] << " ";
        stream_out << endl;
    }
};

#endif // __POINT_HPP__