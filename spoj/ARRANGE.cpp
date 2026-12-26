#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    out.reserve(1 << 20);
    while (T--) {
        int n;
        scanf("%d", &n);
        int ones = 0;
        vector<long long> rest;
        rest.reserve(n);
        for (int i = 0; i < n; i++) {
            long long x;
            scanf("%lld", &x);
            if (x == 1) ones++;
            else rest.push_back(x);
        }
        vector<long long> ans;
        ans.reserve(n);
        for (int i = 0; i < ones; i++) ans.push_back(1);
        if (rest.size() == 2 && ((rest[0] == 2 && rest[1] == 3) || (rest[0] == 3 && rest[1] == 2))) {
            ans.push_back(2);
            ans.push_back(3);
        } else {
            sort(rest.begin(), rest.end(), greater<long long>());
            for (size_t i = 0; i < rest.size(); i++) ans.push_back(rest[i]);
        }
        for (size_t i = 0; i < ans.size(); i++) {
            if (i) out.push_back(' ');
            out += to_string(ans[i]);
        }
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
