// bzoj-P1646 [Usaco2007 Open] Catch That Cow
// On a number line, moves x-1, x+1, 2x in one minute; shortest time from N to K.
// BFS on positions; when N >= K the only useful move is step left, answer N-K.
#include <cstdio>
#include <vector>
#include <queue>
using namespace std;

int main() {
    int N, K;
    if (scanf("%d %d", &N, &K) != 2) return 0;

    if (N >= K) {
        printf("%d\n", N - K);
        return 0;
    }

    const int LIMIT = 200000;
    vector<int> dist(LIMIT + 1, -1);
    queue<int> q;
    dist[N] = 0;
    q.push(N);

    while (!q.empty()) {
        int x = q.front(); q.pop();
        if (x == K) break;
        int nxt[3] = {x - 1, x + 1, 2 * x};
        for (int t = 0; t < 3; ++t) {
            int y = nxt[t];
            if (y >= 0 && y <= LIMIT && dist[y] < 0) {
                dist[y] = dist[x] + 1;
                q.push(y);
            }
        }
    }

    printf("%d\n", dist[K]);
    return 0;
}
