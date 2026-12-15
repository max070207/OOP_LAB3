#include "bounded_value.h"

#include <stdexcept>

BoundedValue::BoundedValue(int maximum, int current) : maximum_(maximum), current_(current) {
    if (!IsValidMaximum(maximum_)) {
        throw std::invalid_argument("Maximum must be greater than 0.");
    }
    if (current_ < 0 || current_ > maximum_) {
        throw std::invalid_argument("Current value must be between 0 and maximum.");
    }
}

int BoundedValue::GetCurrent() const {
    return current_;
}

int BoundedValue::GetMaximum() const {
    return maximum_;
}

bool BoundedValue::IsEmpty() const {
    return current_ == 0;
}

bool BoundedValue::IsFull() const {
    return current_ == maximum_;
}

int BoundedValue::Increase(int amount) {
    if (!IsValidAmount(amount)) {
        throw std::invalid_argument("Amount to increase must be non-negative.");
    }
    int free_space = maximum_ - current_;
    int change = (amount > free_space) ? free_space : amount;
    current_ += change;
    return change;
}

int BoundedValue::Decrease(int amount) {
    if (!IsValidAmount(amount)) {
        throw std::invalid_argument("Amount to decrease must be non-negative.");
    }
    int change = (amount > current_) ? current_ : amount;
    current_ -= change;
    return change;
}

void BoundedValue::Fill() {
    current_ = maximum_;
}

void BoundedValue::Clear() {
    current_ = 0;
}

void BoundedValue::SetMaximum(int new_maximum) {
    if (!IsValidMaximum(new_maximum)) {
        throw std::invalid_argument("Maximum must be greater than 0.");
    }
    maximum_ = new_maximum;
    if (current_ > maximum_) {
        current_ = maximum_;
    }
}

bool BoundedValue::IsValidAmount(int amount) const {
    return amount >= 0;
}

bool BoundedValue::IsValidMaximum(int maximum) const {
    return maximum > 0;
}