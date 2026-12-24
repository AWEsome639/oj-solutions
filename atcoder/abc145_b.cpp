#include <bits/stdc++.h>
using namespace std;

// Check if S is a concatenation of two identical strings
int main() {
    int N;
    string S;
    cin >> N >> S;
    // If N is odd, cannot split into two equal parts
    if (N % 2 != 0) {
        cout << "No" << endl;
        return 0;
    }
    // Compare first half and second half
    string T1 = S.substr(0, N/2);
    string T2 = S.substr(N/2, N/2);
    if (T1 == T2) {
        cout << "Yes" << endl;
    } else {
        cout << "No" << endl;
    }
    return 0;
}
