#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<long long> x(n);
    vector<long double> r(n), R(n);
    for (int i = 0; i < n; ++i) {
        long long xi, ri;
        scanf("%lld %lld", &xi, &ri);
        x[i] = xi;
        r[i] = (long double)ri;
    }
    vector<int> st;
    st.reserve(n);
    for (int i = 0; i < n; ++i) {
        long double rad = r[i];
        while (!st.empty()) {
            int j = st.back();
            long double dx = (long double)(x[i] - x[j]);
            long double cand = dx * dx / (4.0L * R[j]);
            if (cand < rad) rad = cand;
            if (rad >= R[j]) st.pop_back();
            else break;
        }
        R[i] = rad;
        st.push_back(i);
    }
    for (int i = 0; i < n; ++i) printf("%.9Lf\n", R[i]);
    return 0;
}
