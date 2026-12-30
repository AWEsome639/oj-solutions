#include <cstdio>
#include <cstdlib>
using namespace std;
struct Node { int v, pri, sz; bool rev; Node *l, *r; };
int szOf(Node* t){ return t? t->sz : 0; }
void upd(Node* t){ if(t) t->sz = 1 + szOf(t->l) + szOf(t->r); }
void applyRev(Node* t){ if(!t) return; t->rev ^= 1; Node* tmp=t->l; t->l=t->r; t->r=tmp; }
void push(Node* t){ if(t && t->rev){ applyRev(t->l); applyRev(t->r); t->rev=false; } }
Node* newNode(int v){
  Node* n = (Node*)malloc(sizeof(Node));
  n->v=v; n->pri=rand(); n->sz=1; n->rev=false; n->l=n->r=nullptr; return n;
}
void split(Node* t, int k, Node*& a, Node*& b){ // first k in a
  if(!t){ a=b=nullptr; return; }
  push(t);
  if(szOf(t->l) >= k){ split(t->l, k, a, t->l); b=t; upd(b); }
  else { split(t->r, k - szOf(t->l) - 1, t->r, b); a=t; upd(a); }
}
Node* merge(Node* a, Node* b){
  if(!a) return b;
  if(!b) return a;
  if(a->pri > b->pri){ push(a); a->r = merge(a->r, b); upd(a); return a; }
  else { push(b); b->l = merge(a, b->l); upd(b); return b; }
}
void out(Node* t){
  if(!t) return;
  push(t);
  out(t->l);
  printf("%d ", t->v);
  out(t->r);
}
int main(){
  int n, m;
  if(scanf("%d %d",&n,&m)!=2) return 0;
  srand(12345);
  Node* root=nullptr;
  for(int i=1;i<=n;i++) root = merge(root, newNode(i));
  for(int q=0;q<m;q++){
    int p, qq; scanf("%d %d",&p,&qq);
    Node *a,*mid,*c,*tmp;
    split(root, p-1, a, tmp);
    split(tmp, qq-p+1, mid, c);
    applyRev(mid);
    root = merge(merge(a,mid), c);
  }
  out(root);
  printf("\n");
  return 0;
}
