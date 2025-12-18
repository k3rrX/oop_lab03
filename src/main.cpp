#define NOMINMAX  // ОТКЛЮЧАЕТ WINDOWS MIN/MAX МАКРОСЫ
#include <windows.h>
#include <iostream>
#include <vector>
#include <memory>
#include <limits>
#include <algorithm>  // для std::max

#include "../include/Square.h"
#include "../include/Rect.h"      // ИЗМЕНИЛ С Rectangle.h на Rect.h
#include "../include/Trapezoid.h"

class FigureArray {
private:
    std::vector<Figure*> figures;
    
public:
    FigureArray() = default;
    
    ~FigureArray() { clear(); }
    
    FigureArray(const FigureArray& other) {
        for (const auto* fig : other.figures) {
            figures.push_back(fig->clone());
        }
    }
    
    FigureArray(FigureArray&& other) noexcept 
        : figures(std::move(other.figures)) {
        other.figures.clear();
    }
    
    FigureArray& operator=(const FigureArray& other) {
        if (this != &other) {
            clear();
            for (const auto* fig : other.figures) {
                figures.push_back(fig->clone());
            }
        }
        return *this;
    }
    
    void clear() {
        for (auto* fig : figures) delete fig;
        figures.clear();
    }
    
    void addFigure(Figure* fig) { figures.push_back(fig); }
    
    void removeFigure(int index) {
        if (index >= 0 && index < static_cast<int>(figures.size())) {
            delete figures[index];
            figures.erase(figures.begin() + index);
            std::cout << "Фигура удалена.\n";
        } else {
            std::cout << "Неверный индекс.\n";
        }
    }
    
    double totalArea() const {
        double total = 0;
        for (const auto* fig : figures) {
            total += static_cast<double>(*fig);
        }
        return total;
    }
    
    void printAll() const {
        if (figures.empty()) {
            std::cout << "Массив фигур пуст.\n";
            return;
        }
        
        for (size_t i = 0; i < figures.size(); ++i) {
            std::cout << "\n=== Фигура #" << i + 1 << " ===\n";
            std::cout << *figures[i];
            Point center = figures[i]->getCenter();
            std::cout << "Геометрический центр: (" << center.x << ", " << center.y << ")\n";
            std::cout << "Площадь: " << static_cast<double>(*figures[i]) << "\n";
        }
    }
    
    size_t size() const { return figures.size(); }
};

Figure* createSquare() {
    double x, y, side;
    std::cout << "Введите координаты центра (x y): ";
    std::cin >> x >> y;
    std::cout << "Введите длину стороны: ";
    std::cin >> side;
    return new Square(x, y, side);
}

Figure* createRectangle() {
    double x, y, width, height;
    std::cout << "Введите координаты центра (x y): ";
    std::cin >> x >> y;
    std::cout << "Введите ширину: ";
    std::cin >> width;
    std::cout << "Введите высоту: ";
    std::cin >> height;
    return new Rect(x, y, width, height);  // ИЗМЕНИЛ С Rectangle на Rect
}

Figure* createTrapezoid() {
    std::cout << "Введите координаты 4 вершин трапеции (по часовой стрелке):\n";
    Point vertices[4];
    
    std::cout << "Вершина A (x y): ";
    std::cin >> vertices[0].x >> vertices[0].y;
    
    std::cout << "Вершина B (x y): ";
    std::cin >> vertices[1].x >> vertices[1].y;
    
    std::cout << "Вершина C (x y): ";
    std::cin >> vertices[2].x >> vertices[2].y;
    
    std::cout << "Вершина D (x y): ";
    std::cin >> vertices[3].x >> vertices[3].y;
    
    return new Trapezoid(vertices[0], vertices[1], vertices[2], vertices[3]);
}

void printMenu() {
    std::cout << "\n=== Меню управления фигурами ===\n";
    std::cout << "1. Добавить квадрат\n";
    std::cout << "2. Добавить прямоугольник\n";
    std::cout << "3. Добавить трапецию\n";
    std::cout << "4. Удалить фигуру по индексу\n";
    std::cout << "5. Показать все фигуры\n";
    std::cout << "6. Вычислить общую площадь\n";
    std::cout << "7. Очистить все фигуры\n";
    std::cout << "8. Демонстрация работы операторов\n";
    std::cout << "0. Выход\n";
    std::cout << "Выбор: ";
}

void demonstrateOperators() {
    std::cout << "\n=== Демонстрация операторов ===\n";
    
    Square square1(0, 0, 5);
    Square square2 = square1;
    Square square3(1, 1, 3);
    
    std::cout << "Квадрат 1:\n" << square1;
    std::cout << "Квадрат 2 (копия 1):\n" << square2;
    std::cout << "Квадрат 3:\n" << square3;
    
    std::cout << "\nОператор сравнения:\n";
    std::cout << "square1 == square2: " << (square1 == square2 ? "true" : "false") << "\n";
    std::cout << "square1 == square3: " << (square1 == square3 ? "true" : "false") << "\n";
    
    std::cout << "\nОператор приведения к double (площадь):\n";
    std::cout << "Площадь square1: " << static_cast<double>(square1) << "\n";
    std::cout << "Площадь square3: " << static_cast<double>(square3) << "\n";
    
    std::cout << "\nКлонирование:\n";
    Figure* cloned = square1.clone();
    std::cout << "Клонированный квадрат:\n" << *cloned;
    delete cloned;
}

int main() {
    // Устанавливаем UTF-8 для корректного отображения русского текста
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    
    FigureArray figures;
    int choice;
    
    do {
        printMenu();
        std::cin >> choice;
        
        switch (choice) {
            case 1: {
                figures.addFigure(createSquare());
                std::cout << "Квадрат добавлен.\n";
                break;
            }
            case 2: {
                figures.addFigure(createRectangle());
                std::cout << "Прямоугольник добавлен.\n";
                break;
            }
            case 3: {
                figures.addFigure(createTrapezoid());
                std::cout << "Трапеция добавлена.\n";
                break;
            }
            case 4: {
                if (figures.size() == 0) {
                    std::cout << "Массив фигур пуст.\n";
                } else {
                    std::cout << "Всего фигур: " << figures.size() << "\n";
                    int index;
                    std::cout << "Введите индекс для удаления (1-" << figures.size() << "): ";
                    std::cin >> index;
                    figures.removeFigure(index - 1);
                }
                break;
            }
            case 5: {
                figures.printAll();
                break;
            }
            case 6: {
                std::cout << "Общая площадь всех фигур: " << figures.totalArea() << "\n";
                break;
            }
            case 7: {
                figures.clear();
                std::cout << "Все фигуры удалены.\n";
                break;
            }
            case 8: {
                demonstrateOperators();
                break;
            }
            case 0: {
                std::cout << "Выход из программы.\n";
                break;
            }
            default: {
                std::cout << "Неверный выбор. Попробуйте снова.\n";
                break;
            }
        }
        
        // Исправленная строка для избежания конфликта с макросом max
        std::cin.clear();
        std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
        
    } while (choice != 0);
    
    return 0;
}