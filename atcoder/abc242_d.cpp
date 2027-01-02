#include <bits/stdc++.h>
using namespace std;

int main() {
    string S;
    if (!(cin >> S)) return 0;
    int Q;
    cin >> Q;
    string out;
    const char *ABC = "ABC";
    while (Q--) {
        unsigned long long t, k;
        cin >> t >> k;
        long long off = 0;
        while (t > 0 && k > 1) {
            if (k & 1ULL) off += 1;
            else off -= 1;
            k = (k + 1) / 2;
            t--;
        }
        if (t > 0) off += (long long)(t % 3);
        long long v = ((S[(size_t)(k - 1)] - 'A') + off) % 3;
        if (v < 0) v += 3;
        out += ABC[v];
        out += '\n';
    }
    fputs(out.c_str(), stdout);
    return 0;
}
