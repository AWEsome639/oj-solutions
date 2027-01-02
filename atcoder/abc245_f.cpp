#include <bits/stdc++.h>
using namespace std;

int main(){
    int N, M;
    if(scanf("%d %d", &N, &M) != 2) return 0;
    vector<int> outdeg(N + 1, 0), head(N + 1, -1), nxt(M), to(M);
    for(int i = 0; i < M; ++i){
        int u, v;
        scanf("%d %d", &u, &v);
        to[i] = u;          /* reversed graph: edge v -> u */
        nxt[i] = head[v];
        head[v] = i;
        outdeg[u]++;
    }
    vector<int> q; q.reserve(N);
    for(int v = 1; v <= N; ++v) if(outdeg[v] == 0) q.push_back(v);
    size_t qi = 0;
    int removed = 0;
    while(qi < q.size()){
        int v = q[qi++];
        ++removed;
        for(int e = head[v]; e != -1; e = nxt[e]){
            int u = to[e];
            if(--outdeg[u] == 0) q.push_back(u);
        }
    }
    printf("%d\n", N - removed);
    return 0;
}
