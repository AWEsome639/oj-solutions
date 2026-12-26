#include <bits/stdc++.h>
using namespace std;
int main(){
    int t;
    if(scanf("%d",&t)!=1) return 0;
    char posChar[5]={'W','A','A','M','W'};
    char dirChar[5]={'L','L','R','R','R'};
    while(t--){
        long long n; scanf("%lld",&n);
        if(n==1){ puts("poor conductor"); continue; }
        long long r=(n-2)/5+1;
        int off=(int)((n-2)%5);
        int idx=(r%2==1)? off : 4-off;
        printf("%lld %c %c\n", r, posChar[idx], dirChar[idx]);
    }
    return 0;
}
