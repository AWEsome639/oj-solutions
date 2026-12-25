#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int N, X;
    cin >> N >> X;
    vector<int> m(N);
    int sum_m = 0;
    int min_m = INT_MAX;
    for (int i = 0; i < N; ++i) {
        cin >> m[i];
        sum_m += m[i];
        if (m[i] < min_m) min_m = m[i];
    }
    // At least one of each kind
    int base = N;
    int rest = X - sum_m;
    // Use remaining Moto to make as many as possible of the cheapest doughnut
    int extra = rest / min_m;
    cout << base + extra << endl;
    return 0;
}
