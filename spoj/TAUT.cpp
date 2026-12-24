#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
struct Node { char op; int l, r, var; };
static int parseExpr(const string &s, int &pos, vector<Node> &nodes, int varId[26], int &vcount) {
    char c = s[pos++];
    if (c >= 'a' && c <= 'z') {
        int idx = varId[c - 'a'];
        if (idx == -1) { idx = vcount++; varId[c - 'a'] = idx; }
        nodes.push_back({c, -1, -1, idx});
        return (int)nodes.size() - 1;
    }
    if (c == 'N') {
        int a = parseExpr(s, pos, nodes, varId, vcount);
        nodes.push_back({'N', a, -1, -1});
        return (int)nodes.size() - 1;
    }
    int a = parseExpr(s, pos, nodes, varId, vcount);
    int b = parseExpr(s, pos, nodes, varId, vcount);
    nodes.push_back({c, a, b, -1});
    return (int)nodes.size() - 1;
}
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string s;
    while (T--) {
        cin >> s;
        vector<Node> nodes;
        int varId[26];
        fill(varId, varId + 26, -1);
        int vcount = 0;
        int pos = 0;
        int root = parseExpr(s, pos, nodes, varId, vcount);
        int A = 1 << vcount;
        int W = (A + 63) / 64;
        vector<vector<ull>> pat(vcount, vector<ull>(W, 0));
        for (int assign = 0; assign < A; ++assign)
            for (int v = 0; v < vcount; ++v)
                if ((assign >> v) & 1) pat[v][assign >> 6] |= 1ULL << (assign & 63);
        vector<vector<ull>> val(nodes.size(), vector<ull>(W, 0));
        for (int i = 0; i < (int)nodes.size(); ++i) {
            const Node &nd = nodes[i];
            if (nd.op >= 'a' && nd.op <= 'z') {
                val[i] = pat[nd.var];
            } else if (nd.op == 'N') {
                for (int w = 0; w < W; ++w) val[i][w] = ~val[nd.l][w];
            } else if (nd.op == 'C') {
                for (int w = 0; w < W; ++w) val[i][w] = val[nd.l][w] & val[nd.r][w];
            } else if (nd.op == 'D') {
                for (int w = 0; w < W; ++w) val[i][w] = val[nd.l][w] | val[nd.r][w];
            } else if (nd.op == 'I') {
                for (int w = 0; w < W; ++w) val[i][w] = (~val[nd.l][w]) | val[nd.r][w];
            } else { // E iff
                for (int w = 0; w < W; ++w) val[i][w] = ~(val[nd.l][w] ^ val[nd.r][w]);
            }
        }
        bool taut = true;
        for (int assign = 0; assign < A; ++assign) {
            if (((val[root][assign >> 6] >> (assign & 63)) & 1ULL) == 0) { taut = false; break; }
        }
        printf("%s\n", taut ? "YES" : "NO");
    }
    return 0;
}
