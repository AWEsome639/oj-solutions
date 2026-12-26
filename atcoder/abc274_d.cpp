#include <bits/stdc++.h>
using namespace std;

int main() {
    int N;
    long long x, y;
    scanf("%d %lld %lld", &N, &x, &y);
    vector<int> A(N);
    for (int i = 0; i < N; i++) scanf("%d", &A[i]);
    
    // Odd-indexed segments (1-based): A[0], A[2], A[4], ...
    // Even-indexed segments (1-based): A[1], A[3], A[5], ...
    
    // x-direction: A[0] is fixed as +A[0], then A[2], A[4], ... can be + or -
    // y-direction: A[1], A[3], A[5], ... can be + or -
    
    vector<int> x_items, y_items;
    for (int i = 2; i < N; i += 2) x_items.push_back(A[i]);
    for (int i = 1; i < N; i += 2) y_items.push_back(A[i]);
    
    long long Sx = 0;
    for (int v : x_items) Sx += v;
    long long Sy = 0;
    for (int v : y_items) Sy += v;
    
    // For x: need subset sum = (x - A[0] + Sx) / 2
    long long target_x = x - A[0] + Sx;
    // For y: need subset sum = (y + Sy) / 2
    long long target_y = y + Sy;
    
    if (target_x < 0 || target_x > 2 * Sx || target_x % 2 != 0) {
        printf("No\n");
        return 0;
    }
    if (target_y < 0 || target_y > 2 * Sy || target_y % 2 != 0) {
        printf("No\n");
        return 0;
    }
    
    target_x /= 2;
    target_y /= 2;
    
    // DP for x
    vector<bool> dp_x(Sx + 1, false);
    dp_x[0] = true;
    for (int v : x_items) {
        for (int s = Sx; s >= v; s--) {
            if (dp_x[s - v]) dp_x[s] = true;
        }
    }
    
    // DP for y
    vector<bool> dp_y(Sy + 1, false);
    dp_y[0] = true;
    for (int v : y_items) {
        for (int s = Sy; s >= v; s--) {
            if (dp_y[s - v]) dp_y[s] = true;
        }
    }
    
    if (dp_x[target_x] && dp_y[target_y]) {
        printf("Yes\n");
    } else {
        printf("No\n");
    }
    
    return 0;
}
