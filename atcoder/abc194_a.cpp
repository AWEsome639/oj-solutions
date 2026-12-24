#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int A, B;
    cin >> A >> B;
    int milk_solids = A + B;
    // Check for ice cream
    if (milk_solids >= 15 && B >= 8) {
        cout << 1 << endl;
    }
    // Check for ice milk
    else if (milk_solids >= 10 && B >= 3) {
        cout << 2 << endl;
    }
    // Check for lacto ice
    else if (milk_solids >= 3) {
        cout << 3 << endl;
    }
    // Otherwise, flavored ice
    else {
        cout << 4 << endl;
    }
    return 0;
}
