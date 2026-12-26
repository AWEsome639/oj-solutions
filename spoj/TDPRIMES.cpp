#include <bits/stdc++.h>
using namespace std;

int main() {
    const int LIMIT = 100000000;
    vector<bool> comp(LIMIT / 2 + 2, false);
    for (long long i = 3; i * i <= LIMIT; i += 2) {
        if (!comp[(size_t)(i >> 1)]) {
            long long step = i << 1;
            for (long long j = i * i; j <= LIMIT; j += step) {
                comp[(size_t)(j >> 1)] = true;
            }
        }
    }
    string out;
    out.reserve(700000);
    out += "2\n";
    int cnt = 1;
    for (long long v = 3; v <= LIMIT; v += 2) {
        if (!comp[(size_t)(v >> 1)]) {
            cnt++;
            if (cnt % 100 == 1) {
                out += to_string(v);
                out.push_back('\n');
            }
        }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
