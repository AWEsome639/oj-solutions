#include <cstdio>
#include <cstring>
#include <string>
#include <vector>
using namespace std;
static char s[200005];
int main(){
    if(scanf("%s",s)!=1) return 0;
    int n=(int)strlen(s);
    vector<string> cards; vector<int> suit; vector<int> rank;
    int p=0;
    while(p<n){
        int st=p;
        char c=s[p]; p++;
        char rk[4]; int rl=0;
        while(p<n && s[p]>='0'&&s[p]<='9'){ rk[rl++]=s[p]; p++; }
        if(rl==0){ rk[rl++]=s[p]; p++; }
        rk[rl]=0;
        cards.push_back(string(s+st,p-st));
        int si = (c=='S'?0:(c=='H'?1:(c=='D'?2:3)));
        suit.push_back(si);
        int r;
        string R(rk);
        if(R=="A") r=14; else if(R=="J") r=11; else if(R=="Q") r=12; else if(R=="K") r=13;
        else r=atoi(rk);
        rank.push_back(r);
    }
    int need[4][20]; memset(need,0,sizeof(need));
    /* royal ranks: 10,11,12,13,14 */
    vector<int> got(4,0);
    int bestEnd=-1, bestSuit=-1; int bestHave=-1;
    int seen[4]; memset(seen,0,sizeof(seen));
    int mark[4][20]; memset(mark,0,sizeof(mark));
    for(int i=0;i<n;i++){
        if(rank[i]>=10 && rank[i]<=14 && !mark[suit[i]][rank[i]]){
            mark[suit[i]][rank[i]]=1; got[suit[i]]++;
            if(got[suit[i]]==5){ bestEnd=i; bestSuit=suit[i]; break; }
        }
    }
    string out;
    for(int i=0;i<bestEnd;i++){
        if(suit[i]==bestSuit && rank[i]>=10 && rank[i]<=14) continue;
        out+=cards[i];
    }
    if(out.empty()) printf("0\n"); else printf("%s\n",out.c_str());
    return 0;
}
