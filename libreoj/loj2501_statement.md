# LOJ 2501 「NOIP2014」无线网络发射器选址

| 项 | 值 |
|---|---|
| displayId | 2501 |
| API id (meta.id) | 2501（与 displayId 同号） |
| 来源 | LibreOJ https://loj.ac/p/2501 |
| 类型 / 公开 / 可提交 | Traditional / True / True |
| 时间 / 内存限制 | 1000 ms / 128 MiB |
| checker | `{"type": "lines", "caseSensitive": true}` |
| 标签 | 2014, NOIP |
| 实时统计 2026-12-05 | AC 291 / 提交 594 = 48.99% |
| 抓取方式 | problem/getProblem (samples=true, judgeInfo=true)，2026-12-05 |

> 以下正文逐字取自 LOJ `problem/getProblem` 的 `localizedContentsOfLocale.contentSections`，未改写、未截断。

## 题目描述

随着智能手机的日益普及，人们对无线网的需求日益增大。某城市决定对城市内的公共场所覆盖无线网。

假设该城市的布局为由严格平行的 $ 129 $ 条东西向街道和 $ 129 $ 条南北向街道所形成的网格状，并且相邻的平行街道之间的距离都为 $ 1 $。东西向街道从北到南依次编号为 $ 0,1,2 \ldots 128 $，南北向街道从西到东依次编号为 $ 0,1,2 \ldots 128 $ 。  
东西向街道和南北向街道相交形成路口，规定编号为 $ x $ 的南北向街道和编号为 $ y $ 的东西向街道形成的路口的坐标是 $ (x, y) $。在某些路口存在一定数量的公共场所。  
由于政府财政问题，只能安装一个大型无线网络发射器。该无线网络发射器的传播范围是一个以该点为中心，边长为 $ 2d $ 的正方形。传播范围包括正方形边界。  
例如下图是一个 $d = 1$ 的无线网络发射器的覆盖范围示意图。  

![wireless.png](https://img.loj.ac.cn/2019/02/24/5c72325da31df.png)

现在政府有关部门准备安装一个传播参数为 $ d $ 的无线网络发射器，希望你帮助他们在城市内找出合适的路口作为安装地点，使得覆盖的公共场所最多。

## 输入格式

第一行包含一个整数 $ d $，表示无线网络发射器的传播距离。

第二行包含一个整数 $ n $，表示有公共场所的路口数目。

接下来 $ n $ 行，每行给出三个整数 $ x, y, k $，中间用一个空格隔开，分别代表路口的坐标 $ (x, y) $ 以及该路口公共场所的数量。同一坐标只会给出一次。

## 输出格式

输出一行，包含两个整数，用一个空格隔开，分别表示能覆盖最多公共场所的安装地点方案数，以及能覆盖的最多公共场所的数量。

## 样例（sampleId=0）

**输入**

```
1
2
4 4 10
6 6 20
```

**输出**

```
1 30
```

## 数据范围与提示

$ 1 \leq d \leq 20, 1 \leq n \leq 20, 0 \leq x \leq 128, 0 \leq y \leq 128, 0 < k \leq 1000000 $。

## 评测信息（judgeInfo，逐字）

```json
{
  "timeLimit": 1000,
  "memoryLimit": 128,
  "runSamples": true,
  "subtasks": [
    {
      "scoringType": "Sum",
      "points": 100,
      "testcases": [
        {
          "inputFile": "wireless1.in",
          "outputFile": "wireless1.ans"
        },
        {
          "inputFile": "wireless2.in",
          "outputFile": "wireless2.ans"
        },
        {
          "inputFile": "wireless3.in",
          "outputFile": "wireless3.ans"
        },
        {
          "inputFile": "wireless4.in",
          "outputFile": "wireless4.ans"
        },
        {
          "inputFile": "wireless5.in",
          "outputFile": "wireless5.ans"
        },
        {
          "inputFile": "wireless6.in",
          "outputFile": "wireless6.ans"
        },
        {
          "inputFile": "wireless7.in",
          "outputFile": "wireless7.ans"
        },
        {
          "inputFile": "wireless8.in",
          "outputFile": "wireless8.ans"
        },
        {
          "inputFile": "wireless9.in",
          "outputFile": "wireless9.ans"
        },
        {
          "inputFile": "wireless10.in",
          "outputFile": "wireless10.ans"
        }
      ]
    }
  ],
  "checker": {
    "type": "lines",
    "caseSensitive": true
  }
}
```

## 说明

- 子任务结构：单个子任务，`scoringType = Sum`，100 分，10 个测试点（wireless1..wireless10）。
- 官方样例仅 1 组，见上。
