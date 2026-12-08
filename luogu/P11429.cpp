// P11429 [COCI 2024/2025 #2] 谬误 / Paradoks
// 五人顺时针：Igor(0) Lea(1) Marino(2) Sonja(3) Viktor(4)，五色：C红 P蓝 Y黄 Z绿。
// 模拟：每场第一个人由上一场胜者决定（首场 Sonja）；场风 = 第一个人出的牌色。
// 逐人判定该牌是否谬误（该 颜色+数字 组合已用过，或该玩家被禁用该颜色）：
//   · 谬误 → 记录，牌无效（不入已用集合、不算入胜者）
//   · 合法 → 记入已用集合；若颜色 != 场风，则此后该玩家禁用该场风颜色
// 胜者：有合法红牌 → 红牌数字最大者；否则 → 场风颜色中数字最大者。
#include <cstdio>
#include <vector>
using namespace std;
static const char* NAMES[5]={"IGOR","LEA","MARINO","SONJA","VIKTOR"};
static int colorIdx(char c){
    if(c=='C') return 0;   // 红
    if(c=='P') return 1;   // 蓝
    if(c=='Y') return 2;   // 黄
    return 3;              // Z 绿
}
int main(){
    int n; if(scanf("%d",&n)!=1) return 0;
    static bool used[4][10];
    static bool banned[5][4];
    vector<pair<int,int>> bad;
    int first=3;   // Sonja
    for(int r=1;r<=n;r++){
        int col[5], num[5], who[5];
        char buf[16];
        for(int k=0;k<5;k++){
            if(scanf("%s",buf)!=1) return 0;
            col[k]=colorIdx(buf[0]);
            num[k]=buf[1]-'0';
            who[k]=(first+k)%5;
        }
        int wind=col[0];
        int bestRedNum=-1, bestRedWho=-1;
        int bestWindNum=-1, bestWindWho=-1;
        for(int k=0;k<5;k++){
            int p=who[k], c=col[k], v=num[k];
            if(used[c][v] || banned[p][c]){ bad.push_back({r,p}); continue; }
            used[c][v]=true;
            if(c!=wind) banned[p][wind]=true;
            if(c==0){ if(v>bestRedNum){ bestRedNum=v; bestRedWho=p; } }
            if(c==wind){ if(v>bestWindNum){ bestWindNum=v; bestWindWho=p; } }
        }
        first = (bestRedNum>=0)? bestRedWho : bestWindWho;
    }
    printf("%d\n", (int)bad.size());
    for(auto &e:bad) printf("%d %s\n", e.first, NAMES[e.second]);
    return 0;
}
