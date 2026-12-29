#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static int n, m, B, nb;
static vector<int> a, posOf, blkId;
static vector<char> active;
static vector<vector<int>> blocks;
static vector<int> bitPos, bitVal;
static void bitAdd(vector<int>& bit, int i, int v) { for (; i <= n; i += i & -i) bit[i] += v; }
static int bitSum(const vector<int>& bit, int i) { int s = 0; for (; i > 0; i -= i & -i) s += bit[i]; return s; }
static int cntLessPos(int p, int val) {
    if (p <= 0) return 0;
    int b = (p - 1) / B;
    int res = 0;
    for (int t = 0; t < b; t++)
        res += (int)(lower_bound(blocks[t].begin(), blocks[t].end(), val) - blocks[t].begin());
    int start = b * B + 1;
    for (int i = start; i <= p; i++)
        if (active[i] && a[i] < val) res++;
    return res;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!(cin >> n >> m)) return 0;
    a.assign(n + 1, 0); posOf.assign(n + 1, 0);
    for (int i = 1; i <= n; i++) { cin >> a[i]; posOf[a[i]] = i; }
    B = max(1, (int)sqrt((double)n) + 1);
    // tune block size: use ~600 for n=1e5
    B = max(300, B);
    nb = (n + B - 1) / B;
    blkId.assign(n + 1, 0);
    for (int i = 1; i <= n; i++) blkId[i] = (i - 1) / B;
    blocks.assign(nb, {});
    for (int i = 1; i <= n; i++) blocks[blkId[i]].push_back(a[i]);
    for (int b = 0; b < nb; b++) sort(blocks[b].begin(), blocks[b].end());
    active.assign(n + 1, 1);
    // initial inversions
    vector<int> tmpBit(n + 1, 0);
    ll inv = 0;
    for (int i = 1; i <= n; i++) {
        int le = 0;
        for (int x = a[i]; x > 0; x -= x & -x) le += tmpBit[x];
        inv += (i - 1) - le;
        for (int x = a[i]; x <= n; x += x & -x) tmpBit[x]++;
    }
    bitPos.assign(n + 1, 0); bitVal.assign(n + 1, 0);
    for (int i = 1; i <= n; i++) { bitPos[i] += 1; int j = i + (i & -i); if (j <= n) bitPos[j] += bitPos[i]; }
    for (int i = 1; i <= n; i++) { bitVal[i] += 1; int j = i + (i & -i); if (j <= n) bitVal[j] += bitVal[i]; }
    for (int qi = 0; qi < m; qi++) {
        int x; cin >> x;
        if (x < 1 || x > n || !active[posOf[x]]) { cout << inv << "\n"; continue; }
        int p = posOf[x];
        cout << inv << "\n";
        int activeBefore = bitSum(bitPos, p - 1);
        int lessOrEqBefore = cntLessPos(p - 1, x + 1);
        int leftGreater = activeBefore - lessOrEqBefore;
        int totalLess = bitSum(bitVal, x - 1);
        int lessBefore = cntLessPos(p - 1, x);
        int rightSmaller = totalLess - lessBefore;
        inv -= (ll)leftGreater + rightSmaller;
        active[p] = 0;
        bitAdd(bitPos, p, -1);
        bitAdd(bitVal, x, -1);
        auto &vec = blocks[blkId[p]];
        auto it = lower_bound(vec.begin(), vec.end(), x);
        if (it != vec.end() && *it == x) vec.erase(it);
    }
    return 0;
}
