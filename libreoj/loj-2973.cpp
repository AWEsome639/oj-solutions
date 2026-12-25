#include <bits/stdc++.h>
using namespace std;
int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    vector<int> px(N), py(N);
    for (int i = 0; i < N; i++) scanf("%d %d", &px[i], &py[i]);
    vector<int> xs(px), ys(py);
    sort(xs.begin(), xs.end()); xs.erase(unique(xs.begin(), xs.end()), xs.end());
    sort(ys.begin(), ys.end()); ys.erase(unique(ys.begin(), ys.end()), ys.end());
    int Ux = (int)xs.size(), Uy = (int)ys.size();
    vector<int> ord(N);
    for (int i = 0; i < N; i++) ord[i] = i;
    // y -> sorted x values
    sort(ord.begin(), ord.end(), [&](int a, int b) {
        if (py[a] != py[b]) return py[a] < py[b];
        return px[a] < px[b];
    });
    vector<int> flatY(N), startY(Uy + 1);
    for (int k = 0; k < N; k++) flatY[k] = px[ord[k]];
    {
        int ptr = 0;
        for (int u = 0; u < Uy; u++) {
            while (ptr < N && py[ord[ptr]] < ys[u]) ptr++;
            startY[u] = ptr;
        }
        startY[Uy] = N;
    }
    // x -> sorted y values
    sort(ord.begin(), ord.end(), [&](int a, int b) {
        if (px[a] != px[b]) return px[a] < px[b];
        return py[a] < py[b];
    });
    vector<int> flatX(N), startX(Ux + 1);
    for (int k = 0; k < N; k++) flatX[k] = py[ord[k]];
    {
        int ptr = 0;
        for (int u = 0; u < Ux; u++) {
            while (ptr < N && px[ord[ptr]] < xs[u]) ptr++;
            startX[u] = ptr;
        }
        startX[Ux] = N;
    }
    vector<int>().swap(ord);
    auto countY = [&](int y, int x1, int x2) -> int {
        int u = (int)(lower_bound(ys.begin(), ys.end(), y) - ys.begin());
        if (u >= Uy || ys[u] != y) return 0;
        int l = startY[u], r = startY[u + 1];
        return (int)(upper_bound(flatY.begin() + l, flatY.begin() + r, x2) -
                     lower_bound(flatY.begin() + l, flatY.begin() + r, x1));
    };
    auto countX = [&](int x, int y1, int y2) -> int {
        int u = (int)(lower_bound(xs.begin(), xs.end(), x) - xs.begin());
        if (u >= Ux || xs[u] != x) return 0;
        int l = startX[u], r = startX[u + 1];
        return (int)(lower_bound(flatX.begin() + l, flatX.begin() + r, y2) -
                     upper_bound(flatX.begin() + l, flatX.begin() + r, y1));
    };
    int P;
    if (scanf("%d", &P) != 1) return 0;
    while (P--) {
        int x1, y1, x2, y2;
        scanf("%d %d %d %d", &x1, &y1, &x2, &y2);
        int ans = countY(y1, x1, x2) + countY(y2, x1, x2)
                + countX(x1, y1, y2) + countX(x2, y1, y2);
        printf("%d\n", ans);
    }
    return 0;
}
