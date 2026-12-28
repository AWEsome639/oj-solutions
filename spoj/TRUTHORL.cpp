#include <bits/stdc++.h>
using namespace std;

struct DSU {
    vector<int> parent, xr;
    DSU(int n) {
        parent.resize(n+1);
        xr.assign(n+1, 0);
        for (int i = 0; i <= n; i++) parent[i] = i;
    }
    int find(int x, int &parity) {
        if (parent[x] == x) {
            parity = 0;
            return x;
        }
        int p;
        int root = find(parent[x], p);
        parity = xr[x] ^ p;
        xr[x] = parity;
        parent[x] = root;
        return root;
    }
    bool unite(int a, int b, int w) {
        int pa, pb;
        int ra = find(a, pa);
        int rb = find(b, pb);
        if (ra == rb) {
            return (pa ^ pb) == w;
        }
        parent[ra] = rb;
        xr[ra] = pa ^ pb ^ w;
        return true;
    }
};

string multiply2(string s) {
    int carry = 0;
    for (int i = (int)s.size()-1; i >= 0; i--) {
        int d = (s[i]-'0')*2 + carry;
        s[i] = char('0' + d%10);
        carry = d/10;
    }
    if (carry) s = char('0'+carry) + s;
    return s;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        int n, m;
        cin >> n >> m;
        DSU dsu(m);
        bool bad = false;
        for (int i = 0; i < n; i++) {
            int a, b, c, d;
            cin >> a >> b >> c >> d;
            int w = 1 ^ b ^ d;
            if (!dsu.unite(a, c, w)) bad = true;
        }
        if (bad) {
            cout << "No Inference\n";
            continue;
        }
        int comp = 0;
        for (int i = 1; i <= m; i++) {
            int tmp;
            dsu.find(i, tmp);
            if (dsu.parent[i] == i) comp++;
        }
        string ans = "1";
        for (int i = 0; i < comp; i++) ans = multiply2(ans);
        cout << ans << "\n";
    }
    return 0;
}
