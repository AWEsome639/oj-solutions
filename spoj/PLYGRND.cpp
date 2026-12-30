#include <cstdio>
#include <algorithm>
using namespace std;
char tok[64];
int main(){
    while(true){
        if(scanf("%63s",tok)!=1) break;
        int K=0; sscanf(tok,"%d",&K);
        if(K==0) break;
        long long a[25];
        for(int i=0;i<K;i++){
            scanf("%63s",tok);
            long long ip=0,fp=0; int fd=0; bool dot=false; int p=0;
            for(; tok[p]; p++){ char c=tok[p];
                if(c=='.'){ dot=true; continue; }
                if(c>='0'&&c<='9'){ if(!dot) ip=ip*10+(c-'0'); else if(fd<3){ fp=fp*10+(c-'0'); fd++; } }
            }
            while(fd<3){ fp*=10; fd++; }
            a[i]=ip*1000+fp;
        }
        sort(a,a+K);
        long long pre=0; bool ok=false;
        for(int i=0;i<K;i++){
            pre+=a[i];
            if(i>=1 && pre >= 2*a[i]) { ok=true; break; }
        }
        printf("%s\n", ok?"YES":"NO");
    }
    return 0;
}
