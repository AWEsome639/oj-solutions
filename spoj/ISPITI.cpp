#include <cstdio>
#include <vector>
#include <set>
#include <algorithm>
using namespace std;
typedef long long ll;
typedef pair<ll,int> pa; // (A, student id)
int main(){
    int N; if(scanf("%d",&N)!=1) return 0;
    vector<int> typ(N,0); vector<ll> va(N,0), vb(N,0); vector<int> vq(N,0);
    vector<ll> comp;
    for(int t=0;t<N;t++){
        char op[4]; scanf("%s",op);
        if(op[0]=='D'){ typ[t]=1; ll a,b; scanf("%lld %lld",&a,&b); va[t]=a; vb[t]=b; comp.push_back(b); }
        else { typ[t]=2; int i; scanf("%d",&i); vq[t]=i; }
    }
    sort(comp.begin(),comp.end()); comp.erase(unique(comp.begin(),comp.end()),comp.end());
    int Q=(int)comp.size();
    int sz=1; while(sz<Q) sz<<=1;
    vector<ll> mx(2*sz,0);
    vector<set<pa> > bucket(Q);
    vector<ll> sA(1,0), sB(1,0);
    vector<int> nodes; nodes.reserve(64);
    int K=0;
    for(int t=0;t<N;t++){
        if(typ[t]==1){
            K++;
            ll A=va[t], B=vb[t];
            sA.push_back(A); sB.push_back(B);
            int p=(int)(lower_bound(comp.begin(),comp.end(),B)-comp.begin());
            bucket[p].insert(pa(A,K));
            int node=p+sz;
            if(A>mx[node]){ mx[node]=A; node>>=1; while(node){ ll nm=mx[2*node]>mx[2*node+1]?mx[2*node]:mx[2*node+1]; if(nm==mx[node]) break; mx[node]=nm; node>>=1; } }
        } else {
            int i=vq[t];
            ll A0=sA[i], B0=sB[i];
            int l=(int)(lower_bound(comp.begin(),comp.end(),B0)-comp.begin());
            int ans=-1;
            while(ans<0 && l<Q){
                // find first leaf >= l with mx >= A0
                int lo=l+sz, hi=sz+sz-1;
                nodes.clear();
                int rn[64]; int rcnt=0;
                while(lo<=hi){
                    if(lo&1){ nodes.push_back(lo); lo++; }
                    if(!(hi&1)){ if(rcnt<64) rn[rcnt++]=hi; hi--; }
                    lo>>=1; hi>>=1;
                }
                int leaf=-1;
                for(size_t k=0;k<nodes.size();k++) if(mx[nodes[k]]>=A0){
                    int nd=nodes[k];
                    while(nd<sz){ nd = (mx[2*nd]>=A0) ? 2*nd : 2*nd+1; }
                    leaf=nd-sz; break;
                }
                if(leaf<0) for(int k=rcnt-1;k>=0;k--) if(mx[rn[k]]>=A0){
                    int nd=rn[k];
                    while(nd<sz){ nd = (mx[2*nd]>=A0) ? 2*nd : 2*nd+1; }
                    leaf=nd-sz; break;
                }
                if(leaf<0) break;
                set<pa>& s=bucket[leaf];
                set<pa>::iterator it=s.lower_bound(pa(A0,-1));
                if(it==s.end()){ l=leaf+1; continue; }
                if(it->second==i){
                    set<pa>::iterator it2=it; ++it2;
                    if(it2!=s.end()) ans=it2->second;
                    else { l=leaf+1; continue; }
                } else ans=it->second;
            }
            if(ans<0) printf("NE\n"); else printf("%d\n",ans);
        }
    }
    return 0;
}
