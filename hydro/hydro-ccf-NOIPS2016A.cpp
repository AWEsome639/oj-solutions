#include <bits/stdc++.h>
// Toy puzzle solver
// No boost, no __gcd, no __lg, no GCC builtins

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<int> face(n); // 0: inward, 1: outward
    vector<string> name(n);

    for (int i = 0; i < n; ++i) {
        cin >> face[i] >> name[i];
    }

    int pos = 0; // start from the first toy

    for (int i = 0; i < m; ++i) {
        int a, s;
        cin >> a >> s;
        // Determine direction
        // a==0: left, a==1: right
        // face==0: inward, face==1: outward
        // For inward (0): left=+s, right=-s
        // For outward(1): left=-s, right=+s
        int dir = (face[pos] ^ a) ? 1 : -1;
        pos = (pos + dir * s) % n;
        if (pos < 0) pos += n;
    }

    cout << name[pos] << '\n';

    return 0;
}
