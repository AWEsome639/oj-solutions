#include <cstdio>
#include <algorithm>

using namespace std;

/* Taking the shortest pieces is the best deal, and the answer is monotone
   in the number of pieces, so binary search k and test whether the k
   shortest pieces can be cut. The test is a DFS over the boards, longest
   piece first, skipping boards of equal remaining length. */
static int m, n;
static int board[64];
static int need[1005];
static long long needPre[1005];
static long long boardSum;

static bool dfs(int idx, long long restCap) {
    if (idx < 0) return true;
    if (restCap < needPre[idx + 1]) return false;
    int last = -1;
    for (int j = 0; j < m; ++j) {
        if (board[j] < need[idx]) continue;
        if (board[j] == last) continue;          /* equal leftovers are interchangeable */
        last = board[j];
        board[j] -= need[idx];
        if (dfs(idx - 1, restCap - need[idx])) return true;
        board[j] += need[idx];
    }
    return false;
}

int main() {
    scanf("%d", &m);
    for (int i = 0; i < m; ++i) { scanf("%d", &board[i]); boardSum += board[i]; }
    scanf("%d", &n);
    for (int i = 0; i < n; ++i) scanf("%d", &need[i]);
    sort(board, board + m);
    sort(need, need + n);
    needPre[0] = 0;
    for (int i = 0; i < n; ++i) needPre[i + 1] = needPre[i] + need[i];

    int lo = 0, hi = n, ans = 0;
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        if (mid == 0) { ans = 0; lo = 1; continue; }
        if (needPre[mid] > boardSum) { hi = mid - 1; continue; }
        int save[64];
        for (int i = 0; i < m; ++i) save[i] = board[i];
        bool ok = dfs(mid - 1, boardSum);
        for (int i = 0; i < m; ++i) board[i] = save[i];
        if (ok) { ans = mid; lo = mid + 1; }
        else hi = mid - 1;
    }
    printf("%d\n", ans);
    return 0;
}
