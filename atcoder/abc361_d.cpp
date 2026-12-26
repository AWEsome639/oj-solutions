#include <bits/stdc++.h>
using namespace std;

int main() {
    int N;
    string S, T;
    cin >> N >> S >> T;
    int cntS[2] = {0, 0}, cntT[2] = {0, 0};
    for (char c : S) cntS[c == 'W']++;
    for (char c : T) cntT[c == 'W']++;
    if (cntS[0] != cntT[0] || cntS[1] != cntT[1]) {
        cout << -1 << endl;
        return 0;
    }
    // State: positions of the two empty cells (k, k+1) and the arrangement of stones.
    // We encode the arrangement as a string of length N+2 with two '.' for empties.
    // But N+2 <= 16, so we can use a bitmask for empty positions and a permutation.
    // However, the stones are indistinguishable by color only, so we need to track colors.
    // We use BFS over states: (empty_pos, arrangement_string).
    // But arrangement_string has length N+2, with two '.' and N stones (B/W).
    // The number of states is C(N+2,2) * 2^N <= C(16,2)*2^14 = 120 * 16384 = 1,966,080.
    // This is acceptable for BFS.
    string start = S + "..";
    string goal = T + "..";
    unordered_map<string, int> dist;
    queue<string> q;
    dist[start] = 0;
    q.push(start);
    while (!q.empty()) {
        string cur = q.front();
        q.pop();
        int d = dist[cur];
        if (cur == goal) {
            cout << d << endl;
            return 0;
        }
        // Find empty positions
        int k = -1;
        for (int i = 0; i < N+2; i++) {
            if (cur[i] == '.') {
                k = i;
                break;
            }
        }
        // The two empty cells are k and k+1 (since they are adjacent and both empty)
        // Actually, the problem says "the empty two cells" are k and k+1, so they are adjacent.
        // So we can assume the two empty cells are adjacent.
        // But in our state, we have two '.' which might not be adjacent? 
        // Wait, the operation moves two stones to the empty two cells, which are adjacent.
        // So the empty cells are always adjacent. So we can enforce that.
        // But in our BFS, we might generate states where the empty cells are not adjacent?
        // Let's check: the operation moves two stones from x,x+1 to k,k+1 (the empty cells).
        // So the empty cells become x,x+1 (which are adjacent). So the empty cells are always adjacent.
        // So we can assume the two '.' are adjacent.
        // So we can find the first '.' and the next must be '.'.
        // But in our state representation, we have two '.' which are adjacent.
        // So we can find the position of the first '.' and the second is at k+1.
        // Actually, we can just find the two '.' and they are adjacent.
        // So we can iterate over all x such that x and x+1 are stones.
        for (int x = 0; x < N+1; x++) {
            if (cur[x] != '.' && cur[x+1] != '.') {
                // Move stones from x,x+1 to k,k+1
                string nxt = cur;
                nxt[k] = cur[x];
                nxt[k+1] = cur[x+1];
                nxt[x] = '.';
                nxt[x+1] = '.';
                if (dist.find(nxt) == dist.end()) {
                    dist[nxt] = d + 1;
                    q.push(nxt);
                }
            }
        }
    }
    cout << -1 << endl;
    return 0;
}
