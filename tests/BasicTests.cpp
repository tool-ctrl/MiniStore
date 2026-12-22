
#include <gtest/gtest.h>

// 测试基本加法
TEST(GoogleTestSetup, AdditionWorks) {
    EXPECT_EQ(2 + 3, 5);
}

// 测试条件判断
TEST(GoogleTestSetup, ConditionIsTrue) {
    EXPECT_TRUE(10 > 0);
}
