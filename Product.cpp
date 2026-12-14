#include "Product.h"

#include <stdexcept>
#include <limits>

Product::Product(int id,
    const std::string& name,
    double price,
    int stock)
    : id_(id),
    name_(name),
    price_(price),
    stock_(stock)
{
    if (id_ <= 0)
    {
        throw std::invalid_argument("Invalid product ID");
    }

    if (name_.empty())
    {
        throw std::invalid_argument("Product name cannot be empty");
    }

    if (price_ < 0)
    {
        throw std::invalid_argument("Invalid product price");
    }

    if (stock_ < 0)
    {
        throw std::invalid_argument("Invalid product stock");
    }
}

int Product::getId() const noexcept
{
    return id_;
}

const std::string& Product::getName() const noexcept
{
    return name_;
}

double Product::getPrice() const noexcept
{
    return price_;
}

int Product::getStock() const noexcept
{
    return stock_;
}

bool Product::increaseStock(int amount) noexcept {
    if (amount <= 0) {
        return false;
    }

    if (amount > std::numeric_limits<int>::max() - stock_) {
        return false;
    }

    stock_ += amount;

    return true;
}

bool Product::decreaseStock(int amount) noexcept
{
    if (amount <= 0 || amount > stock_)
    {
        return false;
    }

    stock_ -= amount;

    return true;
}