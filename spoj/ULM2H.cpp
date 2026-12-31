#include <cstdio>
#include <vector>
#include <queue>
#include <cstring>
static int n;
static int P[128], Q[128];
static inline bool safe(int pos, long long t){
    if (pos <= 0 || pos > n) return true;      // outside rooms
    int p = P[pos-1];
    if (p == 0) return true;
    int per = 2 * p;
    long long r = ((t - Q[pos-1]) % per + per) % per;
    return r >= p;                              // off during the second t
}
int solve(){
    if (n == 0) return -1;
    const int END = n + 1;
    const int TMAX = 100 * n + 300;
    std::vector<char> vis((size_t)(END+1) * (TMAX+2), 0);
    std::queue<std::pair<int,int> > q;   // (pos, time)
    vis[0] = 1; q.push(std::make_pair(0, 0));
    while (!q.empty()){
        int pos = q.front().first, t = q.front().second; q.pop();
        if (pos == END) return t;
        int np;
        for (int d = -1; d <= 1; d++){
            np = pos + d;
            if (np < 0 || np > END) continue;
            int nt = t + 1;
            if (nt > TMAX) continue;
            if (!safe(np, nt)) continue;
            size_t idx = (size_t)np * (TMAX+2) + (size_t)nt;
            if (vis[idx]) continue;
            vis[idx] = 1;
            q.push(std::make_pair(np, nt));
        }
    }
    return 0;
}
int main(){
    while (scanf("%d", &n) == 1 && n != 0){
        for (int i = 0; i < n; i++) scanf("%d", &P[i]);
        for (int i = 0; i < n; i++) scanf("%d", &Q[i]);
        printf("%d\n", solve());
    }
    return 0;
}
