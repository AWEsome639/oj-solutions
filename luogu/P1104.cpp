#include <cstdio>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;
struct P{ char name[64]; int y,m,d,idx; };
int main(){
    int n; if(scanf("%d",&n)!=1)return 0;
    vector<P> v(n);
    for(int i=0;i<n;i++){
        if(scanf("%63s %d %d %d",v[i].name,&v[i].y,&v[i].m,&v[i].d)!=4) return 0;
        v[i].idx=i;
    }
    sort(v.begin(), v.end(), [](const P&a,const P&b){
        if(a.y!=b.y) return a.y<b.y;
        if(a.m!=b.m) return a.m<b.m;
        if(a.d!=b.d) return a.d<b.d;
        return a.idx>b.idx;    // 年龄相同 ⇒ 输入靠后的先输出
    });
    for(auto&p:v) printf("%s\n", p.name);
    return 0;
}
