#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    scanf("%d", &T);
    while(T--) {
        int n;
        scanf("%d", &n);
        vector<int> res;
        int x = n;
        for(int i = 2; i*i <= x; ++i) {
            while(n % i == 0) {
                res.push_back(i);
                n /= i;
            }
        }
        if(n > 1)
            res.push_back(n);
        for(size_t i=0; i<res.size(); ++i) {
            if(i) putchar(' ');
            printf("%d", res[i]);
        }
        putchar('\n');
    }
    return 0;
}