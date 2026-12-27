#include <bits/stdc++.h>
using namespace std;
int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    while(T--){
        int n; scanf("%d",&n);
        vector<int> a(n);
        for(int i=0;i<n;i++) scanf("%d",&a[i]);
        vector<int> inc(n,1), dec(n,1);
        for(int i=0;i<n;i++){
            for(int j=0;j<i;j++) if(a[j]<a[i] && inc[j]+1>inc[i]) inc[i]=inc[j]+1;
        }
        for(int i=n-1;i>=0;i--){
            for(int j=i+1;j<n;j++) if(a[i]>a[j] && dec[j]+1>dec[i]) dec[i]=dec[j]+1;
        }
        int ans=1;
        for(int i=0;i<n;i++) ans=max(ans, inc[i]+dec[i]-1);
        printf("%d\n", ans);
    }
    return 0;
}
