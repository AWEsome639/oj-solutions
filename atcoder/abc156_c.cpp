#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int N;
    cin >> N;
    vector<int> X(N);
    for (int i = 0; i < N; ++i) {
        cin >> X[i];
    }

    // The meeting can be held at any integer coordinate between min(X) and max(X)
    int minX = *min_element(X.begin(), X.end());
    int maxX = *max_element(X.begin(), X.end());

    int ans = INT_MAX;
    for (int P = minX; P <= maxX; ++P) {
        int total = 0;
        for (int i = 0; i < N; ++i) {
            int diff = X[i] - P;
            total += diff * diff;
        }
        if (total < ans) ans = total;
    }

    cout << ans << endl;
    return 0;
}
