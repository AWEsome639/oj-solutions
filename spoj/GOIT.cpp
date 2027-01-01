#include <bits/stdc++.h>
using namespace std;

int main(){
    int t;
    if(scanf("%d",&t)!=1) return 0;
    while(t--){
        int n,K;
        scanf("%d %d",&n,&K);
        vector<long double> p6(n);
        for(int i=0;i<n;i++){
            long double f[6];
            for(int k=0;k<6;k++){ double v; scanf("%lf",&v); f[k]=(long double)v; }
            p6[i]=f[5];
            if(p6[i]<0) p6[i]=0;
            if(p6[i]>1) p6[i]=1;
        }
        if(K>n){ printf("0\n"); continue; }
        if(K<=0){ printf("1\n"); continue; }
        int m=min(n,K);
        vector<long double> dp(m+1,0.0L);
        dp[0]=1.0L;
        for(int i=0;i<n;i++){
            long double p=p6[i], q=1.0L-p;
            int hi=min(i+1,m);
            for(int j=hi;j>=1;j--){
                if(m==K && j==m) dp[j]=dp[j]+dp[j-1]*p;
                else dp[j]=dp[j]*q+dp[j-1]*p;
            }
            dp[0]*=q;
            for(int j=hi+1;j<=m;j++) dp[j]=0.0L;
        }
        long double ans=dp[m];
        char buf[64];
        snprintf(buf,sizeof(buf),"%.6Lf",ans);
        string s(buf);
        size_t dot=s.find('.');
        if(dot!=string::npos){
            size_t last=s.find_last_not_of('0');
            if(last==dot) last=dot-1;
            s=s.substr(0,last+1);
        }
        if(s.empty()||s=="-0") s="0";
        printf("%s\n",s.c_str());
    }
    return 0;
}
