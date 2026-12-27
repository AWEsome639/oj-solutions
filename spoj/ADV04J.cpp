#include <bits/stdc++.h>
using namespace std;
int main(){
    int t;
    if(scanf("%d",&t)!=1) return 0;
    while(t--){
        int n; scanf("%d",&n);
        int pwr=1, lg=0;
        while(pwr<n){ pwr<<=1; lg++; }
        printf("%d\n", 1+lg);
    }
    return 0;
}
