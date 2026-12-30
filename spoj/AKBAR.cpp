#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <vector>
#include <algorithm>

static const int BUFSZ = 1<<20;
static char ibuf[BUFSZ];
static int blen = 0, bpos = 0;
static inline int gc(){
  if(bpos >= blen){ blen = (int)fread(ibuf,1,BUFSZ,stdin); bpos = 0; if(blen <= 0) return -1; }
  return (unsigned char)ibuf[bpos++];
}
static inline int rd(){
  int c = gc();
  while(c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
  if(c == -1) return -1;
  int sgn = 1;
  if(c == '-'){ sgn = -1; c = gc(); }
  long long v = 0;
  while(c >= '0' && c <= '9'){ v = v*10 + (c-'0'); c = gc(); }
  return (int)(sgn*v);
}

int main(){
  int T=rd();
  while(T-- > 0){
    int N=rd(), R=rd(), M=rd();
    std::vector<int> head(N+1, -1);
    int maxE = 2*R + 10;
    std::vector<int> to(maxE), nxt(maxE);
    int ec=0;
    for(int i=0;i<R;i++){
      int a=rd(), b=rd();
      to[ec]=b; nxt[ec]=head[a]; head[a]=ec++;
      to[ec]=a; nxt[ec]=head[b]; head[b]=ec++;
    }
    std::vector<int> sS(M), sK(M);
    for(int i=0;i<M;i++){ sK[i]=rd(); sS[i]=rd(); }
    // sources sorted by strength descending
    std::vector<int> ord(M);
    for(int i=0;i<M;i++) ord[i]=i;
    std::sort(ord.begin(), ord.end(), [&](int x,int y){ return sS[x]>sS[y]; });
    std::vector<int> owner(N+1, -1);
    std::vector<int> cur, nxtl;
    cur.reserve(N+2); nxtl.reserve(N+2);
    int maxS = M? sS[ord[0]] : 0;
    bool bad=false;
    int idx=0;
    long long covered=0;
    for(int L=maxS; L>=0 && !bad; L--){
      while(idx<M && sS[ord[idx]]==L){
        int k=sK[ord[idx]];
        if(owner[k]!=-1){ bad=true; break; }
        owner[k]=ord[idx]; covered++;
        cur.push_back(k);
        idx++;
      }
      if(bad) break;
      if(L==0) break;
      nxtl.clear();
      for(size_t ii=0; ii<cur.size() && !bad; ii++){
        int u=cur[ii]; int id=owner[u];
        for(int e=head[u]; e!=-1; e=nxt[e]){
          int w=to[e];
          if(owner[w]==-1){ owner[w]=id; covered++; nxtl.push_back(w); }
          else if(owner[w]!=id){ bad=true; break; }
        }
      }
      cur.swap(nxtl);
    }
    if(!bad && covered!=N) bad=true;
    // remaining soldiers never processed (if loop broke early they'd be unprocessed) -> bad already
    puts(bad?"No":"Yes");
  }
  return 0;
}
