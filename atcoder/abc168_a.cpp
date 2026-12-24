#include <bits/stdc++.h>
using namespace std;

// main function
int main() {
    int N;
    cin >> N;
    int d = N % 10; // get one's place digit

    // check pronunciation based on the digit
    if (d == 3) {
        cout << "bon" << endl;
    } else if (d == 0 || d == 1 || d == 6 || d == 8) {
        cout << "pon" << endl;
    } else {
        cout << "hon" << endl;
    }
    return 0;
}
