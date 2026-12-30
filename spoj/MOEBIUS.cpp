#include <bits/stdc++.h>
using namespace std;
static const int INF = 1000000000;
typedef long long ll;

struct Solver {
    int M,N,K;
    vector<string> front, back;
    vector<string> G; // M rows, K cols universal cylinder
    vector<vector<int>> rowObs, colObs;
    vector<int> rowPref, colPref; // rowPref[y*(K+1)+i], colPref[t*(M+1)+i]
    int targetId1,targetId2;
    int tIdX,tIdZ;
    unordered_map<unsigned long long,int> dcache;

    int modk(ll x) const { x%=K; if(x<0) x+=K; return (int)x; }
    ll floordiv(ll x) const { ll q=x/K; ll r=x%K; if(r<0){q--;} return q; }
    int cellId(ll x, int y) const { return y*K + modk(x); }
    char cellChar(ll x, int y) const { if(y<0||y>=M) return '.'; return G[y][modk(x)]; }

    int prefRowCount(int y, ll l, ll r) const { // inclusive [l,r] on periodic row y
        if(y<0||y>=M || l>r) return 0;
        const int base = y*(K+1);
        auto F = [&](ll x)->ll {
            ll q = floordiv(x);
            int rem = modk(x);
            return q*(ll)rowPref[base+K] + rowPref[base+rem];
        };
        return (int)(F(r+1)-F(l));
    }
    int countOpenRow(int y, ll xa, ll xb) const {
        if(y<0||y>=M) return 0;
        ll l=min(xa,xb)+1, r=max(xa,xb)-1;
        if(l>r) return 0;
        return prefRowCount(y,l,r);
    }
    int prefColCount(int t, int l, int r) const { // inclusive rows [l,r] clipped? caller clips
        if(l>r) return 0;
        return colPref[t*(M+1)+r+1] - colPref[t*(M+1)+l];
    }
    int countOpenCol(int x, int ya, int yb) const {
        int l=max(0,min(ya,yb)+1), r=min(M-1,max(ya,yb)-1);
        if(l>r) return 0;
        return prefColCount(modk(x),l,r);
    }
    bool isOcc(int x, int y) const {
        if(y<0||y>=M) return false;
        return G[y][modk(x)]!='.';
    }

    bool getRowReach(int y, ll x, ll &L, ll &R) const {
        // x is an occupied cell position on row y; return inclusive free x interval reachable horizontally without crossing other obstacles
        if(y<0||y>=M) { L=-(ll)4e18; R=(ll)4e18; return true; }
        const auto &obs=rowObs[y];
        if(obs.empty()) { L=-(ll)4e18; R=(ll)4e18; return true; }
        int local=modk(x);
        ll base=x-local;
        auto it=lower_bound(obs.begin(),obs.end(),local);
        int lo;
        if(it!=obs.begin()) lo=*(it-1); else lo=obs.back()-K;
        auto it2=upper_bound(obs.begin(),obs.end(),local);
        int hi;
        if(it2!=obs.end()) hi=*it2; else hi=obs.front()+K;
        L=base+lo+1;
        R=base+hi-1;
        return true;
    }
    void getColReach(int t, int y, ll &L, ll &R) const {
        const auto &obs=colObs[t];
        auto it=lower_bound(obs.begin(),obs.end(),y);
        // nearest strictly above
        if(it!=obs.begin()) { L=*(it-1)+1; } else L=-(ll)4e18;
        auto it2=upper_bound(obs.begin(),obs.end(),y);
        if(it2!=obs.end()) { R=*it2-1; } else R=(ll)4e18;
    }

    int direct_cost(int id1, int id2) {
        if(id1==id2) return 0;
        int a=min(id1,id2), b=max(id1,id2);
        unsigned long long key=((unsigned long long)(unsigned)a<<32)|(unsigned)b;
        auto itc=dcache.find(key);
        if(itc!=dcache.end()) return itc->second;
        int t1=id1%K, y1=id1/K;
        int t2=id2%K, y2=id2/K;
        int best=INF;
        // nearest lift of second
        ll k0 = llround((double)(t1 - t2)/(double)K);
        for(ll kk=k0-1; kk<=k0+1; kk++){
            ll x1=t1, x2=(ll)t2 + kk*K;
            ll xlo=min(x1,x2), xhi=max(x1,x2);
            // straight horizontal
            if(y1==y2){
                if(countOpenRow(y1,x1,x2)==0) best=min(best,(int)llabs(x2-x1));
            }
            // straight vertical (lift can align t mod K)
            if(modk(t1)==modk(t2)){
                // only when this lift has same x modulo? vertical path independent of x lift; handle once outside kk maybe
            }
            // HVH
            if(y1!=y2){
                ll L1,R1,L2,R2;
                getRowReach(y1,x1,L1,R1);
                getRowReach(y2,x2,L2,R2);
                ll L=max(L1,L2), R=min(R1,R2);
                if(L<=R){
                    ll lo=min(x1,x2), hi=max(x1,x2);
                    ll a0=max(L, lo-(ll)2*K-5);
                    ll b0=min(R, hi+(ll)2*K+5);
                    if(a0<=b0){
                        // preferred range [lo,hi] intersect [a0,b0]
                        ll pl=max(a0,lo), pr=min(b0,hi);
                        int bestc=-1;
                        for(ll c=pl;c<=pr;c++) if(countOpenCol((int)c,y1,y2)==0){ bestc=(int)c; break; }
                        if(bestc!=-1){
                            int val=(int)(abs(x2-x1)+llabs(y2-y1));
                            best=min(best,val);
                        } else {
                            // search left then right; evaluate cost directly
                            for(ll c=min(b0,lo-1); c>=a0; c--){
                                if(countOpenCol((int)c,y1,y2)==0){
                                    int val=(int)(llabs(c-x1)+llabs(y2-y1)+llabs(x2-c));
                                    best=min(best,val); break;
                                }
                                if(lo-c > 2*K+5) break;
                            }
                            for(ll c=max(a0,hi+1); c<=b0; c++){
                                if(countOpenCol((int)c,y1,y2)==0){
                                    int val=(int)(llabs(c-x1)+llabs(y2-y1)+llabs(x2-c));
                                    best=min(best,val); break;
                                }
                                if(c-hi > 2*K+5) break;
                            }
                        }
                    }
                }
            }
            // VHV
            if(x1!=x2){
                ll VL1,VR1,VL2,VR2;
                getColReach(modk(x1),y1,VL1,VR1);
                getColReach(modk(x2),y2,VL2,VR2);
                ll L=max(VL1,VL2), R=min(VR1,VR2);
                if(L<=R){
                    ll lo=min(y1,y2), hi=max(y1,y2);
                    ll pl=max(L,lo), pr=min(R,hi);
                    bool found=false;
                    if(pl<=pr){
                        // check outside clear rows in [pl,pr]
                        if(pl<0 || pr>=M) found=true;
                        else {
                            for(int r=(int)pl; r<=pr; r++) if(countOpenRow(r,x1,x2)==0){ found=true; break; }
                        }
                    }
                    if(found){
                        int val=(int)(llabs(x2-x1)+llabs(y1-y2));
                        best=min(best,val);
                    } else {
                        // nearest below lo and above hi within [L,R]
                        // below
                        ll rbest=LLONG_MIN;
                        {
                            ll ub=min(R, lo-1);
                            if(ub>=L){
                                ll start=ub;
                                if(start<0) rbest=start;
                                else {
                                    ll low=max(L, (ll)0);
                                    ll found=LLONG_MIN;
                                    for(ll r=min(start,(ll)M-1); r>=low; --r)
                                        if(countOpenRow((int)r,x1,x2)==0){ found=r; break; }
                                    if(found!=LLONG_MIN) rbest=found;
                                    else if(L<=-1) rbest=-1;
                                }
                            }
                        }
                        ll rall=LLONG_MAX;
                        {
                            ll lb=max(L, hi+1);
                            if(lb<=R){
                                ll start=lb;
                                if(start>=M) rall=start;
                                else {
                                    ll high=min(R, (ll)M-1);
                                    ll found=LLONG_MAX;
                                    for(ll r=max(start,(ll)0); r<=high; r++)
                                        if(countOpenRow((int)r,x1,x2)==0){ found=r; break; }
                                    if(found!=LLONG_MAX) rall=found;
                                    else if(R>=M) rall=M;
                                }
                            }
                        }
                        if(rbest!=LLONG_MIN){
                            int val=(int)(llabs(x2-x1)+llabs(y1-y2)+2*(lo-rbest));
                            best=min(best,val);
                        }
                        if(rall!=LLONG_MAX){
                            int val=(int)(llabs(x2-x1)+llabs(y1-y2)+2*(rall-hi));
                            best=min(best,val);
                        }
                    }
                }
            }
        }
        // vertical straight independent of kk; do once
        if(modk(t1)==modk(t2)){
            // need lift with same x: check t1==t2+kk*K for kk in range; our loop includes; but vertical segment independent x; compute
            if(countOpenCol(t1,y1,y2)==0) best=min(best,abs(y1-y2));
        }
        dcache[key]=best;
        return best;
    }

    struct Collector {
        Solver *S;
        ll Ax,Ay,Bx,By;
        vector<int> ids;
        bool bad=false;
        Collector(Solver *s,ll ax,ll ay,ll bx,ll by):S(s),Ax(ax),Ay(ay),Bx(bx),By(by){}
        void addCell(ll x,int y){
            if(bad || y<0 || y>=S->M) return;
            if((x==Ax && y==Ay) || (x==Bx && y==By)) return;
            int t=S->modk(x), id=y*S->K+t;
            char ch=S->G[y][t];
            if(ch=='.') return;
            if(id==S->targetId1 || id==S->targetId2){ bad=true; return; }
            for(int z:ids) if(z==id) return;
            if(ids.size()>=3){ bad=true; return; }
            ids.push_back(id);
        }
        void collectRowInterior(int y,ll xa,ll xb){
            if(bad || y<0 || y>=S->M) return;
            ll l=min(xa,xb)+1, r=max(xa,xb)-1;
            if(l>r) return;
            const auto &obs=S->rowObs[y];
            if(obs.empty()) return;
            ll ql=S->floordiv(l), qr=S->floordiv(r);
            for(ll q=ql; q<=qr && !bad; q++){
                ll base=q*S->K;
                int lo=(int)(l-base), hi=(int)(r-base);
                if(lo<0) lo=0; if(hi>=S->K) hi=S->K-1;
                auto it=lower_bound(obs.begin(),obs.end(),lo);
                while(it!=obs.end() && *it<=hi){
                    addCell(base+*it,y);
                    if(bad) break;
                    ++it;
                    if(ids.size()>=3){ bad=true; break; }
                }
            }
        }
        void collectColInterior(ll x,int ya,int yb){
            if(bad) return;
            int t=S->modk(x);
            int l=max(0,min(ya,yb)+1), r=min(S->M-1,max(ya,yb)-1);
            if(l>r) return;
            const auto &obs=S->colObs[t];
            auto it=lower_bound(obs.begin(),obs.end(),l);
            while(it!=obs.end() && *it<=r){
                addCell(x,*it);
                if(bad) break;
                ++it;
                if(ids.size()>=3){ bad=true; break; }
            }
        }
    };

    int ans;
    vector<int> singleBest;

    void evalCandidate(int cost, const vector<int>& ids){
        if(cost>=ans) return;
        if(ids.empty()){
            ans=min(ans,cost);
        } else if(ids.size()==1){
            int id=ids[0];
            if(cost<singleBest[id]) singleBest[id]=cost;
        } else if(ids.size()==2){
            int a=ids[0], b=ids[1];
            char ca=G[a/K][a%K], cb=G[b/K][b%K];
            if(ca==cb) return;
            int d=direct_cost(a,b);
            if(d<INF) ans=min(ans,cost+d);
        }
    }

    void enumerateTargetPaths(){
        ans=INF;
        singleBest.assign(M*K, INF);
        int t1=targetId1%K, y1=targetId1/K;
        int t2=targetId2%K, y2=targetId2/K;
        // straight vertical once if same column mod K
        if(t1==t2){
            Collector col(this,t1,y1,t1,y2);
            col.collectColInterior(t1,y1,y2);
            if(!col.bad && col.ids.size()<=2) evalCandidate(abs(y2-y1),col.ids);
        }
        ll k0=llround((double)(t1-t2)/(double)K);
        for(ll kk=k0-1; kk<=k0+1; kk++){
            ll x1=t1, x2=(ll)t2+kk*K;
            // straight horizontal
            if(y1==y2){
                Collector col(this,x1,y1,x2,y2);
                col.collectRowInterior(y1,x1,x2);
                if(!col.bad && col.ids.size()<=2) evalCandidate((int)llabs(x2-x1),col.ids);
            }
            // HVH
            if(y1!=y2){
                ll lo=min(x1,x2), hi=max(x1,x2);
                ll cs=lo-3LL*K-2, ce=hi+3LL*K+2;
                for(ll c=cs;c<=ce;c++){
                    int cnt=countOpenRow(y1,x1,c)+countOpenCol((int)c,y1,y2)+countOpenRow(y2,c,x2);
                    if(cnt>2) continue;
                    // waypoints W1=(c,y1), W2=(c,y2)
                    if(isOcc((int)c,y1) && !((c==x1&&y1==y1)||(c==x2&&y1==y2))) cnt++;
                    if(isOcc((int)c,y2) && !((c==x1&&y2==y1)||(c==x2&&y2==y2))) cnt++;
                    if(cnt>2) continue;
                    Collector col(this,x1,y1,x2,y2);
                    col.collectRowInterior(y1,x1,c);
                    col.collectColInterior(c,y1,y2);
                    col.collectRowInterior(y2,c,x2);
                    col.addCell(c,y1);
                    col.addCell(c,y2);
                    if(col.bad || col.ids.size()>2) continue;
                    int cost=(int)(llabs(c-x1)+llabs(y2-y1)+llabs(x2-c));
                    evalCandidate(cost,col.ids);
                }
            }
            // VHV
            if(x1!=x2){
                for(int r=-1;r<=M;r++){
                    int cnt=countOpenCol((int)x1,y1,r)+countOpenRow(r,x1,x2)+countOpenCol((int)x2,y2,r);
                    if(cnt>2) continue;
                    if(isOcc((int)x1,r) && !((x1==x1&&r==y1)||(x2==x1&&r==y2))) cnt++;
                    if(isOcc((int)x2,r) && !((x1==x2&&r==y1)||(x2==x2&&r==y2))) cnt++;
                    if(cnt>2) continue;
                    Collector col(this,x1,y1,x2,y2);
                    col.collectColInterior(x1,y1,r);
                    col.collectRowInterior(r,x1,x2);
                    col.collectColInterior(x2,y2,r);
                    col.addCell(x1,r);
                    col.addCell(x2,r);
                    if(col.bad || col.ids.size()>2) continue;
                    int cost=(int)(llabs((ll)r-y1)+llabs(x2-x1)+llabs((ll)r-y2));
                    evalCandidate(cost,col.ids);
                }
            }
        }
    }

    // Multi-source <=2-turn DP. Returns for each occupied cell of type != sourceType (not excluded source) min clearance distance to any source cell.
    // Results written into outG for all cells (only meaningful at occupied query cells).
    void computeNearest(char sourceType, int excludeSourceId, vector<int>& outG){
        int R=M+2;
        int P=R*K;
        vector<int> d0[4],d1[4],d2[4];
        for(int d=0;d<4;d++){ d0[d].assign(P,INF); d1[d].assign(P,INF); d2[d].assign(P,INF); }
        auto rpOf=[&](int y){ return y+1; };
        auto idxOf=[&](int rp,int t){ return rp*K+t; };
        auto isSrc=[&](int y,int t)->bool{
            if(y<0||y>=M) return false;
            int id=y*K+t;
            return G[y][t]==sourceType && id!=excludeSourceId;
        };
        // d0 horizontal on band rows
        for(int y=0;y<M;y++){
            const auto &obs=rowObs[y];
            int m=obs.size();
            if(m==0) continue;
            int rp=rpOf(y);
            for(int idx=0;idx<m;idx++){
                int a=obs[idx], b=obs[(idx+1)%m];
                if(idx==m-1) b+=K;
                int len=b-a-1;
                bool sl=isSrc(y,a%K);
                bool sr=isSrc(y,b%K);
                if(!sl && !sr) continue;
                for(int j=1;j<=len;j++){
                    int t=(a+j)%K, id=idxOf(rp,t);
                    if(sl) d0[0][id]=min(d0[0][id], j); // Right
                    if(sr) d0[1][id]=min(d0[1][id], len+1-j); // Left
                }
            }
        }
        // d0 vertical on columns
        for(int t=0;t<K;t++){
            const auto &obs=colObs[t];
            int m=obs.size();
            if(m==0) continue;
            // gaps between obstacles including outside padded range
            // above first obstacle
            {
                int first=obs[0];
                if(isSrc(first,t)){
                    for(int y=-1;y<first;y++){
                        int d=first-y;
                        d0[3][idxOf(rpOf(y),t)]=min(d0[3][idxOf(rpOf(y),t)],d); // Up
                    }
                }
            }
            for(int i=0;i+1<m;i++){
                int a=obs[i], b=obs[i+1];
                bool sa=isSrc(a,t), sb=isSrc(b,t);
                if(!sa && !sb) continue;
                for(int y=a+1;y<b;y++){
                    int id=idxOf(rpOf(y),t);
                    if(sa) d0[2][id]=min(d0[2][id], y-a); // Down
                    if(sb) d0[3][id]=min(d0[3][id], b-y); // Up
                }
            }
            // below last obstacle
            {
                int last=obs.back();
                if(isSrc(last,t)){
                    for(int y=last+1;y<=M;y++){
                        int d=y-last;
                        d0[2][idxOf(rpOf(y),t)]=min(d0[2][idxOf(rpOf(y),t)],d); // Down
                    }
                }
            }
        }
        auto baseVal = [&](int d,int rp,int t, vector<int> ar[4]){
            int id=idxOf(rp,t);
            int val=ar[d][id];
            int p1,p2;
            if(d==0||d==1){ p1=2; p2=3; } else { p1=0; p2=1; }
            if(ar[p1][id]<val) val=ar[p1][id];
            if(ar[p2][id]<val) val=ar[p2][id];
            return val;
        };
        auto blocked=[&](int rp,int t)->bool{
            int y=rp-1;
            return (y>=0 && y<M && G[y][t]!='.');
        };
        // Redo fillLayer with blocking properly: replace lambda by correct version below
        auto fillLayer2 = [&](vector<int> prev[4], vector<int> cur[4]){
            // horizontal Right
            for(int rp=0;rp<R;rp++){
                for(int t=0;t<K;t++){ int id=idxOf(rp,t); cur[0][id] = blocked(rp,t)?INF:baseVal(0,rp,t,prev); }
                for(int it=0;it<2;it++){
                    for(int t=0;t<K;t++){
                        int id=idxOf(rp,t);
                        if(cur[0][id]>=INF) continue;
                        int nt=(t+1)%K, nid=idxOf(rp,nt);
                        if(!blocked(rp,nt) && cur[0][id]+1 < cur[0][nid]) cur[0][nid]=cur[0][id]+1;
                    }
                }
            }
            // horizontal Left
            for(int rp=0;rp<R;rp++){
                for(int t=0;t<K;t++){ int id=idxOf(rp,t); cur[1][id] = blocked(rp,t)?INF:baseVal(1,rp,t,prev); }
                for(int it=0;it<2;it++){
                    for(int t=K-1;t>=0;t--){
                        int id=idxOf(rp,t);
                        if(cur[1][id]>=INF) continue;
                        int nt=(t-1+K)%K, nid=idxOf(rp,nt);
                        if(!blocked(rp,nt) && cur[1][id]+1 < cur[1][nid]) cur[1][nid]=cur[1][id]+1;
                    }
                }
            }
            // Down
            for(int t=0;t<K;t++){
                for(int rp=0;rp<R;rp++){ int id=idxOf(rp,t); cur[2][id] = blocked(rp,t)?INF:baseVal(2,rp,t,prev); }
                for(int rp=0;rp<R;rp++){
                    int id=idxOf(rp,t);
                    if(cur[2][id]>=INF) continue;
                    if(rp+1<R){
                        int nid=idxOf(rp+1,t);
                        if(!blocked(rp+1,t) && cur[2][id]+1 < cur[2][nid]) cur[2][nid]=cur[2][id]+1;
                    }
                }
            }
            // Up
            for(int t=0;t<K;t++){
                for(int rp=0;rp<R;rp++){ int id=idxOf(rp,t); cur[3][id] = blocked(rp,t)?INF:baseVal(3,rp,t,prev); }
                for(int rp=R-1;rp>=0;rp--){
                    int id=idxOf(rp,t);
                    if(cur[3][id]>=INF) continue;
                    if(rp-1>=0){
                        int nid=idxOf(rp-1,t);
                        if(!blocked(rp-1,t) && cur[3][id]+1 < cur[3][nid]) cur[3][nid]=cur[3][id]+1;
                    }
                }
            }
        };
        fillLayer2(d0,d1);
        fillLayer2(d1,d2);
        outG.assign(M*K, INF);
        // For each occupied cell, combine adjacent empty neighbors' d2 state moved into cell + 1, or adjacent opposite source cell cost 1.
        for(int y=0;y<M;y++){
            for(int t=0;t<K;t++){
                if(G[y][t]=='.') continue;
                int cid=y*K+t;
                if(cid==excludeSourceId) continue; // exclude source target if queried? outG for it not needed
                int best=INF;
                // adjacent occupied opposite source
                auto checkOccNeighbor=[&](int nt,int ny){
                    if(ny<0||ny>=M) return;
                    if(G[ny][nt]=='.') return;
                    int nid=ny*K+nt;
                    if(nid==excludeSourceId) return;
                    if(G[ny][nt]==sourceType) best=min(best,1);
                };
                checkOccNeighbor((t+1)%K,y);
                checkOccNeighbor((t-1+K)%K,y);
                checkOccNeighbor(t,y+1);
                checkOccNeighbor(t,y-1);
                // empty neighbors:
                // neighbor left (t-1,y): move Right d0? state Right d=0 at neighbor
                {
                    int nt=(t-1+K)%K, ny=y; int rp=rpOf(ny);
                    if(G[ny][nt]=='.'){ int v=d2[0][idxOf(rp,nt)]; if(v<INF) best=min(best,v+1); }
                }
                {
                    int nt=(t+1)%K, ny=y; int rp=rpOf(ny);
                    if(G[ny][nt]=='.'){ int v=d2[1][idxOf(rp,nt)]; if(v<INF) best=min(best,v+1); }
                }
                {
                    int nt=t, ny=y-1; int rp=rpOf(ny);
                    if(ny>=-1 && (ny<0||ny>=M||G[ny][nt]=='.')){ int v=d2[2][idxOf(rp,nt)]; if(v<INF) best=min(best,v+1); }
                }
                {
                    int nt=t, ny=y+1; int rp=rpOf(ny);
                    if(ny<=M && (ny<0||ny>=M||G[ny][nt]=='.')){ int v=d2[3][idxOf(rp,nt)]; if(v<INF) best=min(best,v+1); }
                }
                outG[cid]=best;
            }
        }
    }


};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if(!(cin>>T)) return 0;
    while(T--){
        int M,N; cin>>M>>N;
        char c1,c2; int u1,v1,u2,v2;
        cin>>c1>>u1>>v1;
        cin>>c2>>u2>>v2;
        Solver S;
        S.M=M; S.N=N; S.K=2*N;
        S.front.resize(M); S.back.resize(M);
        for(int i=0;i<M;i++) cin>>S.front[i];
        for(int i=0;i<M;i++) cin>>S.back[i];
        S.G.assign(M,string(S.K,'.'));
        for(int y=0;y<M;y++){
            for(int t=0;t<N;t++) S.G[y][t]=S.front[y][t];
            for(int t=0;t<N;t++) S.G[y][N+t]=S.back[M-1-y][t];
        }
        auto physId=[&](char side,int u,int v)->int{
            if(side=='F'||side=='f'){
                int t=v-1, y=u-1;
                return y*S.K+t;
            } else {
                int t=N+v-1, y=M-u;
                return y*S.K+t;
            }
        };
        S.targetId1=physId(c1,u1,v1);
        S.targetId2=physId(c2,u2,v2);
        S.tIdX=S.tIdZ=-1;
        char ch1=S.G[S.targetId1/S.K][S.targetId1%S.K];
        char ch2=S.G[S.targetId2/S.K][S.targetId2%S.K];
        if(ch1=='x') S.tIdX=S.targetId1; else if(ch1=='z') S.tIdZ=S.targetId1;
        if(ch2=='x') S.tIdX=S.targetId2; else if(ch2=='z') S.tIdZ=S.targetId2;
        // build obs/prefs
        S.rowObs.assign(M,{});
        S.colObs.assign(S.K,{});
        S.rowPref.assign(M*(S.K+1),0);
        S.colPref.assign(S.K*(M+1),0);
        for(int y=0;y<M;y++){
            int base=y*(S.K+1);
            for(int t=0;t<S.K;t++){
                bool oc=S.G[y][t]!='.';
                S.rowPref[base+t+1]=S.rowPref[base+t]+(oc?1:0);
                if(oc){ S.rowObs[y].push_back(t); S.colObs[t].push_back(y); }
            }
        }
        for(int t=0;t<S.K;t++){
            int base=t*(M+1);
            for(int y=0;y<M;y++){
                bool oc=S.G[y][t]!='.';
                S.colPref[base+y+1]=S.colPref[base+y]+(oc?1:0);
            }
        }
        S.enumerateTargetPaths();
        // single obstacle candidates: run DP by needed source types
        bool needFromX=false, needFromZ=false;
        for(int id=0; id<M*S.K; id++){
            if(S.singleBest[id]>=INF) continue;
            char ch=S.G[id/S.K][id%S.K];
            if(ch=='x') needFromZ=true;
            else if(ch=='z') needFromX=true;
        }
        vector<int> gvec;
        if(needFromX){
            S.computeNearest('x', S.tIdX, gvec);
            for(int id=0; id<M*S.K; id++){
                if(S.singleBest[id]>=INF) continue;
                if(S.G[id/S.K][id%S.K]=='z' && gvec[id]<INF){
                    S.ans=min(S.ans, S.singleBest[id]+gvec[id]);
                }
            }
        }
        if(needFromZ){
            S.computeNearest('z', S.tIdZ, gvec);
            for(int id=0; id<M*S.K; id++){
                if(S.singleBest[id]>=INF) continue;
                if(S.G[id/S.K][id%S.K]=='x' && gvec[id]<INF){
                    S.ans=min(S.ans, S.singleBest[id]+gvec[id]);
                }
            }
        }
        if(S.ans>=INF) cout<<-1<<"\n";
        else cout<<S.ans<<"\n";
    }
    return 0;
}
