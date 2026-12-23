#include <bits/stdc++.h>
using namespace std;

void generate_combinations(int n) {
    int total = 1 << n; // Total number of combinations is 2^n
    for (int i = 0; i < total; ++i) {
        string combination;
        for (int j = 0; j < n; ++j) {
            if (i & (1 << j)) {
                combination += 'Y';
            } else {
                combination += 'N';
            }
        }
        reverse(combination.begin(), combination.end()); // Ensure dictionary order
        cout << combination << '\n';
    }
}

int main() {
    int n;
    cin >> n;
    generate_combinations(n);
    return 0;
}
