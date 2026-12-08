#include <cstdio>
#include <vector>
#include <set>
#include <algorithm>
using namespace std;
int main(){
    int n,m;
    if(scanf("%d %d",&n,&m)!=2)return 0;
    // 最小质因子筛
    vector<int> spf(n+1,0);
    vector<int> primes;
    for(int i=2;i<=n;i++){
        if(!spf[i]){ spf[i]=i; primes.push_back(i); }
        for(int p:primes){ if((long long)i*p>n) break; spf[i*p]=p; if(i%p==0) break; }
    }
    vector<set<int>> who(n+1);   // who[p]：开着的、能被 p 整除的编号
    vector<char> on(n+1,0);
    char op[4]; int x;
    for(int q=0;q<m;q++){
        if(scanf("%s %d",op,&x)!=2) return 0;
        if(op[0]=='+'){
            if(on[x]){ printf("Already on\n"); continue; }
            // 枚举 x 的质因子，找最小冲突
            int t=x, conflict=-1;
            while(t>1){
                int p=spf[t];
                while(t%p==0) t/=p;
                if(!who[p].empty()){
                    int cand=*who[p].begin();
                    if(conflict<0 || cand<conflict) conflict=cand;
                }
            }
            if(conflict>0){ printf("Conflict with %d\n", conflict); continue; }
            on[x]=1;
            t=x;
            while(t>1){ int p=spf[t]; while(t%p==0) t/=p; who[p].insert(x); }
            printf("Success\n");
        } else {
            if(!on[x]){ printf("Already off\n"); continue; }
            on[x]=0;
            int t=x;
            while(t>1){ int p=spf[t]; while(t%p==0) t/=p; who[p].erase(x); }
            printf("Success\n");
        }
    }
    return 0;
}
