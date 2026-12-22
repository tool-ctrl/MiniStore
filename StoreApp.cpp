#include "StoreApp.h"

#include <iostream>
#include <iomanip>
#include <limits>
#include <exception>
#include <vector>
#include <utility>

// 构造函数
StoreApp::StoreApp(
    ProductManager& productManager,
    OrderManager& orderManager,
    Logger& logger
) : productManager_(productManager),
orderManager_(orderManager),
logger_(logger) {
}

// 显示菜单
void StoreApp::showMenu() const {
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
bool StoreApp::readInt(
    const std::string& prompt,
    int& value
) const{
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
bool StoreApp::readDouble(
    const std::string& prompt,
    double& value
) {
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

void StoreApp::showAllProducts() const {
    productManager_.showAllProducts();
}

void StoreApp::addProduct() {
    int id = 0;

    double price = 0.0;

    int stock = 0;

    std::string name;

    if (!readInt("Enter product ID: ", id)) {
        return;
    }

    std::cin.ignore(
        std::numeric_limits<std::streamsize>::max(),
        '\n'
    );

    std::cout << "Enter product name: ";

    if (!std::getline(std::cin, name)) {
        return;
    }

    if (!readDouble("Enter product price: ", price)) {
        return;
    }

    if (!readInt("Enter product stock: ", stock)) {
        return;
    }

    try {
        Product product(id, name, price, stock);

        if (productManager_.addProduct(product)) {
            std::cout << "Product added successfully!"
                << std::endl;

            logger_.info("Product added successfully.");
        }
        else {
            logger_.warning("Failed to add product: duplicate ID.");
        }
    }
    catch (const std::exception& e) {
        std::cout << "Failed to add product: "
            << e.what()
            << std::endl;
    }
}

void StoreApp::searchProduct() const {
    int id = 0;

    if (!const_cast<StoreApp*>(this)->readInt(
        "Enter product ID to search: ",
        id
    )) {
        return;
    }

    const Product* product = productManager_.findProduct(id);

    if (product == nullptr) {
        std::cout << "Product not found!"
            << std::endl;

        return;
    }

    std::cout << "\n========== Product Details ==========\n";

    std::cout << std::fixed << std::setprecision(2);

    std::cout << "ID: " << product->getId()
        << std::endl;

    std::cout << "Name: " << product->getName()
        << std::endl;

    std::cout << "Price: " << product->getPrice()
        << std::endl;

    std::cout << "Stock: " << product->getStock()
        << std::endl;

    std::cout << "=====================================\n";
}

void StoreApp::createOrder() {
    int itemCount = 0;

    if (!readInt("Enter number of order items: ", itemCount)) {
        return;
    }

    if (itemCount <= 0 || itemCount > 100) {
        std::cout << "Invalid item count!"
            << std::endl;

        return;
    }

    std::vector<std::pair<int, int>> requestedItems;

    for (int i = 0; i < itemCount; i++) {
        int productId = 0;

        int quantity = 0;

        if (!readInt("Enter product ID: ", productId)) {
            return;
        }

        if (!readInt("Enter quantity: ", quantity)) {
            return;
        }

        requestedItems.emplace_back(productId, quantity);
    }

    OrderResult result = orderManager_.createOrder(
        productManager_,
        requestedItems
    );

    switch (result) {
    case OrderResult::Success:
        std::cout << "Order created successfully!" << std::endl;
        logger_.info("Order created successfully.");
        break;

    case OrderResult::EmptyItems:
        std::cout << "Order cannot be empty!" << std::endl;
        break;

    case OrderResult::InvalidProductId:
        std::cout << "Invalid product ID!" << std::endl;
        break;

    case OrderResult::InvalidQuantity:
        std::cout << "Invalid quantity!" << std::endl;
        break;

    case OrderResult::ProductNotFound:
        std::cout << "Product not found!" << std::endl;
        break;

    case OrderResult::InsufficientStock:
        std::cout << "Insufficient stock!" << std::endl;
        logger_.warning("Order creation failed: insufficient stock.");
        break;

    case OrderResult::OrderIdExhausted:
        std::cout << "Order ID exhausted!" << std::endl;
        break;
    }
}

void StoreApp::searchOrder() const {
    int orderId = 0;

    std::cout << "Enter order ID to search: ";

    if (!(std::cin >> orderId)) {
        if (!std::cin.eof()) {
            std::cin.clear();

            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(),
                '\n'
            );

            std::cout << "Invalid integer input!"
                << std::endl;
        }

        return;
    }

    const Order* order = orderManager_.findOrder(orderId);

    if (order == nullptr) {
        std::cout << "Order not found!"
            << std::endl;

        return;
    }

    std::string status =
        order->getStatus() == OrderStatus::Created
        ? "Created"
        : "Cancelled";

    std::cout << "\n========== Order Details ==========\n";

    std::cout << "Order ID: " << order->getId() << std::endl;

    std::cout << "Status: " << status << std::endl;

    std::cout << std::fixed << std::setprecision(2);

    for (const auto& item : order->getItems()) {
        std::cout << "\nProduct ID: " << item.productId
            << "\nProduct Name: " << item.productName
            << "\nUnit Price: " << item.unitPrice
            << "\nQuantity: " << item.quantity
            << "\nSubtotal: " << item.getSubtotal()
            << std::endl;
    }

    std::cout << "\nTotal Amount: "
        << order->getTotalAmount()
        << std::endl;

    std::cout << "===================================\n";
}

void StoreApp::cancelOrder() {
    int orderId = 0;

    if (!readInt("Enter order ID to cancel: ", orderId)) {
        return;
    }

    CancelOrderResult result = orderManager_.cancelOrder(
        productManager_,
        orderId
    );

    switch (result) {
    case CancelOrderResult::Success:
        std::cout << "Order cancelled successfully!" << std::endl;
        logger_.info("Order cancelled successfully.");
        break;

    case CancelOrderResult::OrderNotFound:
        std::cout << "Order not found!" << std::endl;
        break;

    case CancelOrderResult::AlreadyCancelled:
        std::cout << "Order has already been cancelled!" << std::endl;
        break;

    case CancelOrderResult::ProductNotFound:
        std::cout << "Product required for restoration was not found!" << std::endl;
        break;

    case CancelOrderResult::StockOverflow:
        std::cout << "Stock restoration would overflow!" << std::endl;
        break;

    case CancelOrderResult::RestoreFailed:
        std::cout << "Failed to restore stock!" << std::endl;
        break;
    }
}

void StoreApp::showAllOrders() const {
    orderManager_.showAllOrders();
}

void StoreApp::run() {
    bool running = true;

    while (running) {
        showMenu();

        int choice = -1;

        if (!readInt("Please enter your choice: ", choice)) {
            if (std::cin.eof()) {
                break;
            }

            continue;
        }

        switch (choice) {
        case 1:
            showAllProducts();
            break;

        case 2:
            addProduct();
            break;

        case 3:
            removeProduct();
            break;

        case 4:
            searchProduct();
            break;

        case 5:
            createOrder();
            break;

        case 6:
            searchOrder();
            break;

        case 7:
            cancelOrder();
            break;

        case 8:
            showAllOrders();
            break;

        case 0:
            std::cout << "Exiting MiniStore..."
                << std::endl;
            logger_.info("MiniStore stopped.");
            running = false;
            break;

        default:
            std::cout << "Invalid choice!"
                << std::endl;
            break;
        }

        if (std::cin.eof()) {
            break;
        }
    }
}

// 删除商品
void StoreApp::removeProduct() {
    int id = 0;

    if (!readInt("Enter product ID to remove: ", id)) {
        return;
    }

    bool usedByActiveOrder = false;

    for (const auto& order : orderManager_.getAllOrders()) {
        if (order.getStatus() != OrderStatus::Created) {
            continue;
        }

        for (const auto& item : order.getItems()) {
            if (item.productId == id) {
                usedByActiveOrder = true;
                break;
            }
        }

        if (usedByActiveOrder) {
            break;
        }
    }

    if (usedByActiveOrder) {
        std::cout << "Cannot remove product! "
            << "It belongs to an active order."
            << std::endl;

        return;
    }

    if (productManager_.removeProduct(id)) {
        std::cout << "Product removed successfully!"<< std::endl;
        logger_.info("Product removed successfully.");
    }
    else {
        std::cout << "Product not found!"<< std::endl;
        logger_.warning("Failed to remove product: product not found.");
    }
}