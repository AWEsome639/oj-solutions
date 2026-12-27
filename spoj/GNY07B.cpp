#include <bits/stdc++.h>
using namespace std;

// main function
int main() {
    int N;
    cin >> N;
    for (int i = 1; i <= N; ++i) {
        double x;
        string u;
        cin >> x >> u;
        double res = 0.0;
        string out_unit;
        if (u == "kg") {
            res = x * 2.2046;
            out_unit = "lb";
        } else if (u == "lb") {
            res = x * 0.4536;
            out_unit = "kg";
        } else if (u == "l") {
            res = x * 0.2642;
            out_unit = "g";
        } else if (u == "g") {
            res = x * 3.7854;
            out_unit = "l";
        }
        cout << i << " " << fixed << setprecision(4) << res << " " << out_unit << endl;
    }
    return 0;
}
