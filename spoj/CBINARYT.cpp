#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int T;
    cin >> T;
    for (int case_num = 1; case_num <= T; ++case_num) {
        int N;
        cin >> N;
        // Calculate total people up to level N: 2^(N+1) - 1
        unsigned long long total = (1ULL << (N + 1)) - 1;
        cout << "Case " << case_num << ": " << total << '\n';
    }
    return 0;
}
