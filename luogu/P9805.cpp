#include <cstdio>
#include <vector>
using namespace std;
int main(){
    int n,H;
    if(scanf("%d %d",&n,&H)!=2)return 0;
    vector<char> s(n+1);
    if(scanf("%s",s.data()+1)!=1)return 0;
    // 贪心：从左到右维护当前深度 bal
    //  '(' 且 bal==H ⇒ 改成 ')'（否则超深）
    //  ')' 且 bal==0 ⇒ 改成 '('（否则出现负）
    //  末尾 bal>0 还需 bal/2 次翻转
    long long bal=0, cost=0;
    for(int i=1;i<=n;i++){
        if(s[i]=='('){
            if(bal==H){ cost++; bal--; }
            else bal++;
        } else {
            if(bal==0){ cost++; bal++; }
            else bal--;
        }
    }
    cost += bal/2;
    printf("%lld\n", cost);
    return 0;
}
