#include <cstdio>
#include <vector>
using namespace std;
typedef unsigned long long ull;

int main(){
    static const int LIM = 10000000;              /* sqrt(1e14) */
    vector<char> isp(LIM+1, 1);
    isp[0]=isp[1]=0;
    for(int i=2;(long long)i*i<=LIM;i++) if(isp[i])
        for(long long j=(long long)i*i;j<=LIM;j+=i) isp[j]=0;
    vector<int> pr; pr.reserve(700000);
    for(int i=2;i<=LIM;i++) if(isp[i]) pr.push_back(i);
    vector<char>().swap(isp);

    int T; if(scanf("%d",&T)!=1) return 0;
    const int CH = 1<<20;
    vector<ull> rem(CH);
    vector<unsigned char> cnt(CH);
    vector<char> flag;
    while(T--){
        ull N,M; scanf("%llu %llu",&N,&M);
        ull L = M-N+1;
        flag.assign((size_t)L, 0);
        for(ull s=N; s<=M; ){
            ull e = s+CH-1; if(e>M) e=M;
            int len = (int)(e-s+1);
            for(int i=0;i<len;i++){ rem[i]=s+i; cnt[i]=0; }
            for(size_t pi=0; pi<pr.size(); pi++){
                ull p = (ull)pr[pi];
                if(p*p>e) break;
                ull t = ((s+p-1)/p)*p;
                for(ull m=t; m<=e; m+=p){
                    int i = (int)(m-s);
                    while(rem[i]%p==0){ rem[i]/=p; cnt[i]++; if(cnt[i]>2) break; }
                }
            }
            for(int i=0;i<len;i++){
                int om = (int)cnt[i] + (rem[i]>1 ? 1 : 0);
                if(om==2){ ull v=s+i; flag[(size_t)(v-N)] = (v%2==0)? 1 : 2; }
            }
            s = e+1;
        }
        vector<ull> cur, best;
        for(ull i=0;i<L;i++){
            char f = flag[(size_t)i];
            if(f==0) continue;                 /* not a semiprime: not in the list, does not break a run */
            if(f==2){ cur.clear(); continue; } /* odd semiprime breaks an even run */
            cur.push_back(N+i);
            if(cur.size()>best.size()) best=cur;
        }
        printf("%d\n",(int)best.size());
        for(size_t k=0;k<best.size();k++){
            if(k) printf(" ");
            printf("%llu",best[k]);
        }
        printf("\n");
    }
    return 0;
}
