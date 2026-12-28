#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int T;
    cin >> T;
    while (T--) {
        long long Xr, Xi, Br, Bi;
        cin >> Xr >> Xi >> Br >> Bi;
        
        long long N = Br * Br + Bi * Bi;
        long long M = (long long)floor(sqrt((double)N));
        if (M * M == N) M--;
        
        vector<long long> digits;
        long long x = Xr, y = Xi;
        bool ok = true;
        
        for (int step = 0; step <= 100; ++step) {
            if (x == 0 && y == 0) break;
            if (step == 100) { ok = false; break; }
            
            long long found = -1;
            for (long long a = 0; a <= M; ++a) {
                long long dx = x - a;
                long long re = dx * Br + y * Bi;
                long long im = y * Br - dx * Bi;
                if (re % N == 0 && im % N == 0) {
                    found = a;
                    break;
                }
            }
            if (found == -1) { ok = false; break; }
            
            long long dx = x - found;
            long long nx = (dx * Br + y * Bi) / N;
            long long ny = (y * Br - dx * Bi) / N;
            x = nx;
            y = ny;
            digits.push_back(found);
        }
        
        if (!ok) {
            cout << "The code cannot be decrypted.\n";
        } else {
            if (digits.empty()) {
                cout << "0\n";
            } else {
                for (int i = (int)digits.size() - 1; i >= 0; --i) {
                    if (i != (int)digits.size() - 1) cout << ',';
                    cout << digits[i];
                }
                cout << '\n';
            }
        }
    }
    return 0;
}
