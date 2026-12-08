#include <cstdio>
#include <algorithm>
using namespace std;
// 状态：0 = a 与 b 打（s 旁观）；1 = s 与 a 打（b 旁观）；2 = s 与 b 打（a 旁观）
// 每局 s 可决定胜负：
//  状态0：s 让 a 赢 -> 下一局 (a 赢家) 与旁观者 s 打 = 状态1；让 b 赢 -> 状态2
//  状态1（s vs a）：s 赢 -> 下一局 s 与旁观者 b = 状态2；a 赢 -> a 与旁观者 b = 状态0
//  状态2（s vs b）：s 赢 -> 下一局 s 与旁观者 a = 状态1；b 赢 -> a 与 b = 状态0
// 计分：状态 1、2 时该局 +1
int main(){
    const int NEG=-1000000000;
    int mn[3]={0,NEG,NEG}, mx[3]={0,NEG,NEG};
    int n; int q;
    if(scanf("%d",&q)!=1)return 0;
    for(int t=0;t<q;t++){
        if(scanf("%d",&n)!=1) return 0;
        int cmn[3]={0,NEG,NEG}, cmx[3]={0,NEG,NEG};
        for(int i=0;i<n;i++){
            int nmn[3]={NEG,NEG,NEG}, nmx[3]={NEG,NEG,NEG};
            for(int s=0;s<3;s++){
                if(cmn[s]<=NEG/2 && cmx[s]<=NEG/2) continue;
                int add=(s==0)?0:1;
                if(s==0){
                    // -> 状态1（a 赢） 或 状态2（b 赢）
                    for(int to=1;to<=2;to++){
                        nmn[to]=max(nmn[to], cmn[s]+add);
                        nmx[to]=max(nmx[to], cmx[s]+add);
                    }
                } else if(s==1){
                    // s 赢 -> 状态2；a 赢 -> 状态0
                    for(int to : {2,0}){
                        nmn[to]=max(nmn[to], cmn[s]+add);
                        nmx[to]=max(nmx[to], cmx[s]+add);
                    }
                } else {
                    // s 赢 -> 状态1；b 赢 -> 状态0
                    for(int to : {1,0}){
                        nmn[to]=max(nmn[to], cmn[s]+add);
                        nmx[to]=max(nmx[to], cmx[s]+add);
                    }
                }
            }
            for(int s=0;s<3;s++){ cmn[s]=nmn[s]; cmx[s]=nmx[s]; }
        }
        int bmn=1<<30, bmx=-1;
        for(int s=0;s<3;s++){ if(cmn[s]>NEG/2) bmn=min(bmn,cmn[s]); if(cmx[s]>NEG/2) bmx=max(bmx,cmx[s]); }
        printf("%d %d\n", bmn, bmx);
    }
    return 0;
}
