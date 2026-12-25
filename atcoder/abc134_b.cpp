#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int N, D;
    cin >> N >> D;

    // Each inspector covers (2*D+1) trees
    int cover = 2 * D + 1;

    // The minimum number of inspectors is ceil(N / cover)
    int ans = (N + cover - 1) / cover;

    cout << ans << endl;
    return 0;
}
