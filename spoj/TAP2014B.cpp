#include <bits/stdc++.h>
using namespace std;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    while (T--) {
        int N;
        scanf("%d", &N);
        string digits;
        int x = N;
        while (x > 0) {
            int r = x % 3;
            if (r == 0) { digits.push_back('0'); x /= 3; }
            else if (r == 1) { digits.push_back('+'); x = (x - 1) / 3; }
            else { digits.push_back('-'); x = (x + 1) / 3; }
        }
        reverse(digits.begin(), digits.end());
        out += digits;
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
