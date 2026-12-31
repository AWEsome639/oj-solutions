#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){
    int n;
    while(scanf("%d",&n)==1 && n){
        vector<int> a1(n),b1(n),p1(n),a2(n),b2(n),p2(n);
        int T=0;
        for(int i=0;i<n;i++){
            scanf("%d %d %d %d %d %d",&a1[i],&b1[i],&p1[i],&a2[i],&b2[i],&p2[i]);
            T=max(T,max(b1[i],b2[i]));
        }
        ll Ls=0; for(int i=0;i<n;i++) Ls+=(b1[i]-a1[i]);
        int SMIN=-(T+3), SMAX=T+3, SZ=SMAX-SMIN+1;
        vector<int> ds(SZ+2);
        ll bestAll=LLONG_MIN;
        for(int d=-120; d<=100; d++){
            ll Lv=0;
            for(int i=0;i<n;i++){ int q=p2[i]+d; if(q>0) Lv+=(b2[i]-a2[i]); }
            fill(ds.begin(),ds.end(),0);
            for(int i=0;i<n;i++){
                int L1=b1[i]-a1[i];
                for(int j=0;j<n;j++){
                    int q=p2[j]+d; if(q<=0) continue;
                    int d1=b2[j]-a2[j];
                    int w = (p1[i]==q)?300:(200-abs(p1[i]-q));
                    int g=min(L1,d1);
                    int u1=-d1, u2=min(0,L1-d1), u3=max(0,L1-d1), u4=L1;
                    int off=a1[i]-a2[j]; /* s = u + a1 - a2 */
                    int s1=u1+off, s2=u2+off, s3=u3+off, s4=u4+off;
                    /* slope +w on (s1,s2), 0, -w on (s3,s4) */
                    ds[s1+1-SMIN]+=w;
                    ds[s2+1-SMIN]-=w;
                    ds[s3+1-SMIN]-=w;
                    ds[s4+1-SMIN]+=w;
                }
            }
            ll cur=0, slope=0, best=0; /* F at SMIN = 0 */
            for(int idx=1; idx<SZ; idx++){
                slope+=ds[idx];
                cur+=slope;
                if(cur>best) best=cur;
            }
            ll sc=best-100*(Ls+Lv);
            if(sc>bestAll) bestAll=sc;
        }
        printf("%lld\n",bestAll);
    }
    return 0;
}
