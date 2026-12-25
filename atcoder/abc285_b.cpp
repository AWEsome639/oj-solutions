#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int N;
    string S;
    cin >> N >> S;

    // For each i = 1 to N-1
    for (int i = 1; i < N; ++i) {
        int l = 0;
        // Compare S[k] and S[k+i] for k = 0 to N-i-1
        while (l + i < N && S[l] != S[l + i]) {
            ++l;
        }
        cout << l << '\n';
    }
    return 0;
}
