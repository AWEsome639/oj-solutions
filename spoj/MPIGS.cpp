#include <bits/stdc++.h>
using namespace std;

// Edge structure for Dinic's algorithm
struct Edge {
    int to, rev;
    int cap;
};

class Dinic {
public:
    int N;
    vector<vector<Edge>> G;
    vector<int> level, iter;

    Dinic(int N): N(N), G(N), level(N), iter(N) {}

    // Add edge u->v with capacity c
    void add_edge(int from, int to, int cap) {
        G[from].push_back({to, (int)G[to].size(), cap});
        G[to].push_back({from, (int)G[from].size()-1, 0});
    }

    // BFS to build level graph
    void bfs(int s) {
        fill(level.begin(), level.end(), -1);
        queue<int> que;
        level[s]=0;
        que.push(s);
        while(!que.empty()) {
            int v=que.front(); que.pop();
            for(const Edge& e:G[v]) {
                if(e.cap>0 && level[e.to]<0) {
                    level[e.to]=level[v]+1;
                    que.push(e.to);
                }
            }
        }
    }

    // DFS to find augmenting paths
    int dfs(int v, int t, int upTo) {
        if(v==t) return upTo;
        for(int &i=iter[v]; i<(int)G[v].size(); ++i) {
            Edge &e=G[v][i];
            if(e.cap>0 && level[v]<level[e.to]) {
                int d=dfs(e.to, t, min(upTo, e.cap));
                if(d>0) {
                    e.cap-=d;
                    G[e.to][e.rev].cap+=d;
                    return d;
                }
            }
        }
        return 0;
    }

    // Main function to compute max flow
    int max_flow(int s, int t) {
        int flow=0;
        while(1) {
            bfs(s);
            if(level[t]<0) break;
            fill(iter.begin(), iter.end(), 0);
            int f;
            while((f=dfs(s, t, INT_MAX))>0) {
                flow+=f;
            }
        }
        return flow;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int M, N;
    cin >> M >> N;
    vector<int> p(M+1);
    for(int i=1;i<=M;++i) cin >> p[i];

    // S=0, customers 1..N, T=N+1
    int S=0, T=N+1;
    Dinic dinic(N+2);

    vector<int> prev(M+1, 0); // prev[h]: last customer who had key to h

    for(int i=1;i<=N;++i) {
        int A;
        cin >> A;
        vector<int> keys(A);
        for(int j=0;j<A;++j) cin >> keys[j];
        int B;
        cin >> B;

        // Edge from customer i to T with capacity B
        dinic.add_edge(i, T, B);

        for(int k:keys) {
            if(prev[k]==0) {
                // First customer with key to k: S->i with capacity p[k]
                if(p[k]>0)
                    dinic.add_edge(S, i, p[k]);
            } else {
                // Previous customer prev[k] to i with INF capacity
                dinic.add_edge(prev[k], i, 1000000000);
            }
            prev[k]=i;
        }
    }

    int ans = dinic.max_flow(S, T);
    cout << ans << '\n';
    return 0;
}
