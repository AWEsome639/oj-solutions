#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int to;
    int cost;
};

int main() {
    int n, m, k;
    if (scanf("%d %d %d", &n, &m, &k) != 3) return 0;

    int s, t;
    scanf("%d %d", &s, &t);

    vector<vector<Edge>> graph(n);
    for (int i = 0; i < m; ++i) {
        int a, b, c;
        scanf("%d %d %d", &a, &b, &c);
        graph[a].push_back({b, c});
        graph[b].push_back({a, c});
    }

    const long long INF = (long long)4e18;
    int layers = k + 1;

    // dist[v * layers + used] = minimum cost to reach v using used free flights
    vector<long long> dist((long long)n * layers, INF);
    dist[(long long)s * layers] = 0;

    typedef pair<long long, long long> State;
    priority_queue<State, vector<State>, greater<State>> pq;
    pq.push({0, (long long)s * layers});

    while (!pq.empty()) {
        long long currentDist = pq.top().first;
        long long id = pq.top().second;
        pq.pop();

        if (currentDist != dist[id]) continue;

        int v = (int)(id / layers);
        int used = (int)(id % layers);

        for (const Edge &e : graph[v]) {
            // Pay for this flight.
            long long nextId = (long long)e.to * layers + used;
            long long nextDist = currentDist + e.cost;
            if (nextDist < dist[nextId]) {
                dist[nextId] = nextDist;
                pq.push({nextDist, nextId});
            }

            // Use one free flight.
            if (used < k) {
                nextId = (long long)e.to * layers + (used + 1);
                if (currentDist < dist[nextId]) {
                    dist[nextId] = currentDist;
                    pq.push({currentDist, nextId});
                }
            }
        }
    }

    long long answer = INF;
    for (int used = 0; used <= k; ++used) {
        answer = min(answer, dist[(long long)t * layers + used]);
    }

    printf("%lld\n", answer);
    return 0;
}
