#include <bits/stdc++.h>
using namespace std;
int P, Q, R;
vector<vector<vector<char>>> ok; // ok[x][y][z]
long long solveOrient(int U, int V, const vector<vector<int>> &H) {
    long long best = 0;
    int lim = min(U, V);
    vector<vector<int>> rowWin(U, vector<int>(V));
    for (int a = 1; a <= lim; a++) {
        for (int u = 0; u < U; u++) {
            deque<int> dq;
            for (int v = 0; v < V; v++) {
                while (!dq.empty() && H[u][dq.back()] >= H[u][v]) dq.pop_back();
                dq.push_back(v);
                while (dq.front() <= v - a) dq.pop_front();
                if (v >= a - 1) rowWin[u][v - a + 1] = H[u][dq.front()];
            }
        }
        int cols = V - a + 1;
        for (int v = 0; v < cols; v++) {
            deque<int> dq;
            for (int u = 0; u < U; u++) {
                while (!dq.empty() && rowWin[dq.back()][v] >= rowWin[u][v]) dq.pop_back();
                dq.push_back(u);
                while (dq.front() <= u - a) dq.pop_front();
                if (u >= a - 1) {
                    int val = rowWin[dq.front()][v];
                    long long b = val;
                    best = max(best, 4LL * a * b);
                }
            }
        }
    }
    return best;
}
int main() {
    scanf("%d %d %d", &P, &Q, &R);
    ok.assign(P, vector<vector<char>>(Q, vector<char>(R, 0)));
    for (int y = 0; y < Q; y++) {
        for (int x = 0; x < P; x++) {
            char s[155];
            scanf("%s", s);
            for (int z = 0; z < R; z++) ok[x][y][z] = (s[z] == 'N');
        }
    }
    long long ans = 0;
    // height along z, base x-y
    {
        vector<vector<int>> H(P, vector<int>(Q, 0));
        for (int x = 0; x < P; x++)
            for (int y = 0; y < Q; y++) {
                int c = 0;
                for (int z = 0; z < R; z++) {
                    c = ok[x][y][z] ? c + 1 : 0;
                    H[x][y] = max(H[x][y], c);
                }
            }
        ans = max(ans, solveOrient(P, Q, H));
    }
    // height along x, base y-z
    {
        vector<vector<int>> H(Q, vector<int>(R, 0));
        for (int y = 0; y < Q; y++)
            for (int z = 0; z < R; z++) {
                int c = 0;
                for (int x = 0; x < P; x++) {
                    c = ok[x][y][z] ? c + 1 : 0;
                    H[y][z] = max(H[y][z], c);
                }
            }
        ans = max(ans, solveOrient(Q, R, H));
    }
    // height along y, base x-z
    {
        vector<vector<int>> H(P, vector<int>(R, 0));
        for (int x = 0; x < P; x++)
            for (int z = 0; z < R; z++) {
                int c = 0;
                for (int y = 0; y < Q; y++) {
                    c = ok[x][y][z] ? c + 1 : 0;
                    H[x][z] = max(H[x][z], c);
                }
            }
        ans = max(ans, solveOrient(P, R, H));
    }
    printf("%lld\n", ans);
    return 0;
}
// Time: O(dim^3), Memory: O(dim^3)
