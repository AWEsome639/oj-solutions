#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    cin >> n >> m;
    double min_price = 1e18;
    for (int i = 0; i < n; ++i) {
        double a, b;
        cin >> a >> b;
        min_price = min(min_price, a / b);
    }
    printf("%.10f\n", m * min_price);
    return 0;
}