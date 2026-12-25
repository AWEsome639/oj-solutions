#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    string S;
    cin >> S;
    int n = S.size();
    int hugs = 0;
    // Compare characters from both ends towards the center
    for (int i = 0; i < n / 2; ++i) {
        if (S[i] != S[n - 1 - i]) {
            ++hugs;
        }
    }
    cout << hugs << endl;
    return 0;
}
