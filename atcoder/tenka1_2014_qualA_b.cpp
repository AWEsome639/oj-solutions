#include <cstdio>
#include <cstring>
#include <vector>
static char s[1000005];
int main(){
    if(scanf("%s",s)!=1) return 0;
    int n=(int)strlen(s);
    int M=2*n+40;
    std::vector<int> ret(M+1,0), dmgCnt(M+1,0);
    std::vector<long long> dmgSum(M+1,0);
    long long bags=5, combo=0, total=0;
    long long busyUntil=-1;
    for(int t=0;t<=M;t++){
        if(ret[t]) bags+=ret[t];
        if(dmgCnt[t]){ total+=dmgSum[t]; combo+=dmgCnt[t]; }
        if(t%2==0){
            int k=t/2;
            if(k<n && t>=busyUntil){
                char c=s[k];
                if(c=='N' && bags>=1){
                    bags--;
                    long long f=combo/10;
                    dmgCnt[t+3]++; dmgSum[t+3]+= (10+f);
                    ret[t+13]++;
                } else if(c=='C' && bags>=3){
                    bags-=3;
                    long long f=combo/10;
                    dmgCnt[t+7]++; dmgSum[t+7]+= 5*(10+f);
                    ret[t+17]+=3;
                    busyUntil=t+5;
                }
            }
        }
    }
    printf("%lld\n", total);
    return 0;
}
