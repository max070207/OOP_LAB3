#pragma once

#include <memory>
#include <stdexcept>
#include <utility>
#include <vector>

template <typename T>
class PolymorphicList {
public:
    PolymorphicList() = default;
    PolymorphicList(const PolymorphicList& other) {
        for (const std::unique_ptr<T>& item : other.items_) {
            items_.push_back(item->Clone());
        }
    }
    PolymorphicList(PolymorphicList&& other) noexcept = default;
    PolymorphicList& operator=(const PolymorphicList& other) {
        if (this != &other) {
            PolymorphicList copy(other);
            items_ = std::move(copy.items_);
        }
        return *this;
    }
    PolymorphicList& operator=(PolymorphicList&& other) noexcept = default;
    void Add(std::unique_ptr<T> item) {
        if (!item) {
            throw std::invalid_argument("Item cannot be null.");
        }
        items_.push_back(std::move(item));
    }
    int Count() const {
        return static_cast<int>(items_.size());
    }
    T& Get(int index) {
        CheckIndex(index);
        return *items_[index];
    }
    const T& Get(int index) const {
        CheckIndex(index);
        return *items_[index];
    }
    std::unique_ptr<T> Take(int index) {
        CheckIndex(index);
        std::unique_ptr<T> item = std::move(items_[index]);
        items_.erase(items_.begin() + index);
        return item;
    }

private:
    void CheckIndex(int index) const {
        if (index < 0 || static_cast<std::size_t>(index) >= items_.size()) {
            throw std::out_of_range("Index is out of range.");
        }
    }
    std::vector<std::unique_ptr<T>> items_;
};