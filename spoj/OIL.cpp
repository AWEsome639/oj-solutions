#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef long double ld;
typedef __int128 lll;

struct Pt { ll x,y; int h; };
static inline lll cross(const Pt&a,const Pt&b,const Pt&c){
    return (lll)(b.x-a.x)*(c.y-a.y) - (lll)(b.y-a.y)*(c.x-a.x);
}
static const ll INFY = (ll)4e18;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    while(cin>>n && n){
        vector<Pt> p(n);
        for(int i=0;i<n;i++) cin>>p[i].x>>p[i].y>>p[i].h;
        {
            lll s2=0;
            for(int i=0;i<n;i++){ int j=(i+1)%n; s2 += (lll)p[i].x*p[j].y - (lll)p[j].x*p[i].y; }
            if(s2<0) reverse(p.begin(),p.end());
        }
        // remove collinear vertices (both holes and non-holes), carrying minimum hole height on merged edges
        vector<int> prv(n), nxt(n);
        vector<char> alive(n,1);
        vector<ll> edgeMin(n, INFY);
        for(int i=0;i<n;i++){ prv[i]=(i-1+n)%n; nxt[i]=(i+1)%n; }
        int remaining=n;
        deque<int> q;
        for(int i=0;i<n;i++) if(cross(p[prv[i]],p[i],p[nxt[i]])==0) q.push_back(i);
        while(!q.empty() && remaining>3){
            int v=q.front(); q.pop_front();
            if(!alive[v] || remaining<=3) continue;
            int a=prv[v], b=nxt[v];
            if(cross(p[a],p[v],p[b])!=0) continue;
            ll add = p[v].h ? p[v].y : INFY;
            ll mn = min(edgeMin[a], min(edgeMin[v], add));
            edgeMin[a]=mn; edgeMin[v]=INFY;
            nxt[a]=b; prv[b]=a; alive[v]=0; remaining--;
            if(remaining>3){
                int pa=prv[a], nb=nxt[a];
                if(cross(p[pa],p[a],p[nb])==0) q.push_back(a);
                int pb=prv[b], nb2=nxt[b];
                if(cross(p[pb],p[b],p[nb2])==0) q.push_back(b);
            }
        }
        int start=0; while(!alive[start]) start++;
        vector<int> red;
        { int cur=start; do { red.push_back(cur); cur=nxt[cur]; } while(cur!=start); }
        int m=(int)red.size();
        vector<ll> X(m), Y(m);
        vector<int> holeFlag(m);
        vector<int> origId(m);
        for(int i=0;i<m;i++){
            int o=red[i]; origId[i]=o; X[i]=p[o].x; Y[i]=p[o].y; holeFlag[i]=p[o].h;
        }
        // ear clipping
        vector<int> prv2(m), nxt2(m);
        vector<char> alive2(m,1);
        for(int i=0;i<m;i++){ prv2[i]=(i-1+m)%m; nxt2[i]=(i+1)%m; }
        struct Tri { int a,b,c; };
        vector<Tri> tris; tris.reserve(max(0,m-2));
        vector<ll> esc; esc.reserve(max(0,m-2));
        auto addTri=[&](int a,int b,int c){
            tris.push_back({a,b,c});
            ll e=INFY;
            if(holeFlag[a]) e=min(e,Y[a]);
            if(holeFlag[b]) e=min(e,Y[b]);
            if(holeFlag[c]) e=min(e,Y[c]);
            esc.push_back(e);
        };
        auto insideTri=[&](int a,int b,int c,int w)->bool{
            // upper bound bbox
            ll minx=min(X[a],min(X[b],X[c])), maxx=max(X[a],max(X[b],X[c]));
            ll miny=min(Y[a],min(Y[b],Y[c])), maxy=max(Y[a],max(Y[b],Y[c]));
            if(X[w]<minx || X[w]>maxx || Y[w]<miny || Y[w]>maxy) return false;
            lll c1=cross(Pt{X[a],Y[a],0},Pt{X[b],Y[b],0},Pt{X[w],Y[w],0});
            lll c2=cross(Pt{X[b],Y[b],0},Pt{X[c],Y[c],0},Pt{X[w],Y[w],0});
            lll c3=cross(Pt{X[c],Y[c],0},Pt{X[a],Y[a],0},Pt{X[w],Y[w],0});
            return c1>=0 && c2>=0 && c3>=0;
        };
        int rem2=m;
        int cur=0;
        while(rem2>3){
            bool found=false;
            int scan=cur;
            for(int it=0; it<rem2; it++){
                int v=scan;
                int a=prv2[v], b=nxt2[v];
                Pt A{X[a],Y[a],0}, B{X[v],Y[v],0}, C{X[b],Y[b],0};
                if(cross(A,B,C)>0){
                    bool ear=true;
                    int w=nxt2[b];
                    while(w!=a){
                        if(insideTri(a,v,b,w)){ ear=false; break; }
                        w=nxt2[w];
                    }
                    if(ear){
                        addTri(a,v,b);
                        nxt2[a]=b; prv2[b]=a; alive2[v]=0; rem2--;
                        scan=nxt2[a];
                        cur=scan;
                        found=true;
                        break;
                    }
                }
                scan=nxt2[v];
            }
            if(!found){
                // fallback: try any convex vertex without containment (should not happen for simple polygon)
                break;
            }
        }
        if(rem2==3){
            int a=0; while(!alive2[a]) a++;
            int b=nxt2[a], c=nxt2[b];
            addTri(a,b,c);
        }
        int T=(int)tris.size();
        // build edges and adjacency
        unordered_map<unsigned long long, pair<int,int> > emap;
        emap.reserve(T*4+16);
        vector<vector<pair<int,ll> > > adj(T);
        auto ekey=[](int a,int b)->unsigned long long{
            if(a>b) swap(a,b);
            return ((unsigned long long)(unsigned int)a<<32) | (unsigned int)b;
        };
        auto edgeWeight=[&](int a,int b)->ll{
            ll ya=Y[a], yb=Y[b];
            return min(ya,yb);
        };
        for(int ti=0; ti<T; ti++){
            int vv[3]={tris[ti].a,tris[ti].b,tris[ti].c};
            for(int e=0;e<3;e++){
                int a=vv[e], b=vv[(e+1)%3];
                auto key=ekey(a,b);
                auto it=emap.find(key);
                if(it==emap.end()){
                    emap[key]={ti,-1};
                } else {
                    int t1=it->second.first;
                    if(it->second.second==-1){
                        it->second.second=ti;
                        ll w=edgeWeight(a,b);
                        adj[t1].push_back({ti,w});
                        adj[ti].push_back({t1,w});
                    }
                }
            }
        }
        // boundary edges: connect removed collinear holes on that boundary edge to its unique triangle
        for(int i=0;i<m;i++){
            int j=(i+1)%m;
            int a=i,b=j;
            auto key=ekey(a,b);
            auto it=emap.find(key);
            if(it!=emap.end()){
                int ti=it->second.first;
                int oid=origId[a];
                if(edgeMin[oid]<esc[ti]) esc[ti]=edgeMin[oid];
            }
        }
        // minimax Dijkstra from holes
        priority_queue<pair<ll,int>, vector<pair<ll,int> >, greater<pair<ll,int> > > pq;
        for(int i=0;i<T;i++) if(esc[i]<INFY) pq.push({esc[i],i});
        while(!pq.empty()){
            pair<ll,int> pr=pq.top(); pq.pop();
            ll d=pr.first; int u=pr.second;
            if(d!=esc[u]) continue;
            for(auto &pr: adj[u]){
                int v=pr.first; ll w=pr.second;
                ll nd=max(d,w);
                if(nd<esc[v]){ esc[v]=nd; pq.push({nd,v}); }
            }
        }
        // sum clipped triangle areas
        ld total=0;
        auto triAreaClip=[&](const Tri& tr, ll cap)->ld{
            ld xs[3]={(ld)X[tr.a],(ld)X[tr.b],(ld)X[tr.c]};
            ld ys[3]={(ld)Y[tr.a],(ld)Y[tr.b],(ld)Y[tr.c]};
            if(cap>=INFY/2){
                ld s=0;
                for(int i=0;i<3;i++){ int j=(i+1)%3; s+=xs[i]*ys[j]-xs[j]*ys[i]; }
                return fabsl(s)/2;
            }
            // clip polygon by y <= cap
            vector<pair<ld,ld> > out;
            for(int i=0;i<3;i++){
                int j=(i+1)%3;
                ld ax=xs[i], ay=ys[i], bx=xs[j], by=ys[j];
                bool ina=ay<=cap+1e-12L, inb=by<=cap+1e-12L;
                if(ina) out.push_back({ax,ay});
                if(ina!=inb){
                    ld t=(cap-ay)/(by-ay);
                    out.push_back({ax+t*(bx-ax), (ld)cap});
                }
            }
            if(out.size()<3) return 0;
            ld s=0;
            for(size_t i=0;i<out.size();i++){
                size_t j=(i+1)%out.size();
                s+=out[i].first*out[j].second - out[j].first*out[i].second;
            }
            return fabsl(s)/2;
        };
        for(int i=0;i<T;i++) total += triAreaClip(tris[i], esc[i]);
        long long ans=llroundl(total);
        cout<<ans<<'\n';
    }
    return 0;
}
