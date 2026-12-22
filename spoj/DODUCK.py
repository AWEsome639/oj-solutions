import sys
d=sys.stdin.read().split()
t=int(d[0])
for i in range(1,t+1):
 n=int(d[i]);o=[];k=1
 while n:
  if n&1:o.append(str(k))
  n>>=1;k+=1
 print(' '.join(o))
