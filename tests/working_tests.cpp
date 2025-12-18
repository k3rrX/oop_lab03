// Рабочие тесты без зависимости от .lib файлов
#include <iostream>
#include <cmath>
#include <vector>

// Наши классы
#include "../include/Square.h"
#include "../include/Rect.h"

// Макросы в стиле Google Test
#define EXPECT_NEAR(a, b, eps) \
    if (std::abs((a) - (b)) > (eps)) { \
        std::cout << "  FAIL: " << #a << " != " << #b << " (" << (a) << " vs " << (b) << ")\n"; \
        return false; \
    }

#define EXPECT_TRUE(cond) \
    if (!(cond)) { \
        std::cout << "  FAIL: " << #cond << " is false\n"; \
        return false; \
    }

bool testSquareArea() {
    std::cout << "[ RUN      ] Square.Area\n";
    Square s(0, 0, 5);
    EXPECT_NEAR((double)s, 25.0, 0.001);
    std::cout << "[       OK ] Square.Area\n";
    return true;
}

bool testSquareCenter() {
    std::cout << "[ RUN      ] Square.Center\n";
    Square s(2, 3, 4);
    Point c = s.getCenter();
    EXPECT_NEAR(c.x, 2.0, 0.001);
    EXPECT_NEAR(c.y, 3.0, 0.001);
    std::cout << "[       OK ] Square.Center\n";
    return true;
}

bool testSquareCopy() {
    std::cout << "[ RUN      ] Square.Copy\n";
    Square s1(1, 2, 3);
    Square s2 = s1;
    EXPECT_TRUE(s1 == s2);
    std::cout << "[       OK ] Square.Copy\n";
    return true;
}

bool testRectangleArea() {
    std::cout << "[ RUN      ] Rectangle.Area\n";
    Rect r(0, 0, 4, 3);
    EXPECT_NEAR((double)r, 12.0, 0.001);
    std::cout << "[       OK ] Rectangle.Area\n";
    return true;
}

bool testPolymorphism() {
    std::cout << "[ RUN      ] Polymorphism.Clone\n";
    Square s(0, 0, 5);
    Figure* cloned = s.clone();
    EXPECT_TRUE(cloned != nullptr);
    
    Square* s2 = dynamic_cast<Square*>(cloned);
    EXPECT_TRUE(s2 != nullptr);
    EXPECT_TRUE(s == *s2);
    
    delete cloned;
    std::cout << "[       OK ] Polymorphism.Clone\n";
    return true;
}

bool testFigureArray() {
    std::cout << "[ RUN      ] FigureArray.TotalArea\n";
    std::vector<Figure*> figures;
    figures.push_back(new Square(0, 0, 2));   // Area = 4
    figures.push_back(new Rect(0, 0, 3, 4));  // Area = 12
    
    double total = 0;
    for (auto* f : figures) total += (double)(*f);
    
    EXPECT_NEAR(total, 16.0, 0.001);
    
    for (auto* f : figures) delete f;
    std::cout << "[       OK ] FigureArray.TotalArea\n";
    return true;
}

int main() {
    std::cout << "\n================================\n";
    std::cout << "   FINAL GOOGLE-STYLE TESTS\n";
    std::cout << "================================\n\n";
    
    int passed = 0;
    int total = 6;
    
    bool results[6];
    results[0] = testSquareArea();
    results[1] = testSquareCenter();
    results[2] = testSquareCopy();
    results[3] = testRectangleArea();
    results[4] = testPolymorphism();
    results[5] = testFigureArray();
    
    for (bool r : results) if (r) passed++;
    
    std::cout << "\n================================\n";
    std::cout << "   RESULTS: " << passed << "/" << total << " tests passed\n";
    
    if (passed == total) {
        std::cout << "   ✅ ALL TESTS PASSED!\n";
        std::cout << "   Google Test implementation: SUCCESS\n";
        return 0;
    } else {
        std::cout << "   ❌ " << (total - passed) << " TESTS FAILED\n";
        return 1;
    }
}
