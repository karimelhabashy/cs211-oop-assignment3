#include <bits/stdc++.h>
#include "KAVector.h"
using namespace std;


int main() {

    KAVector<string> vec(5);
    vec.push_back("Ali");
    vec.push_back("Karim");
    vec.push_back("Three");
    vec.push_back("Four");
    vec.push_back("Five");
    vec.push_back("Six");
    cout << vec;
    vec.pop_back();
    cout << vec;
    vec[2] = "No";
    cout << vec;
    int x = vec.begin();
    vec[x + 2] = "Yes";
    cout << vec;
    vec[vec.end()-1] = "HAHA";
    cout << vec;
    KAVector<string> vec2(vec);
    if(vec == vec2){
        cout << "Yes\n";
    }
    vec2.insert(2, "NOO");
    cout << vec2;
    vec.insert(2, "NOofO");
    if(!(vec < vec2)){
        cout << "No\n";
    }
    vec.clear();
    cout << vec;
    if(vec.empty()){
        cout << "Yes its empty\n";
    }
    cout << vec2;
    vec2.erase(2);
    cout << vec2;
    vec2.erase(1, 3);
    cout << vec2;
    return 0;
}
