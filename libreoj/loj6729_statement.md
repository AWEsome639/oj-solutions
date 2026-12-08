# LOJ #6729 点双连通生成子图计数
来源：`POST https://api.loj.ac/api/problem/getProblem` body `{"id":6729,"localizedContentsOfLocale":"zh_CN","tagsOfAllLocales":true,"samples":true}`
meta: id=6729 displayId=6729 type=Traditional publicTime=2020-06-25T09:23:29.000Z isPublic=True
title: **点双连通生成子图计数**
tags: [{'locale': 'en_US', 'name': 'Set Power Series'}, {'locale': 'zh_CN', 'name': '集合幂级数'}]

## 题目描述
一个无向图是点双连通的，当且仅当它删去任意一个节点后，剩下的子图都是连通的。

给你一个简单无向图，要你求出它有多少个生成子图（边的子集）是点双连通的。
你只需要输出它对 $998244353$ 取模后的值。

## 输入格式
第一行两个非负整数 $n, m$，分别表示无向图的点数和边数。

接下来 $m$ 行每行两个正整数 $u, v$，表示一条无向边。保证没有重边和自环。

## 输出格式
一行一个非负整数表示方案数模 $998244353$ 的值。


## 样例 1
输入:
```
3 3
1 2
2 3
3 1
```
输出:
```
1
```

## 样例 2
输入:
```
7 13
3 2
7 6
7 2
4 6
6 1
5 7
1 5
5 4
7 1
3 5
4 3
6 5
3 1
```
输出:
```
420
```

## 数据范围与提示
- $1\leq n\leq 18$
- $0\leq m \leq \frac{n(n-1)}{2}$
- $1 \leq u,v \leq n$，输入的全体 $(u,v)$，$(v,u)$ 互不相同

子任务：
- （$16$ 分） $n\leq 5$
- （$20$ 分） $n \leq 7$
- （$14$ 分） $n \leq 10$
- （$20$ 分） $n \leq 13$
- （$10$ 分） $n\leq 16$
- （$20$ 分） 没有附加限制
## 附：原始 JSON（题面全文，未删改）
```json
{
 "meta": {
  "id": 6729,
  "displayId": 6729,
  "type": "Traditional",
  "publicTime": "2020-06-25T09:23:29.000Z",
  "isPublic": true,
  "ownerId": 7240,
  "locales": [
   "zh_CN"
  ]
 },
 "localizedContentsOfLocale": {
  "locale": "zh_CN",
  "title": "点双连通生成子图计数",
  "contentSections": [
   {
    "sectionTitle": "题目描述",
    "type": "Text",
    "text": "一个无向图是点双连通的，当且仅当它删去任意一个节点后，剩下的子图都是连通的。\r\n\r\n给你一个简单无向图，要你求出它有多少个生成子图（边的子集）是点双连通的。\r\n你只需要输出它对 $998244353$ 取模后的值。\r\n"
   },
   {
    "sectionTitle": "输入格式",
    "type": "Text",
    "text": "第一行两个非负整数 $n, m$，分别表示无向图的点数和边数。\r\n\r\n接下来 $m$ 行每行两个正整数 $u, v$，表示一条无向边。保证没有重边和自环。\r\n"
   },
   {
    "sectionTitle": "输出格式",
    "type": "Text",
    "text": "一行一个非负整数表示方案数模 $998244353$ 的值。\r\n\r\n"
   },
   {
    "sectionTitle": "样例 1",
    "type": "Sample",
    "sampleId": 0,
    "text": ""
   },
   {
    "sectionTitle": "样例 2",
    "type": "Sample",
    "sampleId": 1,
    "text": ""
   },
   {
    "sectionTitle": "数据范围与提示",
    "type": "Text",
    "text": "- $1\\leq n\\leq 18$\n- $0\\leq m \\leq \\frac{n(n-1)}{2}$\n- $1 \\leq u,v \\leq n$，输入的全体 $(u,v)$，$(v,u)$ 互不相同\n\n子任务：\n- （$16$ 分） $n\\leq 5$\n- （$20$ 分） $n \\leq 7$\n- （$14$ 分） $n \\leq 10$\n- （$20$ 分） $n \\leq 13$\n- （$10$ 分） $n\\leq 16$\n- （$20$ 分） 没有附加限制"
   }
  ]
 },
 "samples": [
  {
   "inputData": "3 3\n1 2\n2 3\n3 1\n",
   "outputData": "1\n"
  },
  {
   "inputData": "7 13\n3 2\n7 6\n7 2\n4 6\n6 1\n5 7\n1 5\n5 4\n7 1\n3 5\n4 3\n6 5\n3 1\n",
   "outputData": "420\n"
  }
 ],
 "tagsOfAllLocales": [
  {
   "id": 204,
   "color": "olive",
   "localizedNames": [
    {
     "locale": "en_US",
     "name": "Set Power Series"
    },
    {
     "locale": "zh_CN",
     "name": "集合幂级数"
    }
   ]
  }
 ]
}
```
