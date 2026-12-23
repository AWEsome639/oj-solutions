#include <bits/stdc++.h>
using namespace std;
int main() {
    int t;
    if (scanf("%d", &t) != 1) return 0;
    string out;
    while (t--) {
        unsigned long long n;
        scanf("%llu", &n);
        if (n % 3ULL == 0) out += "Ritu\n";
        else out += "Hemlata\n";
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
