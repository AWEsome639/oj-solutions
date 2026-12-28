#include <bits/stdc++.h>
using namespace std;
struct Node { int sz; Node *l, *r; bool leaf; };
Node* decode(unsigned long long id, int sz) {
    if (sz == 1) {
        if (id == 0) return new Node{1, nullptr, nullptr, true};
        return nullptr;
    }
    unsigned long long base = 1ULL << (sz - 1);
    if (id < base || id >= (1ULL << sz)) return nullptr;
    unsigned long long rem = id - base;
    for (int s2 = 1; s2 <= sz - 2; s2 += 2) {
        int s1 = sz - 1 - s2;
        unsigned long long mask = (1ULL << s2) - 1;
        unsigned long long N2 = rem & mask;
        unsigned long long N1 = rem >> s2;
        Node* left = decode(N1, s1);
        if (!left) continue;
        Node* right = decode(N2, s2);
        if (!right) { delete left; continue; }
        return new Node{sz, left, right, false};
    }
    return nullptr;
}
void ser(Node* t, string& s) {
    if (t->leaf) { s.push_back('L'); return; }
    s.push_back('I');
    ser(t->l, s);
    ser(t->r, s);
}
bool feasible(int slots, int rem) {
    if (slots < 0) return false;
    if (rem == 0) return slots == 0;
    if (slots == 0) return false;
    if (slots > rem) return false;
    return ((rem - slots) % 2) == 0;
}
string nextStr(const string& s) {
    int n = (int)s.size();
    if (n == 1) return s;
    vector<int> before(n);
    int slots = 1;
    for (int i = 0; i < n; ++i) {
        before[i] = slots;
        if (s[i] == 'I') slots += 1; else slots -= 1;
    }
    for (int i = n - 1; i >= 0; --i) {
        if (s[i] != 'L') continue;
        int S = before[i] + 1;
        int rem = n - 1 - i;
        if (!feasible(S, rem)) continue;
        string res = s.substr(0, i);
        res.push_back('I');
        int cur = S;
        for (int k = 0; k < rem; ++k) {
            int left = rem - 1 - k;
            if (feasible(cur - 1, left)) { res.push_back('L'); cur--; }
            else { res.push_back('I'); cur++; }
        }
        return res;
    }
    string res;
    int pairs = (n - 1) / 2;
    for (int i = 0; i < pairs; ++i) { res.push_back('I'); res.push_back('L'); }
    res.push_back('L');
    return res;
}
pair<unsigned long long, int> parseId(const string& s, int& idx) {
    if (s[idx] == 'L') { idx++; return {0ULL, 1}; }
    idx++;
    auto a = parseId(s, idx);
    auto b = parseId(s, idx);
    int s1 = a.second, s2 = b.second;
    int sz = 1 + s1 + s2;
    unsigned long long id = (1ULL << (sz - 1)) + (1ULL << s2) * a.first + b.first;
    return {id, sz};
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        unsigned long long n;
        cin >> n;
        int m;
        if (n == 0) m = 1;
        else {
            m = 0;
            unsigned long long tmp = n;
            while (tmp) { tmp >>= 1; m++; }
        }
        Node* root = decode(n, m);
        string s;
        ser(root, s);
        string ns = nextStr(s);
        int idx = 0;
        auto r = parseId(ns, idx);
        cout << r.first << "\n";
    }
    return 0;
}
