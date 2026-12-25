#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    string S, T;
    cin >> S >> T;
    int n = S.size(), m = T.size();

    // Try all possible w and c
    for (int w = 1; w < n; ++w) { // w: split width
        for (int c = 1; c <= w; ++c) { // c: position in substring (1-based)
            string res;
            for (int i = 0; i < n; i += w) {
                int len = min(w, n - i);
                if (len >= c) {
                    res += S[i + c - 1];
                }
            }
            if (res == T) {
                cout << "Yes" << endl;
                return 0;
            }
        }
    }
    cout << "No" << endl;
    return 0;
}
