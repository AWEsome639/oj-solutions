#include <bits/stdc++.h>
using namespace std;

int main() {
    const int LIM = 10000;

    /* Sieve: mark all primes below 10000 */
    static bool isPrime[LIM];
    for (int i = 0; i < LIM; i++) isPrime[i] = true;
    isPrime[0] = isPrime[1] = false;
    for (int i = 2; i * i < LIM; i++)
        if (isPrime[i])
            for (int j = i * i; j < LIM; j += i) isPrime[j] = false;

    int T;
    if (scanf("%d", &T) != 1) return 0;

    static int dist[LIM];
    int p10[4] = {1, 10, 100, 1000};

    while (T--) {
        int a, b;
        scanf("%d %d", &a, &b);

        /* BFS over four-digit primes, one digit changed per step */
        fill(dist, dist + LIM, -1);
        queue<int> q;
        dist[a] = 0;
        q.push(a);

        while (!q.empty()) {
            int cur = q.front();
            q.pop();
            if (cur == b) break;

            for (int pos = 0; pos < 4; pos++) {
                int p = p10[pos];
                int digit = (cur / p) % 10;
                for (int d = 0; d <= 9; d++) {
                    if (d == digit) continue;
                    if (pos == 3 && d == 0) continue; /* leading digit stays nonzero */
                    int nxt = cur + (d - digit) * p;
                    if (isPrime[nxt] && dist[nxt] == -1) {
                        dist[nxt] = dist[cur] + 1;
                        q.push(nxt);
                    }
                }
            }
        }

        if (dist[b] == -1) printf("Impossible\n");
        else printf("%d\n", dist[b]);
    }

    return 0;
}
