#pragma once

#include <string>

#include "ProductManager.h"
#include "OrderManager.h"
#include "Logger.h"

class StoreApp {
public:
    // 构造函数
    StoreApp(
        ProductManager& productManager,
        OrderManager& orderManager,
        Logger& logger
    );

    // 运行应用程序
    void run();

private:
    // 显示菜单
    void showMenu() const;

    // 输入辅助函数
    bool readInt(const std::string& prompt, int& value) const;

    bool readDouble(const std::string& prompt, double& value);

    // 商品管理
    void showAllProducts() const;

    void addProduct();

    void removeProduct();

    void searchProduct() const;

    // 订单管理
    void createOrder();

    void searchOrder() const;

    void cancelOrder();

    void showAllOrders() const;

private:
    ProductManager& productManager_;

    OrderManager& orderManager_;

    Logger& logger_;
};