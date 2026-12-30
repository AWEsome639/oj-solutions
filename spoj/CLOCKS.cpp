#include <cstdio>
#include <vector>
#include <string>
using namespace std;
int aff[9][9] = {
 {0,1,3,4,-1},{0,1,2,-1,-1},{1,2,4,5,-1},
 {0,3,6,-1,-1},{1,3,4,5,7},{2,5,8,-1,-1},
 {3,4,6,7,-1},{6,7,8,-1,-1},{4,5,7,8,-1}
};
int main(){
    int a[9];
    for(int i=0;i<9;i++) if(scanf("%d",&a[i])!=1) return 0;
    int best=-1; vector<int> bestSeq;
    int cnt[9];
    for(int m=0;m<262144;m++){
        int x=m; int tot=0; int b[9];
        for(int i=0;i<9;i++){ cnt[i]=x&3; x>>=2; tot+=cnt[i]; }
        if(best!=-1 && tot>best) continue;
        for(int i=0;i<9;i++) b[i]=a[i];
        for(int i=0;i<9;i++){
            for(int j=0;j<5;j++){ int c=aff[i][j]; if(c<0) break; b[c]=(b[c]+cnt[i])%4; }
        }
        bool ok=true; for(int i=0;i<9;i++) if(b[i]!=0) {ok=false;break;}
        if(!ok) continue;
        vector<int> seq;
        for(int i=0;i<9;i++) for(int k=0;k<cnt[i];k++) seq.push_back(i+1);
        if(best==-1 || tot<best || (tot==best && seq<bestSeq)){ best=tot; bestSeq=seq; }
    }
    for(size_t i=0;i<bestSeq.size();i++){ if(i) printf(" "); printf("%d",bestSeq[i]); }
    printf("\n");
    return 0;
}
