#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    cin >> T;
    while(T--) {
        int n;
        cin >> n;
        vector<double> a(n);
        double sum = 0.0, sum_log = 0.0, sum_inv = 0.0;
        for(int i = 0; i < n; ++i) {
            cin >> a[i];
            sum += a[i];
            sum_log += log(a[i]);
            sum_inv += 1.0 / a[i];
        }
        double A = sum / n;
        double G = exp(sum_log / n);
        double H = n / sum_inv;
        cout << fixed << setprecision(9) << A << " " << G << " " << H << endl;
    }
    return 0;
}