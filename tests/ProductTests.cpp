#include <gtest/gtest.h>
#include "Product.h"
#include <stdexcept>

// 测试商品构造函数
TEST(ProductTest, ConstructorWorks) {
    Product product(1, "Laptop", 5999.0, 10);

    EXPECT_EQ(product.getId(), 1);
    EXPECT_EQ(product.getName(), "Laptop");
    EXPECT_DOUBLE_EQ(product.getPrice(), 5999.0);
    EXPECT_EQ(product.getStock(), 10);
}

// 测试增加库存
TEST(ProductTest, IncreaseStockWorks) {
    Product product(1, "Laptop", 5999.0, 10);

    product.increaseStock(5);

    EXPECT_EQ(product.getStock(), 15);
}

// 测试减少库存
TEST(ProductTest, DecreaseStockWorks) {
    Product product(1, "Laptop", 5999.0, 10);

    EXPECT_TRUE(product.decreaseStock(3));

    EXPECT_EQ(product.getStock(), 7);
}

// 测试非法商品 ID
TEST(ProductTest, InvalidIdThrowsException) {
    EXPECT_THROW(
        Product(0, "Laptop", 5999.0, 10),
        std::invalid_argument
    );
}

// 测试空商品名称
TEST(ProductTest, EmptyNameThrowsException) {
    EXPECT_THROW(
        Product(1, "", 5999.0, 10),
        std::invalid_argument
    );
}

// 测试非法商品价格
TEST(ProductTest, InvalidPriceThrowsException) {
    EXPECT_THROW(
        Product(1, "Laptop", -100.0, 10),
        std::invalid_argument
    );
}

// 测试非法商品库存
TEST(ProductTest, InvalidStockThrowsException) {
    EXPECT_THROW(
        Product(1, "Laptop", 5999.0, -1),
        std::invalid_argument
    );
}

// 测试减少库存超过现有库存
// 测试减少库存超过现有库存
TEST(ProductTest, DecreaseStockExceedingStockReturnsFalse) {
    Product product(1, "Laptop", 5999.0, 10);

    EXPECT_FALSE(product.decreaseStock(11));

    EXPECT_EQ(product.getStock(), 10);
}
