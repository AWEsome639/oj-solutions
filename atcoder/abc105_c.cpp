#include <bits/stdc++.h>
// Base -2 representation
// Input: integer N
// Output: string of 0/1, base -2 representation

int main() {
    int N;
    std::cin >> N;
    if (N == 0) {
        std::cout << "0\n";
        return 0;
    }
    std::string res;
    int n = N;
    while (n != 0) {
        int rem = n % -2;
        n /= -2;
        if (rem < 0) {
            rem += 2;
            n += 1;
        }
        res += char('0' + rem);
    }
    std::reverse(res.begin(), res.end());
    std::cout << res << '\n';
    return 0;
}
