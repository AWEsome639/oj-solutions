#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    vector<double> x(n), r(n), R(n);
    for (int i = 0; i < n; i++) {
        scanf("%lf %lf", &x[i], &r[i]);
    }
    vector<int> st;
    for (int i = 0; i < n; i++) {
        double rad = r[i];
        while (!st.empty()) {
            int j = st.back();
            double dx = x[i] - x[j];
            double cand = dx * dx / (4.0 * R[j]);
            rad = min(rad, cand);
            if (rad + 1e-12 >= R[j]) {
                st.pop_back();
            } else {
                break;
            }
        }
        R[i] = rad;
        st.push_back(i);
    }
    for (int i = 0; i < n; i++) {
        printf("%.3f\n", R[i]);
    }
    return 0;
}
// Time: O(n), Memory: O(n)
