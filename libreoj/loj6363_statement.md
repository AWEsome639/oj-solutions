# LibreOJ #6363「地底蔷薇」

- 题号：LOJ 6363（API `id` = 6363，`displayId` = 6363，`type` = Traditional，`ownerId` = 3261）
- 标题：**「地底蔷薇」**（API `localizedContentsOfLocale.title` = `「地底蔷薇」`，已核对）
- 来源：全是水题的 GD 省选模拟赛 by zjt
- 标签：DFT（含 NTT）及FFT / 组合计数 / 生成函数（母函数）
- 模数：**998244353**
- 获取方式：`POST https://api.loj.ac/api/problem/getProblem`，body
  `{"id":6363,"localizedContentsOfLocale":"zh_CN","tagsOfAllLocales":true,"samples":true}`
  → HTTP 201，直接命中（未触发 `NO_SUCH_PROBLEM`，无需 queryProblemSet 反查）

---

## 题目描述

由于内部原因，题目背景没了。

给定集合 $S$，请你求出 $n$ 个点的「所有极大点双连通分量的大小都在 $S$ 内」的不同简单无向连通图的个数对 $998244353$ 取模的结果。

点双连通分量：删去任意一个点后剩下的点依然保持连通的连通子图。

极大点双连通分量：一个点双连通分量，且不存在更大的点双连通分量包含自己。

极大点双连通分量的大小：指连通分量包含的点数。

两个简单无向图不同，当且仅当存在某条边 $(u,v)$ 出现在了其中一个无向图，而没有出现在另一个无向图。

## 输入格式

第一行包含两个整数 $n,|S|$，表示图的点数以及集合 $S$ 的大小。

第二行包含 $|S|$ 个整数，表示集合 $S$ 的元素。

## 输出格式

包含一个整数，表示答案对 $998244353$ 取模的结果。

## 样例

样例 1：

输入：
```
5 1
2
```

输出：
```
125
```

样例说明：$S=\{2\}$，可以证明这等价于图中不存在环。5 个点的有标号无根树共有 $5^3=125$ 种。

（官方仅此 1 组样例。）

## 数据范围与提示

- 对于 10% 的数据，$n\leq 6$。
- 对于 30% 的数据，$n\leq 12$。
- 对于 50% 的数据，$n\leq 1000$。
- 对于 100% 的数据，$n\leq 10^5,\ \left(\sum_{x\in S} x\right)\leq 10^5$。

题目来源：全是水题的 GD 省选模拟赛 by zjt

---

## 原始 API JSON（留档）

见 `/tmp/loj6363_raw.json`（本次抓取，2270 字节）。关键字段：
`meta = {"id":6363,"displayId":6363,"type":"Traditional","isPublic":true,"ownerId":3261,"locales":["zh_CN"]}`，
`samples = [{"inputData":"5 1\n2","outputData":"125"}]`。
