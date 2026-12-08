// UOJ #339 【清华集训2017】小 Y 和二叉树
//
// 模型：答案 = 某棵合法二叉树的中序遍历；取字典序最小者。
// 关键量 A[u->v] = 去掉边(u,v) 后 v 一侧连通块、以 u 为父时 f(v,u) 的首元素
//   m = 子数: 0 -> v; 1 -> min(v, A[v->w]); 2 -> min(A[v->w1], A[v->w2]); >2 -> 非法
// 首元素必是编号最小且度数 <=2 的结点 mn（无左儿子的结点至多一个儿子）。
// 之后从 mn 沿"左链"向上走，每步只依赖 A 值比较首元素，O(1) 决策；边走边按需展开右子树。
#include <cstdio>
#include <cstdlib>
#include <vector>
static const int INFV = 1<<30;
static int n;
static int *head_, *to_, *nxt_, *deg_, *rev_;
static int ecnt;
static int *memo_;

static char obuf[1<<16]; static size_t olen=0;
static inline void pushc(char c){ obuf[olen++]=c; if(olen>=(1<<16)){ fwrite(obuf,1,olen,stdout); olen=0; } }
static inline void pushint(int x){ char t[12]; int k=0; if(x==0){ pushc('0'); return;} while(x){ t[k++]=(char)('0'+x%10); x/=10;} while(k) pushc(t[--k]); }

int main(){
  if(scanf("%d",&n)!=1) return 1;
  int m = 2*(n>1?n-1:0);
  head_=(int*)malloc(sizeof(int)*(n+1));
  deg_ =(int*)malloc(sizeof(int)*(n+1));
  for(int i=0;i<=n;i++){ head_[i]=-1; deg_[i]=0; }
  to_ =(int*)malloc(sizeof(int)*(m>0?m:1));
  nxt_=(int*)malloc(sizeof(int)*(m>0?m:1));
  ecnt=0;
  if(n<1||n>1000000) abort();            // 题面保证 1<=n<=1e6
  for(int i=1;i<=n;i++){ int k; if(scanf("%d",&k)!=1) abort();
    if(k<0||k>3) abort();                // 合法二叉树模型中无向度<=3
    deg_[i]=k;
    for(int j=0;j<k;j++){ int a; if(scanf("%d",&a)!=1) return 1;
      to_[ecnt]=a; nxt_[ecnt]=head_[i]; head_[i]=ecnt++; } }
  if(!head_||!to_||!nxt_||!deg_) abort();
  if(n==1){ printf("1\n"); return 0; }
  // 反向边索引（输入顺序任意，不能假设 e^1 是反向）
  rev_=(int*)malloc(sizeof(int)*(m>0?m:1)); if(!rev_) abort();
  for(int u=1;u<=n;u++) for(int e=head_[u]; e!=-1; e=nxt_[e]){
    int v=to_[e];
    for(int f=head_[v]; f!=-1; f=nxt_[f]) if(to_[f]==u){ rev_[e]=f; break; }
  }
  // 迭代计算 A（显式栈，深度 O(n) 不爆栈）
  memo_=(int*)malloc(sizeof(int)*(m>0?m:1)); if(!memo_) abort();
  for(int i=0;i<m;i++) memo_[i]=-1;
  std::vector<int> stk; stk.reserve((size_t)m*2+8);
  for(int s=0;s<m;s++){
    if(memo_[s]>=0) continue;
    stk.push_back(s);
    while(!stk.empty()){
      int x=stk.back();
      if(memo_[x]>=0){ stk.pop_back(); continue; }
      int v=to_[x];
      int cnt=0, ch[3]; bool pend=false, bad=false;
      for(int i=head_[v]; i!=-1; i=nxt_[i]){
        if(i==rev_[x]) continue;
        if(cnt==2){ bad=true; break; }
        ch[cnt++]=i;
        if(memo_[i]<0) pend=true;
      }
      if(bad){ memo_[x]=INFV; stk.pop_back(); continue; }
      if(pend){ for(int j=0;j<cnt;j++) if(memo_[ch[j]]<0) stk.push_back(ch[j]); continue; }
      int res=v;
      if(cnt==1){ int a=memo_[ch[0]]; if(a>=INFV) res=INFV; else if(a<v) res=a; }
      else if(cnt==2){ int a=memo_[ch[0]], b=memo_[ch[1]]; if(a>=INFV||b>=INFV) res=INFV; else res=(a<b?a:b); }
      memo_[x]=res; stk.pop_back();
    }
  }
  // mn：编号最小的度<=2 结点
  int mn=-1;
  for(int i=1;i<=n;i++) if(deg_[i]<=2){ mn=i; break; }
  if(mn<0){ mn=1; }
  // 沿左链向上：mn = s0，s_{i+1} = s_i 的父
  std::vector<int> spine, rcedge;
  int cur=mn, prev=0;
  while(true){
    int cnt=0, nb[3], ent[3];
    for(int e=head_[cur]; e!=-1; e=nxt_[e]){ int x=to_[e]; if(x==prev) continue; if(cnt==2){ cnt=3; break;} nb[cnt]=x; ent[cnt]=e; cnt++; }
    int par=0, rce=-1;
    if(cnt==1){
      int A=memo_[ent[0]];
      if(A < nb[0]){ rce=ent[0]; } else { par=nb[0]; }   // 首元素更小者作右儿子
    } else if(cnt>=2){
      int A0=memo_[ent[0]], A1=memo_[ent[1]];
      if(A0<A1){ rce=ent[0]; par=nb[1]; } else { rce=ent[1]; par=nb[0]; }
    }
    spine.push_back(cur); rcedge.push_back(rce);
    if(!par) break;
    prev=cur; cur=par;
  }
  // 输出：每个链结点，随后展开其右子树的 f
  std::vector<long long> st;
  for(int i=(int)spine.size()-1;i>=0;i--){
    if(rcedge[i]>=0) st.push_back(((long long)1<<40) | (unsigned)rcedge[i]);
    st.push_back(((long long)0<<40) | spine[i]);
  }
  int emitted=0;
  while(!st.empty()){
    long long it=st.back(); st.pop_back();
    int type=(int)(it>>40); int val=(int)(it & ((1LL<<40)-1));
    if(type==0){ if(emitted++) pushc(' '); pushint(val); continue; }
    int e=val; int v=to_[e];
    int cnt=0, ch[3];
    for(int i=head_[v]; i!=-1; i=nxt_[i]){ if(i==rev_[e]) continue; ch[cnt++]=i; }
    if(cnt==0){ if(emitted++) pushc(' '); pushint(v); }
    else if(cnt==1){ int A=memo_[ch[0]];
      if(A < v){ st.push_back(((long long)0<<40)|v); st.push_back(((long long)1<<40)|(unsigned)ch[0]); }
      else { st.push_back(((long long)1<<40)|(unsigned)ch[0]); st.push_back(((long long)0<<40)|v); } }
    else { int A0=memo_[ch[0]], A1=memo_[ch[1]];
      if(A0<A1){ st.push_back(((long long)1<<40)|(unsigned)ch[1]); st.push_back(((long long)0<<40)|v); st.push_back(((long long)1<<40)|(unsigned)ch[0]); }
      else { st.push_back(((long long)1<<40)|(unsigned)ch[0]); st.push_back(((long long)0<<40)|v); st.push_back(((long long)1<<40)|(unsigned)ch[1]); } }
  }
  pushc('\n'); fwrite(obuf,1,olen,stdout);
  return 0;
}
