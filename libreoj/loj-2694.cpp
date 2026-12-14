#include <bits/stdc++.h>
using namespace std;

static const int MAX = 1000000;

int main() {
    int m;
    scanf("%d", &m);
    vector<char> voucher(MAX + 1, 0);
    for (int i = 0; i < m; i++) {
        int b;
        scanf("%d", &b);
        voucher[b] = 1;
    }
    int n;
    scanf("%d", &n);
    vector<int> ans;
    vector<char> used(MAX + 1, 0);
    long long cust = 0;
    for (int day = 0; day < n; day++) {
        int a;
        scanf("%d", &a);
        int cnt = a;
        for (int mult = a; cnt > 0; mult += a) {
            if (mult > MAX) break;
            if (used[mult]) continue;
            used[mult] = 1;
            cust++;
            cnt--;
            if (voucher[mult]) ans.push_back((int)cust);
        }
        // remaining packages are beyond MAX, no voucher possible
        cust += cnt;
    }
    printf("%d\n", (int)ans.size());
    for (int x : ans) printf("%d\n", x);
    return 0;
}
// Time: O(MAX + total bought multiples scan), Memory: O(MAX)
