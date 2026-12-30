#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef long double ld;
struct Pt { ld x,y; };
struct Line { ll dx,dy,c; bool start=false,end=false; vector<pair<ld,int>> pts; };
struct Node { int lineA,lineB; ld x,y; };

static inline ld distp(const Pt&a,const Pt&b){ ld dx=a.x-b.x,dy=a.y-b.y; return sqrtl(dx*dx+dy*dy); }

struct DSU { vector<int> p; DSU(int n):p(n){iota(p.begin(),p.end(),0);} int f(int x){return p[x]==x?x:p[x]=DSU::f(p[x]);} };

int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int N; int cas=0;
    cout<<fixed<<setprecision(5);
    while(cin>>N && N){
        ll xs,ys,xt,yt; cin>>xs>>ys>>xt>>yt;
        struct El{ll ax,ay,bx,by;}; vector<El> es(N);
        for(auto &e:es) cin>>e.ax>>e.ay>>e.bx>>e.by;
        cas++;
        if(xs==xt && ys==yt){ cout<<"Case "<<cas<<": "<<0.0L<<"\n"; continue; }
        map<tuple<ll,ll,ll>,int> mp;
        vector<Line> lines;
        auto getLine=[&](ll px,ll py,ll dx,ll dy,bool st,bool en){
            if(dx==0 && dy==0) return -1;
            ll g=std::gcd(llabs(dx),llabs(dy)); dx/=g; dy/=g;
            if(dx<0 || (dx==0 && dy<0)){ dx=-dx; dy=-dy; }
            ll c = (-dy)*px + dx*py;
            auto key=make_tuple(dx,dy,c);
            auto it=mp.find(key);
            if(it!=mp.end()){
                int id=it->second;
                if(st) lines[id].start=true;
                if(en) lines[id].end=true;
                return id;
            }
            int id=lines.size();
            mp[key]=id;
            Line L; L.dx=dx; L.dy=dy; L.c=c; L.start=st; L.end=en;
            lines.push_back(L);
            return id;
        };
        for(auto &e:es){
            ll ex=e.bx-e.ax, ey=e.by-e.ay;
            if(ex==0 && ey==0) continue;
            // normal direction perpendicular to electrode
            ll dx=-ey, dy=ex;
            ll el2 = ex*ex+ey*ey;
            auto inStrip=[&](ll x,ll y){
                ll vx=x-e.ax, vy=y-e.ay;
                ll d=vx*ex+vy*ey;
                return d>=0 && d<=el2;
            };
            if(inStrip(xs,ys)) getLine(xs,ys,dx,dy,true,false);
            if(inStrip(xt,yt)) getLine(xt,yt,dx,dy,false,true);
            getLine(e.ax,e.ay,dx,dy,false,false);
            getLine(e.bx,e.by,dx,dy,false,false);
        }
        int M=lines.size();
        vector<Node> nodes;
        int sId=-1,tId=-1;
        nodes.push_back({-1,-1,(ld)xs,(ld)ys}); sId=0;
        nodes.push_back({-1,-1,(ld)xt,(ld)yt}); tId=1;
        for(int i=0;i<M;i++){
            if(lines[i].start) lines[i].pts.push_back({(ld)(lines[i].dx*xs + lines[i].dy*ys),sId}); // temp t numerator later? use dot with d
            if(lines[i].end) lines[i].pts.push_back({(ld)(lines[i].dx*xt + lines[i].dy*yt),tId});
        }
        // Need parameter compatible with dot(p,d); for S/T dot integer exact same formula dx*x+dy*y yes.
        for(int i=0;i<M;i++) for(int j=i+1;j<M;j++){
            ll dx1=lines[i].dx, dy1=lines[i].dy, c1=lines[i].c;
            ll dx2=lines[j].dx, dy2=lines[j].dy, c2=lines[j].c;
            ll D = dx1*dy2 - dy1*dx2;
            if(D==0) continue;
            // solve -dy*x + dx*y = c
            // x = (c1*dx2 - dx1*c2)/D ? Let's derive with matrix [-dy1, dx1; -dy2, dx2]
            // determinant = (-dy1)*dx2 - dx1*(-dy2) = dx1*dy2 - dy1*dx2 = D
            // x numerator = c1*dx2 - dx1*c2
            // y numerator = (-dy1)*c2 - c1*(-dy2) = c1*dy2 - dy1*c2
            ld x = (ld)(c1*dx2 - dx1*c2)/(ld)D;
            ld y = (ld)(c1*dy2 - dy1*c2)/(ld)D;
            int id=nodes.size();
            nodes.push_back({i,j,x,y});
            lines[i].pts.push_back({(ld)(dx1*x+dy1*y),id});
            lines[j].pts.push_back({(ld)(dx2*x+dy2*y),id});
        }
        vector<vector<pair<int,ld>>> adj(nodes.size());
        auto addEdge=[&](int u,int v,ld w){ if(u==v) return; adj[u].push_back({v,w}); adj[v].push_back({u,w}); };
        for(int i=0;i<M;i++){
            auto &vp=lines[i].pts;
            sort(vp.begin(),vp.end(), [](auto&a,auto&b){return a.first<b.first;});
            ld len = sqrtl((ld)lines[i].dx*lines[i].dx + (ld)lines[i].dy*lines[i].dy);
            for(size_t k=0;k+1<vp.size();k++){
                ld t1=vp[k].first/len, t2=vp[k+1].first/len; // dot/|d| = signed coordinate
                ld w=fabsl(t2-t1);
                addEdge(vp[k].second,vp[k+1].second,w);
            }
        }
        priority_queue<pair<ld,int>,vector<pair<ld,int>>,greater<pair<ld,int>>> pq;
        vector<ld> dist(nodes.size(),1e100L);
        dist[sId]=0; pq.push({0,sId});
        while(!pq.empty()){
            auto [d,u]=pq.top(); pq.pop();
            if(d>dist[u]+1e-18L) continue;
            if(u==tId) break;
            for(auto &ed:adj[u]){
                int v=ed.first; ld nd=d+ed.second;
                if(nd<dist[v]-1e-18L){ dist[v]=nd; pq.push({nd,v}); }
            }
        }
        cout<<"Case "<<cas<<": ";
        if(dist[tId]>=1e90L) cout<<"Impossible\n";
        else cout<<(double)dist[tId]<<"\n";
    }
    return 0;
}
