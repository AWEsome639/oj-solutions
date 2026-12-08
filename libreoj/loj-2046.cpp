#include <bits/stdc++.h>
using namespace std;
static const int HBITS = 21, HSIZE = 1<<HBITS, HMASK = HSIZE-1;
// packed slot: (key<<20) | (time+1) ; 0 = empty
static unsigned long long slot[HSIZE];
static inline void hput(unsigned long long k, unsigned t){
    unsigned idx=(unsigned)((k*0x9E3779B97F4A7C15ULL)>>(64-HBITS));
    unsigned long long kk=k<<20;
    while(slot[idx]){ if((slot[idx]>>20)==k){ if(t+1 < (unsigned)(slot[idx]&0xFFFFF)) slot[idx]=kk|(t+1); return; } idx=(idx+1)&HMASK; }
    slot[idx]=kk|(t+1);
}
static inline unsigned hget(unsigned long long k){
    unsigned idx=(unsigned)((k*0x9E3779B97F4A7C15ULL)>>(64-HBITS));
    unsigned long long kk=k<<20;
    while(slot[idx]){ if((slot[idx]&~0xFFFFFULL)==kk) return (unsigned)(slot[idx]&0xFFFFF)-1; idx=(idx+1)&HMASK; }
    return 0xFFFFFFFFu;
}
static char *buf; static size_t blen, bpos;
static inline char *tok(){
    while(bpos<blen && (unsigned char)buf[bpos]<=' ') bpos++;
    if(bpos>=blen) return NULL;
    char *s = buf+bpos;
    while(bpos<blen && (unsigned char)buf[bpos]>' ') bpos++;
    if(bpos<blen) buf[bpos++]='\0';
    return s;
}
static inline unsigned parseip(const char*s){
    unsigned x=0;
    for(int k=0;k<4;k++){
        unsigned v=0;
        while(*s>='0'&&*s<='9'){ v=v*10+(*s-'0'); s++; }
        x=(x<<8)|v;
        if(*s=='.') s++;
    }
    return x;
}
int main(){
    { size_t cap=1<<20; buf=(char*)malloc(cap); blen=0;
      for(;;){ if(blen+1>=cap){ cap*=2; buf=(char*)realloc(buf,cap); }
        size_t n=fread(buf+blen,1,cap-1-blen,stdin);
        if(n==0) break; blen+=n; }
      buf[blen]=0; bpos=0; }
    char *t=tok(); if(!t) return 0;
    int M=atoi(t);
    int e[33];
    string out; out.reserve(1<<20);
    char tmp[16];
    int addcnt=0;
    for(int i=0;i<M;i++){
        char *op=tok(); if(!op) break;
        if(op[0]=='A'){
            char *ad = tok();
            char *slash = strchr(ad,'/');
            int L = atoi(slash+1);
            *slash=0;
            unsigned D = parseip(ad);
            unsigned pfx = D >> (32-L);
            addcnt++;
            hput(((unsigned long long)pfx<<6)|(unsigned)L, addcnt);
        } else {
            char *td=tok(), *ta=tok(), *tb=tok();
            unsigned D = parseip(td);
            int a=atoi(ta), b=atoi(tb);
            for(int L=1;L<=32;L++){
                unsigned pfx = D >> (32-L);
                unsigned v = hget(((unsigned long long)pfx<<6)|(unsigned long long)L);
                e[L] = (v<=(unsigned)b)? (int)v : INT_MAX;
            }
            int sm=INT_MAX, cnt=0;
            for(int L=32;L>=1;L--){
                if(e[L]!=INT_MAX && e[L]<sm){ if(e[L]>=a) cnt++; sm=e[L]; }
            }
            int n=snprintf(tmp,sizeof(tmp),"%d\n",cnt); out.append(tmp,n);
        }
    }
    fwrite(out.data(),1,out.size(),stdout);
    return 0;
}
