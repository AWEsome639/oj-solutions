#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){
    ll N; if(scanf("%lld",&N)!=1) return 0;
    ll k=0;
    // k(k-1)/2 = N
    ll d=1+8*N;
    ll s=(ll)(sqrt((long double)d));
    for(ll t=max(0LL,s-3); t<=s+3; t++) if(t*t==d && (1+t)%2==0){ k=(1+t)/2; break; }
    if(k<2 || k*(k-1)/2!=N){ puts("No"); return 0; }
    vector<vector<int>> S(k);
    int cur=1;
    for(int i=0;i<k;i++) for(int j=i+1;j<k;j++){ S[i].push_back(cur); S[j].push_back(cur); cur++; }
    puts("Yes");
    printf("%d\n",(int)k);
    string out; char buf[32];
    for(int i=0;i<k;i++){
        out.clear();
        int len=snprintf(buf,sizeof(buf),"%d",(int)S[i].size()); out.append(buf,len);
        for(int v : S[i]){ len=snprintf(buf,sizeof(buf)," %d",v); out.append(buf,len); }
        out.push_back('\n');
        fwrite(out.data(),1,out.size(),stdout);
    }
    return 0;
}
