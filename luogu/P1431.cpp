#include <cstdio>
#include <vector>
#include <string>
using namespace std;
typedef long long ll;
const ll BASE=1000000000LL;
void strip(vector<ll>&a){ while(a.size()>1 && a.back()==0) a.pop_back(); }
void mulSmall(vector<ll>&a, ll m){
    ll carry=0;
    for(size_t i=0;i<a.size();i++){ ll cur=a[i]*m+carry; a[i]=cur%BASE; carry=cur/BASE; }
    while(carry){ a.push_back(carry%BASE); carry/=BASE; }
    strip(a);
}
void addSmall(vector<ll>&a, ll v){ mulSmall(a,1); ll carry=v; for(size_t i=0;i<a.size()&&carry;i++){ ll cur=a[i]+carry; a[i]=cur%BASE; carry=cur/BASE; } while(carry){ a.push_back(carry%BASE); carry/=BASE; } }
int cmpBig(const vector<ll>&a, const vector<ll>&b){
    if(a.size()!=b.size()) return a.size()<b.size()? -1:1;
    for(int i=(int)a.size()-1;i>=0;i--) if(a[i]!=b[i]) return a[i]<b[i]? -1:1;
    return 0;
}
vector<ll> parse(const string&s){
    vector<ll> r;
    int n=s.size();
    for(int i=n;i>0;i-=9){
        int st=(i-9<0)?0:i-9;
        ll v=0; for(int k=st;k<i;k++) v=v*10+(s[k]-'0');
        r.push_back(v);
    }
    strip(r);
    return r;
}
int main(){
    int T; if(scanf("%d",&T)!=1)return 0;
    while(T--){
        int k,p; char buf[20005];
        if(scanf("%d %d %s",&k,&p,buf)!=3) return 0;
        vector<ll> t=parse(buf);
        if(p==0){ mulSmall(t,2); addSmall(t,3); }   // 3^m >= 2n+3
        vector<ll> x(1,1);
        ll m=0;
        while(cmpBig(x,t)<0){
            int dx=x.size(), dt=t.size();
            if(dt-dx>4){ mulSmall(x, 1162261467LL); m+=19; }  // 3^19
            else { mulSmall(x,3); m+=1; }
        }
        printf("%lld\n", m);
    }
    return 0;
}
