#include <bits/stdc++.h>
using namespace std;
double P[5005], best[5005], pw[5005];
int main(){
    int N; scanf("%d",&N);
    for(int i=0;i<N;i++) scanf("%lf",&P[i]);
    pw[0]=1; for(int i=1;i<=N;i++) pw[i]=pw[i-1]*0.9;
    for(int i=0;i<=N;i++) best[i]=-1e18;
    best[0]=0;
    for(int i=N-1;i>=0;i--){
        for(int j=N;j>=1;j--){
            double cand=pw[j-1]*P[i]+best[j-1];
            if(cand>best[j]) best[j]=cand;
        }
    }
    double ans=-1e18;
    for(int k=1;k<=N;k++){
        double den=0; for(int t=0;t<k;t++) den+=pw[t];
        double r=best[k]/den-1200.0/sqrt((double)k);
        if(r>ans) ans=r;
    }
    printf("%.12f\n",ans);
    return 0;
}
