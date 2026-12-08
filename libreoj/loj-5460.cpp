// LOJ P5460 「ROI 2012 Day 2」剧院始于演员
// 关键：每个演员的「参演幕次签名」与「肖像的出场幕次签名」一一对应（两者多重集相同），
// 故第 i 幕结束后某演员可唯一确定 <=> 其签名在全体演员中恰出现 1 次。
// 实现：签名用 (父节点, 幕号) 持续化 trie 集合化（hash 内插），按节点维护成员表 + swap-pop 删除。
#include <cstdio>
#include <vector>
#include <unordered_map>
using namespace std;

static inline int rd(char *&p) {
    while (*p && (*p < '0' || *p > '9')) p++;
    int x = 0;
    while (*p >= '0' && *p <= '9') { x = x * 10 + (*p - '0'); p++; }
    return x;
}

int main() {
    static char buf[1 << 22];
    size_t got = fread(buf, 1, sizeof(buf) - 1, stdin);
    buf[got] = 0;
    char *p = buf;
    int N = rd(p), M = rd(p);
    if (N <= 0) return 0;

    vector<vector<int>> members;   // 每个签名节点里的演员
    vector<int> node(N + 1, 0), idx(N + 1, 0), ans(N + 1, 0);
    members.push_back(vector<int>());
    for (int x = 1; x <= N; x++) { members[0].push_back(x); idx[x] = (int)members[0].size() - 1; }

    unordered_map<long long, int> intern;
    intern.reserve(1 << 18);

    vector<int> touch;  // 本幕涉及的节点
    for (int i = 1; i <= M; i++) {
        int K = rd(p);
        touch.clear();
        for (int t = 0; t < K; t++) {
            int x = rd(p);
            int old = node[x];
            // 从 old 的成员表里删除
            vector<int> &ov = members[old];
            int pos = idx[x], lastv = ov.back();
            ov[pos] = lastv; idx[lastv] = pos; ov.pop_back();
            touch.push_back(old);
            // 插入新节点
            long long key = (long long)old * 1000003LL + i;
            auto it = intern.find(key);
            int nn;
            if (it == intern.end()) { nn = (int)members.size(); members.push_back(vector<int>()); intern[key] = nn; }
            else nn = it->second;
            members[nn].push_back(x); idx[x] = (int)members[nn].size() - 1;
            node[x] = nn;
            touch.push_back(nn);
        }
        for (int v : touch)
            if (members[v].size() == 1) {
                int who = members[v][0];
                if (ans[who] == 0) ans[who] = i;
            }
    }
    for (int x = 1; x <= N; x++) printf("%d%c", ans[x], x == N ? '\n' : ' ');
    return 0;
}
