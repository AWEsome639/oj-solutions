#include <bits/stdc++.h>
using namespace std;

// Function to count the number of set bits in an integer (Hamming weight)
int popcount(int x) {
    int cnt = 0;
    while (x) {
        cnt += x & 1;
        x >>= 1;
    }
    return cnt;
}

int main() {
    int N, M, K;
    cin >> N >> M >> K;
    vector<int> test_mask(M);
    vector<char> test_result(M);
    for (int i = 0; i < M; ++i) {
        int C;
        cin >> C;
        int mask = 0;
        for (int j = 0; j < C; ++j) {
            int a;
            cin >> a;
            --a; // 0-based index
            mask |= (1 << a);
        }
        char r;
        cin >> r;
        test_mask[i] = mask;
        test_result[i] = r;
    }

    int ans = 0;
    // Iterate over all possible real/dummy key assignments
    for (int s = 0; s < (1 << N); ++s) {
        bool ok = true;
        for (int i = 0; i < M; ++i) {
            int real_in_test = popcount(s & test_mask[i]);
            if (test_result[i] == 'o') {
                if (real_in_test < K) {
                    ok = false;
                    break;
                }
            } else { // 'x'
                if (real_in_test >= K) {
                    ok = false;
                    break;
                }
            }
        }
        if (ok) ++ans;
    }
    cout << ans << endl;
    return 0;
}
