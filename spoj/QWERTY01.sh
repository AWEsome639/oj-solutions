#!/bin/bash
IFS= read -r w
c=0
while IFS= read -r l; do
  [ "$l" = "end" ] && break
  [ "$l" = "$w" ] && c=$((c+1))
done
echo $c
