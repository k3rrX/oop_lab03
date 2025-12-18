#ifndef FIGURE_H
#define FIGURE_H

#include <iostream>
#include <cmath>

class Point {
public:
    double x, y;
    Point(double x = 0, double y = 0) : x(x), y(y) {}
};

class Figure {
public:
    virtual ~Figure() = default;
    virtual Point getCenter() const = 0;
    virtual operator double() const = 0;
    virtual void print(std::ostream& os) const = 0;
    virtual void read(std::istream& is) = 0;
    virtual Figure* clone() const = 0;
    virtual bool operator==(const Figure& other) const = 0;  // Уже есть
    virtual Figure& operator=(const Figure& other) = 0;
};

inline std::ostream& operator<<(std::ostream& os, const Figure& figure) {
    figure.print(os);
    return os;
}

inline std::istream& operator>>(std::istream& is, Figure& figure) {
    figure.read(is);
    return is;
}

#endif // FIGURE_H