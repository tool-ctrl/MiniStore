#include <iostream>
#include <string>
#include <vector>
#include <utility>
#include <filesystem>
#include <limits>
#include <iomanip>
#include <exception>

#include "ProductManager.h"
#include "ProductStorage.h"
#include "OrderManager.h"
#include "OrderStorage.h"
#include "StoreApp.h"
#include "AppConfig.h"
#include "Logger.h"

// 显示主菜单
void showMenu() {
    std::cout << "\n";
    std::cout << "====================================\n";
    std::cout << "          Welcome to MiniStore      \n";
    std::cout << "====================================\n";

    std::cout << "1. Show All Products\n";
    std::cout << "2. Add Product\n";
    std::cout << "3. Remove Product\n";
    std::cout << "4. Search Product\n";
    std::cout << "5. Create Order\n";
    std::cout << "6. Search Order\n";
    std::cout << "7. Cancel Order\n";
    std::cout << "8. Show All Orders\n";
    std::cout << "0. Save and Exit\n";

    std::cout << "====================================\n";
}

// 读取整数
bool readInt(const std::string& prompt, int& value) {
    std::cout << prompt;

    if (std::cin >> value) {
        return true;
    }

    if (std::cin.eof()) {
        return false;
    }

    std::cin.clear();

    std::cin.ignore(
        std::numeric_limits<std::streamsize>::max(),
        '\n'
    );

    std::cout << "Invalid integer input!"
        << std::endl;

    return false;
}

// 读取浮点数
bool readDouble(const std::string& prompt, double& value) {
    std::cout << prompt;

    if (std::cin >> value) {
        return true;
    }

    if (std::cin.eof()) {
        return false;
    }

    std::cin.clear();

    std::cin.ignore(
        std::numeric_limits<std::streamsize>::max(),
        '\n'
    );

    std::cout << "Invalid number input!"
        << std::endl;

    return false;
}

// 创建数据文件所在目录
bool ensureParentDirectory(const std::string& filePath) {
    const std::filesystem::path parent =
        std::filesystem::path(filePath).parent_path();

    if (parent.empty()) {
        return true;
    }

    std::error_code ec;

    std::filesystem::create_directories(parent, ec);

    return !ec;
}


int main() {
    try {
        ProductManager productManager;

        ProductStorage productStorage;

        OrderManager orderManager;

        OrderStorage orderStorage;

        // 加载程序配置
        AppConfig appConfig;

        const std::string configFilePath = "config/app.ini";

        Logger logger("logs/ministore.log");

        if (!logger.isOpen()) {
            std::cerr << "Failed to initialize logger!"
                << std::endl;

            return 1;
        }

        logger.info("MiniStore started.");

        if (std::filesystem::exists(configFilePath)) {
            if (!appConfig.loadFromFile(configFilePath)) {
                std::cerr << "Failed to load configuration!"
                    << std::endl;

                return 1;
            }

            std::cout << "Configuration loaded successfully."
                << std::endl;
        }
        else {
            std::cout << "Configuration file not found. "
                << "Using default settings."
                << std::endl;
        }

        // 获取数据文件路径
        const std::string productFilePath =
            appConfig.getProductFilePath();

        const std::string orderFilePath =
            appConfig.getOrderFilePath();

        // 创建数据目录
        if (!ensureParentDirectory(productFilePath) ||
            !ensureParentDirectory(orderFilePath)) {

            std::cerr << "Failed to create data directory!"
                << std::endl;

            return 1;
        }

        // ==============================
        // 第一步：加载商品数据
        // ==============================

        if (std::filesystem::exists(productFilePath)) {
            std::vector<Product> loadedProducts;

            if (!productStorage.loadProducts(
                productFilePath,
                loadedProducts
            )) {
                std::cerr << "Failed to load products!"
                    << std::endl;

                return 1;
            }

            for (const auto& product : loadedProducts) {
                if (!productManager.addProduct(product)) {
                    std::cerr << "Duplicate product ID!"
                        << std::endl;

                    return 1;
                }
            }

            std::cout << "Loaded "
                << loadedProducts.size()
                << " products."
                << std::endl;
        }
        else {
            std::cout << "No product data found. Creating initial products."
                << std::endl;

            Product keyboard(
                1001,
                "Mechanical Keyboard",
                299.00,
                50
            );

            Product mouse(
                1002,
                "Gaming Mouse",
                159.00,
                100
            );

            Product monitor(
                1003,
                "Gaming Monitor",
                1299.00,
                30
            );

            productManager.addProduct(keyboard);
            productManager.addProduct(mouse);
            productManager.addProduct(monitor);
        }

        // ==============================
        // 第二步：加载历史订单
        // ==============================

        if (std::filesystem::exists(orderFilePath)) {
            std::vector<Order> loadedOrders;

            if (!orderStorage.loadOrders(
                orderFilePath,
                loadedOrders
            )) {
                std::cerr << "Failed to load orders!"
                    << std::endl;

                return 1;
            }

            if (!orderManager.loadOrders(std::move(loadedOrders))) {
                std::cerr << "Invalid order data!"
                    << std::endl;

                return 1;
            }

            std::cout << "Orders loaded successfully."
                << std::endl;
        }

        // ==============================
        // 第三步：进入主菜单
        // ==============================
        // 启动应用程序
        StoreApp app(productManager, orderManager, logger);

        app.run();




        // ==============================
        // 第四步：保存商品和订单
        // ==============================

        std::cout << "\nSaving data..."
            << std::endl;

        if (!productStorage.saveProducts(
            productManager.getAllProducts(),
            productFilePath
        )) {
            std::cerr << "Failed to save products!"
                << std::endl;

            return 1;
        }

        if (!orderStorage.saveOrders(
            orderManager.getAllOrders(),
            orderFilePath
        )) {
            std::cerr << "Failed to save orders!"
                << std::endl;

            return 1;
        }

        std::cout << "All data saved successfully!"
            << std::endl;
        logger.info("Product data saved successfully.");

        logger.info("Order data saved successfully.");
        std::cout << "Goodbye!"
            << std::endl;

        return 0;
   }
   catch (const std::exception& e) {
       std::cerr << "Fatal error: " << e.what() << std::endl;
       return 1;
   }
   catch (...) {
       std::cerr << "Unknown fatal error!" << std::endl;
       return 1;
   }

}