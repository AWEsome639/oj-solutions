#include <bits/stdc++.h>
using namespace std;

struct SegTree {
    int n;
    vector<int> tree;
    vector<string>* words;
    SegTree(int sz, vector<string>& w, const vector<int>& ids) : n(sz), words(&w) {
        tree.assign(2 * n, -1);
        for (int i = 0; i < n; ++i) tree[i + n] = ids[i];
        for (int i = n - 1; i > 0; --i) {
            int a = tree[i << 1], b = tree[i << 1 | 1];
            if (a == -1) tree[i] = b;
            else if (b == -1) tree[i] = a;
            else tree[i] = ((*words)[a] < (*words)[b]) ? a : b;
        }
    }
    int query(int l, int r) {
        if (l >= r) return -1;
        l += n; r += n;
        int res = -1;
        while (l < r) {
            if (l & 1) {
                if (res == -1) res = tree[l];
                else if (tree[l] != -1 && (*words)[tree[l]] < (*words)[res]) res = tree[l];
                ++l;
            }
            if (r & 1) {
                --r;
                if (res == -1) res = tree[r];
                else if (tree[r] != -1 && (*words)[tree[r]] < (*words)[res]) res = tree[r];
            }
            l >>= 1; r >>= 1;
        }
        return res;
    }
};

int lcp(const string& a, const string& b) {
    int n = min(a.size(), b.size());
    for (int i = 0; i < n; ++i) if (a[i] != b[i]) return i;
    return n;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<string> words;
    string line;
    while (getline(cin, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) break;
        words.push_back(line);
    }

    int n = (int)words.size();
    vector<pair<string, int>> rev;
    rev.reserve(n);
    for (int i = 0; i < n; ++i) {
        string s = words[i];
        reverse(s.begin(), s.end());
        rev.emplace_back(s, i);
    }
    sort(rev.begin(), rev.end());

    vector<string> RS(n);
    vector<int> ID(n);
    unordered_map<string, int> posInSorted;
    posInSorted.reserve(n * 2);
    for (int i = 0; i < n; ++i) {
        RS[i] = rev[i].first;
        ID[i] = rev[i].second;
        posInSorted[words[ID[i]]] = i;
    }

    SegTree seg(n, words, ID);

    string q;
    while (getline(cin, q)) {
        if (!q.empty() && q.back() == '\r') q.pop_back();
        if (q.empty()) continue;

        string rw = q;
        reverse(rw.begin(), rw.end());

        int pos = lower_bound(RS.begin(), RS.end(), rw) - RS.begin();
        bool present = (pos < n && RS[pos] == rw);

        int cand1 = -1, cand2 = -1;
        if (present) {
            if (pos > 0) cand1 = pos - 1;
            if (pos + 1 < n) cand2 = pos + 1;
        } else {
            if (pos < n) cand1 = pos;
            if (pos > 0) cand2 = pos - 1;
        }

        int Lmax = -1;
        if (cand1 != -1) Lmax = max(Lmax, lcp(rw, RS[cand1]));
        if (cand2 != -1) Lmax = max(Lmax, lcp(rw, RS[cand2]));

        if (Lmax == -1) continue;

        string P = rw.substr(0, Lmax);
        int lo = lower_bound(RS.begin(), RS.end(), P) - RS.begin();
        string sentinel = P + char(127);
        int hi = lower_bound(RS.begin(), RS.end(), sentinel) - RS.begin();

        int best = -1;
        if (present) {
            int pw = pos;
            if (lo <= pw && pw < hi) {
                int left = seg.query(lo, pw);
                int right = seg.query(pw + 1, hi);
                if (left == -1) best = right;
                else if (right == -1) best = left;
                else best = (words[left] < words[right]) ? left : right;
            } else {
                best = seg.query(lo, hi);
            }
        } else {
            best = seg.query(lo, hi);
        }

        if (best != -1) cout << words[best] << '\n';
    }

    return 0;
}
