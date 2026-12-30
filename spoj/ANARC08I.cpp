#include <cstdio>
int main(){
    long long N,R,S,E;
    while(scanf("%lld %lld %lld %lld",&N,&R,&S,&E)==4){
        if(N==-1&&R==-1&&S==-1&&E==-1) break;
        unsigned long long r=(unsigned long long)R;
        long long sum=0;
        for(long long c=S;c<=E;c++){
            unsigned long long cc=(unsigned long long)c;
            int pc=__builtin_popcountll(r&cc);
            sum += (pc&1)? -1 : 1;
        }
        printf("%lld\n",sum);
    }
    return 0;
}
