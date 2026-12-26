#include <bits/stdc++.h>
using namespace std;
int main(){
    int t;
    if(scanf("%d",&t)!=1) return 0;
    while(t--){
        int n; scanf("%d",&n);
        int ans=n>=2 ? n-2 : 0;
        if(ans<0) ans=0;
        printf("%d\n",ans);
    }
    return 0;
}
