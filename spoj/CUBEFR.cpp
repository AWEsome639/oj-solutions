#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const int MAXN = 1000000;
    vector<char> notCubeFree(MAXN + 1, 0);

    for (long long i = 2; i * i * i <= MAXN; ++i) {
        long long cube = i * i * i;
        for (long long j = cube; j <= MAXN; j += cube) {
            notCubeFree[(int)j] = 1;
        }
    }

    vector<int> position(MAXN + 1, 0);
    for (int i = 1; i <= MAXN; ++i) {
        position[i] = position[i - 1] + (notCubeFree[i] ? 0 : 1);
    }

    int T;
    cin >> T;

    for (int tc = 1; tc <= T; ++tc) {
        int n;
        cin >> n;

        cout << "Case " << tc << ": ";
        if (notCubeFree[n]) {
            cout << "Not Cube Free\n";
        } else {
            cout << position[n] << '\n';
        }
    }

    return 0;
}
