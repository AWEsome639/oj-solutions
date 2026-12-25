#include <bits/stdc++.h>
using namespace std;

// Check if a character is lowercase English letter
bool is_lower(char c) {
    return 'a' <= c && c <= 'z';
}

int main() {
    string S;
    cin >> S;
    int N = S.size();

    // Condition 1: The initial character is 'A'
    if (S[0] != 'A') {
        cout << "WA" << endl;
        return 0;
    }

    // Condition 2: Exactly one 'C' between S[2] and S[N-2] (inclusive)
    int c_count = 0;
    int c_pos = -1;
    for (int i = 2; i <= N - 2; ++i) {
        if (S[i] == 'C') {
            ++c_count;
            c_pos = i;
        }
    }
    if (c_count != 1) {
        cout << "WA" << endl;
        return 0;
    }

    // Condition 3: All other letters are lowercase
    for (int i = 1; i < N; ++i) {
        if (i == c_pos) continue;
        if (!is_lower(S[i])) {
            cout << "WA" << endl;
            return 0;
        }
    }

    cout << "AC" << endl;
    return 0;
}
