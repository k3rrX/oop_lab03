#ifndef TRAPEZOID_H
#define TRAPEZOID_H

#include "Figure.h"

class Trapezoid : public Figure {
private:
    Point vertices[4];
    
public:
    Trapezoid() {
        vertices[0] = Point(0, 0);
        vertices[1] = Point(4, 0);
        vertices[2] = Point(3, 3);
        vertices[3] = Point(1, 3);
    }
    
    Trapezoid(const Point& A, const Point& B, const Point& C, const Point& D) {
        vertices[0] = A;
        vertices[1] = B;
        vertices[2] = C;
        vertices[3] = D;
    }
    
    Trapezoid(const Trapezoid& other) {
        for (int i = 0; i < 4; ++i) vertices[i] = other.vertices[i];
    }
    
    Trapezoid& operator=(const Trapezoid& other) {
        if (this != &other) {
            for (int i = 0; i < 4; ++i) vertices[i] = other.vertices[i];
        }
        return *this;
    }
    
    Figure& operator=(const Figure& other) override {
        const Trapezoid* trap = dynamic_cast<const Trapezoid*>(&other);
        if (trap) *this = *trap;
        return *this;
    }
    
    bool operator==(const Figure& other) const override {
        const Trapezoid* trap = dynamic_cast<const Trapezoid*>(&other);
        if (!trap) return false;
        return *this == *trap;
    }
    
    bool operator==(const Trapezoid& other) const {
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
        double a = getLowerBase();
        double b = getUpperBase();
        double h = getHeight();
        return (a + b) * h / 2.0;
    }
    
    void print(std::ostream& os) const override {
        os << "Трапеция:\nВершины:\n";
        for (int i = 0; i < 4; ++i) {
            os << "  (" << vertices[i].x << ", " << vertices[i].y << ")\n";
        }
        os << "Нижнее основание: " << getLowerBase() << "\n";
        os << "Верхнее основание: " << getUpperBase() << "\n";
        os << "Высота: " << getHeight() << "\n";
    }
    
    void read(std::istream& is) override {
        std::cout << "Введите координаты 4 вершин трапеции (по часовой стрелке):\n";
        std::cout << "Вершина A (x y): ";
        is >> vertices[0].x >> vertices[0].y;
        std::cout << "Вершина B (x y): ";
        is >> vertices[1].x >> vertices[1].y;
        std::cout << "Вершина C (x y): ";
        is >> vertices[2].x >> vertices[2].y;
        std::cout << "Вершина D (x y): ";
        is >> vertices[3].x >> vertices[3].y;
    }
    
    Figure* clone() const override { return new Trapezoid(*this); }
    
    double getLowerBase() const {
        return std::sqrt(std::pow(vertices[1].x - vertices[0].x, 2) + 
                         std::pow(vertices[1].y - vertices[0].y, 2));
    }
    
    double getUpperBase() const {
        return std::sqrt(std::pow(vertices[2].x - vertices[3].x, 2) + 
                         std::pow(vertices[2].y - vertices[3].y, 2));
    }
    
    double getHeight() const { return std::abs(vertices[2].y - vertices[0].y); }
    const Point* getVertices() const { return vertices; }
};

#endif // TRAPEZOID_H