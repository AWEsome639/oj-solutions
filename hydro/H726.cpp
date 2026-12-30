#include <cstdio>
#include <cstring>
#include <algorithm>

struct Event {
    int type;   // 0 = add, 1 = query
    int x, y;
    long long a;
    int id;
    int sign;
};

static const int MAXE = 200005;
static Event ev[MAXE], tmp[MAXE];
static int wmax;
static long long bit[2000005];
static long long ans[10005];

inline void bitAdd(int i, long long v) {
    for (; i <= wmax; i += i & -i) bit[i] += v;
}
inline long long bitSum(int i) {
    long long s = 0;
    for (; i > 0; i -= i & -i) s += bit[i];
    return s;
}

static void cdq(int l, int r) {
    if (l >= r) return;
    int mid = (l + r) >> 1;
    cdq(l, mid);
    cdq(mid + 1, r);

    int j = l;
    for (int i = mid + 1; i <= r; i++) {
        if (ev[i].type == 0) continue;
        while (j <= mid && ev[j].x <= ev[i].x) {
            if (ev[j].type == 0) bitAdd(ev[j].y, ev[j].a);
            j++;
        }
        ans[ev[i].id] += ev[i].sign * bitSum(ev[i].y);
    }
    for (int k = l; k < j; k++)
        if (ev[k].type == 0) bitAdd(ev[k].y, -ev[k].a);

    int p1 = l, p2 = mid + 1, k = l;
    while (p1 <= mid && p2 <= r) {
        if (ev[p1].x <= ev[p2].x) tmp[k++] = ev[p1++];
        else tmp[k++] = ev[p2++];
    }
    while (p1 <= mid) tmp[k++] = ev[p1++];
    while (p2 <= r) tmp[k++] = ev[p2++];
    for (int t = l; t <= r; t++) ev[t] = tmp[t];
}

int main() {
    long long s;
    int w;
    if (scanf("%lld %d", &s, &w) != 2) return 0;
    wmax = w;

    int cnt = 0;
    int qn = 0;
    while (true) {
        int op;
        if (scanf("%d", &op) != 1) break;
        if (op == 3) break;
        if (op == 1) {
            int x, y;
            long long a;
            scanf("%d %d %lld", &x, &y, &a);
            ev[cnt].type = 0;
            ev[cnt].x = x;
            ev[cnt].y = y;
            ev[cnt].a = a;
            ev[cnt].id = -1;
            ev[cnt].sign = 0;
            cnt++;
        } else if (op == 2) {
            int x1, y1, x2, y2;
            scanf("%d %d %d %d", &x1, &y1, &x2, &y2);
            long long area = (long long)(x2 - x1 + 1) * (y2 - y1 + 1);
            ans[qn] = s * area;
            int xs[2] = {x2, x1 - 1};
            int ys[2] = {y2, y1 - 1};
            int sg[2] = {1, -1};
            for (int i = 0; i < 2; i++) {
                for (int j = 0; j < 2; j++) {
                    if (xs[i] < 1 || ys[j] < 1) continue;
                    ev[cnt].type = 1;
                    ev[cnt].x = xs[i];
                    ev[cnt].y = ys[j];
                    ev[cnt].a = 0;
                    ev[cnt].id = qn;
                    ev[cnt].sign = sg[i] * sg[j];
                    cnt++;
                }
            }
            qn++;
        }
    }

    if (cnt > 0) cdq(0, cnt - 1);
    for (int i = 0; i < qn; i++) printf("%lld\n", ans[i]);
    return 0;
}
