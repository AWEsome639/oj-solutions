#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int B, P;
    while (cin >> B >> P) {
        if (B == 0 && P == 0) break;
        B = -B; // B is given as negative
        
        vector<int> C(B), T(B);
        for (int i = 0; i < B; ++i) {
            cin >> C[i] >> T[i];
        }
        
        vector<int> waiting(B, 0);
        waiting[0] = P;
        vector<bool> busy(B, false);
        vector<int> remain(B, 0);
        vector<int> usize(B, 0);
        int crossed = 0;
        int time = 0;
        
        auto startAll = [&]() {
            for (int b = 0; b < B; ++b) {
                if (!busy[b] && waiting[b] > 0) {
                    int take = min(C[b], waiting[b]);
                    waiting[b] -= take;
                    busy[b] = true;
                    remain[b] = T[b];
                    usize[b] = take;
                }
            }
        };
        
        startAll();
        
        while (crossed < P) {
            ++time;
            for (int b = 0; b < B; ++b) {
                if (busy[b]) {
                    --remain[b];
                    if (remain[b] == 0) {
                        busy[b] = false;
                        if (b == B - 1) {
                            crossed += usize[b];
                        } else {
                            waiting[b + 1] += usize[b];
                        }
                    }
                }
            }
            startAll();
        }
        
        cout << time << "\n";
    }
    
    return 0;
}
