#include <cstdio>
#include <vector>
using namespace std;
int main(){
    int n; long long k;
    while(scanf("%d %lld",&n,&k)==2){
        vector<long long> p(n+1,0);
        for(int i=0;i<n;i++){ long long v; scanf("%lld",&v); p[i+1]=p[i]+v; }
        long long lo=0, hi=p[n];
        while(lo<hi){
            long long mid=(lo+hi)/2;
            long long cnt=0; int i=0;
            for(int j=1;j<=n;j++){
                if(i>j-1) i=j-1;
                while(i<j && p[i]<p[j]-mid) i++;
                cnt += (j-i);
                if(cnt>k) cnt=k+1;
            }
            if(cnt>=k) hi=mid; else lo=mid+1;
        }
        printf("%lld\n", lo);
    }
    return 0;
}
