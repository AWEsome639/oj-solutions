#include <bits/stdc++.h>
using namespace std;

/* Each node keeps the multiset of segment sizes used inside its subtree.
   Merging two children: the sorted lists are combined element-wise with max
   (largest with largest, and so on); afterwards M[u] is inserted as a new
   segment, because u cannot share a segment with any descendant.
   Small-to-large merging keeps it at O(n log^2 n). */

static const int MAXN = 200005;
vector<int> ch[MAXN];
long long M[MAXN];
multiset<long long>* S[MAXN];

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 1; i <= n; ++i) scanf("%lld", &M[i]);
    for (int i = 2; i <= n; ++i) {
        int f;
        scanf("%d", &f);
        ch[f].push_back(i);
    }
    for (int u = 1; u <= n; ++u) S[u] = nullptr;
    /* children always have larger indices than their parent, so a decreasing
       sweep is a valid post-order */
    for (int u = n; u >= 1; --u) {
        int big = -1;
        size_t bestSize = 0;
        for (size_t i = 0; i < ch[u].size(); ++i) {
            int v = ch[u][i];
            if (S[v] && S[v]->size() > bestSize) { bestSize = S[v]->size(); big = v; }
        }
        if (big != -1) {
            S[u] = S[big];
            for (size_t i = 0; i < ch[u].size(); ++i) {
                int v = ch[u][i];
                if (v == big || !S[v]) continue;
                multiset<long long>& A = *S[u];
                multiset<long long>& B = *S[v];
                std::vector<long long> tmp;
                tmp.reserve(B.size());
                while (!B.empty()) {
                    multiset<long long>::iterator itB = B.end(); --itB;
                    long long bv = *itB;
                    B.erase(itB);
                    if (!A.empty()) {
                        multiset<long long>::iterator itA = A.end(); --itA;
                        long long av = *itA;
                        A.erase(itA);
                        tmp.push_back(av > bv ? av : bv);
                    } else {
                        tmp.push_back(bv);
                    }
                }
                for (size_t z = 0; z < tmp.size(); ++z) A.insert(tmp[z]);
                delete S[v];
                S[v] = nullptr;
            }
        } else {
            S[u] = new multiset<long long>();
        }
        S[u]->insert(M[u]);
    }
    long long ans = 0;
    for (multiset<long long>::iterator it = S[1]->begin(); it != S[1]->end(); ++it) ans += *it;
    printf("%lld\n", ans);
    return 0;
}
