#include <gtest/gtest.h>

#include "ProductStorage.h"

#include <filesystem>
#include <fstream>
#include <chrono>
#include <string>
#include <vector>
#include <system_error>

// ProductStorage 测试类
class ProductStorageTest : public ::testing::Test {
protected:
    ProductStorage storage_;

    std::filesystem::path filePath_;

    // 每个测试开始前执行
    void SetUp() override {
        auto timestamp = std::chrono::steady_clock::now()
            .time_since_epoch()
            .count();

        filePath_ = std::filesystem::temp_directory_path() /
            ("MiniStore_ProductStorageTests_" +
                std::to_string(timestamp) + ".txt");
    }

    // 每个测试结束后执行
    void TearDown() override {
        std::error_code error;

        std::filesystem::remove(filePath_, error);
    }

    // 获取文件路径
    std::string getFilePath() const {
        return filePath_.string();
    }

    // 写入测试文件内容
    void writeContent(const std::string& content) {
        std::ofstream file(filePath_);

        ASSERT_TRUE(file.is_open());

        file << content;

        ASSERT_TRUE(file.good());
    }
};

// 测试保存商品
TEST_F(ProductStorageTest, SaveProductsWorks) {
    std::vector<Product> products = {
        Product(1, "Laptop", 5999.99, 10),
        Product(2, "Mouse", 99.99, 20)
    };

    EXPECT_TRUE(
        storage_.saveProducts(products, getFilePath())
    );

    EXPECT_TRUE(std::filesystem::exists(filePath_));
}

// 测试保存空商品集合
TEST_F(ProductStorageTest, SaveEmptyProductsWorks) {
    std::vector<Product> products;

    EXPECT_TRUE(
        storage_.saveProducts(products, getFilePath())
    );

    ASSERT_TRUE(std::filesystem::exists(filePath_));

    EXPECT_EQ(std::filesystem::file_size(filePath_), 0u);
}

// 测试保存到无效路径
TEST_F(ProductStorageTest, SaveToInvalidPathReturnsFalse) {
    std::vector<Product> products = {
        Product(1, "Laptop", 5999.99, 10)
    };

    auto invalidPath = filePath_.parent_path() /
        (filePath_.stem().string() + "_missing") /
        "products.txt";

    EXPECT_FALSE(
        storage_.saveProducts(products, invalidPath.string())
    );
}

// 测试商品保存和读取
TEST_F(ProductStorageTest, SaveAndLoadProductsWorks) {
    std::vector<Product> products = {
        Product(1, "Laptop", 5999.99, 10),
        Product(2, "Mouse", 99.99, 20)
    };

    ASSERT_TRUE(
        storage_.saveProducts(products, getFilePath())
    );

    std::vector<Product> loadedProducts;

    ASSERT_TRUE(
        storage_.loadProducts(getFilePath(), loadedProducts)
    );

    ASSERT_EQ(loadedProducts.size(), 2u);

    EXPECT_EQ(loadedProducts[0].getId(), 1);
    EXPECT_EQ(loadedProducts[0].getName(), "Laptop");
    EXPECT_DOUBLE_EQ(loadedProducts[0].getPrice(), 5999.99);
    EXPECT_EQ(loadedProducts[0].getStock(), 10);

    EXPECT_EQ(loadedProducts[1].getId(), 2);
    EXPECT_EQ(loadedProducts[1].getName(), "Mouse");
    EXPECT_DOUBLE_EQ(loadedProducts[1].getPrice(), 99.99);
    EXPECT_EQ(loadedProducts[1].getStock(), 20);
}

// 测试商品名称中的空格、引号和反斜杠
TEST_F(ProductStorageTest, SaveAndLoadQuotedNameWorks) {
    std::string name = "Gaming \"Pro\" Mouse \\ Edition";

    std::vector<Product> products = {
        Product(1, name, 123.45678901234567, 5)
    };

    ASSERT_TRUE(
        storage_.saveProducts(products, getFilePath())
    );

    std::vector<Product> loadedProducts;

    ASSERT_TRUE(
        storage_.loadProducts(getFilePath(), loadedProducts)
    );

    ASSERT_EQ(loadedProducts.size(), 1u);

    EXPECT_EQ(loadedProducts[0].getName(), name);

    EXPECT_DOUBLE_EQ(
        loadedProducts[0].getPrice(),
        products[0].getPrice()
    );
}

// 测试读取空文件
TEST_F(ProductStorageTest, LoadEmptyFileWorks) {
    writeContent("");

    std::vector<Product> products = {
        Product(1, "Laptop", 5999.99, 10)
    };

    EXPECT_TRUE(
        storage_.loadProducts(getFilePath(), products)
    );

    EXPECT_TRUE(products.empty());
}

// 测试读取不存在的文件
TEST_F(ProductStorageTest, LoadNonExistingFileReturnsFalse) {
    std::vector<Product> products = {
        Product(1, "Laptop", 5999.99, 10)
    };

    auto missingPath = filePath_.parent_path() /
        (filePath_.stem().string() + "_missing") /
        "products.txt";

    EXPECT_FALSE(
        storage_.loadProducts(missingPath.string(), products)
    );

    EXPECT_EQ(products.size(), 1u);

    EXPECT_EQ(products[0].getId(), 1);
}

// 测试文件格式错误
TEST_F(ProductStorageTest, LoadMalformedDataReturnsFalse) {
    writeContent(
        "This is invalid data\n"
    );

    std::vector<Product> products = {
        Product(99, "Existing", 100.0, 5)
    };

    EXPECT_FALSE(
        storage_.loadProducts(getFilePath(), products)
    );

    EXPECT_EQ(products.size(), 1u);

    EXPECT_EQ(products[0].getId(), 99);
}

// 测试文件存在多余字段
TEST_F(ProductStorageTest, LoadExtraFieldReturnsFalse) {
    writeContent(
        "1 5999.99 10 \"Laptop\" extra\n"
    );

    std::vector<Product> products;

    EXPECT_FALSE(
        storage_.loadProducts(getFilePath(), products)
    );

    EXPECT_TRUE(products.empty());
}

// 测试重复商品 ID
TEST_F(ProductStorageTest, LoadDuplicateIdsReturnsFalse) {
    writeContent(
        "1 5999.99 10 \"Laptop\"\n"
        "1 99.99 20 \"Mouse\"\n"
    );

    std::vector<Product> products;

    EXPECT_FALSE(
        storage_.loadProducts(getFilePath(), products)
    );

    EXPECT_TRUE(products.empty());
}

// 测试非法商品数据
TEST_F(ProductStorageTest, LoadInvalidProductReturnsFalse) {
    writeContent(
        "0 5999.99 10 \"Laptop\"\n"
    );

    std::vector<Product> products = {
        Product(99, "Existing", 100.0, 5)
    };

    EXPECT_FALSE(
        storage_.loadProducts(getFilePath(), products)
    );

    EXPECT_EQ(products.size(), 1u);

    EXPECT_EQ(products[0].getId(), 99);
}

// 测试忽略空白行
TEST_F(ProductStorageTest, LoadBlankLinesWorks) {
    writeContent(
        "\n"
        "   \n"
        "1 5999.99 10 \"Laptop\"\n"
        "\n"
    );

    std::vector<Product> products;

    ASSERT_TRUE(
        storage_.loadProducts(getFilePath(), products)
    );

    ASSERT_EQ(products.size(), 1u);

    EXPECT_EQ(products[0].getId(), 1);
}

// 测试读取中途发生错误时不修改原有数据
TEST_F(ProductStorageTest, LoadFailureDoesNotModifyExistingProducts) {
    writeContent(
        "1 5999.99 10 \"Laptop\"\n"
        "Invalid Data\n"
    );

    std::vector<Product> products = {
        Product(99, "Existing", 100.0, 5)
    };

    EXPECT_FALSE(
        storage_.loadProducts(getFilePath(), products)
    );

    ASSERT_EQ(products.size(), 1u);

    EXPECT_EQ(products[0].getId(), 99);
    EXPECT_EQ(products[0].getName(), "Existing");
    EXPECT_DOUBLE_EQ(products[0].getPrice(), 100.0);
    EXPECT_EQ(products[0].getStock(), 5);
}