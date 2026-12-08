#include <cstdio>
#include <algorithm>
using namespace std;
typedef __int128 lll;
int main(){
    long long xl,xu,yl,yu;
    if(scanf("%lld %lld",&xl,&xu)!=2)return 0;
    if(scanf("%lld %lld",&yl,&yu)!=2)return 0;
    const lll LO=-(lll)2147483648LL, HI=(lll)2147483647LL;
    lll cand[4]={ (lll)xl*yl, (lll)xl*yu, (lll)xu*yl, (lll)xu*yu };
    bool over=false;
    for(int i=0;i<4;i++) if(cand[i]<LO || cand[i]>HI) over=true;
    printf("%s\n", over? "long long int" : "int");
    return 0;
}
