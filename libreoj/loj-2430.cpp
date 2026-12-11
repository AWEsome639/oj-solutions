#include <cstdio>
#include <climits>
#include <vector>
using namespace std;

static char line_[1000005];
static int pref[1000005];

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    scanf("%s", line_);
    for (int i = 0; i < n; ++i) pref[i + 1] = pref[i] + (line_[i] == 'p' ? 1 : -1);

    /* next container index strictly lower than pref[i] */
    vector<int> nxt(n + 2, n + 1);
    vector<int> st;
    st.reserve(n + 2);
    for (int i = n; i >= 0; --i) {
        while (!st.empty() && pref[st.back()] >= pref[i]) st.pop_back();
        nxt[i] = st.empty() ? n + 1 : st.back();
        st.push_back(i);
    }

    int sz = 1;
    while (sz < n + 2) sz <<= 1;
    vector<int> mx(2 * sz, INT_MIN), who(2 * sz, -1);
    for (int i = 0; i <= n; ++i) { mx[sz + i] = pref[i]; who[sz + i] = i; }
    for (int p = sz - 1; p >= 1; --p) {
        int a = 2 * p, b = 2 * p + 1;
        if (mx[a] > mx[b] || (mx[a] == mx[b] && who[a] > who[b])) { mx[p] = mx[a]; who[p] = who[a]; }
        else { mx[p] = mx[b]; who[p] = who[b]; }
    }

    int best = 0;
    for (int i = 0; i <= n; ++i) {
        int l = i, r = nxt[i] - 1;
        if (r < l) continue;
        int L = l + sz, R = r + sz, bv = INT_MIN, bp = -1;
        while (L <= R) {
            if (L & 1) {
                if (mx[L] > bv || (mx[L] == bv && who[L] > bp)) { bv = mx[L]; bp = who[L]; }
                ++L;
            }
            if (!(R & 1)) {
                if (mx[R] > bv || (mx[R] == bv && who[R] > bp)) { bv = mx[R]; bp = who[R]; }
                --R;
            }
            L >>= 1; R >>= 1;
        }
        if (bp - i > best) best = bp - i;
    }
    printf("%d\n", best);
    return 0;
}
