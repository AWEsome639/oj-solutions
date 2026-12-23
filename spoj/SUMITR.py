import sys
d=sys.stdin.read().split();t=int(d[0]);q=1
for _ in range(t):
 n=int(d[q]);q+=1;a=[0]*(n+1)
 for r in range(n):
  b=d[q:q+r+1];q+=r+1
  for j in range(r,-1,-1):a[j]=int(b[j])+max(a[j],a[j-1] if j else -9**9)
 print(max(a))
