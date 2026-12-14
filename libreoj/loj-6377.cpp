#include <bits/stdc++.h>
using namespace std;

struct State {
    int len, link;
    int next[26];
    State() { len = 0; link = -1; fill(next, next + 26, -1); }
};

vector<State> sam;
int last;

void samInit() {
    sam.clear();
    sam.push_back(State());
    last = 0;
}

void samExtend(int c) {
    int cur = (int)sam.size();
    sam.push_back(State());
    sam[cur].len = sam[last].len + 1;
    int p = last;
    while (p != -1 && sam[p].next[c] == -1) {
        sam[p].next[c] = cur;
        p = sam[p].link;
    }
    if (p == -1) {
        sam[cur].link = 0;
    } else {
        int q = sam[p].next[c];
        if (sam[p].len + 1 == sam[q].len) {
            sam[cur].link = q;
        } else {
            int clone = (int)sam.size();
            sam.push_back(sam[q]);
            sam[clone].len = sam[p].len + 1;
            while (p != -1 && sam[p].next[c] == q) {
                sam[p].next[c] = clone;
                p = sam[p].link;
            }
            sam[q].link = clone;
            sam[cur].link = clone;
        }
    }
    last = cur;
}

int findState(const string &s) {
    int u = 0;
    for (char ch : s) {
        int c = ch - 'a';
        if (sam[u].next[c] == -1) return -1;
        u = sam[u].next[c];
    }
    return u;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string t;
    while (cin >> t) {
        samInit();
        for (char ch : t) samExtend(ch - 'a');
        int n; cin >> n;
        int S = (int)sam.size();
        vector<int> order(S);
        iota(order.begin(), order.end(), 0);
        sort(order.begin(), order.end(), [&](int a, int b) {
            return sam[a].len > sam[b].len;
        });
        vector<int> sg(S, 0);
        for (int u : order) {
            vector<int> vals;
            for (int c = 0; c < 26; c++) {
                int v = sam[u].next[c];
                if (v != -1) vals.push_back(sg[v]);
            }
            sort(vals.begin(), vals.end());
            vals.erase(unique(vals.begin(), vals.end()), vals.end());
            int mex = 0;
            for (int x : vals) {
                if (x == mex) mex++;
                else break;
            }
            sg[u] = mex;
        }
        int xorSum = 0;
        for (int i = 0; i < n; i++) {
            string s; cin >> s;
            int u = findState(s);
            if (u != -1) xorSum ^= sg[u];
        }
        cout << (xorSum != 0 ? "Alice" : "Bob") << '\n';
    }
    return 0;
}
// Time: O(|t| * 26 + total |s_i|), Memory: O(|t| * 26)
