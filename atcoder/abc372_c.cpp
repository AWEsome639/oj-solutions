#include <bits/stdc++.h>
using namespace std;

// Function to check if S[i..i+2] == "ABC"
bool is_ABC(const string& S, int i) {
    // S must have at least i+2
    return S[i] == 'A' && S[i+1] == 'B' && S[i+2] == 'C';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, Q;
    cin >> N >> Q;
    string S;
    cin >> S;

    int cnt = 0;
    // Count initial number of "ABC"
    for (int i = 0; i <= N - 3; ++i) {
        if (is_ABC(S, i)) ++cnt;
    }

    for (int q = 0; q < Q; ++q) {
        int X;
        char C;
        cin >> X >> C;
        --X; // 0-based index

        // For all substrings "ABC" that could be affected by S[X], check and update
        // Only substrings starting at X-2, X-1, X can be affected
        for (int i = max(0, X - 2); i <= min(N - 3, X); ++i) {
            if (is_ABC(S, i)) --cnt;
        }

        S[X] = C;

        for (int i = max(0, X - 2); i <= min(N - 3, X); ++i) {
            if (is_ABC(S, i)) ++cnt;
        }

        cout << cnt << '\n';
    }

    return 0;
}
