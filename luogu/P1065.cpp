// Luogu P1065 Job scheduling (NOIP 2006 senior group)
// m machines, n jobs, each job has m operations in fixed order.
// Process operations in the given order. An operation of job j must
// start after job j's previous operation ends, must fit in a fully
// free gap of that machine, and is placed in the earliest such gap.
#include <cstdio>
using namespace std;
int mach[25][25], tim[25][25];
int order[505];
int step[25], jobEnd[25], done[25];
int busy[25][10005];
int main() {
    int m, n;
    if (scanf("%d %d", &m, &n) != 2) return 0;
    int total = m * n;
    for (int i = 0; i < total; i++) {
        if (scanf("%d", &order[i]) != 1) return 0;
    }
    for (int j = 1; j <= n; j++)
        for (int k = 1; k <= m; k++) {
            if (scanf("%d", &mach[j][k]) != 1) return 0;
        }
    for (int j = 1; j <= n; j++)
        for (int k = 1; k <= m; k++) {
            if (scanf("%d", &tim[j][k]) != 1) return 0;
        }
    int ans = 0;
    for (int i = 0; i < total; i++) {
        int j = order[i];
        int k = ++step[j];
        int mc = mach[j][k];
        int dur = tim[j][k];
        int start = jobEnd[j];
        while (true) {
            bool ok = true;
            for (int t = start; t < start + dur; t++) {
                if (busy[mc][t]) {
                    ok = false;
                    break;
                }
            }
            if (ok) break;
            start++;
        }
        for (int t = start; t < start + dur; t++) busy[mc][t] = 1;
        jobEnd[j] = start + dur;
        if (jobEnd[j] > ans) ans = jobEnd[j];
    }
    printf("%d\n", ans);
    return 0;
}
