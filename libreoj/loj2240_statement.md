# LOJ-2240 「CQOI2014」数三角形

type=Traditional  isPublic=True  subs=?
timeLimit=1000 ms  memoryLimit=256 MiB  checker={'type': 'lines', 'caseSensitive': True}  submittable=True
tags: 标签待整理, 数据待检查, CQOI, 2014

## 

给定一个 $n \times m$ 的网格，请计算三点都在格点上的三角形共有多少个。下图为 $4 \times 4$ 的网格上的一个三角形。

<img src="https://ooo.0o0.ooo/2017/05/03/59091867eebda.png">

**注意**：三角形的三点不能共线。

## 

输入一行，包含两个空格分隔的正整数 $m$ 和 $n$。

## 

输出一个正整数，为所求三角形数量。

## 



## 

对于所有数据，$1 \leq m,n \leq 1000$。

## 官方样例（共 1 组）

### 样例 1 输入
```
2 2
```

### 样例 1 输出
```
76
```

---

## 本地补充（抓取说明）
- 抓取：`python3 loj_fetch.py 2240` → `https://api.loj.ac/api/problem/getProblem`（匿名，未登录、未提交）
- 索引核对：`loj_problems_index.json['2240']` = `{id:2240, title:「CQOI2014」数三角形, ac:500, sub:850, tags:[标签待整理,数据待检查,CQOI,2014]}`，displayId 与 API id 相同
- 时限 1000 ms / 256 MiB，checker=lines(caseSensitive)，1≤m,n≤1000，无子任务
- 旧稿核对：`记录.md` grep「数三角形」「2240」均 0 命中；`答案库状态.md` grep `loj-2240` 0 命中；`work/easy/loj-2240.cpp` 原不存在
