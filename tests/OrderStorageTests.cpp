#include <gtest/gtest.h>

#include "OrderStorage.h"

#include <filesystem>
#include <fstream>
#include <chrono>
#include <string>
#include <vector>
#include <system_error>

// OrderStorage 测试类
class OrderStorageTest : public ::testing::Test {
protected:
    OrderStorage storage_;

    std::filesystem::path filePath_;

    // 每个测试开始前执行
    void SetUp() override {
        auto timestamp = std::chrono::steady_clock::now()
            .time_since_epoch()
            .count();

        filePath_ = std::filesystem::temp_directory_path() /
            ("MiniStore_OrderStorageTests_" +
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

    // 写入测试文件
    bool writeContent(const std::string& content) {
        std::ofstream file(filePath_);

        if (!file.is_open()) {
            return false;
        }

        file << content;

        file.close();

        return !file.fail();
    }
};

// 测试保存订单
TEST_F(OrderStorageTest, SaveOrdersWorks) {
    std::vector<Order> orders;

    orders.emplace_back(
        1,
        std::vector<OrderItem>{
            {1, "Laptop", 5999.99, 1}
    }
    );

    EXPECT_TRUE(
        storage_.saveOrders(orders, getFilePath())
    );

    EXPECT_TRUE(std::filesystem::exists(filePath_));
}

// 测试保存空订单集合
TEST_F(OrderStorageTest, SaveEmptyOrdersWorks) {
    std::vector<Order> orders;

    EXPECT_TRUE(
        storage_.saveOrders(orders, getFilePath())
    );

    ASSERT_TRUE(std::filesystem::exists(filePath_));

    EXPECT_GT(std::filesystem::file_size(filePath_), 0u);

    std::ifstream file(filePath_);

    std::string header;

    ASSERT_TRUE(std::getline(file, header));

    EXPECT_EQ(header, "MINISTORE_ORDERS_V2");
}

// 测试保存到无效路径
TEST_F(OrderStorageTest, SaveToInvalidPathReturnsFalse) {
    std::vector<Order> orders;

    orders.emplace_back(
        1,
        std::vector<OrderItem>{
            {1, "Laptop", 5999.99, 1}
    }
    );

    auto invalidPath = filePath_.parent_path() /
        (filePath_.stem().string() + "_missing") /
        "orders.txt";

    EXPECT_FALSE(
        storage_.saveOrders(orders, invalidPath.string())
    );
}

// 测试订单保存和读取
TEST_F(OrderStorageTest, SaveAndLoadOrdersWorks) {
    std::vector<Order> orders;

    orders.emplace_back(
        1,
        std::vector<OrderItem>{
            {1, "Laptop", 5999.99, 1},
            { 2, "Mouse", 99.99, 2 }
    },
        OrderStatus::Created
    );

    orders.emplace_back(
        2,
        std::vector<OrderItem>{
            {3, "Keyboard", 199.99, 1}
    },
        OrderStatus::Cancelled
    );

    ASSERT_TRUE(
        storage_.saveOrders(orders, getFilePath())
    );

    std::vector<Order> loadedOrders;

    ASSERT_TRUE(
        storage_.loadOrders(getFilePath(), loadedOrders)
    );

    ASSERT_EQ(loadedOrders.size(), 2u);

    // 检查第一个订单
    EXPECT_EQ(loadedOrders[0].getId(), 1);

    EXPECT_EQ(
        loadedOrders[0].getStatus(),
        OrderStatus::Created
    );

    EXPECT_EQ(loadedOrders[0].getItems().size(), 2u);

    EXPECT_DOUBLE_EQ(
        loadedOrders[0].getTotalAmount(),
        6199.97
    );

    // 检查第二个订单
    EXPECT_EQ(loadedOrders[1].getId(), 2);

    EXPECT_EQ(
        loadedOrders[1].getStatus(),
        OrderStatus::Cancelled
    );

    EXPECT_EQ(loadedOrders[1].getItems().size(), 1u);

    EXPECT_DOUBLE_EQ(
        loadedOrders[1].getTotalAmount(),
        199.99
    );
}

// 测试商品名称中的特殊字符
TEST_F(OrderStorageTest, SaveAndLoadQuotedNameWorks) {
    std::string name = "Gaming \"Pro\" Mouse \\ Edition";

    std::vector<Order> orders;

    orders.emplace_back(
        1,
        std::vector<OrderItem>{
            {1, name, 123.45678901234567, 2}
    }
    );

    ASSERT_TRUE(
        storage_.saveOrders(orders, getFilePath())
    );

    std::vector<Order> loadedOrders;

    ASSERT_TRUE(
        storage_.loadOrders(getFilePath(), loadedOrders)
    );

    ASSERT_EQ(loadedOrders.size(), 1u);

    ASSERT_EQ(loadedOrders[0].getItems().size(), 1u);

    EXPECT_EQ(
        loadedOrders[0].getItems()[0].productName,
        name
    );

    EXPECT_DOUBLE_EQ(
        loadedOrders[0].getItems()[0].unitPrice,
        123.45678901234567
    );
}

// 测试读取 V1 格式订单
TEST_F(OrderStorageTest, LoadVersion1OrdersWorks) {
    writeContent(
        "1 2 1 5999.99 1 \"Laptop\" "
        "2 99.99 2 \"Mouse\"\n"
    );

    std::vector<Order> orders;

    ASSERT_TRUE(
        storage_.loadOrders(getFilePath(), orders)
    );

    ASSERT_EQ(orders.size(), 1u);

    EXPECT_EQ(orders[0].getId(), 1);

    EXPECT_EQ(
        orders[0].getStatus(),
        OrderStatus::Created
    );

    EXPECT_EQ(orders[0].getItems().size(), 2u);

    EXPECT_DOUBLE_EQ(
        orders[0].getTotalAmount(),
        6199.97
    );
}

// 测试读取包含空白行的订单文件
TEST_F(OrderStorageTest, LoadBlankLinesWorks) {
    writeContent(
        "\n"
        "MINISTORE_ORDERS_V2\n"
        "\n"
        "1 0 1 1 5999.99 1 \"Laptop\"\n"
        "\n"
    );

    std::vector<Order> orders;

    ASSERT_TRUE(
        storage_.loadOrders(getFilePath(), orders)
    );

    ASSERT_EQ(orders.size(), 1u);

    EXPECT_EQ(orders[0].getId(), 1);
}

// 测试读取不存在的文件
TEST_F(OrderStorageTest, LoadNonExistingFileReturnsFalse) {
    std::vector<Order> orders;

    orders.emplace_back(
        99,
        std::vector<OrderItem>{
            {1, "Existing", 100.0, 1}
    }
    );

    auto missingPath = filePath_.parent_path() /
        (filePath_.stem().string() + "_missing") /
        "orders.txt";

    EXPECT_FALSE(
        storage_.loadOrders(missingPath.string(), orders)
    );

    ASSERT_EQ(orders.size(), 1u);

    EXPECT_EQ(orders[0].getId(), 99);
}

// 测试读取空文件
TEST_F(OrderStorageTest, LoadEmptyFileWorks) {
    ASSERT_TRUE(writeContent(""));

    std::vector<Order> orders;

    orders.emplace_back(
        99,
        std::vector<OrderItem>{
            {1, "Existing", 100.0, 1}
    }
    );

    EXPECT_TRUE(
        storage_.loadOrders(getFilePath(), orders)
    );

    EXPECT_TRUE(orders.empty());
}

// 测试文件格式错误
TEST_F(OrderStorageTest, LoadMalformedDataReturnsFalse) {
    ASSERT_TRUE(writeContent(
        "This is invalid data\n"
    ));

    std::vector<Order> orders;

    EXPECT_FALSE(
        storage_.loadOrders(getFilePath(), orders)
    );

    EXPECT_TRUE(orders.empty());
}

// 测试订单状态非法
TEST_F(OrderStorageTest, LoadInvalidStatusReturnsFalse) {
    ASSERT_TRUE(writeContent(
        "MINISTORE_ORDERS_V2\n"
        "1 99 1 1 100.0 1 \"Laptop\"\n"
    ));

    std::vector<Order> orders;

    EXPECT_FALSE(
        storage_.loadOrders(getFilePath(), orders)
    );

    EXPECT_TRUE(orders.empty());
}

// 测试订单商品数量为零
TEST_F(OrderStorageTest, LoadZeroItemCountReturnsFalse) {
    ASSERT_TRUE(writeContent(
        "MINISTORE_ORDERS_V2\n"
        "1 0 0\n"
    ));

    std::vector<Order> orders;

    EXPECT_FALSE(
        storage_.loadOrders(getFilePath(), orders)
    );

    EXPECT_TRUE(orders.empty());
}

// 测试订单商品数量超过限制
TEST_F(OrderStorageTest, LoadTooManyItemsReturnsFalse) {
    ASSERT_TRUE(writeContent(
        "MINISTORE_ORDERS_V2\n"
        "1 0 10001\n"
    ));

    std::vector<Order> orders;

    EXPECT_FALSE(
        storage_.loadOrders(getFilePath(), orders)
    );

    EXPECT_TRUE(orders.empty());
}

// 测试重复订单 ID
TEST_F(OrderStorageTest, LoadDuplicateOrderIdsReturnsFalse) {
    ASSERT_TRUE(writeContent(
        "MINISTORE_ORDERS_V2\n"
        "1 0 1 1 100.0 1 \"Laptop\"\n"
        "1 0 1 2 200.0 1 \"Mouse\"\n"
    ));

    std::vector<Order> orders;

    EXPECT_FALSE(
        storage_.loadOrders(getFilePath(), orders)
    );

    EXPECT_TRUE(orders.empty());
}

// 测试同一订单存在重复商品 ID
TEST_F(OrderStorageTest, LoadDuplicateProductIdsReturnsFalse) {
    ASSERT_TRUE(writeContent(
        "MINISTORE_ORDERS_V2\n"
        "1 0 2 "
        "1 100.0 1 \"Laptop\" "
        "1 200.0 1 \"Mouse\"\n"
    ));

    std::vector<Order> orders;

    EXPECT_FALSE(
        storage_.loadOrders(getFilePath(), orders)
    );

    EXPECT_TRUE(orders.empty());
}

// 测试非法商品数据
TEST_F(OrderStorageTest, LoadInvalidOrderItemReturnsFalse) {
    ASSERT_TRUE(writeContent(
        "MINISTORE_ORDERS_V2\n"
        "1 0 1 0 100.0 1 \"Laptop\"\n"
    ));

    std::vector<Order> orders;

    EXPECT_FALSE(
        storage_.loadOrders(getFilePath(), orders)
    );

    EXPECT_TRUE(orders.empty());
}

// 测试存在多余字段
TEST_F(OrderStorageTest, LoadExtraFieldReturnsFalse) {
    ASSERT_TRUE(writeContent(
        "MINISTORE_ORDERS_V2\n"
        "1 0 1 1 100.0 1 \"Laptop\" extra\n"
    ));

    std::vector<Order> orders;

    EXPECT_FALSE(
        storage_.loadOrders(getFilePath(), orders)
    );

    EXPECT_TRUE(orders.empty());
}

// 测试加载失败不会修改原有订单
TEST_F(OrderStorageTest, LoadFailureDoesNotModifyExistingOrders) {
    ASSERT_TRUE(writeContent(
        "MINISTORE_ORDERS_V2\n"
        "1 0 1 1 100.0 1 \"Laptop\"\n"
        "Invalid Data\n"
    ));

    std::vector<Order> orders;

    orders.emplace_back(
        99,
        std::vector<OrderItem>{
            {9, "Existing", 500.0, 2}
    }
    );

    EXPECT_FALSE(
        storage_.loadOrders(getFilePath(), orders)
    );

    ASSERT_EQ(orders.size(), 1u);

    EXPECT_EQ(orders[0].getId(), 99);

    EXPECT_EQ(
        orders[0].getItems()[0].productName,
        "Existing"
    );

    EXPECT_DOUBLE_EQ(
        orders[0].getTotalAmount(),
        1000.0
    );
}