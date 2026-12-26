#include <bits/stdc++.h>
using namespace std;

// Function to compute minimal number of replacements to make s a palindrome
int min_replacements(const string& s) {
    int n = s.size();
    int cnt = 0;
    for (int i = 0; i < n / 2; ++i) {
        if (s[i] != s[n - 1 - i]) ++cnt;
    }
    return cnt;
}

int main() {
    // Input
    int N;
    long long A, B;
    string S;
    cin >> N >> A >> B >> S;

    long long ans = LLONG_MAX;
    string T = S;
    // Try all rotations
    for (int rot = 0; rot < N; ++rot) {
        int rep = min_replacements(T);
        long long cost = rot * A + 1LL * rep * B;
        ans = min(ans, cost);
        // Rotate left by 1 for next iteration
        rotate(T.begin(), T.begin() + 1, T.end());
    }
    cout << ans << endl;
    return 0;
}
