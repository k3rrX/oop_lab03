#ifndef SQUARE_H
#define SQUARE_H

#include "Figure.h"

class Square : public Figure {
private:
    Point vertices[4];
    
    void calculateVertices(double centerX, double centerY, double side) {
        double half = side / 2.0;
        vertices[0] = Point(centerX - half, centerY - half);
        vertices[1] = Point(centerX + half, centerY - half);
        vertices[2] = Point(centerX + half, centerY + half);
        vertices[3] = Point(centerX - half, centerY + half);
    }
    
public:
    Square() { calculateVertices(0, 0, 1); }
    
    Square(double centerX, double centerY, double side) {
        calculateVertices(centerX, centerY, side);
    }
    
    Square(const Square& other) {
        for (int i = 0; i < 4; ++i) vertices[i] = other.vertices[i];
    }
    
    Square& operator=(const Square& other) {
        if (this != &other) {
            for (int i = 0; i < 4; ++i) vertices[i] = other.vertices[i];
        }
        return *this;
    }
    
    Figure& operator=(const Figure& other) override {
        const Square* square = dynamic_cast<const Square*>(&other);
        if (square) *this = *square;
        return *this;
    }
    
    bool operator==(const Figure& other) const override {
        const Square* square = dynamic_cast<const Square*>(&other);
        if (!square) return false;
        return *this == *square;
    }
    
    bool operator==(const Square& other) const {
        for (int i = 0; i < 4; ++i) {
            if (std::abs(vertices[i].x - other.vertices[i].x) > 1e-9 ||
                std::abs(vertices[i].y - other.vertices[i].y) > 1e-9) return false;
        }
        return true;
    }
    
    Point getCenter() const override {
        double sumX = 0, sumY = 0;
        for (int i = 0; i < 4; ++i) {
            sumX += vertices[i].x;
            sumY += vertices[i].y;
        }
        return Point(sumX / 4, sumY / 4);
    }
    
    operator double() const override {
        double side = std::abs(vertices[1].x - vertices[0].x);
        return side * side;
    }
    
    void print(std::ostream& os) const override {
        os << "Квадрат:\nВершины:\n";
        for (int i = 0; i < 4; ++i) {
            os << "  (" << vertices[i].x << ", " << vertices[i].y << ")\n";
        }
        os << "Сторона: " << getSide() << "\n";
    }
    
    void read(std::istream& is) override {
        double x, y, side;
        std::cout << "Введите координаты центра (x y): ";
        is >> x >> y;
        std::cout << "Введите длину стороны: ";
        is >> side;
        calculateVertices(x, y, side);
    }
    
    Figure* clone() const override { return new Square(*this); }
    
    double getSide() const { return std::abs(vertices[1].x - vertices[0].x); }
    const Point* getVertices() const { return vertices; }
};

#endif // SQUARE_H