#include <cstdio>
int main() {
    int N;
    long long A, B, C;
    if (scanf("%d %lld %lld %lld", &N, &A, &B, &C) != 4) return 0;
    static char s[100005][4];
    for (int i = 0; i < N; i++) scanf("%s", s[i]);
    long long v[3];
    v[0] = A; v[1] = B; v[2] = C;
    static char out[100005];
    for (int i = 0; i < N; i++) {
        int p = s[i][0] - 'A', q = s[i][1] - 'A';
        int inc = -1;
        if (v[p] == 0 && v[q] == 0) { printf("No\n"); return 0; }
        else if (v[p] == 0) inc = p;
        else if (v[q] == 0) inc = q;
        else if (v[p] != v[q]) inc = (v[p] < v[q]) ? p : q;
        else {
            if (v[p] == 1 && i + 1 < N) {
                int np = s[i + 1][0] - 'A', nq = s[i + 1][1] - 'A';
                bool pIn = (np == p || nq == p), qIn = (np == q || nq == q);
                if (pIn && !qIn) inc = p;
                else if (qIn && !pIn) inc = q;
            }
            if (inc < 0) inc = p;
        }
        v[inc]++;
        v[p + q - inc]--;
        out[i] = (char)('A' + inc);
    }
    printf("Yes\n");
    for (int i = 0; i < N; i++) printf("%c\n", out[i]);
    return 0;
}
