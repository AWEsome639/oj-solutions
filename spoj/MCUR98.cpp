#include <bits/stdc++.h>
using namespace std;
int main() {
    const int LIM = 1000000;
    vector<unsigned char> generated(LIM, 0);
    for (int n = 1; n < LIM; ++n) {
        int d = n, x = n;
        while (x > 0) { d += x % 10; x /= 10; }
        if (d < LIM) generated[d] = 1;
    }
    // Buffer output for speed
    string out;
    out.reserve(1200000);
    for (int i = 1; i < LIM; ++i) {
        if (!generated[i]) {
            out += to_string(i);
            out.push_back('\n');
        }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
