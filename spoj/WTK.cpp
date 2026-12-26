#include <bits/stdc++.h>
using namespace std;
int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    while(T--){
        int n; scanf("%d",&n);
        int s=0;
        for(int k=n-1;k>=1;k--){
            int m=n-k+1;
            s=(s+k)%m;
        }
        printf("%d\n", s+1);
    }
    return 0;
}
