#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
int main(){
    int C; if(scanf("%d",&C)!=1) return 0;
    while(C--){
        int N; scanf("%d",&N);
        int P; scanf("%d",&P);
        vector<long long> freeAt(N,0);
        long long total=0;
        for(int i=0;i<P;i++){
            long long t; int k; scanf("%lld %d",&t,&k);
            long long dur=5+k;
            int best=-1;
            for(int c=0;c<N;c++) if(freeAt[c]<=t){ best=c; break; }
            if(best<0){
                for(int c=0;c<N;c++) if(best<0 || freeAt[c]<freeAt[best]) best=c;
            }
            long long start = max(t, freeAt[best]);
            long long finish = start + dur;
            freeAt[best]=finish;
            total += finish - t;
        }
        printf("%lld\n",total);
    }
    return 0;
}
