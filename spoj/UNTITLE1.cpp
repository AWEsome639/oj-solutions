#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
struct Block {
    vector<int> hull; // indices (positions 1..N)
};
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int N; if(!(cin>>N)) return 0;
    vector<ll> A(N+1), S(N+1,0);
    for(int i=1;i<=N;i++) cin>>A[i];
    for(int i=1;i<=N;i++) S[i]=S[i-1]+A[i];
    int M; cin>>M;
    int B=320;
    int nb=(N+B-1)/B;
    vector<ll> val(N+1);
    for(int i=1;i<=N;i++) val[i]=S[i];
    vector<ll> lazyA(nb,0), lazyB(nb,0);
    vector<Block> blocks(nb);
    auto build=[&](int b){
        int L=b*B+1, R=min(N,(b+1)*B);
        auto& h=blocks[b].hull; h.clear();
        for(int i=L;i<=R;i++){
            while(h.size()>=2){
                int i1=h[h.size()-2], i2=h[h.size()-1];
                ll cr=(ll)(i2-i1)*(val[i]-val[i1])-(ll)(val[i2]-val[i1])*(i-i1);
                if(cr>=0) h.pop_back(); else break;
            }
            h.push_back(i);
        }
    };
    for(int b=0;b<nb;b++) build(b);
    auto pushLazy=[&](int b){
        if(lazyA[b]==0 && lazyB[b]==0) return;
        int L=b*B+1, R=min(N,(b+1)*B);
        for(int i=L;i<=R;i++) val[i]+=lazyA[b]*i+lazyB[b];
        lazyA[b]=lazyB[b]=0;
    };
    auto hullQuery=[&](int b)->ll{
        auto& h=blocks[b].hull;
        ll m=lazyA[b];
        int lo=0, hi=(int)h.size()-1;
        auto f=[&](int pos)->ll{ int idx=h[pos]; return val[idx]+m*idx; };
        while(lo<hi){
            int mid=(lo+hi)/2;
            if(f(mid)<=f(mid+1)) lo=mid+1; else hi=mid;
        }
        return f(lo)+lazyB[b];
    };
    auto addPartial=[&](int b,int l,int r,ll a,ll bb){
        pushLazy(b);
        for(int i=l;i<=r;i++) val[i]+=a*i+bb;
        build(b);
    };
    auto addRange=[&](int l,int r,ll a,ll bb){
        if(l>r) return;
        int bl=(l-1)/B, br=(r-1)/B;
        if(bl==br){ addPartial(bl,l,r,a,bb); return; }
        int Lr=bl*B+1, Rr=min(N,(bl+1)*B);
        addPartial(bl,l,Rr,a,bb);
        int Rl=br*B+1, Rr2=min(N,(br+1)*B);
        addPartial(br,Rl,r,a,bb);
        for(int b=bl+1;b<br;b++){ lazyA[b]+=a; lazyB[b]+=bb; }
    };
    auto queryRange=[&](int l,int r)->ll{
        int bl=(l-1)/B, br=(r-1)/B;
        ll ans=LLONG_MIN;
        if(bl==br){
            for(int i=l;i<=r;i++) ans=max(ans, val[i]+lazyA[bl]*i+lazyB[bl]);
            return ans;
        }
        int Rr=min(N,(bl+1)*B);
        for(int i=l;i<=Rr;i++) ans=max(ans, val[i]+lazyA[bl]*i+lazyB[bl]);
        int Lr=br*B+1;
        for(int i=Lr;i<=r;i++) ans=max(ans, val[i]+lazyA[br]*i+lazyB[br]);
        for(int b=bl+1;b<br;b++) ans=max(ans, hullQuery(b));
        return ans;
    };
    while(M--){
        int op,x,y; ll k;
        cin>>op>>x>>y;
        if(op==0){
            cin>>k;
            addRange(x,y,k,k*(1LL-x));
            addRange(y+1,N,0,k*(ll)(y-x+1));
        } else {
            cout<<queryRange(x,y)<<"\n";
        }
    }
    return 0;
}
