#include <bits/stdc++.h>
using namespace std;

// main function
int main() {
    int A, B, C;
    while (cin >> A >> B >> C) {
        // stop if input is 0 0 0
        if (A == 0 && B == 0 && C == 0) break;
        // check if Maryam wins
        if (A == B + C) {
            cout << "Maryam Win!!!" << endl;
        }
        // check if Majid wins
        else if (A == abs(B - C)) {
            cout << "Majid Win!!!" << endl;
        }
        // otherwise, print nothing
    }
    return 0;
}
