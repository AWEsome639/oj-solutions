#include <bits/stdc++.h>
using namespace std;

// For each test case, read 10 bits, compute the required XORs over all pairs and triplets
int main() {
    int T;
    cin >> T;
    while (T--) {
        int x[10];
        for (int i = 0; i < 10; ++i) cin >> x[i];
        int val = 0;
        // XOR over all pairs (i < j) of (x[i] | x[j])
        for (int i = 0; i < 10; ++i) {
            for (int j = i + 1; j < 10; ++j) {
                val ^= (x[i] | x[j]);
            }
        }
        // XOR over all triplets (i < j < k) of (x[i] | x[j] | x[k])
        for (int i = 0; i < 10; ++i) {
            for (int j = i + 1; j < 10; ++j) {
                for (int k = j + 1; k < 10; ++k) {
                    val ^= (x[i] | x[j] | x[k]);
                }
            }
        }
        cout << val << '\n';
    }
    return 0;
}
