#ifndef GROUP_TASK___1____VECTOR_KAVECTOR_H
#define GROUP_TASK___1____VECTOR_KAVECTOR_H
#include <bits/stdc++.h>
using namespace std;


template <class T>
class KAVector {

private:
    T* arr;
    int size{}, current{};

public:

    explicit KAVector (int i);

    [[maybe_unused]] KAVector(T* , int n);
    KAVector(const KAVector& copy);
    ~KAVector();

    KAVector &operator = (const KAVector& vec);
    KAVector &operator = (const KAVector&& vec) noexcept ;

    T& operator [](int index);
    int push_back(T item);
    T pop_back();

    int begin();
    int end();

    bool operator == (const KAVector& vec2);
    bool operator <  (const KAVector& vec2);

    void erase(int index);
    void erase(int index1, int index2);
    void clear();
    void insert(int index, T item);

    int get_size();
    int capacity();
    int resize();
    bool empty();

    template<class T1>
    friend ostream& operator << (ostream& out, KAVector<T1>& vec);
};
#endif //GROUP_TASK___1____VECTOR_KAVECTOR_H
