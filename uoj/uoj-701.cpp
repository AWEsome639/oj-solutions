// UOJ #701 关羽下象棋
// 卒(x1,y1) 每回合只能走 下/左/右 一格，且不能停在毒气格；车(x2,y2) 每回合沿其当前
// 所在行或列移动任意格（含不动），途经格（含起点）永久留毒；车与卒同格即吃子。
// 车先动、卒后动；卒只有在三个方向全部不可走时才可不动。求最优双方下的回合数。
// 结论：答案只可能是 1/2/3/4。
//   1 = 初始同行或同列。
//   2 = 车的某一步使得卒的所有可行应答都与车终点同行/同列。
//   3 = 车的某一步使得卒的所有应答局面都是 2 步可胜。
//   4 = 其余（构造：车先下到卒下方一行 x1+1，横扫该行造墙封住卒无法下移，
//       再上到卒所在行，最后沿该行吃掉；x1=100 时卒本就不能下移，故最多 2）。
#include <cstdio>
#include <cstdlib>
#include <cassert>
#include <cstring>
#include <vector>
#include <algorithm>
using namespace std;

static const int N = 100;

struct Seg { int h, a, b, c; };   // h=1: 第 a 行 [b,c] 列；h=0: 第 a 列 [b,c] 行

static inline bool inSeg(const Seg &s, int x, int y) {
    return s.h ? (x == s.a && y >= s.b && y <= s.c)
               : (y == s.a && x >= s.b && x <= s.c);
}
static inline bool blocked(const Seg *v, int n, int x, int y) {
    for (int i = 0; i < n; i++) if (inSeg(v[i], x, y)) return true;
    return false;
}
static inline bool aligned(int px, int py, int rx, int ry) {
    return px == rx || py == ry;
}
// 卒在 (px,py)、车落在 (rx,ry)、毒气 v[0..n) 时卒的可行应答；返回 0 表示卒被迫不动。
static int replies(int px, int py, int rx, int ry, const Seg *v, int n, int out[3][2]) {
    static const int DX[3] = {1, 0, 0}, DY[3] = {0, -1, 1};
    int m = 0;
    for (int d = 0; d < 3; d++) {
        int ax = px + DX[d], ay = py + DY[d];
        if (ax < 1 || ax > N || ay < 1 || ay > N) continue;
        if (ax == rx && ay == ry) continue;
        if (blocked(v, n, ax, ay)) continue;
        out[m][0] = ax; out[m][1] = ay; m++;
    }
    return m;
}
// 车自 (rx,ry)（毒气 v[0..n)）出发，能否在自方 2 步内必吃卒。
static bool win2(int px, int py, int rx, int ry, const Seg *v, int n) {
    Seg vv[8];
    for (int i = 0; i < n; i++) vv[i] = v[i];
    for (int dir = 0; dir < 2; dir++) {
        for (int t = 1; t <= N; t++) {
            int nx = dir ? t : rx, ny = dir ? ry : t;
            if (nx == px && ny == py) return true;               // 本步直接吃
            int m = n;
            if (!(nx == rx && ny == ry)) {                        // 不动则不新增毒气
                Seg s2;
                if (dir) { s2.h = 0; s2.a = ry; s2.b = min(rx, nx); s2.c = max(rx, nx); }
                else     { s2.h = 1; s2.a = rx; s2.b = min(ry, ny); s2.c = max(ry, ny); }
                vv[m++] = s2;
            }
            int rep[3][2];
            int nr = replies(px, py, nx, ny, vv, m, rep);
            bool ok = true;
            if (nr == 0) { if (!aligned(px, py, nx, ny)) ok = false; }
            else for (int j = 0; j < nr; j++)
                if (!aligned(rep[j][0], rep[j][1], nx, ny)) { ok = false; break; }
            if (ok) return true;
        }
    }
    return false;
}
// 车自 (rx,ry)（毒气 v[0..n)）出发，能否在自方 3 步内必吃卒。
static bool win3(int px, int py, int rx, int ry, const Seg *v, int n) {
    Seg vv[8];
    for (int i = 0; i < n; i++) vv[i] = v[i];
    for (int dir = 0; dir < 2; dir++) {
        for (int t = 1; t <= N; t++) {
            int nx = dir ? t : rx, ny = dir ? ry : t;
            if (nx == px && ny == py) return true;
            int m = n;
            if (!(nx == rx && ny == ry)) {
                Seg s2;
                if (dir) { s2.h = 0; s2.a = ry; s2.b = min(rx, nx); s2.c = max(rx, nx); }
                else     { s2.h = 1; s2.a = rx; s2.b = min(ry, ny); s2.c = max(ry, ny); }
                vv[m++] = s2;
            }
            int rep[3][2];
            int nr = replies(px, py, nx, ny, vv, m, rep);
            bool ok = true;
            if (nr == 0) { if (!win2(px, py, nx, ny, vv, m)) ok = false; }
            else for (int j = 0; j < nr; j++)
                if (!win2(rep[j][0], rep[j][1], nx, ny, vv, m)) { ok = false; break; }
            if (ok) return true;
        }
    }
    return false;
}
int main(void) {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int x1, y1, x2, y2;
        if (scanf("%d %d %d %d", &x1, &y1, &x2, &y2) != 4) abort();
        assert(1 <= x1 && x1 <= 100 && 1 <= y1 && y1 <= 100);
        assert(1 <= x2 && x2 <= 100 && 1 <= y2 && y2 <= 100);
        assert(!(x1 == x2 && y1 == y2));
        int ans;
        if (aligned(x1, y1, x2, y2))      ans = 1;
        else if (win2(x1, y1, x2, y2, NULL, 0)) ans = 2;
        else if (win3(x1, y1, x2, y2, NULL, 0)) ans = 3;
        else                               ans = 4;
        assert(1 <= ans && ans <= 4);
        printf("%d\n", ans);
    }
    return 0;
}
