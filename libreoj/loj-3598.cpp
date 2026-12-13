#include <bits/stdc++.h>
using namespace std;

int main() {
    char buf[300005];
    scanf("%s", buf);
    string s = buf;
    int n = s.size();
    long long A = 0, B = 0, C = 0;

    // Case 1: all three present with equal counts.
    map<pair<long long, long long>, long long> m1;
    m1[{0, 0}] = 1;
    long long ans = 0;
    for (int i = 0; i < n; i++) {
        if (s[i] == 'a') A++;
        else if (s[i] == 'b') B++;
        else C++;
        pair<long long, long long> key = {A - B, A - C};
        ans += m1[key];
        m1[key]++;
    }

    // Case 2: only a and b, equal counts, no c.
    long long a = 0, b = 0, c = 0;
    map<long long, long long> m2;
    m2[0] = 1;
    for (int i = 0; i < n; i++) {
        if (s[i] == 'c') { m2.clear(); m2[0] = 1; a = b = 0; continue; }
        if (s[i] == 'a') a++; else b++;
        long long d = a - b;
        ans += m2[d];
        m2[d]++;
    }

    // Case 3: only a and c, equal counts, no b.
    a = 0; c = 0;
    map<long long, long long> m3;
    m3[0] = 1;
    for (int i = 0; i < n; i++) {
        if (s[i] == 'b') { m3.clear(); m3[0] = 1; a = c = 0; continue; }
        if (s[i] == 'a') a++; else c++;
        long long d = a - c;
        ans += m3[d];
        m3[d]++;
    }

    // Case 4: only b and c, equal counts, no a.
    b = 0; c = 0;
    map<long long, long long> m4;
    m4[0] = 1;
    for (int i = 0; i < n; i++) {
        if (s[i] == 'a') { m4.clear(); m4[0] = 1; b = c = 0; continue; }
        if (s[i] == 'b') b++; else c++;
        long long d = b - c;
        ans += m4[d];
        m4[d]++;
    }

    // Case 5: substrings of a single repeated character.
    for (int i = 0; i < n; ) {
        int j = i;
        while (j < n && s[j] == s[i]) j++;
        long long len = j - i;
        ans += len * (len + 1) / 2;
        i = j;
    }

    printf("%lld\n", ans);
    return 0;
}
// Time: O(n log n), Memory: O(n)
