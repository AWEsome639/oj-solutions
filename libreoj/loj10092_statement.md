# LOJ-10092 「一本通 3.5 例 2」最大半连通子图

type=Traditional  isPublic=True  subs=?
timeLimit=1000 ms  memoryLimit=512 MiB  checker={'type': 'lines', 'caseSensitive': True}  submittable=True
tags: 图论, DP, ZJOI, 拓扑排序, 早于 2000

## 

**原题来自：ZJOI 2007**

一个有向图 $G = (V,E)$ 称为半连通的 *(Semi-Connected)*，如果满足：$\forall u,v\in V$，满足 $u\to v$ 或 $v\to u$，即对于图中任意两点 $u,v$，存在一条 $u$ 到 $v$ 的有向路径或者从 $v$ 到 $u$ 的有向路径。

若 $G'=(V',E')$ 满足，$E’$ 是 $E$ 中所有和 $V’$ 有关的边，则称 $G’$ 是 $G$ 的一个导出子图。若 $G’$ 是 $G$ 的导出子图，且 $G’$ 半连通，则称 $G’$ 为 $G$ 的半连通子图。若 $G’$ 是 $G$ 所有半连通子图中包含节点数最多的，则称 $G’$ 是 $G$ 的最大半连通子图。

给定一个有向图 $G$，请求出 $G$ 的最大半连通子图拥有的节点数 $K$，以及不同的最大半连通子图的数目 $C$。由于 $C$ 可能比较大，仅要求输出 $C$ 对 $X$ 的余数。

## 

第一行包含三个整数 $N,M,X$。$N,M$ 分别表示图 $G$ 的点数与边数，$X$ 的意义如上文所述；  
接下来 $M$ 行，每行两个正整数 $a, b$，表示一条有向边 $(a, b)$。

图中的每个点将编号为 $1,2,3,\cdots ,N$，保证输入中同一个 $(a,b)$ 不会出现两次。

## 

应包含两行。第一行包含一个整数 $K$，第二行包含整数 $C \bmod X$。

## 



## 

对于 $20\%$ 的数据，$N \le 18$；  
对于 $60\%$ 的数据，$N \le 10^4$；  
对于 $100\%$ 的数据，$1\le N \le 10^5,1\le M \le 10^6,X\le 10^8$。

## 官方样例（共 1 组）

### 样例 1 输入
```
6 6 20070603
1 2
2 1
1 3
2 4
5 6
6 4
```

### 样例 1 输出
```
3
3
```

---
## 原始 judgeInfo（API getProblem 返回）
```json
{"timeLimit": 1000, "memoryLimit": 512, "runSamples": true, "subtasks": null,
 "checker": {"type": "lines", "caseSensitive": true}}
```
- **无 `fileIo` 字段 ⇒ 不是文件 IO 题**（判据 385 已核对）
- checker = lines（逐行比较，非 SPJ）
- 原始返回体存档：`/tmp/loj_stmt/10092.json`

## 选题三查（只按 LOJ，判据 381）
```
grep -n "loj-10092" 答案库状态.md          -> 无命中
grep -x "10092" 已完成题号.txt             -> 无命中
ls work/easy/loj-10092.cpp                -> 不存在
loj_catalog.json ac[] 含 10092            -> 不含
LOJ API querySubmission{problemId:10092, submitter:"Andrew_Oscar"} -> submissions: []  （0 次提交）
```
对照验证查询本身可用：problemId=105 -> 2 条 Accepted；2670 -> 1 条；10053 -> 1 条。
⇒ **从未提交过 10092**，标题与题面已核对为 ZJOI2007 最大半连通子图（判据 349：非跨站同号）。

## 指标
- 提交 2407 / AC 839 = **34.9%**（`work/loj_scout.md` 同值，sub≥250 满足判据 366）
- 时限 1000 ms / 内存 512 MiB
