#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    for (int case_num = 1; case_num <= T; ++case_num) {
        int x, N;
        cin >> x >> N;
        cout << "Case " << case_num << ":";
        for (int m = x; m <= N; m += x) {
            cout << ' ' << m;
        }
        cout << '\n';
    }
    return 0;
}
