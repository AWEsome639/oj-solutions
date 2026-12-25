#include <bits/stdc++.h>
using namespace std;

// main function
int main() {
    int X, A, B;
    cin >> X >> A >> B;
    // After buying one cake
    int remain = X - A;
    // Buy as many donuts as possible
    remain -= (remain / B) * B;
    cout << remain << endl;
    return 0;
}
