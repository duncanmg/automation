#include <iostream>
using namespace std;

#include "banana.h"

int main() {
    // This statement prints "Hello World"
    cout << "Hello World\n";
    cout << "Done\n";
    Banana* banana = new Banana();
    banana->peel(); 
    return 0;
}