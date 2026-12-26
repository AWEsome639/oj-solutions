#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// ABC379 C: stones only move right. Every cell must end with one stone.
// Necessary: total stones == N. Process the M occupied cells in increasing
// position order, jumping over empty gaps. Let surplus be (#stones seen) - pos
// after handling the current cell; feasibility requires surplus >= 0 at every
// cell. In a gap of g empty cells, surplus decreases by 1 per cell and costs
// (surplus-1)+(surplus-2)+...+(surplus-g) operations; at an occupied cell x
// with a stones, surplus becomes surplus + a - 1 and adds that value (the
// number of stones that must pass from x to the right). Total time O(M log M).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll N;
    int M;
    if (!(cin >> N >> M)) return 0;
    vector<ll> X(M), A(M);
    for (int i = 0; i < M; ++i) cin >> X[i];
    for (int i = 0; i < M; ++i) cin >> A[i];
    vector<pair<ll, ll> > cells(M);
    ll total = 0;
    for (int i = 0; i < M; ++i) {
        cells[i] = make_pair(X[i], A[i]);
        total += A[i];
    }
    if (total != N) {
        cout << -1 << '\n';
        return 0;
    }
    sort(cells.begin(), cells.end());
    ll pos = 0;
    ll surplus = 0;
    ll ans = 0;
    for (int i = 0; i < M; ++i) {
        ll x = cells[i].first, a = cells[i].second;
        ll gap = x - pos - 1; // empty cells strictly between pos and x
        if (surplus - gap < 0) {
            cout << -1 << '\n';
            return 0;
        }
        // cost over the gap: sum_{t=1..gap} (surplus - t)
        ans += gap * surplus - gap * (gap + 1) / 2;
        surplus -= gap;
        surplus += a - 1;
        ans += surplus;
        pos = x;
    }
    ll gap = N - pos; // trailing cells after the last occupied cell
    if (surplus - gap < 0) {
        cout << -1 << '\n';
        return 0;
    }
    ans += gap * surplus - gap * (gap + 1) / 2;
    surplus -= gap;
    if (surplus != 0) {
        cout << -1 << '\n';
        return 0;
    }
    cout << ans << '\n';
    return 0;
}
