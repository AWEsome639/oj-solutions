#include <bits/stdc++.h>
using namespace std;
static long long ways[10];
int main() {
    long long s[3];
    int k;
    if (!(cin >> s[0] >> s[1] >> s[2] >> k)) return 0;
    map<int, long long> cur;
    cur[0] = 1;
    for (int d = 0; d < 3; d++) {
        map<int, long long> nx;
        map<int, long long> dim;
        if (s[d] == 1) dim[2] = 1;
        else if (s[d] == 2) dim[1] = 2;
        else { dim[0] = s[d] - 2; dim[1] = 2; }
        for (map<int, long long>::iterator it = cur.begin(); it != cur.end(); ++it)
            for (map<int, long long>::iterator jt = dim.begin(); jt != dim.end(); ++jt)
                nx[it->first + jt->first] += it->second * jt->second;
        cur = nx;
    }
    cout << cur[k] << "\n";
    return 0;
}
