#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100005;

int ch[MAXN][2], fa[MAXN], sz[MAXN], rev[MAXN];
int root, tot;

struct Item {
    int val, idx;
    bool operator < (const Item& other) const {
        if (val != other.val) return val < other.val;
        return idx < other.idx;
    }
};

int nodeOfRank[MAXN];

void pushup(int x) {
    sz[x] = sz[ch[x][0]] + sz[ch[x][1]] + 1;
}

void pushdown(int x) {
    if (rev[x]) {
        swap(ch[x][0], ch[x][1]);
        if (ch[x][0]) rev[ch[x][0]] ^= 1;
        if (ch[x][1]) rev[ch[x][1]] ^= 1;
        rev[x] = 0;
    }
}

void rotate(int x) {
    int y = fa[x], z = fa[y];
    int k = (ch[y][1] == x);
    if (z) ch[z][ch[z][1] == y] = x;
    fa[x] = z;
    ch[y][k] = ch[x][k ^ 1];
    if (ch[x][k ^ 1]) fa[ch[x][k ^ 1]] = y;
    ch[x][k ^ 1] = y;
    fa[y] = x;
    pushup(y);
    pushup(x);
}

void splay(int x, int goal) {
    vector<int> stk;
    int y = x;
    stk.push_back(y);
    while (fa[y] != goal) {
        y = fa[y];
        stk.push_back(y);
    }
    for (int i = (int)stk.size() - 1; i >= 0; --i) pushdown(stk[i]);
    while (fa[x] != goal) {
        int y = fa[x], z = fa[y];
        if (z != goal) {
            if ((ch[y][0] == x) ^ (ch[z][0] == y)) rotate(x);
            else rotate(y);
        }
        rotate(x);
    }
    if (goal == 0) root = x;
}

int kth(int k) {
    int x = root;
    while (true) {
        pushdown(x);
        if (sz[ch[x][0]] >= k) x = ch[x][0];
        else if (sz[ch[x][0]] + 1 == k) return x;
        else {
            k -= sz[ch[x][0]] + 1;
            x = ch[x][1];
        }
    }
}

int getRank(int x) {
    splay(x, 0);
    return sz[ch[x][0]] + 1;
}

void reverseRange(int l, int r) {
    int left = kth(l);
    int right = kth(r + 2);
    splay(left, 0);
    splay(right, left);
    int mid = ch[right][0];
    if (mid) rev[mid] ^= 1;
}

int build(int l, int r, int parent) {
    if (l > r) return 0;
    int mid = (l + r) >> 1;
    int x = mid;
    fa[x] = parent;
    ch[x][0] = build(l, mid - 1, x);
    ch[x][1] = build(mid + 1, r, x);
    pushup(x);
    return x;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    while (cin >> N && N) {
        vector<Item> items(N);
        for (int i = 0; i < N; ++i) {
            cin >> items[i].val;
            items[i].idx = i + 1;
        }
        sort(items.begin(), items.end());

        for (int i = 0; i < N; ++i) {
            nodeOfRank[i + 1] = items[i].idx + 1; // +1 for sentinel
        }

        tot = N + 2;
        for (int i = 0; i <= N + 2; ++i) {
            ch[i][0] = ch[i][1] = fa[i] = rev[i] = 0;
            sz[i] = 1;
        }
        sz[0] = 0;
        root = build(1, N + 2, 0);

        vector<int> ans;
        for (int i = 1; i <= N; ++i) {
            int node = nodeOfRank[i];
            int pos = getRank(node) - 1;
            ans.push_back(pos);
            reverseRange(i, pos);
        }

        for (int i = 0; i < N; ++i) {
            if (i) cout << ' ';
            cout << ans[i];
        }
        cout << '\n';
    }

    return 0;
}
