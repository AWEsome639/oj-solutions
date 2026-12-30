#include <cstdio>
#include <cstring>
#include <string>
#include <vector>
using namespace std;

static string hexs;
static char outbuf[1<<20];
static unsigned char dout[200005];

int main(){
    int P;
    if(scanf("%d",&P)!=1) return 0;
    for(int tc=0;tc<P;tc++){
        int num,B;
        scanf("%d %d",&num,&B);
        hexs.clear();
        char tok[128];
        while((int)hexs.size() < 2*B && scanf("%s", tok)==1){
            hexs += tok;
        }
        int dn=0;
        int pos=0;
        while(pos+1 < 2*B && dn < 200000){
            int b=0;
            for(int k=0;k<2;k++){
                char ch=hexs[pos+k];
                int v = (ch>='0'&&ch<='9')? ch-'0' : (ch>='A'&&ch<='F'? ch-'A'+10 : ch-'a'+10);
                b = b*16 + v;
            }
            pos+=2;
            if(b & 0x80){
                if(pos+1 < 2*B+1 && pos+2<=2*B){
                    int v=0;
                    for(int k=0;k<2;k++){
                        char ch=hexs[pos+k];
                        int x = (ch>='0'&&ch<='9')? ch-'0' : (ch>='A'&&ch<='F'? ch-'A'+10 : ch-'a'+10);
                        v = v*16 + x;
                    }
                    pos+=2;
                    int cnt=(b & 0x7F)+3;
                    for(int k=0;k<cnt && dn<200000;k++) dout[dn++]=(unsigned char)v;
                }
            } else {
                int cnt=b+1;
                for(int k=0;k<cnt && dn<200000;k++){
                    if(pos+2>2*B) break;
                    int v=0;
                    for(int j=0;j<2;j++){
                        char ch=hexs[pos+j];
                        int x = (ch>='0'&&ch<='9')? ch-'0' : (ch>='A'&&ch<='F'? ch-'A'+10 : ch-'a'+10);
                        v = v*16 + x;
                    }
                    pos+=2;
                    dout[dn++]=(unsigned char)v;
                }
            }
        }
        printf("%d %d\n", num, dn);
        int w=0;
        for(int i=0;i<dn;i++){
            outbuf[w++] = "0123456789ABCDEF"[dout[i]>>4];
            outbuf[w++] = "0123456789ABCDEF"[dout[i]&15];
            if(w>=80){ outbuf[w]=0; printf("%s\n", outbuf); w=0; }
        }
        if(w>0){ outbuf[w]=0; printf("%s\n", outbuf); }
    }
    return 0;
}
