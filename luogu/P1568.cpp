// P1568 赛跑：两人分段匀速、总时间相同，统计「领先顺序变化」次数
// 统计口径：只看非零符号的变化（SH 领先 → 打平 → KC 领先 算一次）
#include <cstdio>
static int spd[1000005], spd2[1000005];
int main() {
    int N, M;
    if (scanf("%d %d", &N, &M) != 2) return 0;
    int pos = 0;
    for (int i = 0; i < N; ++i) {
        int v, t; scanf("%d %d", &v, &t);
        for (int k = 0; k < t && pos + k < 1000000; ++k) spd[pos + k] = v;
        pos += t;
    }
    int T1 = pos;
    pos = 0;
    for (int i = 0; i < M; ++i) {
        int v, t; scanf("%d %d", &v, &t);
        for (int k = 0; k < t && pos + k < 1000000; ++k) spd2[pos + k] = v;
        pos += t;
    }
    int T = T1 < pos ? T1 : pos;
    long long d1 = 0, d2 = 0;
    int last = 0, cnt = 0;
    for (int i = 0; i < T; ++i) {
        d1 += spd[i]; d2 += spd2[i];
        int s = (d1 > d2) ? 1 : ((d1 < d2) ? -1 : 0);
        if (s != 0) {
            if (last != 0 && s != last) ++cnt;
            last = s;
        }
    }
    printf("%d\n", cnt);
    return 0;
}
