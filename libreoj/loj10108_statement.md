# LOJ-10108 「一本通 3.7 练习 2」Ant Trip

> 原文抓取：2026-12-05，通过 LibreOJ 官方接口
> `POST https://api.loj.ac/api/problem/getProblem`
> body: `{"id":10108,"localizedContentsOfLocale":"zh_CN","tagsOfLocale":"zh_CN","samples":true,"judgeInfo":true,"discussionCount":true,"permissionOfCurrentUser":true}`
> 逐字校验：四段 Text 与样例与接口返回内容逐字一致，仅把原文的 CRLF 换行统一成 LF
> （`contentSections[i].text` 原含 `\r\n`，其余字符未改）。样例输入/输出逐字节保留（含空行）。

## 元信息

| 项 | 值 |
|---|---|
| displayId | 10108 |
| API id | 10108（`meta.id == meta.displayId == 10108`） |
| 标题 | 「一本通 3.7 练习 2」Ant Trip |
| 原题来源 | 2009 Multi-University Training Contest 12 - Host by FZU |
| 类型 | Traditional（非交互、非提交答案、无文件 IO） |
| 时间 / 内存 | 1000 ms / 32 MiB |
| 比较器 | `lines`，`caseSensitive = true` |
| 子任务 | `subtasks = null`（单组全量数据） |
| 通过 / 提交 | 444 / 1187 = 37.40%（`loj_problems_index.json` 2026-12-03 快照） |
| 标签 | 图论 / 欧拉回路（id 168） |
| 讨论数 | 2 |

## 题目描述

**原题来自：2009 Multi-University Training Contest 12 - Host by FZU**

给你无向图的 $N$ 个点和 $M$ 条边，保证这 $M$ 条边都不同且不会存在同一点的自环边，现在问你至少要几笔才能所有边都画一遍。（一笔画的时候笔不离开纸）

## 输入格式

多组数据，每组数据用空行隔开。  
对于每组数据，第一行两个整数 $N,M$ 表示点数和边数。接下去 $M$ 行每行两个整数 $a,b$，表示 $a,b$ 之间有一条边。

## 输出格式

对于每组数据，输出答案。

## 样例

### 输入 #1

```
3 3
1 2
2 3
1 3

4 2
1 2
3 4
```

### 输出 #1

```
1
2
```

## 数据范围与提示

$1 \le N \le 10^5,0 \le M \le 2\times 10^5,1 \le a,b \le N$

## 原文附注

- 无图、无表格、无脚注；题面只有上述四段文字与一组样例。
- 输入为**多组数据直到 EOF**（题面只说明"多组数据，每组数据用空行隔开"，未给组数）。
