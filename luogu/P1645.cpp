#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
struct Seg{ int l,r,c; };
int main(){
    int N; if(scanf("%d",&N)!=1)return 0;
    vector<Seg> v(N);
    for(int i=0;i<N;i++){ if(scanf("%d %d %d",&v[i].l,&v[i].r,&v[i].c)!=3) return 0; }
    // 按右端点升序贪心：不足的从区间右端往左补
    sort(v.begin(), v.end(), [](const Seg&a,const Seg&b){ return a.r<b.r || (a.r==b.r && a.l<b.l); });
    const int MAXC=1005;
    vector<char> used(MAXC,0);
    int ans=0;
    for(auto&s:v){
        int cnt=0;
        for(int x=s.l;x<=s.r;x++) if(used[x]) cnt++;
        int need=s.c-cnt;
        for(int x=s.r;x>=s.l && need>0;x--){
            if(!used[x]){ used[x]=1; need--; ans++; }
        }
    }
    printf("%d\n", ans);
    return 0;
}
