# LOJ-10218 「一本通 6.4 练习 4」C Looooops

> 题面来源：LibreOJ `problem/getProblem`（locale=zh_CN）逐字落盘，2026-12-05 抓取。

> 原题：CTU Open 2004 / POJ 2115。

## 元数据（API 事实）

| 项 | 值 |
|---|---|
| displayId | 10218 |
| API id (meta.id) | 10218 |
| 类型 | Traditional |
| 是否公开 | True |
| 可提交 | True |
| 时间限制 | 1000 ms |
| 内存限制 | 512 MiB |
| checker | `{"type": "lines", "caseSensitive": true}` |
| 子任务 | 无（subtasks=null，全数据一组） |
| 标签 | 扩展欧几里德算法 |

## 题目描述

**原题来自：CTU Open 2004**

对于 C 语言的
```c
for (variable = A; variable != B; variable += C)
  statement;
```
循环语句，问在 $k$ 位存储系统中循环几次才会结束。若在有限次内结束，则输出循环次数。否则输出死循环。

## 输入格式

多组数据，每组数据一行四个整数 $A, B, C, k$。$k$ 表示 $k$ 位存储系统。

读入以 `0 0 0 0` 结束。

## 输出格式

若在有限次内结束，则输出循环次数。否则输出 `FOREVER`。

## 数据范围与提示

对于全部数据，$1\le k\le 32,0\le A,B,C\lt 2^k$。

## 样例（官方，共 1 组）

### 样例 1 输入
```
3 3 2 16
3 7 2 16
7 3 2 16
3 4 2 16
0 0 0 0
```

### 样例 1 输出
```
0
2
32766
FOREVER
```
