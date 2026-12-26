#include <bits/stdc++.h>
using namespace std;

int main() {
    long long R;
    cin >> R;
    
    long long total = 0;
    long long R2 = 4 * R * R;
    
    for (long long i = 0; i < R; i++) {
        long long a = 2 * i + 1;
        long long rem = R2 - a * a;
        if (rem < 0) break;
        
        // Find max j >= 0 such that (2j+1)^2 <= rem
        // 2j+1 <= sqrt(rem)
        // j <= (sqrt(rem) - 1) / 2
        
        long long b_max = (long long)sqrt((long double)rem);
        // Adjust b_max to be odd and satisfy b_max^2 <= rem
        if (b_max % 2 == 0) b_max--;
        while (b_max > 0 && b_max * b_max > rem) b_max -= 2;
        while ((b_max + 2) * (b_max + 2) <= rem) b_max += 2;
        
        if (b_max < 1) {
            // j = 0 might still work if 1 <= rem
            if (1 <= rem) {
                // j = 0 works
                if (i == 0) total += 1;
                else total += 2;
            }
            continue;
        }
        
        long long max_j = (b_max - 1) / 2;
        
        // j = 0 contributes
        if (i == 0) total += 1;
        else total += 2;
        
        // j = 1 to max_j contribute
        if (max_j >= 1) {
            if (i == 0) total += 2 * max_j;
            else total += 4 * max_j;
        }
    }
    
    cout << total << endl;
    return 0;
}
