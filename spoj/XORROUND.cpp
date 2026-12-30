#include <cstdio>
#include <vector>
using namespace std;
int main(){
    int T; if(scanf("%d",&T)!=1) return 0;
    while(T--){
        int n; long long K; scanf("%d %lld",&n,&K);
        vector<int> A(n); for(int i=0;i<n;i++) scanf("%d",&A[i]);
        vector<unsigned char> c(n,0);
        c[0]=1;
        for(int b=0;b<62;b++){
            if(((K>>b)&1LL)==0) continue;
            long long s = (1LL<<b) % n;   /* b<=61, n<=500 */
            vector<unsigned char> nc(n,0);
            for(int i=0;i<n;i++){
                int a1 = (int)((i - s % n + n) % n);
                int a2 = (int)((i + s) % n);
                nc[i] = (unsigned char)(c[i] ^ c[a1] ^ c[a2]);
            }
            c.swap(nc);
        }
        for(int i=0;i<n;i++){
            int v=0;
            for(int j=0;j<n;j++) if(c[j]) v ^= A[(i+j)%n];
            if(i) printf(" ");
            printf("%d",v);
        }
        printf("\n");
    }
    return 0;
}
