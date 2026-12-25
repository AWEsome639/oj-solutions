#include <bits/stdc++.h>
using namespace std;

// Function to compute the lexicographical order (1-based) of a permutation
int permutation_order(const vector<int>& perm) {
    int n = perm.size();
    vector<int> unused(n);
    for (int i = 0; i < n; ++i) unused[i] = i + 1;
    int order = 1; // 1-based
    int fact = 1;
    for (int i = 1; i <= n; ++i) fact *= i;
    for (int i = 0; i < n; ++i) {
        fact /= (n - i);
        int cnt = 0;
        for (int j = 0; j < unused.size(); ++j) {
            if (unused[j] < perm[i]) ++cnt;
        }
        order += cnt * fact;
        // Remove perm[i] from unused
        for (int j = 0; j < unused.size(); ++j) {
            if (unused[j] == perm[i]) {
                unused.erase(unused.begin() + j);
                break;
            }
        }
    }
    return order;
}

int main() {
    int N;
    cin >> N;
    vector<int> P(N), Q(N);
    for (int i = 0; i < N; ++i) cin >> P[i];
    for (int i = 0; i < N; ++i) cin >> Q[i];
    int a = permutation_order(P);
    int b = permutation_order(Q);
    cout << abs(a - b) << endl;
    return 0;
}
