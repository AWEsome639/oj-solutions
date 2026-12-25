#include <bits/stdc++.h>
using namespace std;

// main function
int main() {
    int N;
    cin >> N;
    double total = 0.0;
    for (int i = 0; i < N; ++i) {
        string s;
        double x;
        cin >> x >> s;
        if (s == "JPY") {
            total += x;
        } else if (s == "BTC") {
            total += x * 380000.0;
        }
    }
    // Output with enough precision
    cout << fixed << setprecision(10) << total << endl;
    return 0;
}
