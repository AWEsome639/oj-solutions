#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const int MAXN = 20000;
    static double logfact[2 * MAXN + 1];

    logfact[0] = 0.0;
    for (int i = 1; i <= 2 * MAXN; ++i) {
        logfact[i] = logfact[i - 1] + log((double)i);
    }

    int n;
    double p;
    int caseNo = 0;

    cout.setf(ios::fixed);
    cout << setprecision(6);

    while (cin >> n >> p) {
        ++caseNo;
        double q = 1.0 - p;
        double answer;

        if (p <= 0.0 || q <= 0.0) {
            answer = (double)n;
        } else {
            double lp = log(p);
            double lq = log(q);
            vector<double> terms;
            terms.reserve(2 * n);

            double mx = -1e300;

            for (int k = 1; k <= n; ++k) {
                double logChoose = logfact[2 * n - k] - logfact[n] - logfact[n - k];
                double base = logChoose + log((double)k);

                double t1 = base + (double)(n + 1) * lp + (double)(n - k) * lq;
                double t2 = base + (double)(n + 1) * lq + (double)(n - k) * lp;

                terms.push_back(t1);
                terms.push_back(t2);

                if (t1 > mx) mx = t1;
                if (t2 > mx) mx = t2;
            }

            double sum = 0.0;
            for (double t : terms) {
                sum += exp(t - mx);
            }

            answer = exp(mx) * sum;
        }

        cout << "Case " << caseNo << ": " << answer << "\n";
    }

    return 0;
}
