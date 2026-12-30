#include <cstdio>
int main(){
    int T; if(scanf("%d",&T)!=1) return 0;
    int tab[7]={0,0,1,1,2,2,3};
    while(T--){
        int n; scanf("%d",&n);
        int a[1005], x=0;
        for(int i=0;i<n;i++){ scanf("%d",&a[i]); x ^= tab[a[i]%7]; }
        if(x==0){ printf("Robert wins.\n\n"); continue; }
        printf("Julia wins.\n");
        int ks[3]={5,3,2}; int done=0;
        for(int t=0;t<3 && !done;t++){
            int k=ks[t];
            for(int i=0;i<n;i++){
                if(a[i]<k) continue;
                int nx = x ^ tab[a[i]%7] ^ tab[(a[i]-k)%7];
                if(nx==0){ printf("Take %d sticks from heap number %d.\n\n", k, i+1); done=1; break; }
            }
        }
    }
    return 0;
}
