#include <bits/stdc++.h>
using namespace std;
typedef __int128 i128;
static char buf[1<<20]; static size_t blen=0, bpos=0;
static inline int gc(){
    if(bpos>=blen){ blen=fread(buf,1,sizeof(buf),stdin); bpos=0; if(blen==0) return -1; }
    return buf[bpos++];
}
static long long readInt(){
    int c; do { c=gc(); if(c==-1) return 0; } while(c<=' ');
    bool neg=false;
    if(c=='-'){ neg=true; c=gc(); }
    long long x=0;
    while(c>='0' && c<='9'){ x=x*10+(c-'0'); c=gc(); }
    return neg?-x:x;
}
static i128 floorDiv(i128 a, i128 b){ // b>0
    if(a>=0) return a/b;
    return - ((-a + b - 1)/b);
}
static string fmt2(i128 num, i128 den){
    // round half up to 2 decimals: r = floor(100*num/den + 1/2)
    if(den<0){ den=-den; num=-num; }
    i128 N=100*num;
    i128 r=floorDiv(2*N + den, 2*den);
    bool neg=r<0;
    i128 ar = neg? -r : r;
    long long v=(long long)ar;
    string s;
    if(neg && v!=0) s += '-';
    s += to_string(v/100);
    s += '.';
    int f=(int)(v%100);
    s += char('0'+f/10);
    s += char('0'+f%10);
    return s;
}
int main(){
    int T=(int)readInt();
    string out;
    out.reserve((size_t)T*24);
    for(int tc=0;tc<T;tc++){
        int N=(int)readInt();
        long long x0=readInt(), y0=readInt();
        long long px=x0, py=y0;
        i128 A2=0, NX=0, NY=0;
        for(int i=1;i<N;i++){
            long long x=readInt(), y=readInt();
            i128 cross=(i128)px*y - (i128)x*py;
            A2 += cross;
            NX += (i128)(px+x)*cross;
            NY += (i128)(py+y)*cross;
            px=x; py=y;
        }
        {
            i128 cross=(i128)px*y0 - (i128)x0*py;
            A2 += cross;
            NX += (i128)(px+x0)*cross;
            NY += (i128)(py+y0)*cross;
        }
        i128 den=3*A2;
        if(den<0){ den=-den; NX=-NX; NY=-NY; }
        out += fmt2(NX, den);
        out += ' ';
        out += fmt2(NY, den);
        out += '\n';
    }
    fwrite(out.data(),1,out.size(),stdout);
    return 0;
}
