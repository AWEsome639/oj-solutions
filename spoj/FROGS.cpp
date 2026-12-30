#include <cstdio>
#include <vector>
#include <cstdint>
using namespace std;
int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    while(T--){
        int N;
        if(scanf("%d",&N)!=1) break;
        int K;
        if(scanf("%d",&K)!=1) break;
        int total=1<<N;
        int W=(total+63)/64;
        vector<vector<uint64_t>> pos(N, vector<uint64_t>(W,0));
        for(int k=0;k<N;k++){
            if(k>=6){
                for(int w=0;w<W;w++){
                    uint64_t base=(uint64_t)w*64;
                    pos[k][w]=((base>>k)&1)?~0ULL:0ULL;
                }
            } else {
                uint64_t unit=(1ULL<<(1<<k))-1;
                uint64_t pat=0;
                for(int p=0;p<64;p++) if((p>>k)&1) pat|=(1ULL<<p);
                (void)unit;
                for(int w=0;w<W;w++) pos[k][w]=pat;
            }
        }
        for(int q=0;q<K;q++){
            int a,b;
            if(scanf("%d %d",&a,&b)!=2) break;
            a--; b--;
            if(a>b){int t=a;a=b;b=t;}
            if(a==b) continue;
            for(int w=0;w<W;w++){
                uint64_t x=pos[a][w], y=pos[b][w];
                pos[a][w]=x&y;
                pos[b][w]=x|y;
            }
        }
        bool ok=true;
        for(int k=0;k+1<N && ok;k++){
            for(int w=0;w<W;w++){
                if(pos[k][w] & ~pos[k+1][w]){ ok=false; break; }
            }
        }
        printf("%s\n", ok?"YES":"NO");
    }
    return 0;
}
