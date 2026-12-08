// P1515 旅行
// 固定旅馆位置 + N 个新增旅馆；每天行驶距离必须在 [A,B] 内，求从 0 到 7000 的方案数。
// 排序去重后做 DP：ways[i] = Σ ways[j]（A <= p[i]-p[j] <= B）。
#include <cstdio>
#include <algorithm>
using namespace std;
int main(){
    int A,B,N;
    if(scanf("%d %d %d",&A,&B,&N)!=3) return 0;
    static long long p[64];
    int cnt=0;
    long long base[14]={0,990,1010,1970,2030,2940,3060,3930,4060,4970,5030,5990,6010,7000};
    for(int i=0;i<14;i++) p[cnt++]=base[i];
    for(int i=0;i<N;i++){ long long m; scanf("%lld",&m); p[cnt++]=m; }
    sort(p,p+cnt);
    int uniq=0;
    for(int i=0;i<cnt;i++) if(i==0 || p[i]!=p[i-1]) p[uniq++]=p[i];
    cnt=uniq;
    static long long ways[64];
    ways[0]=1;
    for(int i=1;i<cnt;i++){
        long long s=0;
        for(int j=0;j<i;j++){
            long long d=p[i]-p[j];
            if(d>=A && d<=B) s+=ways[j];
        }
        ways[i]=s;
    }
    printf("%lld\n", ways[cnt-1]);
    return 0;
}
