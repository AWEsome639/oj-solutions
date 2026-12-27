#include <bits/stdc++.h>
using namespace std;

// PATTERN1 - Letter pattern
// Input: single integer N (1 <= N <= 26)
// Output: N lines, each line is letters from 'A'+i to 'A'+N-1

int main() {
    int N;
    cin >> N;
    for (int i = 0; i < N; ++i) {
        for (int ch = 'A' + i; ch < 'A' + N; ++ch) {
            cout << char(ch);
        }
        cout << '\n';
    }
    return 0;
}
