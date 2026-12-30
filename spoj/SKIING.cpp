#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
int main(){
    int N; if(scanf("%d",&N)!=1) return 0;
    vector<double> A(N), B(N);
    for(int i=0;i<N;i++) scanf("%lf %lf",&A[i],&B[i]);
    vector<double> pts;
    for(int i=0;i<N;i++){ pts.push_back(A[i]); pts.push_back(B[i]); }
    sort(pts.begin(), pts.end());
    pts.erase(unique(pts.begin(), pts.end(), [](double x,double y){ return x==y; }), pts.end());
    long double total=0.0L;
    for(size_t s=0;s+1<pts.size();s++){
        long double l=pts[s], r=pts[s+1];
        if(r<=l) continue;
        if(r<=A[0] || l>=B[0]) continue;
        if(l<A[0]) l=A[0];
        if(r>B[0]) r=B[0];
        long double mid = (l+r)/2;
        bool zero=false;
        vector<long double> poly(1,1.0L);
        for(int i=1;i<N;i++){
            long double fl, fr;
            if(mid >= B[i]) { zero=true; break; }
            if(mid <= A[i]) { fl=1.0L; fr=1.0L; }
            else {
                fl = (B[i]-l)/(B[i]-A[i]);
                fr = (B[i]-r)/(B[i]-A[i]);
            }
            vector<long double> np(poly.size()+1, 0.0L);
            for(size_t k=0;k<poly.size();k++){
                np[k] += poly[k]*fl;
                np[k+1] += poly[k]*(fr-fl);
            }
            poly.swap(np);
        }
        if(zero) continue;
        long double integ=0.0L;
        for(size_t k=0;k<poly.size();k++) integ += poly[k]/(long double)(k+1);
        total += (r-l)*integ;
    }
    long double ans = total/(long double)(B[0]-A[0]);
    printf("%.6f\n",(double)ans);
    return 0;
}
