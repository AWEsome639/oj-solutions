#include <cstdio>
#include <vector>

/* Every vertex has exactly one outgoing edge: a functional graph.
   ans[u] = sum over the distinct vertices met on the walk from u.
   The walk ends by entering a cycle or by meeting a solved vertex. */
int main() {
    int n;
    scanf("%d", &n);
    std::vector<long long> val(n);
    std::vector<int> nxt(n);
    for (int i = 0; i < n; ++i) scanf("%lld", &val[i]);
    for (int i = 0; i < n; ++i) { scanf("%d", &nxt[i]); --nxt[i]; }

    std::vector<long long> ans(n, 0);
    std::vector<char> state(n, 0);   /* 0 unseen, 1 on stack, 2 solved */
    std::vector<int> pos(n, -1);
    std::vector<int> stk;

    for (int s = 0; s < n; ++s) {
        if (state[s]) continue;
        stk.clear();
        int u = s;
        while (state[u] == 0) {
            state[u] = 1;
            pos[u] = (int)stk.size();
            stk.push_back(u);
            u = nxt[u];
        }
        if (state[u] == 1) {
            /* the stack suffix starting at u is a cycle */
            int start = pos[u];
            long long cyc = 0;
            for (int k = start; k < (int)stk.size(); ++k) cyc += val[stk[k]];
            for (int k = start; k < (int)stk.size(); ++k) {
                ans[stk[k]] = cyc;
                state[stk[k]] = 2;
            }
            for (int k = start - 1; k >= 0; --k) {
                ans[stk[k]] = val[stk[k]] + ans[nxt[stk[k]]];
                state[stk[k]] = 2;
            }
        } else {
            for (int k = (int)stk.size() - 1; k >= 0; --k) {
                ans[stk[k]] = val[stk[k]] + ans[nxt[stk[k]]];
                state[stk[k]] = 2;
            }
        }
    }

    for (int i = 0; i < n; ++i) printf("%lld\n", ans[i]);
    return 0;
}
