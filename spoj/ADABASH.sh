#!/bin/bash
while read -r N M; do
  [ -z "$N" ] && continue
  parent=()
  for ((i=0;i<N;i++)); do parent[i]=$i; done
  find_root() {
    local x=$1
    while [ "${parent[$x]}" -ne "$x" ]; do
      parent[$x]=${parent[${parent[$x]}]}
      x=${parent[$x]}
    done
    echo "$x"
  }
  comps=$N
  for ((e=0;e<M;e++)); do
    read -r a b || break
    ra=$(find_root "$a")
    rb=$(find_root "$b")
    if [ "$ra" -ne "$rb" ]; then
      parent[$rb]=$ra
      comps=$((comps-1))
    fi
  done
  echo "$comps"
done
