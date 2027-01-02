#include <bits/stdc++.h>
using namespace std;
int main(){
    int H,W; if(scanf("%d %d",&H,&W)!=2) return 0;
    vector<vector<long long>> C(H, vector<long long>(W));
    for(int i=0;i<H;i++) for(int j=0;j<W;j++) scanf("%lld",&C[i][j]);
    vector<vector<long long>> w(H, vector<long long>(W));
    for(int i=0;i<H;i++) for(int j=0;j<W;j++) w[i][j] = ((i+j)%2==0)? C[i][j] : -C[i][j];
    long long best=0;
    vector<long long> col(W,0);
    for(int r1=0;r1<H;r1++){
        fill(col.begin(), col.end(), 0);
        for(int r2=r1;r2<H;r2++){
            for(int c=0;c<W;c++) col[c]+=w[r2][c];
            unordered_map<long long,int> first;
            first.reserve(W*2);
            long long pref=0;
            first[0]=-1;
            for(int c=0;c<W;c++){
                pref+=col[c];
                auto it=first.find(pref);
                if(it==first.end()) first[pref]=c;
                else { long long area=(long long)(r2-r1+1)*(c-it->second); if(area>best) best=area; }
            }
        }
    }
    printf("%lld\n",best);
    return 0;
}
