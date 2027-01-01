#include <bits/stdc++.h>
using namespace std;

static const int MAXC = 1000005;
static char grid[MAXC];
static signed char own[MAXC];
static int mark1[MAXC];
static int mark2[MAXC];
static int bufA[MAXC], bufB[MAXC], bufC[MAXC], bufD[MAXC];

int main(){
    // fast input
    static char inbuf[1<<16];
    size_t inLen=0, inPos=0;
    auto readChar=[&]()->int{
        if(inPos>=inLen){
            inLen=fread(inbuf,1,sizeof(inbuf),stdin);
            inPos=0;
            if(inLen==0) return -1;
        }
        return (unsigned char)inbuf[inPos++];
    };
    int T=0;
    {
        int c=readChar();
        while(c!=-1 && (c<'0'||c>'9')) c=readChar();
        while(c>='0'&&c<='9'){ T=T*10+(c-'0'); c=readChar(); }
    }
    string outStr;
    outStr.reserve(1024);
    int stamp=0;
    for(int tc=0;tc<T;tc++){
        int N=0;
        int c=readChar();
        while(c!=-1 && (c<'0'||c>'9')) c=readChar();
        while(c>='0'&&c<='9'){ N=N*10+(c-'0'); c=readChar(); }
        if(N<=0) break;
        int total=N*N;
        int sPos=-1,tPos=-1;
        int filled=0;
        while(filled<total){
            int ch=readChar();
            if(ch==-1) break;
            if(ch=='\n'||ch=='\r'||ch==' '||ch=='\t') continue;
            grid[filled]=(char)ch;
            own[filled]=0;
            if(ch=='X') sPos=filled;
            else if(ch=='Y') tPos=filled;
            filled++;
        }
        for(int i=filled;i<total;i++){ grid[i]='B'; own[i]=0; }
        if(sPos<0||tPos<0){ outStr+="Gru gets to keep all bananas!\n"; continue; }
        own[sPos]=1; own[tPos]=2;
        int *cur1=bufA,*nxt1=bufB,*cur2=bufC,*nxt2=bufD;
        int l1=0,l2=0;
        cur1[l1++]=sPos;
        cur2[l2++]=tPos;
        int W=N;
        while(l1>0||l2>0){
            stamp++;
            int m1=0,m2=0;
            for(int k=0;k<l1;k++){
                int idx=cur1[k];
                int x=idx/W, y=idx-x*W;
                int cand[4]; int cnt=0;
                if(x>0) cand[cnt++]=idx-W;
                if(x+1<N) cand[cnt++]=idx+W;
                if(y>0) cand[cnt++]=idx-1;
                if(y+1<N) cand[cnt++]=idx+1;
                for(int q=0;q<cnt;q++){
                    int u=cand[q];
                    if(grid[u]=='B') continue;
                    if(own[u]!=0) continue;
                    if(mark1[u]==stamp) continue;
                    mark1[u]=stamp;
                    nxt1[m1++]=u;
                }
            }
            for(int k=0;k<l2;k++){
                int idx=cur2[k];
                int x=idx/W, y=idx-x*W;
                int cand[4]; int cnt=0;
                if(x>0) cand[cnt++]=idx-W;
                if(x+1<N) cand[cnt++]=idx+W;
                if(y>0) cand[cnt++]=idx-1;
                if(y+1<N) cand[cnt++]=idx+1;
                for(int q=0;q<cnt;q++){
                    int u=cand[q];
                    if(grid[u]=='B') continue;
                    if(own[u]!=0) continue;
                    if(mark2[u]==stamp) continue;
                    mark2[u]=stamp;
                    nxt2[m2++]=u;
                }
            }
            for(int k=0;k<m1;k++){
                int u=nxt1[k];
                own[u]=(mark2[u]==stamp)?-1:1;
            }
            for(int k=0;k<m2;k++){
                int u=nxt2[k];
                if(mark1[u]==stamp) continue;
                own[u]=2;
            }
            int nl1=0,nl2=0;
            for(int k=0;k<m1;k++) if(own[nxt1[k]]==1) cur1[nl1++]=nxt1[k];
            for(int k=0;k<m2;k++) if(own[nxt2[k]]==2) cur2[nl2++]=nxt2[k];
            l1=nl1; l2=nl2;
        }
        int c1=0,c2=0;
        for(int idx=0;idx<total;idx++){
            if(grid[idx]!='b') continue;
            if(own[idx]==1) c1++;
            else if(own[idx]==2) c2++;
        }
        if(c1>c2) outStr+="Pack 1\n";
        else if(c2>c1) outStr+="Pack 2\n";
        else outStr+="Gru gets to keep all bananas!\n";
    }
    fwrite(outStr.data(),1,outStr.size(),stdout);
    return 0;
}
