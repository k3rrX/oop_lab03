#include <gtest/gtest.h>
#include <cmath>
#include "../include/Square.h"
#include "../include/Rect.h"
#include "../include/Trapezoid.h"

// Быстрые тесты для проверки
TEST(QuickTest, SquareArea) {
    Square s(0, 0, 5);
    EXPECT_NEAR(static_cast<double>(s), 25.0, 0.001);
}

TEST(QuickTest, RectArea) {
    Rect r(0, 0, 4, 3);
    EXPECT_NEAR(static_cast<double>(r), 12.0, 0.001);
}

TEST(QuickTest, SquareCopy) {
    Square s1(1, 2, 3);
    Square s2 = s1;
    EXPECT_TRUE(s1 == s2);
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}