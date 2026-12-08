# LibreOJ #2200 「ZJOI2014」力 —— 题目原文落盘

- 抓取时间：2026-12-04 22:02:07 +0800
- 来源 1（正文，权威）：LOJ 公开 API `POST https://api.loj.ac/api/problem/getProblem`，body `{"id":2200,"localizedContentsOfLocale":"zh_CN"}`，HTTP 201，原始响应存 `/tmp/loj2200_api.json`
- 说明：LOJ 前端为 SPA，`loj.ac/p/2200` 的 HTML 只有启动壳；其静态资源在 `static.cdn.menci.xyz/libreoj-frontend`。API 的 `getProblem` 只返回 `meta` + `localizedContentsOfLocale.contentSections`，**样例数据不在该响应里**（`contentSections` 中样例栏的 `type` 为 `Sample`、`sampleId=0`，但样例实体需另一接口，公开 API 未暴露）。
- 来源 2（官方样例，同一道题）：洛谷 P3338 [ZJOI2014] 力 的官方题面 JSON（`https://www.luogu.com.cn/problem/P3338` 内嵌 `lentille-context`），其 `samples` 字段与本题为同一份 ZJOI2014 官方数据。

## 标题

「ZJOI2014」力

## 题目描述

给出 $n$ 个数 $q_i$，给出 $F_j$ 的定义如下：

$$F_j=\sum_{i<j} \frac{q_iq_j}{(i-j)^2} - \sum_{i>j} \frac{q_iq_j}{(i-j)^2}$$

令 $E_i=F_i/q_i$，求 $E_i$。

## 输入格式

第一行一个整数 $n$。  
接下来 $n$ 行每行输入一个数，第 $i$ 行表示 $q_i$。

## 输出格式

$n$ 行，第 $i$ 行输出 $E_i$。与标准答案误差不超过 $10^{-2}$ 即可。

## 样例

*(样例栏占位，sampleId = 0)*

## 数据范围与提示

对于所有的数据，$n\leq 100000,\ 0<q_i<10^9$。

## 样例（官方）

### 输入
```
5
4006373.885184
15375036.435759
1717456.469144
8514941.004912
1410681.345880
```

### 输出
```
-16838672.693
3439.793
7509018.566
4595686.886
10903040.872
```

## 原始 JSON（完整，未经改写）

```json
{
  "meta": {
    "id": 2200,
    "displayId": 2200,
    "type": "Traditional",
    "publicTime": null,
    "isPublic": true,
    "ownerId": 1,
    "locales": [
      "zh_CN"
    ]
  },
  "localizedContentsOfLocale": {
    "locale": "zh_CN",
    "title": "「ZJOI2014」力",
    "contentSections": [
      {
        "sectionTitle": "题目描述",
        "type": "Text",
        "text": "给出 $n$ 个数 $q_i$，给出 $F_j$ 的定义如下：\r\n\r\n$$F_j=\\sum_{i<j} \\frac{q_iq_j}{(i-j)^2} - \\sum_{i>j} \\frac{q_iq_j}{(i-j)^2}$$\r\n\r\n令 $E_i=F_i/q_i$，求 $E_i$。"
      },
      {
        "sectionTitle": "输入格式",
        "type": "Text",
        "text": "第一行一个整数 $n$。  \n接下来 $n$ 行每行输入一个数，第 $i$ 行表示 $q_i$。"
      },
      {
        "sectionTitle": "输出格式",
        "type": "Text",
        "text": "$n$ 行，第 $i$ 行输出 $E_i$。与标准答案误差不超过 $10^{-2}$ 即可。"
      },
      {
        "sectionTitle": "样例",
        "type": "Sample",
        "sampleId": 0,
        "text": ""
      },
      {
        "sectionTitle": "数据范围与提示",
        "type": "Text",
        "text": "对于所有的数据，$n\\leq 100000,\\ 0<q_i<10^9$。"
      }
    ]
  }
}
```
