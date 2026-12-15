#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 200005;
static const int MAXW = 10005;

int trie[MAXN][26];
int terminalId[MAXN];
int seenStamp[MAXW];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;

    string s;
    int nodes = 1;
    for (int id = 1; id <= N; ++id) {
        cin >> s;
        int u = 0;
        for (int i = 0; i < (int)s.size(); ++i) {
            int c = s[i] - 'a';
            if (trie[u][c] == 0) {
                trie[u][c] = nodes++;
            }
            u = trie[u][c];
        }
        terminalId[u] = id;
    }

    int stamp = 0;
    for (int qi = 0; qi < M; ++qi) {
        string q;
        cin >> q;
        int len = (int)q.size();

        int u = 0;
        bool exists = true;
        for (int i = 0; i < len; ++i) {
            int v = trie[u][q[i] - 'a'];
            if (v == 0) {
                exists = false;
                break;
            }
            u = v;
        }
        if (exists && terminalId[u] != 0) {
            cout << -1 << '\n';
            continue;
        }

        ++stamp;
        int answer = 0;

        auto addWord = [&](int id) {
            if (id != 0 && seenStamp[id] != stamp) {
                seenStamp[id] = stamp;
                ++answer;
            }
        };

        auto suffixTerminal = [&](int v, int start) -> int {
            for (int i = start; i < len; ++i) {
                v = trie[v][q[i] - 'a'];
                if (v == 0) return 0;
            }
            return terminalId[v];
        };

        int prefixNode[21];
        prefixNode[0] = 0;
        for (int i = 0; i < len; ++i) {
            if (prefixNode[i] < 0) {
                prefixNode[i + 1] = -1;
            } else {
                int v = trie[prefixNode[i]][q[i] - 'a'];
                prefixNode[i + 1] = (v == 0 ? -1 : v);
            }
        }

        for (int skip = 0; skip < len; ++skip) {
            int v = 0;
            bool ok = true;
            for (int i = 0; i < len; ++i) {
                if (i == skip) continue;
                v = trie[v][q[i] - 'a'];
                if (v == 0) {
                    ok = false;
                    break;
                }
            }
            if (ok) addWord(terminalId[v]);
        }

        for (int i = 0; i < len; ++i) {
            int base = prefixNode[i];
            if (base < 0) continue;
            int original = q[i] - 'a';
            for (int c = 0; c < 26; ++c) {
                if (c == original) continue;
                int v = trie[base][c];
                if (v == 0) continue;
                int id = suffixTerminal(v, i + 1);
                if (id != 0) addWord(id);
            }
        }

        if (len < 20) {
            for (int i = 0; i <= len; ++i) {
                int base = prefixNode[i];
                if (base < 0) continue;
                for (int c = 0; c < 26; ++c) {
                    int v = trie[base][c];
                    if (v == 0) continue;
                    int id = suffixTerminal(v, i);
                    if (id != 0) addWord(id);
                }
            }
        }

        cout << answer << '\n';
    }
    return 0;
}
