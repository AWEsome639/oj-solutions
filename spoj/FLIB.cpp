#include <cstdio>
#include <cstring>
using namespace std;
typedef long long ll;
const ll MOD = 1000000007LL;
static ll pw[52][3][3];
static void mulMat(const ll A[3][3], const ll B[3][3], ll C[3][3]){
    for(int i=0;i<3;i++) for(int j=0;j<3;j++){
        ll s = 0;
        for(int k=0;k<3;k++) s += A[i][k]*B[k][j] % MOD;
        C[i][j] = s % MOD;
    }
}
int main(){
    ll T[3][3] = {{2,3,0},{3,5,0},{2,3,1}};
    for(int i=0;i<3;i++) for(int j=0;j<3;j++) pw[0][i][j] = T[i][j];
    for(int b=1;b<52;b++) mulMat(pw[b-1], pw[b-1], pw[b]);
    int t;
    if(scanf("%d",&t)!=1) return 0;
    char nb[64];
    while(t--){
        scanf("%63s", nb);
        unsigned long long n = 0;
        for(int i=0; nb[i]; i++) n = n*10ULL + (unsigned long long)(nb[i]-'0');
        ll v[3] = {1,0,0};
        for(int b=0;b<52;b++){
            if((n>>b)&1ULL){
                ll w[3];
                for(int i=0;i<3;i++){
                    ll s=0;
                    for(int k=0;k<3;k++) s += v[k]*pw[b][i][k] % MOD;
                    w[i] = s % MOD;
                }
                v[0]=w[0]; v[1]=w[1]; v[2]=w[2];
            }
        }
        printf("%lld\n", v[2]);
    }
    return 0;
}
