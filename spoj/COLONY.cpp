#include <bits/stdc++.h>
using namespace std;
int main() {
    int Y;
    unsigned long long P;
    if (!(cin >> Y >> P)) return 0;
    int bit = (__builtin_popcountll(P) & 1) ^ (Y & 1);
    cout << (bit ? "blue" : "red") << '\n';
    return 0;
}
