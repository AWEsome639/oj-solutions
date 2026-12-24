#include <bits/stdc++.h>
using namespace std;

// main function
int main() {
    string S;
    cin >> S;
    // S[0] and S[2] are digits '1'-'9'
    int a = S[0] - '0';
    int b = S[2] - '0';
    cout << a * b << endl;
    return 0;
}
