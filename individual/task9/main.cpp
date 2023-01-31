#include <iostream>
#include <algorithm>
using namespace std;
template <class T>
class Set
{
private:
    int size , capacity;
    T *data;
public:
    Set(int cap = 2)
    {
        capacity = cap;
        size = 0;
        data = new T[capacity];
    }
    //------------------------------
    ~Set()
    {
        delete[] data;
        data = nullptr;
    }
    //------------------------------
    int Size()
    {
        return size;
    }
    //------------------------------
    bool Find(T item)
    {
        for (int i = 0; i < size; i++)
        {
            if (data[i] == item)
            {
                return true;
            }
        }
        return false;
    }
    //--------------------------------
    T& operator [] (int index)
    {
        if (index >= size)
        {
            cout << "Index is out of the range" << endl;
            exit(-1);
        }
        return data[index];
    }
    //--------------------------------
    T Insert(T item)
    {
        if (Find(item))
        {
            cout << "Item is alreadt in the set" << endl;
            return item;
        }
        if (size < capacity)
        {
            data[size++] = item;
        }
        else
        {
            cout << "Convert the size to " << capacity * 2 << endl;
            T *newdata = new T[capacity * 2];
            capacity *= 2;
            for (int i = 0; i < size; i++)
            {
                newdata[i] = data[i];
            }
            delete[] data;
            data = newdata;
            newdata = nullptr;
            data[size++] = item;
        }
        sort(data , data + size);
        return item;
    }
    //---------------------------------------
    void Delete (T item)
    {
        if (!Find(item))
        {
            cout << "Item isn't in the set" << endl;
            return;
        }
        int counter = 0;
        T *newdata = new T[size - 1];
        for (int i = 0; i < size; i++)
        {
            if (data[i] == item)
            {
                continue;
            }
            else
            {
                newdata[counter] = data[i];
                counter++;
            }
        }
        delete[] data;
        data = newdata;
        size--;
        newdata = nullptr;
    }
    //------------------------------------------
    void Print_Set()
    {
        for (int i = 0; i < size; i++)
        {
            cout << data[i] << " ";
        }
        cout << endl;
    }
    //-----------------------------------------
    T* deallocation()
    {
        T *temp = data;
        data = nullptr;
        return temp;
    }
};

int main() {
    Set<int> s;
    s.Insert(1);
    s.Insert(2);
    s.Insert(3);
    s.Insert(4);
    s.Insert(5);
    s.Insert(6);
    s.Insert(7);
    s.Insert(8);
    s.Print_Set();
    s.Delete(3);
    s.Print_Set();
    cout<<s.Size()<<endl;
    cout<<s.Find(3)<<endl;
    cout<<s.Find(4)<<endl;
    cout<<s[0]<<endl;
    cout<<*s.deallocation()<<endl;
}