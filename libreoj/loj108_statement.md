# LibreOJ #108 多项式乘法

> 原文抓取：2026-12-04，通过 LibreOJ 官方接口
> `POST https://api.loj.ac/api/problem/getProblem`
> body: `{"id":108,"localizedContentsOfLocale":"zh_CN","tagsOfLocale":"zh_CN","samples":true,"judgeInfo":true,"discussionCount":true,"permissionOfCurrentUser":true}`
> （前端 SPA 页面 `https://loj.ac/p/108` 直接 curl 只有空壳，正文来自上述接口；Turnstile 拦截页面访问，未用浏览器）
>
> 逐字校验：四段 Text 与样例与接口返回内容逐字一致，仅把原文的 CRLF 换行统一成 LF
> （`contentSections[i].text` 原含 `\r\n`，其余字符未改）。

## 元信息

| 项 | 值 |
|---|---|
| 题目 ID | 108（displayId 108） |
| 标题 | 多项式乘法 |
| 类型 | Traditional |
| 语言 | zh_CN |
| 时间限制 | 1000 ms |
| 内存限制 | 256 MiB |
| 比较器 | integers |
| 测试点 | 20 个（1.in ~ 20.in），单个 Sum 子任务，全部计分 |
| 标签 | 模板 / 数学 / 多项式·形式幂级数 / DFT（含 NTT）及 FFT |
| 通过/提交 | 5671 / 8390（抓取时） |

## 题目描述

这是一道模板题。

输入两个多项式，输出这两个多项式的乘积。

## 输入格式

第一行两个整数 $ n $ 和 $ m $，分别表示两个多项式的次数。

第二行 $ n + 1 $ 个整数，分别表示第一个多项式的 $ 0 $ 到 $ n $ 次项前的系数。

第三行 $ m + 1 $ 个整数，分别表示第二个多项式的 $ 0 $ 到 $ m $ 次项前的系数。

## 输出格式

一行 $ n + m +  1 $ 个整数，分别表示乘起来后的多项式的 $ 0 $ 到 $ n + m $ 次项前的系数。

## 样例

输入：

```
1 2
1 2
1 2 1
```

输出：

```
1 4 5 2
```

## 数据范围与提示

$ 0 \leq n, m \leq 10 ^ 5 $，保证输入中的系数大于等于 $ 0 $ 且小于等于 $ 9 $。
