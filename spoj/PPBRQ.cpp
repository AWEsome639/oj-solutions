#include <cstdio>
#include <cstring>

static int pX[6]={2,0,5,3,4,1};
static int pY[6]={0,3,4,2,1,5};
static int pZ[6]={3,1,2,5,0,4};

static void app(int* cur, const int* perm){
    int tmp[6];
    for(int i=0;i<6;i++) tmp[i]=cur[perm[i]];
    for(int i=0;i<6;i++) cur[i]=tmp[i];
}

int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    while(T--){
        char s[6][16];
        for(int i=0;i<6;i++) scanf("%s", s[i]);
        int N;
        if(scanf("%d",&N)!=1) break;
        int perm[6];
        for(int i=0;i<6;i++) perm[i]=i;
        for(int q=0;q<N;q++){
            char c[8]; int m;
            scanf("%s %d", c, &m);
            int times = m % 4;
            for(int t=0;t<times;t++){
                if(c[0]=='X') app(perm,pX);
                else if(c[0]=='Y') app(perm,pY);
                else app(perm,pZ);
            }
        }
        for(int i=0;i<6;i++) printf("%s%s", s[perm[i]], i==5?"\n":" ");
    }
    return 0;
}
