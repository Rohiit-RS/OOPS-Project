#ifndef PILE_H
#define PILE_H

#include "Utils.h"

template <typename T>
class Pile {
private:
    vector<T> items;

public:
    Pile() {}

    void push(const T& x) { items.push_back(x); }
    Pile& operator+=(const T& x) { push(x); return *this; }

    T pop() {
        if (items.empty()) throw EmptyPileException();
        T x = items.back();
        items.pop_back();
        return x;
    }

    const T& top() const {
        if (items.empty()) throw EmptyPileException();
        return items.back();
    }

    bool empty() const { return items.empty(); }
    int  size()  const { return static_cast<int>(items.size()); }
    void clear()       { items.clear(); }

    void shuffle() { shuffleArray(items); }
    void insertMiddle(const T& x) { items.insert(items.begin() + items.size() / 2, x); }
};

#endif
