#include <bits/stdc++.h>
using namespace std;
int main(){
    int A,B,Q; if(scanf("%d %d %d",&A,&B,&Q)!=3) return 0;
    const long long BIG=4e18;
    vector<long long> s(A+2),t(B+2);
    s[0]=t[0]=-BIG; s[A+1]=t[B+1]=BIG;
    for(int i=1;i<=A;i++) scanf("%lld",&s[i]);
    for(int i=1;i<=B;i++) scanf("%lld",&t[i]);
    while(Q--){
        long long x;scanf("%lld",&x);
        int is=lower_bound(s.begin(),s.end(),x)-s.begin();
        int it=lower_bound(t.begin(),t.end(),x)-t.begin();
        long long ans=BIG;
        for(int ii=is-1;ii<=is;ii++)for(int jj=it-1;jj<=it;jj++){
            if(ii<0||ii>A+1||jj<0||jj>B+1) continue;
            long long sv=s[ii],tv=t[jj];
            if(sv<=-BIG/2||sv>=BIG/2||tv<=-BIG/2||tv>=BIG/2) continue;
            long long d1=llabs(x-sv), d2=llabs(x-tv);
            ans=min(ans, min(d1,d2)+llabs(sv-tv));
        }
        printf("%lld\n",ans);
    }
    return 0;
}
