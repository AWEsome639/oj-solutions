// P1248 加工生产调度
// 两台机器流水作业（Johnson 规则）：先加工 A_i < B_i 的产品（按 A_i 升序），
// 再加工 A_i >= B_i 的产品（按 B_i 降序），拼起来即为最优顺序。
// 总时间用模拟计算：tA 累加 A，tB = max(tB, tA) + B，最后的 tB 即完工时间。
#include <cstdio>
#include <algorithm>
using namespace std;
struct Job{int id,a,b;};
static Job jb[1005], left_[1005], right_[1005];
int main(){
    int n;
    if(scanf("%d",&n)!=1) return 0;
    for(int i=0;i<n;i++){ scanf("%d",&jb[i].a); jb[i].id=i+1; }
    for(int i=0;i<n;i++) scanf("%d",&jb[i].b);
    int nl=0,nr=0;
    for(int i=0;i<n;i++){
        if(jb[i].a < jb[i].b) left_[nl++]=jb[i];
        else right_[nr++]=jb[i];
    }
    sort(left_, left_+nl, [](const Job&x,const Job&y){ return x.a<y.a; });
    sort(right_, right_+nr, [](const Job&x,const Job&y){ return x.b>y.b; });
    int order[1005], cnt=0;
    for(int i=0;i<nl;i++) order[cnt++]=left_[i].id;
    for(int i=0;i<nr;i++) order[cnt++]=right_[i].id;
    long long tA=0,tB=0;
    for(int i=0;i<n;i++){
        int id=order[i]-1;
        tA += jb[id].a;
        tB = (tB>tA? tB : tA) + jb[id].b;
    }
    printf("%lld\n", tB);
    for(int i=0;i<n;i++){ if(i) printf(" "); printf("%d", order[i]); }
    printf("\n");
    return 0;
}
