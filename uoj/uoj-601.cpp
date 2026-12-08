// UOJ #601 【WC2021】括号路径
// 标准 IO（附件仅 ex_bracket*.in/ans，无 .h + grader.cpp）
//
// 记号：输入一行 (u,v,w) 表示 '(' u->v 与 ')' v->u（第 w 种括号）。
// 定义 u ~ v 当且仅当存在 u -> v 的路径，其标记串为合法括号序列。
// 合法串拼接仍合法 => 传递；把路径反向并把 '(' 换成 ')' 仍是合法串 => 对称。
// 故 ~ 是等价关系，答案 = sum C(|C|,2)。
//
// 两条生成规则（均给出合法串）：
//   (A) 同一顶点 a、同一类型 w 的两条 ')' 出边 a->x, a->y  =>  x ~ y
//       （反向即 x->a '('、a->y ')'，串 "()"）
//   (B) u ~ v 且 u->u' ')' 、v->v' ')' 同类型 w  =>  u' ~ v'
//       （u'->u '(' + u~v 的合法串 + v->v' ')'）
// 合起来：对每个等价类 C 与每个类型 w，C 中所有顶点的同类型 ')' 出边的目标全部互达。
// 用 DSU +「每类每类型留一个代表元」的启发式合并求闭包。

#include <cstdio>
#include <vector>
#include <unordered_map>
#include <utility>
using namespace std;

static const int MAXB = 1 << 16;
static char ibuf[MAXB];
static int ipos = 0, ilen = 0;
static inline int gc() {
    if (ipos == ilen) { ilen = (int)fread(ibuf, 1, MAXB, stdin); ipos = 0; if (ilen <= 0) return -1; }
    return ibuf[ipos++];
}
static inline int readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}

int n, m, k;
vector<int> par, sz;
vector<unordered_map<int, int> > mp;   // 只在根上有意义: 类型 w -> 该根所代表的 ')' 目标(某一代表顶点)
vector<pair<int, int> > stk;           // 待合并的顶点对

int findr(int x) {
    while (par[x] != x) { par[x] = par[par[x]]; x = par[x]; }
    return x;
}

void uniteAll() {
    while (!stk.empty()) {
        int a = stk.back().first, b = stk.back().second;
        stk.pop_back();
        a = findr(a); b = findr(b);
        if (a == b) continue;
        if (sz[a] < sz[b]) { int t = a; a = b; b = t; }
        par[b] = a; sz[a] += sz[b];
        if (mp[a].size() < mp[b].size()) mp[a].swap(mp[b]);
        for (unordered_map<int, int>::iterator it = mp[b].begin(); it != mp[b].end(); ++it) {
            int t = it->first, r = it->second;
            unordered_map<int, int>::iterator jt = mp[a].find(t);
            if (jt == mp[a].end()) mp[a].insert(make_pair(t, r));
            else stk.push_back(make_pair(jt->second, r));
        }
        mp[b].clear();
    }
}

int main() {
    n = readInt(); m = readInt(); k = readInt();
    if (n <= 0) { printf("0\n"); return 0; }
    par.resize(n + 1); sz.assign(n + 1, 1);
    for (int i = 1; i <= n; ++i) par[i] = i;
    mp.resize(n + 1);
    stk.reserve(1024);
    for (int i = 0; i < m; ++i) {
        int u = readInt(), v = readInt(), w = readInt();
        unordered_map<int, int>::iterator it = mp[v].find(w);
        if (it == mp[v].end()) mp[v].insert(make_pair(w, u));
        else if (it->second != u) stk.push_back(make_pair(it->second, u));
    }
    uniteAll();
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
        if (findr(i) == i) { long long s = (long long)sz[i]; ans += s * (s - 1) / 2; }
    printf("%lld\n", ans);
    return 0;
}
