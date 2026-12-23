#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    if (!(cin >> n)) return 0;

    int q = 0, h = 0, t = 0; // q: 1/4 slices, h: 1/2 slices, t: 3/4 slices
    for (int i = 0; i < n; ++i) {
        string s;
        cin >> s;
        if (s == "3/4") ++t;
        else if (s == "1/2") ++h;
        else ++q;
    }

    // Each 3/4 slice needs its own pizza and leaves a 1/4 gap.
    int ans = t;

    // Fill those gaps with 1/4 slices.
    int fill = min(q, t);
    q -= fill;

    // Two halves share one pizza.
    ans += h / 2;
    if (h % 2 == 1) {
        ++ans;               // one pizza for the unpaired half
        int take = min(q, 2); // its free half holds up to two 1/4 slices
        q -= take;
    }

    // Remaining 1/4 slices: four per pizza.
    ans += (q + 3) / 4;

    // Plus one whole pizza for Abotrika.
    ++ans;

    cout << ans << "\n";
    return 0;
}
