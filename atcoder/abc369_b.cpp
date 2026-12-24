#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    long long ans = 0;
    int lastL = -1, lastR = -1;
    for (int i = 0; i < N; ++i) {
        int a; char c;
        cin >> a >> c;
        if (c == 'L') {
            if (lastL != -1) ans += llabs((long long)a - lastL);
            lastL = a;
        } else {
            if (lastR != -1) ans += llabs((long long)a - lastR);
            lastR = a;
        }
    }
    cout << ans << "\n";
    return 0;
}
