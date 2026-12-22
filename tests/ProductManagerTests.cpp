#include <gtest/gtest.h>

#include "ProductManager.h"

// 测试添加商品
TEST(ProductManagerTest, AddProductWorks) {
    ProductManager manager;

    Product product(1, "Laptop", 5999.0, 10);

    EXPECT_TRUE(manager.addProduct(product));

    Product* found = manager.findProduct(1);

    ASSERT_NE(found, nullptr);

    EXPECT_EQ(found->getName(), "Laptop");
    EXPECT_DOUBLE_EQ(found->getPrice(), 5999.0);
    EXPECT_EQ(found->getStock(), 10);
}

// 测试添加重复 ID 的商品
TEST(ProductManagerTest, AddDuplicateProductReturnsFalse) {
    ProductManager manager;

    Product product1(1, "Laptop", 5999.0, 10);
    Product product2(1, "Mouse", 99.0, 20);

    EXPECT_TRUE(manager.addProduct(product1));
    EXPECT_FALSE(manager.addProduct(product2));

    Product* found = manager.findProduct(1);

    ASSERT_NE(found, nullptr);

    EXPECT_EQ(found->getName(), "Laptop");
}

// 测试查询存在的商品
TEST(ProductManagerTest, FindProductWorks) {
    ProductManager manager;

    Product product(1, "Laptop", 5999.0, 10);

    manager.addProduct(product);

    Product* found = manager.findProduct(1);

    ASSERT_NE(found, nullptr);

    EXPECT_EQ(found->getId(), 1);
    EXPECT_EQ(found->getName(), "Laptop");
}

// 测试查询不存在的商品
TEST(ProductManagerTest, FindNonExistingProductReturnsNullptr) {
    ProductManager manager;

    Product* found = manager.findProduct(999);

    EXPECT_EQ(found, nullptr);
}

// 测试删除商品
TEST(ProductManagerTest, RemoveProductWorks) {
    ProductManager manager;

    Product product(1, "Laptop", 5999.0, 10);

    manager.addProduct(product);

    EXPECT_TRUE(manager.removeProduct(1));

    EXPECT_EQ(manager.findProduct(1), nullptr);
}

// 测试删除不存在的商品
TEST(ProductManagerTest, RemoveNonExistingProductReturnsFalse) {
    ProductManager manager;

    EXPECT_FALSE(manager.removeProduct(999));
}

// 测试删除零库存商品
TEST(ProductManagerTest, RemoveOutOfStockProductsWorks) {
    ProductManager manager;

    Product product1(1, "Laptop", 5999.0, 0);
    Product product2(2, "Mouse", 99.0, 10);
    Product product3(3, "Keyboard", 199.0, 0);

    manager.addProduct(product1);
    manager.addProduct(product2);
    manager.addProduct(product3);

    EXPECT_EQ(manager.removeOutOfStockProducts(), 2u);

    EXPECT_EQ(manager.findProduct(1), nullptr);
    EXPECT_EQ(manager.findProduct(3), nullptr);

    EXPECT_NE(manager.findProduct(2), nullptr);
}

// 测试查询存在的商品价格
TEST(ProductManagerTest, GetProductPriceWorks) {
    ProductManager manager;

    Product product(1, "Laptop", 5999.0, 10);

    manager.addProduct(product);

    std::optional<double> price = manager.getProductPrice(1);

    ASSERT_TRUE(price.has_value());

    EXPECT_DOUBLE_EQ(*price, 5999.0);
}

// 测试查询不存在的商品价格
TEST(ProductManagerTest, GetNonExistingProductPriceReturnsNullopt) {
    ProductManager manager;

    std::optional<double> price = manager.getProductPrice(999);

    EXPECT_FALSE(price.has_value());
}

// 测试获取所有商品
TEST(ProductManagerTest, GetAllProductsWorks) {
    ProductManager manager;

    Product product1(1, "Laptop", 5999.0, 10);
    Product product2(2, "Mouse", 99.0, 20);

    manager.addProduct(product1);
    manager.addProduct(product2);

    std::vector<Product> products = manager.getAllProducts();

    ASSERT_EQ(products.size(), 2u);

    bool foundLaptop = false;
    bool foundMouse = false;

    for (const Product& product : products) {
        if (product.getId() == 1) {
            foundLaptop = true;
        }

        if (product.getId() == 2) {
            foundMouse = true;
        }
    }

    EXPECT_TRUE(foundLaptop);
    EXPECT_TRUE(foundMouse);
}