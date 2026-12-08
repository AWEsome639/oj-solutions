#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
typedef long long ll;
const ll BASE=1000000000LL;
struct Big{
    vector<ll> d;   // 低位在前，base 1e9
    Big(){}
    Big(ll x){ if(x==0){ d.push_back(0); return; } while(x){ d.push_back(x%BASE); x/=BASE; } }
    bool zero() const { return d.empty() || (d.size()==1 && d[0]==0); }
};
Big operator*(const Big&A,const Big&B){
    Big C; C.d.assign(A.d.size()+B.d.size(), 0);
    for(size_t i=0;i<A.d.size();i++){
        ll carry=0;
        for(size_t j=0;j<B.d.size();j++){
            ll cur = C.d[i+j] + A.d[i]*B.d[j] + carry;
            C.d[i+j] = cur % BASE; carry = cur / BASE;
        }
        size_t k=i+B.d.size();
        while(carry){ ll cur=C.d[k]+carry; C.d[k]=cur%BASE; carry=cur/BASE; k++; }
    }
    while(C.d.size()>1 && C.d.back()==0) C.d.pop_back();
    return C;
}
bool operator<(const Big&A,const Big&B){
    if(A.d.size()!=B.d.size()) return A.d.size()<B.d.size();
    for(int i=(int)A.d.size()-1;i>=0;i--) if(A.d[i]!=B.d[i]) return A.d[i]<B.d[i];
    return false;
}
int n;
vector<vector<int>> g;
vector<vector<Big>> f;   // f[u][s]
vector<int> sz;
void dfs(int u,int p){
    f[u].assign(2, Big(1));   // f[u][1] = 1
    f[u][1]=Big(1);
    sz[u]=1;
    for(int v:g[u]){
        if(v==p) continue;
        dfs(v,u);
        // best[v] = max over s' of f[v][s'] * s'
        Big best; bool has=false;
        for(size_t s=1;s<f[v].size();s++){
            if(f[v][s].zero()) continue;
            Big cand = f[v][s] * Big((ll)s);
            if(!has || best<cand){ best=cand; has=true; }
        }
        int oldsz=sz[u], vsz=sz[v];
        vector<Big> nf(oldsz+vsz+1);
        for(int s=1;s<=oldsz;s++){
            if(f[u][s].zero() && s!=1) continue;
            if(f[u][s].zero()) continue;
            // 切边
            {
                Big cand = f[u][s] * best;
                if(nf[s].zero() || nf[s]<cand) nf[s]=cand;
            }
            // 合并
            for(int t=1;t<=vsz;t++){
                if(f[v][t].zero()) continue;
                Big cand = f[u][s] * f[v][t];
                int ns=s+t;
                if(nf[ns].zero() || nf[ns]<cand) nf[ns]=cand;
            }
        }
        f[u]=nf; sz[u]=oldsz+vsz;
    }
}
void printBig(const Big&x){
    printf("%lld", x.d.empty()? 0 : x.d.back());
    for(int i=(int)x.d.size()-2;i>=0;i--) printf("%09lld", x.d[i]);
    printf("\n");
}
int main(){
    if(scanf("%d",&n)!=1)return 0;
    g.assign(n+1,{});
    for(int i=0;i<n-1;i++){
        int u,v; if(scanf("%d %d",&u,&v)!=2) return 0;
        g[u].push_back(v); g[v].push_back(u);
    }
    f.assign(n+1,{});
    sz.assign(n+1,0);
    dfs(1,0);
    Big best; bool has=false;
    for(size_t s=1;s<f[1].size();s++){
        if(f[1][s].zero()) continue;
        Big cand = f[1][s] * Big((ll)s);
        if(!has || best<cand){ best=cand; has=true; }
    }
    printBig(best);
    return 0;
}
