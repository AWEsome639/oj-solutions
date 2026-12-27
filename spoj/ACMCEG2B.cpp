#include <bits/stdc++.h>
using namespace std;

// Fast input
void fast_scan(int &x) {
    x = 0;
    int c = getchar();
    int sign = 1;
    while (c != '-' && (c < '0' || c > '9')) c = getchar();
    if (c == '-') {
        sign = -1;
        c = getchar();
    }
    for (; c >= '0' && c <= '9'; c = getchar())
        x = x * 10 + (c - '0');
    x *= sign;
}

int main() {
    int n;
    fast_scan(n);
    unordered_map<long long, string> mp;
    for (int i = 0; i < n; ++i) {
        int a, b;
        char name[25];
        fast_scan(a);
        fast_scan(b);
        scanf("%s", name);
        // Combine a and b into a unique key
        long long key = ((long long)a + 1000000) * 2000001LL + (b + 1000000);
        mp[key] = name;
    }
    int t;
    fast_scan(t);
    for (int i = 0; i < t; ++i) {
        int a, b;
        fast_scan(a);
        fast_scan(b);
        long long key = ((long long)a + 1000000) * 2000001LL + (b + 1000000);
        printf("%s\n", mp[key].c_str());
    }
    return 0;
}
