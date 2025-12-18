#ifndef RECT_H
#define RECT_H

#include "Figure.h"

class Rect : public Figure {  // Изменил имя с Rectangle на Rect
private:
    Point vertices[4];
    
    void calculateVertices(double centerX, double centerY, double width, double height) {
        double halfWidth = width / 2.0;
        double halfHeight = height / 2.0;
        vertices[0] = Point(centerX - halfWidth, centerY - halfHeight);
        vertices[1] = Point(centerX + halfWidth, centerY - halfHeight);
        vertices[2] = Point(centerX + halfWidth, centerY + halfHeight);
        vertices[3] = Point(centerX - halfWidth, centerY + halfHeight);
    }
    
public:
    Rect() { calculateVertices(0, 0, 2, 1); }
    
    Rect(double centerX, double centerY, double width, double height) {
        calculateVertices(centerX, centerY, width, height);
    }
    
    Rect(const Rect& other) {
        for (int i = 0; i < 4; ++i) vertices[i] = other.vertices[i];
    }
    
    Rect& operator=(const Rect& other) {
        if (this != &other) {
            for (int i = 0; i < 4; ++i) vertices[i] = other.vertices[i];
        }
        return *this;
    }
    
    Figure& operator=(const Figure& other) override {
        const Rect* rect = dynamic_cast<const Rect*>(&other);
        if (rect) *this = *rect;
        return *this;
    }
    
    bool operator==(const Figure& other) const override {
        const Rect* rect = dynamic_cast<const Rect*>(&other);
        if (!rect) return false;
        return *this == *rect;
    }
    
    bool operator==(const Rect& other) const {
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
        double width = std::abs(vertices[1].x - vertices[0].x);
        double height = std::abs(vertices[2].y - vertices[1].y);
        return width * height;
    }
    
    void print(std::ostream& os) const override {
        os << "Прямоугольник:\nВершины:\n";
        for (int i = 0; i < 4; ++i) {
            os << "  (" << vertices[i].x << ", " << vertices[i].y << ")\n";
        }
        os << "Ширина: " << getWidth() << ", Высота: " << getHeight() << "\n";
    }
    
    void read(std::istream& is) override {
        double x, y, width, height;
        std::cout << "Введите координаты центра (x y): ";
        is >> x >> y;
        std::cout << "Введите ширину: ";
        is >> width;
        std::cout << "Введите высоту: ";
        is >> height;
        calculateVertices(x, y, width, height);
    }
    
    Figure* clone() const override { return new Rect(*this); }
    
    double getWidth() const { return std::abs(vertices[1].x - vertices[0].x); }
    double getHeight() const { return std::abs(vertices[2].y - vertices[1].y); }
    const Point* getVertices() const { return vertices; }
};

#endif // RECT_H