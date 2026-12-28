from math import comb
while 1:
    n = int(input())
    if n == -1: break
    print(comb(2*n,n)//(n+1))
