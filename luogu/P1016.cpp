// P1016 [NOIP 1999 普及组/提高组] 旅行家的预算
// 贪心：在站 i，找到射程内第一个比 p[i] 便宜的站 j
//   有：只买够到 j 的油；无：把油箱加满
// 然后开到下一站，扣掉这一段耗油
#include <cstdio>
#include <cmath>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    double S, C, L, P0;
    int N;
    if (scanf("%lf %lf %lf %lf %d", &S, &C, &L, &P0, &N) != 5) return 0;

    vector<pair<double, double> > st;  // (距离, 油价)
    st.push_back(make_pair(0.0, P0));
    for (int i = 0; i < N; ++i) {
        double d, p;
        if (scanf("%lf %lf", &d, &p) != 2) return 0;
        st.push_back(make_pair(d, p));
    }
    st.push_back(make_pair(S, 0.0));  // 终点，油价 0（必比任何站便宜）

    struct Less {
        bool operator()(const pair<double, double> &a, const pair<double, double> &b) const {
            if (fabs(a.first - b.first) > 1e-9) return a.first < b.first;
            return a.second < b.second;
        }
    };
    sort(st.begin(), st.end(), Less());

    const double EPS = 1e-9;
    const double maxd = C * L;
    const int m = static_cast<int>(st.size()) - 1;  // 终点下标

    // 相邻两站超出射程 -> 无解
    for (int i = 0; i < m; ++i) {
        if (st[i + 1].first - st[i].first > maxd + EPS) {
            printf("No Solution\n");
            return 0;
        }
    }

    double ans = 0.0, fuel = 0.0;  // ans: 总花费；fuel: 当前油量（升）
    for (int i = 0; i < m; ) {
        int j = -1;
        for (int k = i + 1; k <= m; ++k) {
            if (st[k].first - st[i].first > maxd + EPS) break;
            if (st[k].second < st[i].second - 1e-12) { j = k; break; }
        }
        if (j != -1) {
            double need = (st[j].first - st[i].first) / L;
            if (need > fuel) {
                ans += (need - fuel) * st[i].second;
                fuel = need;
            }
        } else {
            ans += (C - fuel) * st[i].second;
            fuel = C;
        }
        fuel -= (st[i + 1].first - st[i].first) / L;
        if (fuel < 0) fuel = 0;
        ++i;
    }

    printf("%.2f\n", ans);
    return 0;
}
