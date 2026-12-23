#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    for (int a = 2; a <= 100; ++a) {
        int a3 = a * a * a;

        for (int b = 2; b < a; ++b) {
            int b3 = b * b * b;
            if (b3 * 3 > a3) break;

            for (int c = b; c < a; ++c) {
                int c3 = c * c * c;
                if (b3 + c3 * 2 > a3) break;

                for (int d = c; d < a; ++d) {
                    int d3 = d * d * d;
                    int sum = b3 + c3 + d3;

                    if (sum == a3) {
                        cout << "Cube = " << a
                             << ", Triple = (" << b << "," << c << "," << d << ")\n";
                    } else if (sum > a3) {
                        break;
                    }
                }
            }
        }
    }

    return 0;
}
