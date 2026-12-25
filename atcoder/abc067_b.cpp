#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int N, K;
    cin >> N >> K;
    vector<int> l(N);
    for (int i = 0; i < N; ++i) {
        cin >> l[i];
    }
    // Sort in descending order
    sort(l.begin(), l.end(), greater<int>());
    int ans = 0;
    // Sum the largest K elements
    for (int i = 0; i < K; ++i) {
        ans += l[i];
    }
    cout << ans << endl;
    return 0;
}
