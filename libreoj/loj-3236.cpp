#include <bits/stdc++.h>
using namespace std;
static const int N = 1005;
int n, m, k, op;
bool v[N][N];
struct Edge { int x1, y1, x2, y2; };
vector<Edge> edges;
static bool flip;
inline void addEdge(int x1, int y1, int x2, int y2) {
    if (flip) { swap(x1, y1); swap(x2, y2); }
    edges.push_back({x1, y1, x2, y2});
}
// fast output
static char obuf[1 << 20]; static int opos;
inline void wc(char c) { obuf[opos++] = c; if (opos == (1 << 20)) { fwrite(obuf, 1, opos, stdout); opos = 0; } }
inline void wi(int x) { char s[12]; int t = 0; if (!x) s[t++] = '0'; while (x > 0) { s[t++] = char('0' + x % 10); x /= 10; } while (t) wc(s[--t]); }
void task1() {
    if (k < n + m - 2 || k >= n * m) { puts("NIE"); return; }
    puts("TAK");
    int cen = (n + 1) / 2;
    for (int i = 1; i < m; i++) addEdge(cen, i, cen, i + 1);
    for (int i = 1; i < cen; i++) { addEdge(i, 1, i + 1, 1); v[i][1] = 1; }
    for (int i = cen + 1; i <= n; i++) { addEdge(i, m, i - 1, m); v[i][m] = 1; }
    int x = 1, y = 1, tp = 0; k -= n + m - 2;
    int w = min(k, (cen - 1) * (m - 1));
    for (int i = 1; i <= w; i++) {
        k--;
        if (tp == 0 && y == m) { addEdge(x, y, x + 1, y); tp = 1; x++; }
        else if (tp == 1 && y == 2) { addEdge(x, y, x + 1, y); tp = 0; x++; }
        else if (tp == 0) { addEdge(x, y, x, y + 1); y++; }
        else { addEdge(x, y, x, y - 1); y--; }
        v[x][y] = 1;
    }
    for (int i = 1; i <= m; i++) v[cen][i] = 1;
    x = n; y = m; tp = 0; w = min(k, (cen - 1) * (m - 1));
    for (int i = 1; i <= w; i++) {
        k--;
        if (tp == 0 && y == 1) { addEdge(x, y, x - 1, y); tp = 1; x--; }
        else if (tp == 1 && y == m - 1) { addEdge(x, y, x - 1, y); tp = 0; x--; }
        else if (tp == 0) { addEdge(x, y, x, y - 1); y--; }
        else { addEdge(x, y, x, y + 1); y++; }
        v[x][y] = 1;
    }
    for (int i = 1; i <= n; i++) for (int j = 1; j <= m; j++) if (!v[i][j]) {
        if (i > cen) addEdge(i, j, i - 1, j);
        else addEdge(i, j, i + 1, j);
    }
}
void task2() {
    if (n == 2 && m == 2) {
        if (k != 3) { puts("NIE"); return; }
        printf("TAK\n1 1 1 2\n1 1 2 1\n2 2 1 2\n");
        return;
    }
    if (n < m) { swap(n, m); flip = !flip; }
    if (k < n + m - 1 || k >= n * m) { puts("NIE"); return; }
    puts("TAK");
    int cen = n / 2;
    for (int i = 1; i <= m; i++) v[cen][i] = 1;
    for (int i = 1; i < m; i++) addEdge(cen, i, cen, i + 1);
    for (int i = 1; i < cen; i++) { addEdge(i, 1, i + 1, 1); v[i][1] = 1; }
    for (int i = cen + 1; i <= n; i++) { addEdge(i, m, i - 1, m); v[i][m] = 1; }
    v[1][2] = 1; addEdge(1, 1, 1, 2);
    int x = 1, y = 2, tp = 0; k -= n + m - 1;
    int w = min(k, (cen - 1) * (m - 1) - 1);
    for (int i = 1; i <= w; i++) {
        k--;
        if (tp == 0 && y == m) { addEdge(x, y, x + 1, y); tp = 1; x++; }
        else if (tp == 1 && y == 2) { addEdge(x, y, x + 1, y); tp = 0; x++; }
        else if (tp == 0) { addEdge(x, y, x, y + 1); y++; }
        else { addEdge(x, y, x, y - 1); y--; }
        v[x][y] = 1;
    }
    x = n; y = m; tp = 0; w = min(k, cen * (m - 1));
    for (int i = 1; i <= w; i++) {
        k--;
        if (tp == 0 && y == 1) { addEdge(x, y, x - 1, y); tp = 1; x--; }
        else if (tp == 1 && y == m - 1) { addEdge(x, y, x - 1, y); tp = 0; x--; }
        else if (tp == 0) { addEdge(x, y, x, y - 1); y--; }
        else { addEdge(x, y, x, y + 1); y++; }
        v[x][y] = 1;
    }
    for (int i = 1; i <= n; i++) for (int j = 1; j <= m; j++) if (!v[i][j]) {
        if (i > cen) addEdge(i, j, i - 1, j);
        else addEdge(i, j, i + 1, j);
    }
}
int main() {
    if (scanf("%d %d %d", &n, &m, &k) != 3) return 0;
    flip = false;
    if (m & 1) { swap(n, m); flip = true; }
    edges.reserve((size_t)n * m);
    if (n & 1) task1(); else task2();
    for (auto &e : edges) {
        wi(e.x1); wc(' '); wi(e.y1); wc(' '); wi(e.x2); wc(' '); wi(e.y2); wc('\n');
    }
    if (opos) fwrite(obuf, 1, opos, stdout);
    return 0;
}
