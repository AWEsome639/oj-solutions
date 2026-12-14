#include <bits/stdc++.h>
using namespace std;

struct ACA {
    map<int,int> ch;
    int fail;
    vector<int> pat;
};
vector<ACA> ac;

int newNode() {
    ac.push_back(ACA());
    ac.back().fail = 0;
    return (int)ac.size() - 1;
}

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int N, M; cin >> N >> M;
    newNode();
    vector<vector<int>> cats(N);
    vector<int> catSplit(N);
    for (int i = 0; i < N; i++) {
        int L; cin >> L;
        for (int j = 0; j < L; j++) { int x; cin >> x; cats[i].push_back(x); }
        catSplit[i] = (int)cats[i].size();
        int L2; cin >> L2;
        for (int j = 0; j < L2; j++) { int x; cin >> x; cats[i].push_back(x); }
    }
    for (int p = 0; p < M; p++) {
        int L; cin >> L;
        int u = 0;
        for (int j = 0; j < L; j++) {
            int x; cin >> x;
            if (!ac[u].ch.count(x)) ac[u].ch[x] = newNode();
            u = ac[u].ch[x];
        }
        ac[u].pat.push_back(p);
    }
    queue<int> q;
    for (auto &kv : ac[0].ch) {
        ac[kv.second].fail = 0;
        q.push(kv.second);
    }
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (auto &kv : ac[u].ch) {
            int c = kv.first, v = kv.second;
            int f = ac[u].fail;
            while (f && !ac[f].ch.count(c)) f = ac[f].fail;
            ac[v].fail = ac[f].ch.count(c) ? ac[f].ch[c] : 0;
            q.push(v);
        }
    }
    vector<int> patCnt(M, 0), catCnt(N, 0);
    vector<int> nodeMark(ac.size(), -1), patMark(M, -1);
    for (int c = 0; c < N; c++) {
        int u = 0;
        for (int phase = 0; phase < 2; phase++) {
            u = 0;
            int lo = phase == 0 ? 0 : catSplit[c];
            int hi = phase == 0 ? catSplit[c] : (int)cats[c].size();
            for (int idx = lo; idx < hi; idx++) {
                int x = cats[c][idx];
                while (u && !ac[u].ch.count(x)) u = ac[u].fail;
                if (ac[u].ch.count(x)) u = ac[u].ch[x];
                int x2 = u;
                while (x2 && nodeMark[x2] != c) {
                    nodeMark[x2] = c;
                    for (int p : ac[x2].pat) {
                        if (patMark[p] != c) {
                            patMark[p] = c;
                            patCnt[p]++;
                            catCnt[c]++;
                        }
                    }
                    x2 = ac[x2].fail;
                }
            }
        }
    }
    for (int p = 0; p < M; p++) cout << patCnt[p] << "\n";
    for (int c = 0; c < N; c++) cout << catCnt[c] << (c + 1 == N ? "\n" : " ");
    return 0;
}
// Time: O((totalLen) log sigma), Memory: O(totalLen)
