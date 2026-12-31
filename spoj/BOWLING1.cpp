#include <cstdio>
#include <cstring>
static char line[1<<16];
static int readLine(){
    if(!fgets(line, sizeof(line), stdin)) return 0;
    return 1;
}
int main(){
    if(!readLine()) return 0;
    int t=0, p=0;
    while(line[p]>='0'&&line[p]<='9'){ t=t*10+(line[p]-'0'); p++; }
    for(int tc=0;tc<t;tc++){
        if(!readLine()) break;
        int v[64], n=0;
        int len=(int)strlen(line), q=0;
        while(q<len){
            while(q<len && (line[q]<'0'||line[q]>'9')) q++;
            if(q>=len) break;
            int x=0;
            while(q<len && line[q]>='0'&&line[q]<='9'){ x=x*10+(line[q]-'0'); q++; }
            if(n<64) v[n++]=x;
        }
        int i=0, sc=0, ok=(n>0);
        for(int f=1; f<=10 && ok; f++){
            if(i>=n){ ok=0; break; }
            int a1=v[i++];
            if(f<10){
                if(a1==10){ if(i+1>=n){ok=0;break;} sc += 10 + v[i] + v[i+1]; }
                else{
                    if(i>=n){ok=0;break;}
                    int a2=v[i++], s=a1+a2;
                    if(s==10){ if(i>=n){ok=0;break;} sc += 10 + v[i]; }
                    else sc += s;
                }
            } else {
                if(a1==10){
                    if(i+1>=n){ok=0;break;}
                    sc += 10 + v[i] + v[i+1]; i+=2;
                } else {
                    if(i>=n){ok=0;break;}
                    int a2=v[i++], s=a1+a2;
                    if(s==10){ if(i>=n){ok=0;break;} sc += 10 + v[i]; i++; }
                    else sc += s;
                }
            }
        }
        printf("%d\n", sc);
    }
    return 0;
}
