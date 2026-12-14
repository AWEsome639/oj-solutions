#include <bits/stdc++.h>
using namespace std;

struct Node {
    int ch[26];
    int val;
    Node() { memset(ch, -1, sizeof(ch)); val = 0; }
};

vector<Node> tr;

int main() {
    tr.push_back(Node());
    int n;
    scanf("%d", &n);
    int ans = 0;
    static char buf[2000005];
    for (int idx = 0; idx < n; idx++) {
        scanf("%s", buf);
        string s = buf;
        int len = (int)s.size();
        vector<int> fail(len + 1, 0);
        for (int i = 1; i < len; i++) {
            int j = fail[i];
            while (j && s[i] != s[j]) j = fail[j];
            if (s[i] == s[j]) j++;
            fail[i + 1] = j;
        }
        // collect border lengths
        vector<int> borders;
        int L = len;
        while (L > 0) {
            borders.push_back(L);
            L = fail[L];
        }
        reverse(borders.begin(), borders.end());
        // traverse trie along s, record node val at border depths
        int node = 0;
        int best = 0;
        int depth = 0;
        int bi = 0;
        for (int i = 0; i < len; i++) {
            int c = s[i] - 'A';
            if (tr[node].ch[c] == -1) break;
            node = tr[node].ch[c];
            depth++;
            while (bi < (int)borders.size() && borders[bi] <= depth) {
                if (borders[bi] == depth) best = max(best, tr[node].val);
                bi++;
            }
        }
        int dp = best + 1;
        ans = max(ans, dp);
        // insert
        node = 0;
        for (int i = 0; i < len; i++) {
            int c = s[i] - 'A';
            if (tr[node].ch[c] == -1) {
                tr.push_back(Node());
                tr[node].ch[c] = (int)tr.size() - 1;
            }
            node = tr[node].ch[c];
        }
        tr[node].val = max(tr[node].val, dp);
    }
    printf("%d\n", ans);
    return 0;
}
// Time: O(sum |s|), Memory: O(sum |s|)
