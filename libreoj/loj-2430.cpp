#include <bits/stdc++.h>
using namespace std;

static char s[1000005];

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    scanf("%s", s);

    /* prefix sums: orange ('p') = +1, apple ('j') = -1 */
    vector<int> ps(n + 1);
    ps[0] = 0;
    for (int i = 0; i < n; ++i) ps[i + 1] = ps[i] + (s[i] == 'p' ? 1 : -1);

    /* next position with strictly smaller prefix sum */
    vector<int> ns(n + 2, n + 1);
    vector<int> st;
    st.reserve(n + 1);
    for (int i = n; i >= 0; --i) {
        while (!st.empty() && ps[st.back()] >= ps[i]) st.pop_back();
        ns[i] = st.empty() ? n + 1 : st.back();
        st.push_back(i);
    }

    /* segment tree: maximum, and rightmost position of the maximum */
    int base = 1;
    while (base < n + 1) base <<= 1;
    vector<int> mx(2 * base, INT_MIN), pos(2 * base, -1);
    for (int i = 0; i <= n; ++i) { mx[base + i] = ps[i]; pos[base + i] = i; }
    for (int i = base - 1; i >= 1; --i) {
        if (mx[2 * i + 1] >= mx[2 * i]) { mx[i] = mx[2 * i + 1]; pos[i] = pos[2 * i + 1]; }
        else { mx[i] = mx[2 * i]; pos[i] = pos[2 * i]; }
    }

    int ans = 0;
    for (int L = 0; L < n; ++L) {
        int r = ns[L] - 1;              /* farthest allowed right end */
        int l = L + base, rr = r + base + 1;
        int bestv = INT_MIN, bestp = -1;
        while (l < rr) {
            if (l & 1) {
                if (mx[l] > bestv || (mx[l] == bestv && pos[l] > bestp)) { bestv = mx[l]; bestp = pos[l]; }
                ++l;
            }
            if (rr & 1) {
                --rr;
                if (mx[rr] > bestv || (mx[rr] == bestv && pos[rr] > bestp)) { bestv = mx[rr]; bestp = pos[rr]; }
            }
            l >>= 1; rr >>= 1;
        }
        if (bestp - L > ans) ans = bestp - L;
    }

    printf("%d\n", ans);
    return 0;
}
