#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <unordered_map>
#include <algorithm>
using namespace std;

int n;
vector<string> w;
vector<int> cap;
int ov[25][25];
int usedCnt[25];
int bestLen = 0;
int minIn[25];
long long remainGain = 0;
unordered_map<unsigned long long, int> seen;
unsigned long long pow3[26];
const size_t SEEN_CAP = 2000000;

int calcOverlap(const string &a, const string &b) {
    int la = (int)a.size(), lb = (int)b.size();
    int lim = min(la, lb) - 1;
    for (int k = 1; k <= lim; ++k)
        if (a.compare(la - k, k, b, 0, k) == 0) return k;
    return -1;
}
int gainMax(int j) { return minIn[j] < 0 ? 0 : (int)w[j].size() - minIn[j]; }

unsigned long long packState(int last) {
    unsigned long long key = (unsigned long long)last;
    for (int j = 0; j < n; ++j) key += (unsigned long long)usedCnt[j] * pow3[j];
    return key * 100 + last;
}

void dfs(int last, int len) {
    if (len > bestLen) bestLen = len;
    if ((long long)len + remainGain <= bestLen) return;
    unsigned long long key = packState(last);
    if (seen.size() < SEEN_CAP) {
        unordered_map<unsigned long long,int>::iterator it = seen.find(key);
        if (it != seen.end()) {
            if (it->second >= len) return;
            it->second = len;
        } else seen.insert(make_pair(key, len));
    }
    for (int j = 0; j < n; ++j) {
        if (usedCnt[j] >= cap[j]) continue;
        int k = ov[last][j];
        if (k < 0) continue;
        usedCnt[j]++; remainGain -= gainMax(j);
        dfs(j, len + (int)w[j].size() - k);
        remainGain += gainMax(j); usedCnt[j]--;
    }
}

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int m; if (!(cin >> m)) return 0;
    map<string,int> cnt;
    for (int i = 0; i < m; ++i) { string s; cin >> s; cnt[s]++; }
    string start; cin >> start;
    char sc = start.empty() ? '\0' : start[0];
    for (map<string,int>::iterator it = cnt.begin(); it != cnt.end(); ++it) {
        w.push_back(it->first); cap.push_back(2 * it->second);
    }
    n = (int)w.size();
    pow3[0] = 1;
    for (int i = 1; i <= n; ++i) pow3[i] = pow3[i-1] * 3ULL;
    for (int j = 0; j < n; ++j) {
        minIn[j] = -1; usedCnt[j] = 0;
        for (int i = 0; i < n; ++i) {
            ov[i][j] = calcOverlap(w[i], w[j]);
            if (ov[i][j] >= 0 && (minIn[j] < 0 || ov[i][j] < minIn[j])) minIn[j] = ov[i][j];
        }
    }
    for (int j = 0; j < n; ++j) remainGain += (long long)cap[j] * gainMax(j);
    seen.reserve(300000);
    for (int i = 0; i < n; ++i) {
        if (!w[i].empty() && w[i][0] == sc) {
            usedCnt[i] = 1; remainGain -= gainMax(i);
            dfs(i, (int)w[i].size());
            remainGain += gainMax(i); usedCnt[i] = 0;
        }
    }
    cout << bestLen << "\n";
    return 0;
}
