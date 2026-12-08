#include <cstdio>
#include <vector>
#include <unordered_set>
#include <algorithm>
#include <utility>

using namespace std;

static int n, m;
static vector<int> par, gsz;
static vector<vector<int> > mem;
static vector<unordered_set<int> > E, O, I;
static long long ans = 0;

static int findRoot(int x) {
    while (par[x] != x) { par[x] = par[par[x]]; x = par[x]; }
    return x;
}

/* merge group a into group b (a,b roots, a!=b), b becomes root */
static void mergeInto(int a, int b, vector<pair<int,int> > &stk) {
    if (gsz[a] > gsz[b]) { int t = a; a = b; b = t; }
    int sa = gsz[a], sb = gsz[b];
    long long ca = (long long)E[a].size();
    long long cb = (long long)E[b].size();

    par[a] = b;
    gsz[b] = sa + sb;

    /* E: G's follower set = (E[a] | E[b]) \ (a|b) */
    for (int i = 0; i < (int)mem[a].size(); ++i) E[b].erase(mem[a][i]);
    for (unordered_set<int>::iterator it = E[a].begin(); it != E[a].end(); ++it)
        if (findRoot(*it) != b) E[b].insert(*it);
    long long c = (long long)E[b].size();

    ans += 2LL * sa * sb + (long long)(sa + sb) * c - ca * sa - cb * sb;

    /* O/I: drop internal relations, relabel neighbours a -> b */
    O[a].erase(b); I[a].erase(b); O[b].erase(a); I[b].erase(a);

    vector<int> oa(O[a].begin(), O[a].end());
    vector<int> ia(I[a].begin(), I[a].end());
    for (int i = 0; i < (int)oa.size(); ++i) { I[oa[i]].erase(a); I[oa[i]].insert(b); }
    for (int i = 0; i < (int)ia.size(); ++i) { O[ia[i]].erase(a); O[ia[i]].insert(b); }
    for (int i = 0; i < (int)oa.size(); ++i) O[b].insert(oa[i]);
    for (int i = 0; i < (int)ia.size(); ++i) I[b].insert(ia[i]);
    O[a].clear(); I[a].clear(); E[a].clear();

    mem[b].insert(mem[b].end(), mem[a].begin(), mem[a].end());
    vector<int>().swap(mem[a]);

    /* new mutual relations caused by the union */
    for (int i = 0; i < (int)oa.size(); ++i)
        if (I[b].count(oa[i])) stk.push_back(make_pair(oa[i], b));
    for (int i = 0; i < (int)ia.size(); ++i)
        if (O[b].count(ia[i])) stk.push_back(make_pair(ia[i], b));
}

static inline int readInt() {
    int c = getchar_unlocked();
    while (c != '-' && (c < '0' || c > '9')) c = getchar_unlocked();
    int s = 0;
    while (c >= '0' && c <= '9') { s = s * 10 + (c - '0'); c = getchar_unlocked(); }
    return s;
}

int main() {
    n = readInt(); m = readInt();
    par.resize(n); gsz.assign(n, 1);
    mem.resize(n); E.resize(n); O.resize(n); I.resize(n);
    for (int i = 0; i < n; ++i) { par[i] = i; mem[i].push_back(i); }

    vector<pair<int,int> > stk;
    for (int day = 0; day < m; ++day) {
        int a = readInt() - 1, b = readInt() - 1;
        int A = findRoot(a), B = findRoot(b);
        if (A == B) { printf("%lld\n", ans); continue; }
        if (E[B].count(a)) { printf("%lld\n", ans); continue; }   /* a already follows b */
        if (O[B].count(A)) {                                        /* b's group follows a's group: merge */
            O[A].insert(B); I[B].insert(A);                          /* the new relation a->B (edge itself) */
            stk.clear();
            stk.push_back(make_pair(A, B));
            while (!stk.empty()) {
                pair<int,int> pr = stk.back(); stk.pop_back();
                int x = findRoot(pr.first), y = findRoot(pr.second);
                if (x == y) continue;
                if (O[y].count(x) && I[y].count(x)) mergeInto(x, y, stk);
            }
        } else {
            E[B].insert(a); O[A].insert(B); I[B].insert(A);
            ans += gsz[B];
        }
        printf("%lld\n", ans);
    }
    return 0;
}
