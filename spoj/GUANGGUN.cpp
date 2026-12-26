#include <bits/stdc++.h>
using namespace std;
int main(){
    unsigned long long n;
    while(scanf("%llu",&n)==1){
        unsigned long long q=(n-1)/9, r=(n-1)%9+1;
        unsigned long long ans=81*q+r*r;
        printf("%llu\n",ans);
    }
    return 0;
}
