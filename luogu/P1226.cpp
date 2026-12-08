// P1226 【模板】快速幂
// 求 a^b mod p，按 "a^b mod p=s" 原样输出（a,b,p 用输入值）。
// 快速幂：底数先对 p 取模，按二进制拆分指数；注意 0 次方结果为 1 mod p。
#include <cstdio>
int main(){
    long long a,b,p;
    if(scanf("%lld %lld %lld",&a,&b,&p)!=3) return 0;
    long long base=a%p, e=b, res=1%p;
    while(e>0){
        if(e&1) res=res*base%p;
        base=base*base%p;
        e>>=1;
    }
    printf("%lld^%lld mod %lld=%lld\n", a, b, p, res);
    return 0;
}
