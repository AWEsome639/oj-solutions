#include <bits/stdc++.h>
using namespace std;
int main(){
    static double H[100001];
    H[0]=0;
    for(int i=1;i<=100000;i++) H[i]=H[i-1]+1.0/i;
    int t;
    if(scanf("%d",&t)!=1) return 0;
    while(t--){
        int n; scanf("%d",&n);
        printf("%.10f\n", H[n]);
    }
    return 0;
}
