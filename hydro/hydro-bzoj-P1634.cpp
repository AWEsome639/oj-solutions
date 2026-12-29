#include <bits/stdc++.h>
using namespace std;

struct Cow {
    long long T, D;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    vector<Cow> cows(N);
    for (int i = 0; i < N; ++i) {
        cin >> cows[i].T >> cows[i].D;
    }

    // Sort by T/D ascending, using cross multiplication to avoid floating point
    sort(cows.begin(), cows.end(), [](const Cow& a, const Cow& b) {
        return a.T * b.D < b.T * a.D;
    });

    long long ans = 0;
    long long elapsed = 0; // total time spent transporting previous cows

    for (const auto& c : cows) {
        ans += elapsed * c.D;
        elapsed += 2 * c.T;
    }

    cout << ans << '\n';
    return 0;
}
