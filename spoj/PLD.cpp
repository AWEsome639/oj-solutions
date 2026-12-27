#include <bits/stdc++.h>
using namespace std;
int main(){
    int k;
    if(scanf("%d",&k)!=1) return 0;
    char buf[30005];
    if(scanf("%s",buf)!=1) return 0;
    string s(buf);
    int n=(int)s.size();
    vector<int> d1(n), d2(n);
    // odd
    for(int i=0,l=0,r=-1;i<n;i++){
        int kk = (i>r) ? 1 : min(d1[l+r-i], r-i+1);
        while(i-kk>=0 && i+kk<n && s[i-kk]==s[i+kk]) kk++;
        d1[i]=kk;
        if(i+kk-1>r){ l=i-kk+1; r=i+kk-1; }
    }
    // even
    for(int i=0,l=0,r=-1;i<n;i++){
        int kk = (i>r) ? 0 : min(d2[l+r-i+1], r-i+1);
        while(i-kk-1>=0 && i+kk<n && s[i-kk-1]==s[i+kk]) kk++;
        d2[i]=kk;
        if(i+kk-1>r){ l=i-kk; r=i+kk-1; }
    }
    long long ans=0;
    if(k%2==1){
        int half=(k+1)/2;
        // start i from 0..n-k, center c=i+k/2
        for(int i=0;i+k<=n;i++){
            int c=i+k/2;
            if(d1[c]>=half) ans++;
        }
    } else {
        int half=k/2;
        for(int i=0;i+k<=n;i++){
            int c=i+half;
            if(d2[c]>=half) ans++;
        }
    }
    printf("%lld\n", ans);
    return 0;
}
