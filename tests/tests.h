#pragma once
#include <iostream>
using namespace std; 

template <typename T>
class Test{
public: 
    static int tests_reussis;
    static int tests_rates;
 
    static void printResult(bool condition, const string& testName) {
        if (condition) {
            cout << "[OK]   " << testName << endl;
            tests_reussis++;
        } else {
            cout << "[FAIL] " << testName << endl;
            tests_rates++;
        }
    }

    static void ASSERT_EQ(T val1, T val2, string testName) {
        printResult((val1) == (val2), testName); 
    }
    

}; 

template <typename T>
int Test<T>::tests_reussis = 0; 
template <typename T>
int Test<T>::tests_rates = 0; 