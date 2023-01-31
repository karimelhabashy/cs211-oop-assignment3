#include <iostream>
#include <bits/stdc++.h>
using namespace std;

class MonthError: public exception{
    virtual const char* what() const throw(){
        return " Month Erorr , U entered invaild month ";
    }
} ;

class DayError: public exception{
    virtual const char* what() const throw(){
        return " Day Erorr , U entered invaild day ";
    }
} ;

int main()
{
    vector<pair<string , int>> MonthsAndDays = {{"January" , 31} ,{"February" , 29},{"March" , 31},{"April" , 0},{"May" , 31},
                                        {"June" , 30}, {"July" , 31} ,{"August" , 31}, {"September" , 30},{"October" , 31},
                                        {"November" , 30},{"December" , 31}};


    try{
        int month, day;
        char c;
        cout << "enter a date \"month/day\" (ex 1/31): " << endl;
        cin >> month >> c >> day;
        if(month < 1 || month > 12){
            MonthError m;
            throw m;
        }
        if(day < 1 || day > MonthsAndDays[month-1].second){
            DayError d;
            throw d;
        }
        cout << MonthsAndDays[month-1].first << " " << day <<endl;

    }
    catch(exception& e){
        cout << e.what() << endl;
    }

}
