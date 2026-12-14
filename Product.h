#pragma once

#include <string>

class Product
{
public:
    Product(int id, const std::string& name, double price, int stock);

    int getId() const noexcept;

    const std::string& getName() const noexcept;

    double getPrice() const noexcept;

    int getStock() const noexcept;

    bool increaseStock(int amount) noexcept;

    bool decreaseStock(int amount) noexcept;

private:
    int id_;
    std::string name_;
    double price_;
    int stock_;
};