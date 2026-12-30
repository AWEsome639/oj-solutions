#include <cstdio>
#include <algorithm>
using namespace std;
static int w[1005];
int main(){
    int T; if(scanf("%d",&T)!=1) return 0;
    while(T--){
        long long a,b,h,v;
        scanf("%lld %lld %lld %lld",&a,&b,&h,&v);
        int N; scanf("%d",&N);
        for(int i=0;i<N;i++) scanf("%d",&w[i]);
        sort(w,w+N,greater<int>());
        long long need=h-v, s=0;
        int cnt=N;
        for(int i=0;i<N;i++){ s+=w[i]; if(s>need){ cnt=i+1; break; } }
        printf("%d\n", cnt);
    }
    return 0;
}
