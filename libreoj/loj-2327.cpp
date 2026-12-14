#include <bits/stdc++.h>
using namespace std;

const long long P = 998244353;

struct Game {
    string s;
    vector<int> moveL; // L to move: L frog moves right
    vector<int> moveR; // R to move: R frog moves left
};

vector<Game> games;
map<string, int> id;

long long power(long long x, long long y) {
    long long r = 1;
    x %= P;
    while (y > 0) {
        if (y & 1) r = r * x % P;
        x = x * x % P;
        y >>= 1;
    }
    return r;
}

void bfs() {
    queue<string> q;
    q.push("LL_RR");
    id["LL_RR"] = games.size();
    games.push_back({"LL_RR", {}, {}});
    while (!q.empty()) {
        string s = q.front(); q.pop();
        int u = id[s];
        // generate L moves
        for (int i = 0; i < 5; i++) {
            if (s[i] != 'L') continue;
            if (i + 1 < 5 && s[i+1] == '_') {
                string t = s; swap(t[i], t[i+1]);
                if (!id.count(t)) { id[t] = games.size(); games.push_back({t, {}, {}}); q.push(t); }
                games[u].moveL.push_back(id[t]);
            }
            if (i + 2 < 5 && s[i+1] == 'R' && s[i+2] == '_') {
                string t = s; swap(t[i], t[i+2]);
                if (!id.count(t)) { id[t] = games.size(); games.push_back({t, {}, {}}); q.push(t); }
                games[u].moveL.push_back(id[t]);
            }
        }
        // generate R moves
        for (int i = 0; i < 5; i++) {
            if (s[i] != 'R') continue;
            if (i - 1 >= 0 && s[i-1] == '_') {
                string t = s; swap(t[i], t[i-1]);
                if (!id.count(t)) { id[t] = games.size(); games.push_back({t, {}, {}}); q.push(t); }
                games[u].moveR.push_back(id[t]);
            }
            if (i - 2 >= 0 && s[i-1] == 'L' && s[i-2] == '_') {
                string t = s; swap(t[i], t[i-2]);
                if (!id.count(t)) { id[t] = games.size(); games.push_back({t, {}, {}}); q.push(t); }
                games[u].moveR.push_back(id[t]);
            }
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    bfs();
    int G = games.size();
    vector<int> WL(G, 0), WR(G, 0); // 1 means L wins
    bool changed = true;
    while (changed) {
        changed = false;
        for (int u = 0; u < G; u++) {
            int nWL = 0;
            for (int v : games[u].moveL) if (WR[v] == 1) { nWL = 1; break; }
            int nWR = 0; // R wins (0) when R can move to state where WL=R (0)
            for (int v : games[u].moveR) if (WL[v] == 0) { nWR = 1; break; }
            // nWR=1 means R wins when R starts, i.e. L loses; WR stored as L-win
            int nWRL = nWL;
            int nWRL_R = 1 - nWR; // L-win when R starts
            if (nWRL != WL[u] || nWRL_R != WR[u]) {
                WL[u] = nWRL; WR[u] = nWRL_R;
                changed = true;
            }
        }
    }
    // class: 0 L, 1 R, 2 N, 3 P
    vector<int> cls(G);
    for (int u = 0; u < G; u++) {
        if (WL[u] == 1 && WR[u] == 1) cls[u] = 0;
        else if (WL[u] == 0 && WR[u] == 0) cls[u] = 1;
        else if (WL[u] == 1 && WR[u] == 0) cls[u] = 2;
        else cls[u] = 3;
    }
    int T, C;
    cin >> T >> C;
    while (C--) {
        int n; cin >> n;
        long long cnt[4] = {0, 0, 0, 0};
        for (int i = 0; i < n; i++) {
            string s; long long a; cin >> s >> a;
            int u = id.count(s) ? id[s] : -1;
            if (u < 0) continue;
            cnt[cls[u]] += a;
        }
        long long cl = cnt[0], cr = cnt[1], cn = cnt[2], cp = cnt[3];
        long long sl = power(2, cl), sr = power(2, cr), sn = power(2, cn), sp = power(2, cp);
        long long ansL = (sl - 1 + P) % P * sr % P * sn % P * sp % P;
        long long ansR = ((sr - 1 + P) % P) % P * sn % P * sp % P;
        long long ansN = ((sn - 1 + P) % P) % P * sp % P;
        long long ansP = sp % P;
        cout << ansL << ' ' << ansR << ' ' << ansN << ' ' << ansP << '\n';
    }
    return 0;
}
