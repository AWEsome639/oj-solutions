#include <bits/stdc++.h>
using namespace std;
int main() {
    int r[] = {0, 1, 1, 1, 4, 6, 19, 43, 120, 307, 866, 2336, 6588, 18373, 52119, 147700, 422016};
    int T;
    if (!(cin >> T)) return 0;
    for (int t = 1; t <= T; ++t) {
        int N;
        cin >> N;
        cout << "Case #" << t << ": " << r[N] << "\n";
    }
    return 0;
}
