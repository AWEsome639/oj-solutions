#include <bits/stdc++.h>
using namespace std;
struct Node { int op; int a, b; bool isOp; };
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int n;
        cin >> n;
        vector<Node> nodes;
        nodes.reserve(26 + n);
        for (int i = 0; i < 26; i++) nodes.push_back(Node{ -1, -1, -1, false });
        map<tuple<int,int,int>, int> seen;
        int reg[26];
        for (int i = 0; i < 26; i++) reg[i] = i;
        for (int i = 0; i < n; i++) {
            string s;
            cin >> s;
            int op = s[0] - 'A';
            int a = s[1] - 'a';
            int b = s[2] - 'a';
            int d = s[3] - 'a';
            int na = reg[a], nb = reg[b];
            tuple<int,int,int> key(op, na, nb);
            map<tuple<int,int,int>, int>::iterator it = seen.find(key);
            int id;
            if (it != seen.end()) id = it->second;
            else {
                id = (int)nodes.size();
                nodes.push_back(Node{ op, na, nb, true });
                seen[key] = id;
            }
            reg[d] = id;
        }
        vector<char> vis(nodes.size(), 0);
        vector<int> st;
        for (int i = 0; i < 26; i++) if (!vis[reg[i]]) { vis[reg[i]] = 1; st.push_back(reg[i]); }
        int count = 0;
        while (!st.empty()) {
            int u = st.back(); st.pop_back();
            if (!nodes[u].isOp) continue;
            count++;
            int a = nodes[u].a, b = nodes[u].b;
            if (!vis[a]) { vis[a] = 1; st.push_back(a); }
            if (!vis[b]) { vis[b] = 1; st.push_back(b); }
        }
        cout << count << "\n";
    }
    return 0;
}
