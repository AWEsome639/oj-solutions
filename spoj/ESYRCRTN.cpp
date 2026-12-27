#include <bits/stdc++.h>
using namespace std;

// main function
int main() {
    // S(N) for N % 6 = 0..5
    long long table[6] = {0, 1, 4, 6, 5, 2};
    int T;
    cin >> T;
    while (T--) {
        long long N;
        cin >> N;
        cout << table[N % 6] << '\n';
    }
    return 0;
}
