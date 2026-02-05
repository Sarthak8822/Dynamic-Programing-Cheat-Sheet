# 🚀 Dynamic Programming Flowcharts & Visual Guide
## Complete Reference for Infosys Specialist Programmer

---

## 📊 Table of Contents
1. [DP Decision Tree](#dp-decision-tree)
2. [Memoization vs Tabulation Flow](#memoization-vs-tabulation)
3. [Pattern Recognition Guide](#pattern-recognition)
4. [Problem-Solving Workflow](#problem-solving-workflow)
5. [All DP Patterns with Examples](#patterns)

---

## 🎯 DP Decision Tree

```
                    ┌─────────────────┐
                    │  Problem Given  │
                    └────────┬────────┘
                             │
                             ▼
                    ┌─────────────────────┐
                    │ Can be broken into  │
                    │   subproblems?      │
                    └──────────┬──────────┘
                            YES│         │NO
                               │         ▼
                               │    Use other approach
                               ▼    (Greedy, Divide & Conquer)
                    ┌─────────────────────┐
                    │  Optimal solution   │
                    │ uses optimal sub-   │
                    │  solutions?         │
                    └──────────┬──────────┘
                            YES│         │NO
                               │         ▼
                               │    Not optimal substructure
                               ▼
                    ┌─────────────────────┐
                    │   Overlapping       │
                    │   subproblems?      │
                    └──────────┬──────────┘
                            YES│         │NO
                               │         ▼
                               │    Use Divide & Conquer
                               ▼
                    ┌─────────────────────┐
                    │   USE DYNAMIC       │
                    │   PROGRAMMING! 🎉   │
                    └─────────────────────┘
```

---

## 🔄 Memoization vs Tabulation

### Memoization Flow (Top-Down)
```
    Start
      │
      ▼
   f(n) called
      │
      ▼
   ┌─────────────────┐
   │ Check if cached?│
   └────┬───────┬────┘
     YES│       │NO
        │       │
        │       ▼
        │   ┌─────────────────┐
        │   │ Compute f(n-1), │
        │   │ f(n-2), etc     │
        │   └────────┬────────┘
        │            │
        │            ▼
        │   ┌─────────────────┐
        │   │  Store in cache │
        │   └────────┬────────┘
        │            │
        └────────────┘
                │
                ▼
          Return result
```

### Tabulation Flow (Bottom-Up)
```
    Start
      │
      ▼
   Initialize dp array
   dp[0], dp[1] = base cases
      │
      ▼
   ┌──────────────────────┐
   │ FOR i = 2 to n       │
   │   dp[i] = f(dp[...]) │
   └──────────┬───────────┘
              │
              ▼
      All values computed
              │
              ▼
        Return dp[n]
```

---

## 🎨 Pattern Recognition Guide

### How to Identify DP Pattern?

```
Input Type          →  Pattern              →  Example Problem
─────────────────────────────────────────────────────────────────
1D Array            →  Linear DP            →  Climbing Stairs
                                             →  House Robber

2D Grid             →  Grid DP              →  Unique Paths
                                             →  Min Path Sum

Weight + Value      →  0/1 Knapsack         →  Knapsack Problem
                                             →  Subset Sum

Unlimited items     →  Unbounded Knapsack   →  Coin Change
                                             →  Rod Cutting

Two Sequences       →  LCS Pattern          →  Edit Distance
                                             →  LCS, LIS

Partition/Target    →  Subset Sum Variant   →  Partition Array
                                             →  Target Sum

Range [i,j]         →  Interval DP          →  Palindrome
                                             →  Matrix Chain Mult

Tree Structure      →  Tree DP              →  Max Path Sum
                                             →  House Robber III
```

---

## 🔧 Problem-Solving Workflow

```
    ┌──────────────────────────────────────┐
    │  STEP 1: Identify if it's DP         │
    │  - Optimal substructure?             │
    │  - Overlapping subproblems?          │
    └──────────────────┬───────────────────┘
                       │
                       ▼
    ┌──────────────────────────────────────┐
    │  STEP 2: Define the State            │
    │  What does dp[i] or dp[i][j] mean?   │
    │  - dp[i] = answer for index i        │
    │  - dp[i][j] = answer for subproblem  │
    └──────────────────┬───────────────────┘
                       │
                       ▼
    ┌──────────────────────────────────────┐
    │  STEP 3: Write Recurrence Relation   │
    │  How does dp[i] relate to previous?  │
    │  - dp[i] = f(dp[i-1], dp[i-2], ...)  │
    └──────────────────┬───────────────────┘
                       │
                       ▼
    ┌──────────────────────────────────────┐
    │  STEP 4: Identify Base Cases         │
    │  - dp[0] = ?                         │
    │  - dp[1] = ?                         │
    └──────────────────┬───────────────────┘
                       │
                       ▼
    ┌──────────────────────────────────────┐
    │  STEP 5: Decide Order of Computation │
    │  - Memoization (recursive)           │
    │  - Tabulation (iterative)            │
    └──────────────────┬───────────────────┘
                       │
                       ▼
    ┌──────────────────────────────────────┐
    │  STEP 6: Code the Solution           │
    │  - Handle edge cases                 │
    │  - Test with examples                │
    └──────────────────┬───────────────────┘
                       │
                       ▼
    ┌──────────────────────────────────────┐
    │  STEP 7: Optimize Space (if possible)│
    │  - Can we use O(1) or O(n)?          │
    │  - Remove unused dimensions          │
    └──────────────────────────────────────┘
```

---

## 📚 All DP Patterns with Examples

### Pattern 1: Linear DP (1D)
```
Example: Fibonacci

State: dp[i] = ith Fibonacci number

Recurrence: dp[i] = dp[i-1] + dp[i-2]

Base Case: dp[0] = 0, dp[1] = 1

Visualization:
Index:  0  1  2  3  4  5   6   7   8
Value:  0  1  1  2  3  5   8  13  21
        ↑  ↑  ↑←─────┘
       base│  └─ dp[2] = dp[1] + dp[0]
           └─── = 1 + 0 = 1
```

### Pattern 2: 2D Grid DP
```
Example: Unique Paths in m×n grid

State: dp[i][j] = paths to reach cell (i,j)

Recurrence: dp[i][j] = dp[i-1][j] + dp[i][j-1]

Grid Visualization (3×3):
    0   1   2
  ┌───┬───┬───┐
0 │ 1 │ 1 │ 1 │
  ├───┼───┼───┤
1 │ 1 │ 2 │ 3 │
  ├───┼───┼───┤
2 │ 1 │ 3 │ 6 │
  └───┴───┴───┘

dp[2][2] = dp[1][2] + dp[2][1] = 3 + 3 = 6
```

### Pattern 3: 0/1 Knapsack
```
Example: Knapsack with capacity W

State: dp[i][w] = max value using first i items with capacity w

Recurrence: 
  dp[i][w] = max(
    dp[i-1][w],              // don't take item i
    val[i] + dp[i-1][w-wt[i]] // take item i
  )

Decision Tree for each item:
         Item i
         /    \
     Take      Don't Take
      /           \
  val[i] +     dp[i-1][w]
  dp[i-1][w-wt[i]]
```

### Pattern 4: Longest Common Subsequence (LCS)
```
Example: LCS of "ABCD" and "AEBD"

State: dp[i][j] = LCS length of s1[0..i-1] and s2[0..j-1]

Recurrence:
  if (s1[i-1] == s2[j-1]):
    dp[i][j] = 1 + dp[i-1][j-1]
  else:
    dp[i][j] = max(dp[i-1][j], dp[i][j-1])

DP Table:
      ""  A  E  B  D
   "" 0   0  0  0  0
   A  0   1  1  1  1
   B  0   1  1  2  2
   C  0   1  1  2  2
   D  0   1  1  2  3

Answer: dp[4][4] = 3 (LCS = "ABD")
```

### Pattern 5: Longest Increasing Subsequence (LIS)
```
Example: LIS of [10,9,2,5,3,7,101,18]

State: dp[i] = length of LIS ending at index i

Recurrence:
  for j from 0 to i-1:
    if (arr[j] < arr[i]):
      dp[i] = max(dp[i], dp[j] + 1)

Visualization:
Index:  0   1  2  3  4  5   6   7
Array: 10   9  2  5  3  7 101  18
DP:     1   1  1  2  2  3   4   4
                ↑     ↑   ↑
                └─────┴───┘
          LIS: [2,5,7,101] or [2,3,7,101]
```

---

## ⚡ Time & Space Complexity Cheatsheet

```
┌──────────────────────┬─────────────┬─────────────────┐
│ Problem              │ Time        │ Space           │
├──────────────────────┼─────────────┼─────────────────┤
│ Fibonacci            │ O(n)        │ O(1) optimized  │
│ Climbing Stairs      │ O(n)        │ O(1)            │
│ House Robber         │ O(n)        │ O(1)            │
│ 0/1 Knapsack         │ O(n×W)      │ O(W) optimized  │
│ Unbounded Knapsack   │ O(n×W)      │ O(W)            │
│ Coin Change          │ O(n×amount) │ O(amount)       │
│ LCS                  │ O(m×n)      │ O(min(m,n))     │
│ LIS (DP)             │ O(n²)       │ O(n)            │
│ LIS (Binary Search)  │ O(n log n)  │ O(n)            │
│ Edit Distance        │ O(m×n)      │ O(min(m,n))     │
│ Unique Paths         │ O(m×n)      │ O(n) optimized  │
│ Min Path Sum         │ O(m×n)      │ O(n) optimized  │
│ Max Subarray         │ O(n)        │ O(1)            │
│ Matrix Chain Mult    │ O(n³)       │ O(n²)           │
└──────────────────────┴─────────────┴─────────────────┘
```

---

## 🎓 Interview Tips for Infosys

### Before Coding:
1. ✅ Ask clarifying questions
2. ✅ Discuss approach (brute force → DP)
3. ✅ Draw recursion tree if needed
4. ✅ Define state clearly
5. ✅ Explain recurrence relation

### While Coding:
1. ✅ Start with base cases
2. ✅ Use meaningful variable names
3. ✅ Add comments for complex logic
4. ✅ Handle edge cases (n=0, n=1)
5. ✅ Mention space optimization potential

### After Coding:
1. ✅ Dry run with example
2. ✅ State time & space complexity
3. ✅ Discuss optimizations
4. ✅ Test edge cases

### Common Mistakes to Avoid:
```
❌ Not initializing DP array properly
❌ Wrong base cases
❌ Index out of bounds
❌ Integer overflow (use long long)
❌ Wrong loop order in tabulation
❌ Forgetting to return correct dp state
❌ Not handling negative numbers
```

---

## 🏆 Practice Schedule

### Week 1: Basics
- Day 1-2: Fibonacci, Climbing Stairs, Min Cost Climbing
- Day 3-4: House Robber I & II, Jump Game I & II
- Day 5-7: Practice & Review

### Week 2: Knapsack Patterns
- Day 1-2: 0/1 Knapsack, Subset Sum
- Day 3-4: Partition Equal Subset, Target Sum
- Day 5-6: Coin Change I & II, Rod Cutting
- Day 7: Practice & Review

### Week 3: String DP
- Day 1-2: LCS, LIS
- Day 3-4: Edit Distance, Distinct Subsequences
- Day 5-6: Longest Palindromic Subsequence
- Day 7: Practice & Review

### Week 4: Advanced & Mixed
- Day 1-2: Grid problems (Unique Paths, Min Path Sum)
- Day 3-4: Matrix Chain Multiplication
- Day 5-6: Mixed problem solving
- Day 7: Mock interviews

---

## 📝 Quick Reference Card

```
┌────────────────────────────────────────────────────────┐
│         DP QUICK DECISION TREE                         │
├────────────────────────────────────────────────────────┤
│                                                        │
│  1D Array?        → Linear DP (Fib, Climb Stairs)     │
│                                                        │
│  2D Grid?         → Grid DP (Paths, Min Sum)          │
│                                                        │
│  Items + Weight?  → Knapsack (0/1 or Unbounded)       │
│                                                        │
│  Two Strings?     → LCS/Edit Distance                 │
│                                                        │
│  Increasing Seq?  → LIS                               │
│                                                        │
│  Range [i,j]?     → Interval DP (Palindrome)          │
│                                                        │
│  Tree?            → Tree DP (DFS + memo)              │
│                                                        │
└────────────────────────────────────────────────────────┘
```

---

## 🚀 Final Checklist Before Interview

- [ ] Can solve Fibonacci in 3 ways (memo, tab, optimized)
- [ ] Know all Knapsack variations
- [ ] Can implement LCS and LIS from scratch
- [ ] Understand space optimization techniques
- [ ] Can explain time/space complexity
- [ ] Practiced at least 30 DP problems
- [ ] Can recognize DP patterns quickly
- [ ] Know common edge cases
- [ ] Can code without IDE
- [ ] Can explain approach before coding

---

**Good luck with your Infosys Specialist Programmer interview! 🎉**

*Remember: The key to mastering DP is recognizing patterns and lots of practice!*
