#include <iostream>
using namespace std;
#include "test.h"
// ---- Test runner ----

void testTimerExpires();
void testAllContinuousServoActor();
void testAllPositionalServoActor();
unsigned long startMillis;

int main() {
    cout << "Running tests...\n\n";

    testTimerExpires();
    testAllContinuousServoActor();
    testAllPositionalServoActor();

    /*
    cout << "\n------------------\n";
    cout << "Tests run: " << testsRun << "\n";
    cout << "Failures : " << testsFailed << "\n";

    if (testsFailed == 0) {
        cout << "🎉 ALL TESTS PASSED\n";
    }
    else {
        cout << "⚠️ SOME TESTS FAILED\n";
    }

    return testsFailed;
    */
    return 1;
}