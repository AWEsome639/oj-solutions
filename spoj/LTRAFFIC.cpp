#include <cstdio>
#include <cstdlib>
#include <vector>
#include <queue>
#include <cstring>
int main(){
    long long N, M, Q;
    if (scanf("%lld %lld %lld", &N, &M, &Q) != 3) return 0;
    int n = (int)N, m = (int)M;
    std::vector<char> g((size_t)n * m);
    char buf[1 << 16];
    for (int i = 0; i < n; i++){
        // read one line: skip whitespace, then read up to m non-space chars
        int c = getchar();
        while (c == '\n' || c == '\r' || c == ' ') c = getchar();
        int got = 0;
        while (got < m){
            if (c == '\n' || c == '\r' || c == EOF) {
                // line shorter than m: fill rest with '1'? shouldn't happen
                while (got < m) g[(size_t)i*m + (got++)] = '1';
                break;
            }
            if (c == ' ') break;
            g[(size_t)i*m + got] = (char)c;
            got++;
            c = getchar();
        }
        while (got < m) { g[(size_t)i*m + got] = '1'; got++; }
        while (c != '\n' && c != EOF) c = getchar();
    }
    long long s1, s2;
    scanf("%lld %lld", &s1, &s2);
    (void)buf;
    std::vector<int> dist((size_t)n * m, -1);
    int sr = (int)(s1 - 1), sc = (int)(s2 - 1);
    std::queue<int> q;
    if (sr >= 0 && sr < n && sc >= 0 && sc < m && g[(size_t)sr*m + sc] != '*') {
        dist[(size_t)sr*m + sc] = 0;
        q.push(sr * m + sc);
    }
    const int dr[4] = {-1, 1, 0, 0}, dc[4] = {0, 0, -1, 1};
    while (!q.empty()){
        int cur = q.front(); q.pop();
        int r = cur / m, c = cur % m;
        for (int k = 0; k < 4; k++){
            int nr = r + dr[k], nc = c + dc[k];
            if (nr < 0 || nr >= n || nc < 0 || nc >= m) continue;
            if (g[(size_t)nr*m + nc] == '*') continue;
            if (dist[(size_t)nr*m + nc] != -1) continue;
            dist[(size_t)nr*m + nc] = dist[(size_t)cur] + 1;
            q.push(nr * m + nc);
        }
    }
    long long best = -1;
    for (long long i = 0; i < Q; i++){
        long long d1, d2;
        if (scanf("%lld %lld", &d1, &d2) != 2) break;
        int r = (int)(d1 - 1), c = (int)(d2 - 1);
        if (r < 0 || r >= n || c < 0 || c >= m) continue;
        int dd = dist[(size_t)r*m + c];
        if (dd < 0) continue;
        if (best < 0 || dd < best) best = dd;
    }
    printf("%lld\n", best);
    return 0;
}
