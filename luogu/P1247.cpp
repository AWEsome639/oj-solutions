#include <cstdio>
using namespace std;
int main(){
    int k; if(scanf("%d",&k)!=1)return 0;
    int n[100005];
    int xr=0;
    for(int i=0;i<k;i++){ if(scanf("%d",&n[i])!=1) return 0; xr^=n[i]; }
    if(xr==0){ printf("lose\n"); return 0; }
    // 找一堆 n_i 使 n_i ^ xr < n_i
    for(int i=0;i<k;i++){
        int target=n[i]^xr;
        if(target<n[i]){
            printf("%d %d\n", n[i]-target, i+1);
            n[i]=target;
            break;
        }
    }
    for(int i=0;i<k;i++) printf("%d%c", n[i], i+1==k?'\n':' ');
    return 0;
}
