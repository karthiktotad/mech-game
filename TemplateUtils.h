#pragma once

#include <vector>
#include <algorithm>
#include <stdexcept>

using namespace std;

// TEMPLATES: Generic utility template class for managing collections
template<typename T>
class GameCollection {
private:
    vector<T> items;

public:
    // Add item to collection
    void add(const T& item) {
        items.push_back(item);
    }

    // Get item at index
    T& get(size_t index) {
        if (index >= items.size()) {
            throw out_of_range("Index out of range");
        }
        return items[index];
    }

    // Get size of collection
    size_t size() const {
        return items.size();
    }

    // Check if collection is empty
    bool isEmpty() const {
        return items.empty();
    }

    // Find item using a predicate function
    template<typename Predicate>
    T* find(Predicate pred) {
        auto it = find_if(items.begin(), items.end(), pred);
        if (it != items.end()) {
            return &(*it);
        }
        return nullptr;
    }

    // Remove item at index
    void remove(size_t index) {
        if (index >= items.size()) {
            throw out_of_range("Index out of range");
        }
        items.erase(items.begin() + index);
    }

    // Clear all items
    void clear() {
        items.clear();
    }
};

// TEMPLATES: Generic template function for calculating average
template<typename T>
double calculateAverage(const vector<T>& values) {
    if (values.empty()) {
        return 0.0;
    }
    T sum = T{};
    for (const auto& val : values) {
        sum += val;
    }
    return static_cast<double>(sum) / values.size();
}

// TEMPLATES: Generic template function for finding maximum value
template<typename T>
T findMax(const vector<T>& values) {
    if (values.empty()) {
        throw runtime_error("Cannot find max of empty vector");
    }
    return *max_element(values.begin(), values.end());
}

// TEMPLATES: Generic template function for clamping values
template<typename T>
T clamp(const T& value, const T& min, const T& max) {
    if (value < min) return min;
    if (value > max) return max;
    return value;
}

