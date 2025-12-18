// tests/gtest_simple.cpp
#include <gtest/gtest.h>
#include <iostream>

// Простейший тест для проверки работы
TEST(HelloTest, BasicAssertions) {
    EXPECT_EQ(2 + 2, 4);
    EXPECT_NE(2 + 2, 5);
    EXPECT_TRUE(true);
    EXPECT_FALSE(false);
}

// Тест для Point (если нужно проверить структуру)
struct Point { double x, y; };

TEST(PointTest, Creation) {
    Point p{1.5, 2.5};
    EXPECT_DOUBLE_EQ(p.x, 1.5);
    EXPECT_DOUBLE_EQ(p.y, 2.5);
}

int main(int argc, char **argv) {
    std::cout << "=== ЗАПУСК GOOGLE TEST ===\n";
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}