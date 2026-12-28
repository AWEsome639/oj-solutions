#include <bits/stdc++.h>
using namespace std;

using i128 = __int128_t;

long long C[31][31];

void buildC() {
    for (int i = 0; i <= 30; ++i) {
        C[i][0] = C[i][i] = 1;
        for (int j = 1; j < i; ++j) {
            C[i][j] = C[i-1][j-1] + C[i-1][j];
        }
    }
}

struct Node {
    int val;
    Node* left;
    Node* right;
    Node(int v) : val(v), left(nullptr), right(nullptr) {}
};

Node* buildFromPreorder(const vector<int>& pre, int& idx, int lo, int hi) {
    if (idx >= (int)pre.size()) return nullptr;
    int v = pre[idx];
    if (v < lo || v > hi) return nullptr;
    idx++;
    Node* root = new Node(v);
    root->left = buildFromPreorder(pre, idx, lo, v-1);
    root->right = buildFromPreorder(pre, idx, v+1, hi);
    return root;
}

pair<int, i128> dfs(Node* node) {
    if (!node) return {0, 1};
    auto l = dfs(node->left);
    auto r = dfs(node->right);
    int sz = l.first + r.first + 1;
    i128 ways = (i128)C[l.first + r.first][l.first] * l.second * r.second;
    return {sz, ways};
}

void print128(i128 x) {
    if (x == 0) {
        cout << 0;
        return;
    }
    string s;
    while (x > 0) {
        s.push_back('0' + (int)(x % 10));
        x /= 10;
    }
    reverse(s.begin(), s.end());
    cout << s;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    buildC();
    int d;
    cin >> d;
    while (d--) {
        int n;
        cin >> n;
        vector<int> pre(n);
        for (int i = 0; i < n; ++i) cin >> pre[i];
        int idx = 0;
        Node* root = buildFromPreorder(pre, idx, 1, n);
        auto res = dfs(root);
        print128(res.second);
        cout << "\n";
        // cleanup
        function<void(Node*)> del = [&](Node* p) {
            if (!p) return;
            del(p->left);
            del(p->right);
            delete p;
        };
        del(root);
    }
    return 0;
}
