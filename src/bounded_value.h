#pragma once

class BoundedValue {
public:
    BoundedValue(int maximum, int current);

    int GetCurrent() const;
    int GetMaximum() const;
    bool IsEmpty() const;
    bool IsFull() const;
    int Increase(int amount);
    int Decrease(int amount);
    void Fill();
    void Clear();
    void SetMaximum(int new_maximum);

private:
    int maximum_;
    int current_;

    bool IsValidAmount(int amount) const;
    bool IsValidMaximum(int maximum) const;
};