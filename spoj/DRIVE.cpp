#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;

struct RadixHeap {
    static const int B = 65;
    vector<pair<ull,int> > v[B];
    ull last = 0;
    size_t sz = 0;
    static int bsr(ull x) { return x ? 64 - __builtin_clzll(x) : 0; }
    void clear() { for (int i=0;i<B;i++) v[i].clear(); last=0; sz=0; }
    bool empty() const { return sz==0; }
    void push(ull key, int val) {
        int b = bsr(key ^ last);
        v[b].push_back({key,val});
        sz++;
    }
    pair<ull,int> pop() {
        if (v[0].empty()) {
            int i=1; while (v[i].empty()) i++;
            ull mn=ULLONG_MAX;
            for (auto &p : v[i]) if (p.first < mn) mn = p.first;
            last = mn;
            for (auto &p : v[i]) v[bsr(p.first ^ last)].push_back(p);
            v[i].clear();
        }
        auto res = v[0].back();
        v[0].pop_back();
        sz--;
        return res;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        ll xa, ya, xb, yb;
        cin >> xa >> ya >> xb >> yb;
        int n; cin >> n;
        struct Rect { ll x1,y1,x2,y2; int t; };
        vector<Rect> rects(n);
        vector<ll> xs, ys;
        xs.reserve(2*n+2); ys.reserve(2*n+2);
        xs.push_back(xa); xs.push_back(xb);
        ys.push_back(ya); ys.push_back(yb);
        for (int i=0;i<n;i++) {
            cin >> rects[i].x1 >> rects[i].y1 >> rects[i].x2 >> rects[i].y2 >> rects[i].t;
            xs.push_back(rects[i].x1); xs.push_back(rects[i].x2);
            ys.push_back(rects[i].y1); ys.push_back(rects[i].y2);
        }
        sort(xs.begin(), xs.end()); xs.erase(unique(xs.begin(), xs.end()), xs.end());
        sort(ys.begin(), ys.end()); ys.erase(unique(ys.begin(), ys.end()), ys.end());
        int nx=(int)xs.size(), ny=(int)ys.size();
        int W=nx-1, H=ny-1;
        vector<int> hc((size_t)W*ny, 10);
        vector<int> vc((size_t)nx*H, 10);
        for (auto &r : rects) {
            int ix1=(int)(lower_bound(xs.begin(),xs.end(),r.x1)-xs.begin());
            int ix2=(int)(lower_bound(xs.begin(),xs.end(),r.x2)-xs.begin());
            int iy1=(int)(lower_bound(ys.begin(),ys.end(),r.y1)-ys.begin());
            int iy2=(int)(lower_bound(ys.begin(),ys.end(),r.y2)-ys.begin());
            for (int iy=iy1+1; iy<iy2; iy++) {
                size_t base=(size_t)iy*W;
                for (int ix=ix1; ix<ix2; ix++) hc[base+ix]=r.t;
            }
            for (int iy=iy1; iy<iy2; iy++) {
                size_t base=(size_t)iy*nx;
                for (int ix=ix1+1; ix<ix2; ix++) vc[base+ix]=r.t;
            }
        }
        int sx=(int)(lower_bound(xs.begin(),xs.end(),xa)-xs.begin());
        int sy=(int)(lower_bound(ys.begin(),ys.end(),ya)-ys.begin());
        int tx=(int)(lower_bound(xs.begin(),xs.end(),xb)-xs.begin());
        int ty=(int)(lower_bound(ys.begin(),ys.end(),yb)-ys.begin());
        int start=sy*nx+sx, goal=ty*nx+tx;
        const ull INF=ULLONG_MAX;
        vector<ull> dist((size_t)nx*ny, INF);
        RadixHeap pq;
        auto heur=[&](int ix,int iy)->ull {
            ll dx = xs[ix] - xs[tx]; if (dx<0) dx=-dx;
            ll dy = ys[iy] - ys[ty]; if (dy<0) dy=-dy;
            return (ull)(dx+dy)*10ULL;
        };
        dist[start]=0;
        pq.push(heur(sx,sy), start);
        ull ans=0;
        while (!pq.empty()) {
            auto pr=pq.pop();
            ull f=pr.first; int id=pr.second;
            int ix=id % nx, iy=id / nx;
            ull g=dist[id];
            if (g==INF) continue;
            if (f != g + heur(ix,iy)) continue;
            if (id==goal) { ans=g; break; }
            // neighbors
            if (ix>0) {
                int nid=id-1;
                ull w=(ull)hc[(size_t)iy*W + (ix-1)]*(ull)(xs[ix]-xs[ix-1]);
                ull ng=g+w;
                if (ng<dist[nid]) { dist[nid]=ng; pq.push(ng+heur(ix-1,iy), nid); }
            }
            if (ix<nx-1) {
                int nid=id+1;
                ull w=(ull)hc[(size_t)iy*W + ix]*(ull)(xs[ix+1]-xs[ix]);
                ull ng=g+w;
                if (ng<dist[nid]) { dist[nid]=ng; pq.push(ng+heur(ix+1,iy), nid); }
            }
            if (iy>0) {
                int nid=id-nx;
                ull w=(ull)vc[(size_t)(iy-1)*nx + ix]*(ull)(ys[iy]-ys[iy-1]);
                ull ng=g+w;
                if (ng<dist[nid]) { dist[nid]=ng; pq.push(ng+heur(ix,iy-1), nid); }
            }
            if (iy<ny-1) {
                int nid=id+nx;
                ull w=(ull)vc[(size_t)iy*nx + ix]*(ull)(ys[iy+1]-ys[iy]);
                ull ng=g+w;
                if (ng<dist[nid]) { dist[nid]=ng; pq.push(ng+heur(ix,iy+1), nid); }
            }
        }
        cout << ans << '\n';
    }
    return 0;
}
