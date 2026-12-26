#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    if (scanf("%d", &t) != 1) return 0;
    string out;
    while (t--) {
        long long N;
        scanf("%lld", &N);
        if (N % 2 == 0) out += "Thankyou Shaktiman\n";
        else out += "Sorry Shaktiman\n";
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
