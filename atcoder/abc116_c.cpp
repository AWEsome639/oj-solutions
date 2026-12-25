#include <bits/stdc++.h>
using namespace std;

// abc116_c Various Sushi? No: "Watering" / flower bed range increments.
// Initially all heights 0.  One operation chooses [l,r] and adds 1 to every
// flower in it.  Need the minimum number of operations to reach h[1..N].
// The gpt-4.1 draft used a divide-and-conquer with an incorrect cap
// min(res, r-l+1) (e.g. N=1, h=[100] wrongly returned 1 instead of 100).
// Standard solution: think of the height profile as columns; each operation
// paints a horizontal segment at one height level.  Number of new horizontal
// segments started at position i equals max(0, h[i]-h[i-1]) (with h[0]=0);
// these segments can be extended as far right as heights allow, so the total
// minimum number of operations is h[1] + sum_{i=2..N} max(0, h[i]-h[i-1]).
// Equivalently, sweep the skyline and count every upward step from the left.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int N;
    if (!(cin >> N)) return 0;
    vector<int> h(N + 1, 0);
    for (int i = 1; i <= N; ++i) cin >> h[i];
    long long ans = 0;
    for (int i = 1; i <= N; ++i) {
        if (h[i] > h[i - 1]) ans += h[i] - h[i - 1];
    }
    cout << ans << "\n";
    return 0;
}
