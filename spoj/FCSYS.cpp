#include <bits/stdc++.h>
using namespace std;
int main(){
    int N,K; int cs=0;
    static double ang[5005*2+5];
    while(scanf("%d %d",&N,&K)==2){
        if(N==0&&K==0) break;
        vector<pair<double,long long> > pts(N);
        for(int i=0;i<N;i++){
            long long x,y; scanf("%lld %lld",&x,&y);
            pts[i].first = atan2((double)y,(double)x);
            pts[i].second = x*x + y*y;
        }
        sort(pts.begin(), pts.end());
        if(K==0||N==0){ printf("Case #%d: 0.00\n", ++cs); continue; }
        vector<long long> ds; ds.reserve(N);
        for(int i=0;i<N;i++) ds.push_back(pts[i].second);
        sort(ds.begin(), ds.end());
        ds.erase(unique(ds.begin(), ds.end()), ds.end());
        double ans = 1e100;
        for(size_t t=0;t<ds.size();t++){
            long long v = ds[t];
            int m = 0;
            for(int i=0;i<N;i++) if(pts[i].second <= v) ang[m++] = pts[i].first;
            if(m < K) continue;
            double best = 1e100;
            for(int i=0;i<m;i++){
                int j = i + K - 1;
                double right = (j < m) ? ang[j] : (ang[j-m] + 2.0*M_PI);
                double w = right - ang[i];
                if(w < best) best = w;
            }
            double area = 0.5 * best * (double)v;
            if(area < ans) ans = area;
        }
        if(ans < 5e-9) ans = 0.0;
        printf("Case #%d: %.2f\n", ++cs, ans);
    }
    return 0;
}
