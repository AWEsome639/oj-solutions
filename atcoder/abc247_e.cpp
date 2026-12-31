#include <bits/stdc++.h>
using namespace std;
long long A[200005];
int main(){
    int N; long long X,Y; scanf("%d %lld %lld",&N,&X,&Y);
    for(int i=0;i<N;i++) scanf("%lld",&A[i]);
    long long ans=0, lastX=-1, lastY=-1, segStart=0;
    for(int i=0;i<N;i++){
        if(A[i]>X||A[i]<Y){ lastX=lastY=-1; segStart=i+1; continue; }
        if(A[i]==X) lastX=i;
        if(A[i]==Y) lastY=i;
        long long best=min(lastX,lastY);
        if(best>=segStart) ans+=best-segStart+1;
    }
    printf("%lld\n",ans);
    return 0;
}
