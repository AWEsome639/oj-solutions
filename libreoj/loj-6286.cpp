#include <bits/stdc++.h>
using namespace std;
int main(){
    int T; scanf("%d",&T);
    const double PI=acos(-1.0);
    while(T--){
        int a,b; scanf("%d %d",&a,&b);
        vector<pair<double,double>> cut;
        if(a<b) cut.push_back({(double)a,(double)b});
        else { cut.push_back({(double)a,360.0}); cut.push_back({0.0,(double)b}); }
        vector<pair<double,double>> front={{270.0,360.0},{0.0,90.0}};
        double ans=0;
        for(auto c:cut){
            for(auto f:front){
                double l=max(c.first,f.first), r=min(c.second,f.second);
                if(l<r) ans += sin(r*PI/180.0)-sin(l*PI/180.0);
            }
        }
        double pct=ans/2*100.0;
        printf("%.1f%%\n", pct);
    }
    return 0;
}
// Time: O(T), Memory: O(1)
