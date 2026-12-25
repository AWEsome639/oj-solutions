#include <bits/stdc++.h>
using namespace std;

// main function
int main() {
    int N;
    cin >> N;
    int ans = 0;
    for (int i = 0; i < N; ++i) {
        int l, r;
        cin >> l >> r;
        // add the number of seats occupied by this group
        ans += (r - l + 1);
    }
    cout << ans << endl;
    return 0;
}
