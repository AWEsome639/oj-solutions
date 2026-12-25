#include <bits/stdc++.h>
// Find the largest square number not exceeding N

int main() {
    int N;
    std::cin >> N;
    // Binary search for largest integer x such that x*x <= N
    int left = 0, right = N, ans = 0;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        // To avoid overflow, use 1LL * mid * mid
        if (1LL * mid * mid <= N) {
            ans = mid;
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    std::cout << 1LL * ans * ans << std::endl;
    return 0;
}
