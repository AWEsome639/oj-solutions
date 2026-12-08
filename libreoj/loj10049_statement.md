# LOJ 10049 「一本通 2.3 例 1」Phone List

| 项 | 值 |
|---|---|
| displayId | 10049 |
| API id (meta.id) | 10049（与 displayId 同号；`getProblem` 回包 `meta.id=meta.displayId=10049`） |
| 来源 | LibreOJ https://loj.ac/p/10049 ；原题 [POJ 3630](http://poj.org/problem?id=3630) |
| 类型 / 公开 / 可提交 | Traditional / True / True |
| 时间 / 内存限制 | 1000 ms / 512 MiB |
| checker | `{"type": "lines", "caseSensitive": true}`（逐行比对，大小写敏感） |
| 标签 | 字典树（仅此一个，无坏标签） |
| 实时统计 2026-12-05 | AC 2210 / 提交 6614 = 33.42%（`queryProblemSet` 的 `acceptedSubmissionCount` / `submissionCount`） |
| 子任务 | judgeInfo 为空（`subtasks` 为空列表）⇒ 无子任务，全数据一组 |
| 抓取方式 | `problem/getProblem`（`samples=true, judgeInfo=true, localizedContentsOfLocale=zh_CN`），2026-12-05 |

> 以下正文逐字取自 LOJ `getProblem` 的 `localizedContentsOfLocale.contentSections` 与 `samples`，未改写、未截断。

## 题目描述

**原题来自：[POJ 3630](http://poj.org/problem?id=3630)**

给定 $n$ 个长度不超过 $10$ 的数字串，问其中是否存在两个数字串 $S,T$，使得 $S$ 是 $T$ 的前缀，多组数据。

## 输入格式

第一行一个整数 $T$，表示数据组数。

对于每组数据，第一行一个数 $n$，接下来 $n$ 行输入 $n$ 个数字串。

## 输出格式

对于每组数据，若存在两个数字串 $S$，$T$，使得 $S$ 是 $T$ 的前缀，则输出 ```NO``` ，否则输出 ```YES``` 。

**请注意此处结果与输出的对应关系！**

## 样例（sampleId=0）

**输入**

```
2
3
911
97625999
91125426
5
113
12340
123440
12345
98346
```

**输出**

```
NO
YES
```

## 数据范围与提示

对于 $100\%$ 的数据，$1\le T\le 40, 1\le n \le 10^4$。

## 附加事实（抓取所得，非题面正文）

- `meta.publicTime = 2018-07-29T07:25:38.000Z`；`meta.ownerId = 5097`。
- `judgeInfo = {}`（无 subtasks、无 checker 细节）；`checker = {"type":"lines","caseSensitive":true}` ⇒ 输出必须恰好是 `YES` / `NO`，每行一组。
- 输入规模上界：字符串总长度 ≤ T·n·10 = 40·10^4·10 = 4·10^6 字符；字符串为数字串（可含前导 0，不能当整数读）。
- 题意边界（POJ 3630 通行口径）：**前缀含自身**，即两个完全相同的数字串也判 `NO`（重复号码本身即“一个是另一个的前缀”）。
