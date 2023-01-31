#include "KAVector.h"
#include <bits/stdc++.h>
using namespace std;

/// Constructor used to create the a vector
/// \tparam T : type of the created vector
/// \param i  : is the size of the vector created
template <class T>
KAVector<T>::KAVector(int i){

    arr = new T[i];
    size = i;
    current = 0;

}

/// Constructor used to create a vectoe from a dynamic array
/// \tparam T  : type of the created vector
/// \param arr : dynamical array created to save the elements of the vector
/// \param n   :
template <class T>
[[maybe_unused]] KAVector<T>::KAVector(T* arr, int n){

    arr = new T[n];
    size = n;
    current = n;
    for (int i = 0; i < size; i++) {
        this->arr[i] = arr[i];
    }

}

/// Copy Constructor
/// \tparam T   : type of the vector
/// \param copy : the vector that will be copied
template <class T>
KAVector<T>::KAVector(const KAVector<T> &copy) {

    this->arr = copy.arr;
    this->size = copy.size;
    this->current = copy.current;
}

/// Destructor
/// \tparam T : type of the vector
template <class T>
KAVector<T>::~KAVector() {
    delete [] arr;
    size = 0;
    current = 0;
}

/// = Operator Overloading --> Copy Assignment
/// \tparam T  : type of the vector
/// \param vec : vector to be assigned
/// \return    : KAVector
template <class T>
KAVector<T> &KAVector<T>::operator=(const KAVector<T> &vec) {
    if(this != &vec){
        delete[] arr;
        size = vec.size;
        current = vec.current;
        arr = new T[current];
        for(int i = 0; i < vec.current; i++){
            arr[i] = vec.arr[i];
        }
    }
    else{
        cout << "Cannot delete self" << endl;
    }
}


/// Move Assignment
/// \tparam T  : type of the vector
/// \param vec : vector to be assigned
/// \return    : KAVector
template <class T>
KAVector<T> &KAVector<T>::operator=(const KAVector<T> &&vec) noexcept {

    if(this != &vec){
        delete[] arr;
        size = vec.size;
        current = vec.current;
        arr = new T[current];
        for(int i = 0; i < vec.current; i++){
            arr[i] = vec.arr[i];
        }
        ~vec();
    }
    else{
        cout << "Cannot delete self" << endl;
    }

}

/// [] operator overloading
/// \tparam T    : type of the vector
/// \param index : the index of the element requested
/// \return      : element at index in the vector
template <class T>
T &KAVector<T>::operator[](int index) {
    if(index > current){
        cout << "An error has occured, index out of range." << endl;
        exit(-1);
    }
    return arr[index];


}


/// Add element to the vector
/// \tparam T   : type of the vector
/// \param item : the item to be added to the vector
/// \return     : int
template <class T>
int KAVector<T>::push_back(T item) {

    if (get_size() == capacity()) {
        resize();
    }

    // Inserting data
    arr[current] = item;
    ++current;

}

template <class T>
T KAVector<T>::pop_back() {
    T last = arr[current];
    current--;
    return last;
}

template<class T>
int KAVector<T>::begin() {
    return 0;
}

/// The index of the last element of the vector
/// \tparam T : type of the vector
/// \return   : the index of the last element of the vector
template<class T>
int KAVector<T>::end() {
    return current;
}


/// == Operator overloading
/// /// \tparam T   : type of the vector
/// \param vec2     : vec to be compared
/// \return         : return true if the two vectors are equal
template<class T>
bool KAVector<T>::operator==(const KAVector &vec2) {

    if (current != vec2.current){
        return false;
    }

    for (int i = 0; i < capacity(); i++){
        if(arr[i] != vec2.arr[i]){
            return false;
        }
    }

    return true;
}

/// < Operator overloading
/// \tparam T   : type of the vector
/// \param vec2 : vec to be compared
/// \return     : compare index by index and return true if one is less than the vec2
template<class T>
bool KAVector<T>::operator<(const KAVector &vec2) {

    if (current != vec2.current){
        cout << "\nOne of the vectors has more values than the other\n";
        return false;
    }

    for (int i = 0; i < capacity(); i++){

        if (arr[i] < vec2.arr[i]){
            return true;
        }
    }

    return false;
}

/// Delete the value at index
/// \tparam T    : type of the vector
/// \param index : the index at which the value will be deleted
template <class T>
void KAVector<T>::erase(int index) {

    for (int i = index; i < capacity(); i++){
        arr[i] = arr[i+1];
    }
    current--;
}

/// Delete values between index1 to index2 inclusively
/// \tparam T     : type of the vector
/// \param index1
/// \param index2
template <class T>
void KAVector<T>::erase(int index1, int index2) {
    int num = index2 - index1;
    for (int i = index1; i < index2+1; i++){
        arr[i] = arr[i+num];
    }
    current -= num;
}

/// Clear the vector from all the values
/// \tparam T : type of the vector
template <class T>
void KAVector<T>::clear() {
    arr = nullptr;
    current = 0;
}


/// Insert a value at a specific index
/// \tparam T    : type of the vector
/// \param index : the index at which the item will be added
/// \param item  : the item that will be added
template <class T>
void KAVector<T>::insert(int index, T item) {
    if(current == size){
        resize();
    }

    T* temp = new T [size];
    for (int i = 0; i < current; i++){
        temp[i] = arr[i];
    }

    current++;
    arr[index] = item;

    for (int i = index + 1;i < current; i++){
        arr[i] = temp[i-1];
    }
}

/// Return the size of the vector
/// \tparam T : type of the vector
/// \return   : size of vector
template<class T>
int KAVector<T>::get_size() {
    return size;
}

/// Return how many elements are saved in the vector
/// \tparam T : type of the vector
/// \return   : number of the current elements
template<class T>
int KAVector<T>::capacity() {
    return current;
}

/// Resizes the vector in case all the available storage is full
/// \tparam T : type of the vector
/// \return  : int
template<class T>
int KAVector<T>::resize() {

    T* temp = new T[2 * size];

    for (int i = 0; i < size; i++) {
        temp[i] = arr[i];
    }

    empty();
    size *= 2;
    arr = temp;
}

/// Checks if there is elements saved in the vector
/// \tparam T : type of the vector
/// \return   : true if it is empty
template<class T>
bool KAVector<T>::empty() {

    if (current == 0){
        return true;
    }
    return false;
}

/// Friend function :: Operator << overloading
/// \tparam T  : type of the vector
/// \param out : cout
/// \param vec : vec to be printed
/// \return    : out to be used again
template <class T>
ostream &operator<<(ostream &out, KAVector<T> &vec) {
    for (int i = 0; i < vec.current; i++){
        out << "Item number " << i << ": " << vec.arr[i] << endl;
    }

    return out;
}











