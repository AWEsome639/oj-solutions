#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int T;
    scanf("%d", &T);
    while (T--) {
        long long H, A;
        scanf("%lld %lld", &H, &A);
        long long H2 = H * H;
        long long fourA = 4 * A;
        if (fourA > H2) {
            // Impossible case
            puts("-1");
            continue;
        }
        double s = sqrt((double)H2 + (double)fourA);
        double d = sqrt((double)H2 - (double)fourA);
        double a = (s + d) / 2.0;
        double b = (s - d) / 2.0;
        double arr[3] = {a, b, (double)H};
        sort(arr, arr + 3);
        printf("%.6f %.6f %.6f\n", arr[0], arr[1], arr[2]);
    }
    return 0;
}
