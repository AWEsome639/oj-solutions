#include <bits/stdc++.h>
using namespace std;
long long A[200005], pre[200005];
int main(){
    int T; scanf("%d",&T);
    while(T--){
        int N; scanf("%d",&N);
        for(int i=1;i<=N;i++) scanf("%lld",&A[i]);
        sort(A+1,A+N+1);
        for(int i=1;i<=N;i++) pre[i]=pre[i-1]+A[i];
        int best=0;
        for(int k=1;k<=N;k++){
            long long s=pre[k];
            int lo=1,hi=k,first=k+1;
            while(lo<=hi){ int mid=(lo+hi)/2; if(A[mid]*k>s){ first=mid; hi=mid-1; } else lo=mid+1; }
            int cnt=k-first+1;
            if(cnt>best) best=cnt;
        }
        printf("%d\n",best);
    }
    return 0;
}
