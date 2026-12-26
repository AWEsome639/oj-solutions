#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    const long long NEG = -(1LL << 60);
    long long healthy = 0, upset = NEG;
    for (int i = 0; i < N; ++i) {
        int X;
        long long Y;
        cin >> X >> Y;
        long long nh = healthy, nu = upset;
        if (X == 0) {
            // Antidotal: healthy stays healthy; upset becomes healthy; may skip.
            nh = max(nh, healthy + Y);
            nh = max(nh, upset + Y);
            nu = max(nu, upset);
        } else {
            // Poisonous: healthy can eat and become upset; upset must skip.
            nu = max(nu, healthy + Y);
            nu = max(nu, upset);
            nh = max(nh, healthy);
        }
        healthy = nh;
        upset = nu;
    }
    cout << max(healthy, upset) << '\n';
    return 0;
}
