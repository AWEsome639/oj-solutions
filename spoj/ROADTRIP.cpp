#include <cstdio>
#include <vector>
using namespace std;

int main() {
    int T;
    scanf("%d", &T);
    while (T--) {
        int N;
        long long C;
        scanf("%d %lld", &N, &C);

        vector<long long> p(N + 1);
        p[0] = 0;
        for (int i = 1; i <= N; i++) scanf("%lld", &p[i]);
        vector<long long> c(N);
        for (int i = 0; i < N; i++) scanf("%lld", &c[i]);

        /* nxt[i]: first station to the right whose fuel price is strictly lower */
        vector<int> nxt(N, -1);
        vector<int> st;
        for (int i = N - 1; i >= 0; i--) {
            while (!st.empty() && c[st.back()] >= c[i]) st.pop_back();
            if (!st.empty()) nxt[i] = st.back();
            st.push_back(i);
        }

        long long fuel = 0, ans = 0;
        for (int i = 0; i < N; i++) {
            long long seg = p[i + 1] - p[i];
            int j = nxt[i];
            if (j != -1 && p[j] - p[i] <= C) {
                long long need = p[j] - p[i];
                if (fuel < need) { ans += (need - fuel) * c[i]; fuel = need; }
            } else {
                long long fill = C;
                if (p[N] - p[i] < fill) fill = p[N] - p[i];
                ans += (fill - fuel) * c[i];
                fuel = fill;
            }
            fuel -= seg;
        }
        printf("%lld\n", ans);
    }
    return 0;
}
