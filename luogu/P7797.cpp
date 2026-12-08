#include <cstdio>
#include <cstring>
using namespace std;
int main(){
    int N; char B;
    if(scanf("%d %c",&N,&B)!=2)return 0;
    // 特殊牌（花色==B）与普通牌的分值表
    auto val=[](char rank, bool special)->int{
        switch(rank){
            case 'A': return 11;
            case 'K': return 4;
            case 'Q': return 3;
            case 'J': return special?20:2;
            case 'T': return 10;
            case '9': return special?14:0;
            default:  return 0;   // 8,7
        }
    };
    int total=0;
    char buf[8];
    for(int i=0;i<4*N;i++){
        if(scanf("%s",buf)!=1)return 0;
        total+=val(buf[0], buf[1]==B);
    }
    printf("%d\n",total);
    return 0;
}
