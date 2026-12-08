#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
typedef long long ll;
struct Ant{ ll pos; int dir; int id; };
int main(){
    int n; ll t;
    if(scanf("%d %lld",&n,&t)!=2)return 0;
    vector<Ant> a(n);
    for(int i=0;i<n;i++){ if(scanf("%lld %d",&a[i].pos,&a[i].dir)!=2) return 0; a[i].id=i; }
    sort(a.begin(), a.end(), [](const Ant&x,const Ant&y){ return x.pos<y.pos; });
    // 最终位置（穿身而过）
    vector<ll> fp(n);
    for(int i=0;i<n;i++) fp[i]=a[i].pos + a[i].dir*t;
    vector<ll> sorted=fp;
    sort(sorted.begin(), sorted.end());
    // 第 i 只（按初始位置排序后）最终占据 sorted[i] 的位置，方向 = 原第 i 只的方向
    vector<ll> ansPos(n);
    vector<int> ansDir(n,0);
    for(int i=0;i<n;i++){
        ansPos[a[i].id]=sorted[i];
        ansDir[a[i].id]=a[i].dir;
    }
    // 处理「正在转向中」：最终位置相同的两只（同一时刻相遇掉头）方向都输出 0
    for(int i=0;i<n;i++){
        for(int j=i+1;j<n;j++){
            if(ansPos[i]==ansPos[j]){ ansDir[i]=0; ansDir[j]=0; }
        }
    }
    for(int i=0;i<n;i++) printf("%lld %d\n", ansPos[i], ansDir[i]);
    return 0;
}
