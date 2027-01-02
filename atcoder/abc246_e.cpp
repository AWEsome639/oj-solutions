#include <bits/stdc++.h>
using namespace std;

int main(){
    int N, ax, ay, bx, by;
    if(scanf("%d %d %d %d %d", &N, &ax, &ay, &bx, &by) != 5) return 0;
    vector<string> S(N + 1);
    char buf[1600];
    for(int i = 1; i <= N; ++i){ scanf("%s", buf); S[i] = string(" ") + buf; }
    if(ax == bx && ay == by){ printf("0\n"); return 0; }
    const int INF = 1e9;
    int W = N + 1;
    vector<int> dist((size_t)W * W * 4, INF);
    auto id = [&](int i, int j, int d)->size_t{ return ((size_t)i * W + j) * 4 + d; };
    const int di[4] = {1, 1, -1, -1}, dj[4] = {1, -1, 1, -1};
    deque<int> dq;
    for(int d = 0; d < 4; ++d){ dist[id(ax, ay, d)] = 1; dq.push_back(id(ax, ay, d)); }
    int ans = INF;
    while(!dq.empty()){
        size_t s = dq.front(); dq.pop_front();
        int d = s % 4;
        size_t c = s / 4;
        int j = c % W, i = c / W;
        int cur = dist[s];
        if(cur >= ans) continue;
        int ni = i + di[d], nj = j + dj[d];
        if(ni >= 1 && ni <= N && nj >= 1 && nj <= N && S[ni][nj] == '.'){
            size_t t = id(ni, nj, d);
            if(cur < dist[t]){ dist[t] = cur; dq.push_front(t); }
        }
        for(int e = 0; e < 4; ++e){
            if(e == d) continue;
            size_t t = id(i, j, e);
            if(cur + 1 < dist[t]){ dist[t] = cur + 1; dq.push_back(t); }
        }
        if(i == bx && j == by && cur < ans) ans = cur;
    }
    printf("%d\n", ans >= INF ? -1 : ans);
    return 0;
}
