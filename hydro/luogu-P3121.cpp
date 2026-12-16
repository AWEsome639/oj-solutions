#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 100000 + 5;

int nxt[MAXN][26];
int failLink[MAXN];
int wordLen[MAXN];
int nodeCnt = 1;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    if (!(cin >> s)) return 0;

    int n;
    cin >> n;

    memset(nxt[0], 0, sizeof(nxt[0]));
    failLink[0] = 0;
    wordLen[0] = 0;

    for (int i = 0; i < n; ++i) {
        string t;
        cin >> t;

        int u = 0;
        for (char ch : t) {
            int c = ch - 'a';
            if (nxt[u][c] == 0) {
                nxt[u][c] = nodeCnt;
                memset(nxt[nodeCnt], 0, sizeof(nxt[nodeCnt]));
                failLink[nodeCnt] = 0;
                wordLen[nodeCnt] = 0;
                ++nodeCnt;
            }
            u = nxt[u][c];
        }
        wordLen[u] = (int)t.size();
    }

    queue<int> q;
    for (int c = 0; c < 26; ++c) {
        int v = nxt[0][c];
        if (v != 0) {
            failLink[v] = 0;
            q.push(v);
        }
    }

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        for (int c = 0; c < 26; ++c) {
            int v = nxt[u][c];
            if (v != 0) {
                failLink[v] = nxt[failLink[u]][c];
                q.push(v);
            } else {
                nxt[u][c] = nxt[failLink[u]][c];
            }
        }
    }

    vector<char> stChar;
    vector<int> stState;
    stChar.reserve(s.size());
    stState.reserve(s.size());

    int state = 0;

    for (char ch : s) {
        state = nxt[state][ch - 'a'];
        stChar.push_back(ch);
        stState.push_back(state);

        int len = wordLen[state];
        if (len != 0) {
            for (int i = 0; i < len; ++i) {
                stChar.pop_back();
                stState.pop_back();
            }
            state = stState.empty() ? 0 : stState.back();
        }
    }

    for (char ch : stChar) {
        cout << ch;
    }
    cout << '\n';

    return 0;
}
