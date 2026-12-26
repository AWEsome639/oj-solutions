#include <bits/stdc++.h>
using namespace std;
int main(){
    double ans[1001];
    double h=0.0;
    ans[0]=0.0;
    for(int n=1;n<=1000;n++){
        h += 1.0/n;
        ans[n]=n*h;
    }
    int t;
    if(scanf("%d",&t)!=1) return 0;
    while(t--){
        int n; scanf("%d",&n);
        printf("%.2f\n", ans[n]);
    }
    return 0;
}
