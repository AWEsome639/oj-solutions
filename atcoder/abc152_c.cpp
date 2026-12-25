#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int N;
    cin >> N;
    vector<int> P(N);
    for (int i = 0; i < N; ++i) {
        cin >> P[i];
    }
    int cnt = 0;
    int mn = INT_MAX; // Initialize to a large value
    for (int i = 0; i < N; ++i) {
        if (P[i] <= mn) {
            ++cnt;
            mn = P[i];
        }
    }
    cout << cnt << endl;
    return 0;
}
