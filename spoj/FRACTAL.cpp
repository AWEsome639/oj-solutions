// SPOJ FRACTAL - Hilbert Curve
// Water area in a Hilbert-curve burrow tilted by alpha degrees.
// C++14, precompute curve[1..12] once, BFS flood-fill per test.
#include <bits/stdc++.h>
using namespace std;

static vector<char> curve[13];
static int W[13]; // W[i] = 1<<i (grid side for order i)

static void precompute() {
    W[1] = 2;
    curve[1].assign(4, 0);
    curve[1][0] = 1; // cell (0,0)
    for (int i = 2; i <= 12; i++) {
        int stride = 1 << i;
        int w = stride - 1;          // max index
        int hw = (stride >> 1) - 1;  // half max index
        int lstride = stride >> 1;
        curve[i].assign((size_t)stride * stride, 0);
        char* c = curve[i].data();
        const char* last = curve[i - 1].data();
        // connecting segments
        for (int j = 0; j <= w - 1; j++) c[(size_t)hw * stride + j] = 1;
        for (int j = 0; j <= hw - 1; j++) c[(size_t)j * stride + hw] = 1;
        // four quadrants
        for (int j = 0; j <= hw - 1; j++) {
            for (int k = 0; k <= hw - 1; k++) {
                c[(size_t)j * stride + k]                 = !last[(size_t)k * lstride + (hw - 1 - j)];
                c[(size_t)j * stride + (k + hw + 1)]      = !last[(size_t)(hw - 1 - k) * lstride + j];
                c[(size_t)(j + hw + 1) * stride + k]      = last[(size_t)j * lstride + k];
                c[(size_t)(j + hw + 1) * stride + (k + hw + 1)] = last[(size_t)j * lstride + k];
            }
        }
        W[i] = stride;
    }
}

struct Node {
    double h;
    int r, c;
    unsigned char pd;
};

static double solve(int n, int alpha) {
    const double PI = acos(-1.0);
    double a = alpha * PI / 180.0;
    double sn = sin(a), cs = cos(a);
    double mn = min(sn, cs), mx = max(sn, cs);
    double full = sn + cs;
    // tan / cot with guard against alpha == 0 (sn == 0)
    double tn = (cs > 0) ? sn / cs : 0.0;
    double ct = (sn > 0) ? cs / sn : 0.0;
    double halfMin = 0.5 * min(tn, ct);
    double inv2sncs = (sn > 0 && cs > 0) ? 1.0 / (2.0 * sn * cs) : 0.0;

    int stride = W[n];
    const char* g = curve[n].data();
    double area = 0.0;

    static const int dr[4] = {1, 0, -1, 0};
    static const int dc[4] = {0, 1, 0, -1};

    queue<Node> q;
    for (int c = 0; c < stride; c++) {
        if (g[c]) q.push(Node{cs, 0, c, 2});
    }
    while (!q.empty()) {
        Node u = q.front(); q.pop();
        double h = u.h;
        // water area in this tilted unit cell
        if (h <= mn) {
            area += h * h * inv2sncs;
        } else if (h <= mx) {
            area += halfMin + (h - mn) / mx;
        } else {
            double h2 = full - h;
            area += 1.0 - h2 * h2 * inv2sncs;
        }
        for (int i = 0; i < 4; i++) {
            if (i == u.pd) continue;
            int r2 = u.r + dr[i], c2 = u.c + dc[i];
            if (r2 < 0 || r2 >= stride || c2 < 0 || c2 >= stride) continue;
            if (!g[(size_t)r2 * stride + c2]) continue;
            double h2;
            if (i == 0) {            // down
                h2 = min(h + cs, full);
            } else if (i == 1) {     // right
                if (h <= sn) continue;
                h2 = h - sn;
            } else if (i == 2) {     // up
                if (h <= cs) continue;
                h2 = h - cs;
            } else {                 // left
                h2 = min(h + sn, full);
            }
            q.push(Node{h2, r2, c2, (unsigned char)((i + 2) % 4)});
        }
    }
    return area;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    precompute();
    int n, alpha;
    cout.setf(ios::fixed);
    cout << setprecision(12);
    while (cin >> n >> alpha) {
        cout << solve(n, alpha) << "\n";
    }
    return 0;
}
