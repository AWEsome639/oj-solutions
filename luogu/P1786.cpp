// Luogu P1786 Ranking by guild contribution
// Keep BangZhu and FuBangZhu fixed. Sort the rest by contribution
// descending then by input order, and hand out positions by rank.
// Finally sort everyone by position, then level, then input order.
#include <cstdio>
#include <cstring>
#include <algorithm>
using namespace std;
struct P {
    char name[40];
    char pos[16];
    int gong;
    int lv;
    int idx;
};
P p[115];
int n;
const char *names[7] = {"BangZhu", "FuBangZhu", "HuFa", "ZhangLao",
                        "TangZhu", "JingYing", "BangZhong"};
int rankOf(const char *s) {
    for (int i = 0; i < 7; i++)
        if (strcmp(s, names[i]) == 0) return i;
    return 7;
}
int rest[115], cnt = 0;
bool byGong(int a, int b) {
    if (p[a].gong != p[b].gong) return p[a].gong > p[b].gong;
    return p[a].idx < p[b].idx;
}
int out[115], oc = 0;
bool byFinal(int a, int b) {
    int ra = rankOf(p[a].pos), rb = rankOf(p[b].pos);
    if (ra != rb) return ra < rb;
    if (p[a].lv != p[b].lv) return p[a].lv > p[b].lv;
    return p[a].idx < p[b].idx;
}
int main() {
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 0; i < n; i++) {
        if (scanf("%39s %15s %d %d", p[i].name, p[i].pos, &p[i].gong, &p[i].lv) != 4)
            return 0;
        p[i].idx = i;
        out[oc++] = i;
    }
    for (int i = 0; i < n; i++) {
        int r = rankOf(p[i].pos);
        if (r >= 2) rest[cnt++] = i;
    }
    sort(rest, rest + cnt, byGong);
    for (int i = 0; i < cnt; i++) {
        int r;
        if (i < 2) r = 2;
        else if (i < 6) r = 3;
        else if (i < 13) r = 4;
        else if (i < 38) r = 5;
        else r = 6;
        strcpy(p[rest[i]].pos, names[r]);
    }
    sort(out, out + oc, byFinal);
    for (int i = 0; i < oc; i++) {
        printf("%s %s %d\n", p[out[i]].name, p[out[i]].pos, p[out[i]].lv);
    }
    return 0;
}
