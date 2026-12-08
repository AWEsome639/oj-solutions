// P1148 拱猪计分
// 计分牌 16 张：猪 S12、13 张红心 H1..H13、羊 D11、加倍 C10。
// 规则：
// 1. 没持有任何计分牌 → 0 分。
// 2. 只持有 C10 一张 → +50；否则 C10 持有者「其它计分牌所得分」加倍。
// 3. 红心不在同一家：H1..H13 = -50,-2,-3,...,-9,-10,-20,-30,-40；S12=-100, D11=+100。
// 4. 红心全在一家：该家红心合计 +200；若 S12 与 D11 也都在这家 → 该家 +500（取代 +200，不叠加）；
//    否则 S12/D11 按前文正负计算。C10 仍按第 2 条处理。
#include <cstdio>
#include <cstring>
#include <cctype>
static int heartVal[14]={0,-50,-2,-3,-4,-5,-6,-7,-8,-9,-10,-20,-30,-40};
int main(){
    static char line[4096];
    int outCnt=0;
    while(true){
        int cnt[4]={0,0,0,0};
        int heartCnt[4]={0,0,0,0};
        bool hasPig[4]={false,false,false,false};
        bool hasSheep[4]={false,false,false,false};
        bool hasDouble[4]={false,false,false,false};
        long long heartSum[4]={0,0,0,0};
        bool stop=false;
        for(int p=0;p<4;p++){
            if(!fgets(line,sizeof(line),stdin)){ stop=true; break; }
            // 解析：第一个整数是牌数，后面跟若干个牌名
            int i=0, L=(int)strlen(line);
            while(i<L && !isdigit((unsigned char)line[i]) ) i++;
            int k=0;
            while(i<L && isdigit((unsigned char)line[i])){ k=k*10+(line[i]-'0'); i++; }
            cnt[p]=k;
            for(int t=0;t<k;t++){
                while(i<L && !isupper((unsigned char)line[i])) i++;
                if(i>=L) break;
                char suit=line[i]; i++;
                int num=0;
                while(i<L && isdigit((unsigned char)line[i])){ num=num*10+(line[i]-'0'); i++; }
                if(suit=='H'){
                    heartCnt[p]++;
                    if(num>=1 && num<=13) heartSum[p]+=heartVal[num];
                } else if(suit=='S' && num==12) hasPig[p]=true;
                else if(suit=='D' && num==11) hasSheep[p]=true;
                else if(suit=='C' && num==10) hasDouble[p]=true;
            }
        }
        if(stop) break;
        if(cnt[0]==0 && cnt[1]==0 && cnt[2]==0 && cnt[3]==0) break;   // 结束
        int pigOwner=-1, sheepOwner=-1, dblOwner=-1, allHearts=-1;
        for(int p=0;p<4;p++){
            if(hasPig[p]) pigOwner=p;
            if(hasSheep[p]) sheepOwner=p;
            if(hasDouble[p]) dblOwner=p;
            if(heartCnt[p]==13) allHearts=p;
        }
        long long score[4]={0,0,0,0};
        for(int p=0;p<4;p++){
            if(allHearts==p){
                if(pigOwner==p && sheepOwner==p) score[p]=500;
                else{
                    score[p]=200;
                    if(pigOwner==p) score[p]-=100;
                    if(sheepOwner==p) score[p]+=100;
                }
            } else {
                long long s=heartSum[p];
                if(pigOwner==p) s-=100;
                if(sheepOwner==p) s+=100;
                score[p]=s;
            }
        }
        if(dblOwner>=0){
            if(cnt[dblOwner]==1) score[dblOwner]+=50;    // 只有 C10 一张
            else score[dblOwner]*=2;                     // 其它牌得分加倍
        }
        if(outCnt++) putchar('\n');
        for(int p=0;p<4;p++){
            if(p) putchar(' ');
            if(score[p]!=0) printf("%+lld", score[p]);
            else printf("0");
        }
    }
    printf("\n");
    return 0;
}
