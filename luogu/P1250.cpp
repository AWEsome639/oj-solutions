#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
struct Req{int b,e,t;};
int main(){
    int n,h;
    if(scanf("%d",&n)!=1)return 0;
    if(scanf("%d",&h)!=1)return 0;
    vector<Req> r(h);
    for(int i=0;i<h;i++){ if(scanf("%d %d %d",&r[i].b,&r[i].e,&r[i].t)!=3) return 0; }
    // 按右端点升序贪心：每个区间从最右端往左补树
    sort(r.begin(), r.end(), [](const Req&x,const Req&y){ return x.e<y.e; });
    vector<char> planted(n+2,0);
    int total=0;
    for(int i=0;i<h;i++){
        int cnt=0;
        for(int x=r[i].b;x<=r[i].e;x++) if(planted[x]) cnt++;
        for(int x=r[i].e; x>=r[i].b && cnt<r[i].t; x--){
            if(!planted[x]){ planted[x]=1; cnt++; total++; }
        }
    }
    printf("%d\n", total);
    return 0;
}
