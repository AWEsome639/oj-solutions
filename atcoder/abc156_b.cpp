#include <bits/stdc++.h>
// Count the number of digits of N in base K

int main() {
    int N, K;
    std::cin >> N >> K;
    int cnt = 0;
    // Keep dividing N by K until N becomes 0
    do {
        N /= K;
        cnt++;
    } while (N > 0);
    std::cout << cnt << std::endl;
    return 0;
}
