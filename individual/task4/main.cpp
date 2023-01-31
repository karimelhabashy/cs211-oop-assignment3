#include <iostream>
#include <vector>

using namespace std;
void comb(string set[], int k,int n);




void combination(string set[], string prefix, int n, int k) {

    if (k == 0)
    {
        cout << prefix << endl;
        return;
    }
    // One by one add all characters
    // from set and recursively
    // call for k equals to k-1
    for (int i = 0; i < n; i++){
        string newPrefix;
        // Next character of input added
        newPrefix = prefix +  " " + set[i];
        // k is decreased, because we have added a new character
        combination(set, newPrefix, n, k - 1);
        }

}


int main() {


    string Lights[] = {"Red", "Green", "Yellow"};
    string choice;
    int ch, tr;
    string traffics;


    while (true) {
        cout << "Which Light System does your country use?\n"
                "1- Two Lights System {Red and Green Only}\n"
                "2- Three Lights System {Red, Yellow and Green}\n"
                "\nPlease enter your choice here:\n>>";

        getline(cin, choice);
        if ((choice[0] == '1' or choice[0] == '2') and choice.length() == 1) {
            ch = stoi(choice);
            break;
        } else {
            cout << "\nThe value entered is invalid\nPlease enter an available value\n";
        }
    }

    while (true) {
        cout << "How many traffic lights do you pass on your way?\n>>";
        getline(cin, traffics);
        int count = 0;
        for (int i = 0; i < traffics.length(); i++) {

            if (!isdigit(traffics[i])) {
                cout << "Invalid Input\nTry again now\n";
            } else { count++; }
        }
        if (count == traffics.length()) { tr = stoi(traffics); break; }
    }

    if(ch == 1){
        comb(Lights, tr, 2);
    }
    if(ch == 2){
        comb(Lights, tr, 3);
    }

}









void comb(string set[], int k,int n)
{
    combination(set, "", n, k);
}