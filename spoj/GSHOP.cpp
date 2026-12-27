#include <bits/stdc++.h>
using namespace std;
int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    while(T--){
        int n,k;
        scanf("%d %d",&n,&k);
        vector<long long> a(n);
        for(int i=0;i<n;i++) scanf("%lld",&a[i]);
        int i=0;
        while(i<n && k>0 && a[i]<0){
            a[i]=-a[i];
            k--;
            i++;
        }
        if(k>0 && (k%2==1)){
            long long mn=a[0];
            for(int j=1;j<n;j++) if(a[j]<mn) mn=a[j];
            int idx=0;
            // subtract 2*min absolute value (all remaining are >=0? if loop stopped because i==n or a[i]>=0; yes after loop either k==0 or no more negatives)
            // find min over a
            mn = *min_element(a.begin(), a.end());
            long long sum=0;
            for(int j=0;j<n;j++) sum+=a[j];
            printf("%lld\n", sum - 2*mn);
            continue;
        }
        long long sum=0;
        for(int j=0;j<n;j++) sum+=a[j];
        printf("%lld\n", sum);
    }
    return 0;
}
