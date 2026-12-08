// P1255 数楼梯：每次走 1 或 2 阶，求走 N 阶的方案数（N<=5000，需要高精度）。
// 方案数 f(N)=f(N-1)+f(N-2)，f(1)=1,f(2)=2 —— 即斐波那契数列。
// 用 10^9 进制大整数做加法。
#include <cstdio>
#include <vector>
using namespace std;
typedef vector<int> Big;      // 小端，base 1e9
static const int BASE=1000000000;
static Big addBig(const Big&a,const Big&b){
    Big c; int carry=0;
    size_t n = a.size()>b.size()? a.size() : b.size();
    c.reserve(n+1);
    for(size_t i=0;i<n;i++){
        long long s=carry+(i<a.size()?a[i]:0)+(i<b.size()?b[i]:0);
        c.push_back((int)(s%BASE));
        carry=(int)(s/BASE);
    }
    if(carry) c.push_back(carry);
    return c;
}
int main(){
    int n;
    if(scanf("%d",&n)!=1) return 0;
    if(n<=0){ printf("0\n"); return 0; }
    Big f1(1,1), f2(1,2);          // f(1)=1, f(2)=2
    if(n==1){ printf("1\n"); return 0; }
    if(n==2){ printf("2\n"); return 0; }
    Big cur;
    for(int i=3;i<=n;i++){ cur=addBig(f1,f2); f1=f2; f2=cur; }
    // 输出 f2
    printf("%d", f2.back());
    for(int i=(int)f2.size()-2;i>=0;i--) printf("%09d", f2[i]);
    printf("\n");
    return 0;
}
