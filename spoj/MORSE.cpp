#include <bits/stdc++.h>
using namespace std;

static const char *MORSE_CODE[26] = {
    ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---",
    "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", "...", "-",
    "..-", "...-", ".--", "-..-", "-.--", "--.."
};

struct Node {
    int next[2];
    long long cnt;
    Node() { next[0] = next[1] = -1; cnt = 0; }
};

int main() {
    int d;
    if (scanf("%d", &d) != 1) return 0;
    while (d--) {
        static char seq[10050];
        scanf("%s", seq);
        int n;
        scanf("%d", &n);
        vector<Node> trie;
        trie.reserve(1000 * 80);
        trie.push_back(Node());
        for (int i = 0; i < n; i++) {
            static char w[32];
            scanf("%s", w);
            int cur = 0;
            for (int j = 0; w[j]; j++) {
                const char *code = MORSE_CODE[w[j] - 'A'];
                for (int k = 0; code[k]; k++) {
                    int b = (code[k] == '-') ? 1 : 0;
                    if (trie[cur].next[b] == -1) {
                        trie[cur].next[b] = (int)trie.size();
                        trie.push_back(Node());
                    }
                    cur = trie[cur].next[b];
                }
            }
            trie[cur].cnt++;
        }
        int L = (int)strlen(seq);
        vector<long long> dp(L + 1, 0);
        dp[0] = 1;
        for (int i = 0; i < L; i++) {
            if (dp[i] == 0) continue;
            int cur = 0;
            for (int j = i; j < L; j++) {
                int b = (seq[j] == '-') ? 1 : 0;
                int nxt = trie[cur].next[b];
                if (nxt == -1) break;
                cur = nxt;
                if (trie[cur].cnt > 0) dp[j + 1] += dp[i] * trie[cur].cnt;
            }
        }
        printf("%lld\n", dp[L]);
    }
    return 0;
}
