#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Fast IO
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N;
    cin >> N;
    vector<int> d(N);
    for (int i = 0; i < N; ++i) {
        cin >> d[i];
    }

    // Sort the difficulties
    sort(d.begin(), d.end());

    // The split point is between d[N/2-1] and d[N/2]
    // All K such that d[N/2-1] < K <= d[N/2] will make the split even
    int left = d[N/2 - 1];
    int right = d[N/2];

    // The number of valid K is max(0, right - left)
    cout << max(0, right - left) << '\n';

    return 0;
}
