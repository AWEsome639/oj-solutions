#include <bits/stdc++.h>

int main() {
    int t;
    if (!(std::cin >> t)) return 0;
    std::string out;
    for (int i = 0; i < t; ++i) {
        long long n;
        if (!(std::cin >> n)) break;
        long long tmp = n;
        bool magic = (n > 0);
        if (n <= 0) {
            out += "no\n";
            continue;
        }
        while (tmp > 0) {
            int d = static_cast<int>(tmp % 10);
            tmp /= 10;
            if (d == 0) continue;
            if (n % d != 0) {
                magic = false;
                break;
            }
        }
        out += magic ? "yes\n" : "no\n";
    }
    std::cout << out;
    return 0;
}
