#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    vector<int> x(n+1);
    for(int i=1;i<=n;++i) scanf("%d", &x[i]);
    int Q;
    scanf("%d", &Q);
    while(Q--) {
        int l, r;
        scanf("%d%d", &l, &r);
        int e_l = (l % 2 == 0) ? l : l+1;
        int e_r = (r % 2 == 0) ? r : r-1;
        int count = 0;
        if(e_l <= e_r) count = (e_r - e_l)/2 + 1;
        puts((count % 2) ? "Odd" : "Even");
    }
    return 0;
}