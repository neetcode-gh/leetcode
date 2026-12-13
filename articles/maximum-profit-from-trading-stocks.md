## Prerequisites

Before attempting this problem, you should be comfortable with:

- **0/1 Knapsack Dynamic Programming** - Selecting a subset of items under a capacity constraint where each item can be chosen at most once
- **2D Dynamic Programming** - Transitioning across item indices and remaining capacity states
- **Space Optimization in DP** - Compressing a 2D DP table into a 1D array using reverse iteration

---

## 1. Dynamic Programming (Bottom-Up 2D)

### Intuition

Each stock has a purchase cost `present[i]` and yields a net profit of `future[i] - present[i]` if we buy it. Since we can buy at most one share of each stock and cannot exceed our initial `budget`, this problem is directly equivalent to the classic **0/1 Knapsack** problem where costs are weights, net profits are values, and `budget` is the knapsack capacity. Any stock with non-positive profit (`future[i] <= present[i]`) can never improve our total profit, so we only need to consider stocks with positive profit.

### Algorithm

1. Let $n$ be the number of stocks. Create a 2D array `dp` of size `(n + 1) x (budget + 1)` initialized to `0`, where `dp[i][b]` represents the maximum profit achievable using the first `i` stocks with budget `b`.
2. For each stock `i` from `1` to `n`:
   - Compute `cost = present[i - 1]` and `gain = future[i - 1] - cost`.
   - For each budget `b` from `0` to `budget`:
     - Start with `dp[i][b] = dp[i - 1][b]` (skipping stock `i - 1`).
     - If `gain > 0` and `b >= cost`, update `dp[i][b] = max(dp[i][b], dp[i - 1][b - cost] + gain)` (buying stock `i - 1`).
3. Return `dp[n][budget]`.

::tabs-start

```python
class Solution:
    def maximumProfit(self, present: List[int], future: List[int], budget: int) -> int:
        n = len(present)
        dp = [[0] * (budget + 1) for _ in range(n + 1)]

        for i in range(1, n + 1):
            cost = present[i - 1]
            gain = future[i - 1] - cost
            for b in range(budget + 1):
                dp[i][b] = dp[i - 1][b]
                if gain > 0 and b >= cost:
                    dp[i][b] = max(dp[i][b], dp[i - 1][b - cost] + gain)

        return dp[n][budget]
```

```java
class Solution {
    public int maximumProfit(int[] present, int[] future, int budget) {
        int n = present.length;
        int[][] dp = new int[n + 1][budget + 1];

        for (int i = 1; i <= n; i++) {
            int cost = present[i - 1];
            int gain = future[i - 1] - cost;
            for (int b = 0; b <= budget; b++) {
                dp[i][b] = dp[i - 1][b];
                if (gain > 0 && b >= cost) {
                    dp[i][b] = Math.max(dp[i][b], dp[i - 1][b - cost] + gain);
                }
            }
        }

        return dp[n][budget];
    }
}
```

```cpp
class Solution {
public:
    int maximumProfit(vector<int>& present, vector<int>& future, int budget) {
        int n = present.size();
        vector<vector<int>> dp(n + 1, vector<int>(budget + 1, 0));

        for (int i = 1; i <= n; i++) {
            int cost = present[i - 1];
            int gain = future[i - 1] - cost;
            for (int b = 0; b <= budget; b++) {
                dp[i][b] = dp[i - 1][b];
                if (gain > 0 && b >= cost) {
                    dp[i][b] = max(dp[i][b], dp[i - 1][b - cost] + gain);
                }
            }
        }

        return dp[n][budget];
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} present
     * @param {number[]} future
     * @param {number} budget
     * @return {number}
     */
    maximumProfit(present, future, budget) {
        const n = present.length;
        const dp = Array.from({ length: n + 1 }, () => Array(budget + 1).fill(0));

        for (let i = 1; i <= n; i++) {
            const cost = present[i - 1];
            const gain = future[i - 1] - cost;
            for (let b = 0; b <= budget; b++) {
                dp[i][b] = dp[i - 1][b];
                if (gain > 0 && b >= cost) {
                    dp[i][b] = Math.max(dp[i][b], dp[i - 1][b - cost] + gain);
                }
            }
        }

        return dp[n][budget];
    }
}
```

```csharp
public class Solution {
    public int MaximumProfit(int[] present, int[] future, int budget) {
        int n = present.Length;
        int[][] dp = new int[n + 1][];
        for (int i = 0; i <= n; i++) {
            dp[i] = new int[budget + 1];
        }

        for (int i = 1; i <= n; i++) {
            int cost = present[i - 1];
            int gain = future[i - 1] - cost;
            for (int b = 0; b <= budget; b++) {
                dp[i][b] = dp[i - 1][b];
                if (gain > 0 && b >= cost) {
                    dp[i][b] = Math.Max(dp[i][b], dp[i - 1][b - cost] + gain);
                }
            }
        }

        return dp[n][budget];
    }
}
```

```go
func maximumProfit(present []int, future []int, budget int) int {
    n := len(present)
    dp := make([][]int, n+1)
    for i := range dp {
        dp[i] = make([]int, budget+1)
    }

    for i := 1; i <= n; i++ {
        cost := present[i-1]
        gain := future[i-1] - cost
        for b := 0; b <= budget; b++ {
            dp[i][b] = dp[i-1][b]
            if gain > 0 && b >= cost {
                candidate := dp[i-1][b-cost] + gain
                if candidate > dp[i][b] {
                    dp[i][b] = candidate
                }
            }
        }
    }

    return dp[n][budget]
}
```

```kotlin
class Solution {
    fun maximumProfit(present: IntArray, future: IntArray, budget: Int): Int {
        val n = present.size
        val dp = Array(n + 1) { IntArray(budget + 1) }

        for (i in 1..n) {
            val cost = present[i - 1]
            val gain = future[i - 1] - cost
            for (b in 0..budget) {
                dp[i][b] = dp[i - 1][b]
                if (gain > 0 && b >= cost) {
                    dp[i][b] = maxOf(dp[i][b], dp[i - 1][b - cost] + gain)
                }
            }
        }

        return dp[n][budget]
    }
}
```

```swift
class Solution {
    func maximumProfit(_ present: [Int], _ future: [Int], _ budget: Int) -> Int {
        let n = present.count
        var dp = Array(repeating: Array(repeating: 0, count: budget + 1), count: n + 1)

        for i in 1...n {
            let cost = present[i - 1]
            let gain = future[i - 1] - cost
            for b in 0...budget {
                dp[i][b] = dp[i - 1][b]
                if gain > 0 && b >= cost {
                    dp[i][b] = max(dp[i][b], dp[i - 1][b - cost] + gain)
                }
            }
        }

        return dp[n][budget]
    }
}
```

```rust
impl Solution {
    pub fn maximum_profit(present: Vec<i32>, future: Vec<i32>, budget: i32) -> i32 {
        let n = present.len();
        let budget = budget as usize;
        let mut dp = vec![vec![0; budget + 1]; n + 1];

        for i in 1..=n {
            let cost = present[i - 1] as usize;
            let gain = future[i - 1] - present[i - 1];
            for b in 0..=budget {
                dp[i][b] = dp[i - 1][b];
                if gain > 0 && b >= cost {
                    dp[i][b] = dp[i][b].max(dp[i - 1][b - cost] + gain);
                }
            }
        }

        dp[n][budget]
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} present
     * @param {number[]} future
     * @param {number} budget
     * @return {number}
     */
    maximumProfit(present: number[], future: number[], budget: number): number {
        const n = present.length;
        const dp: number[][] = Array.from({ length: n + 1 }, () =>
            Array(budget + 1).fill(0),
        );

        for (let i = 1; i <= n; i++) {
            const cost = present[i - 1];
            const gain = future[i - 1] - cost;
            for (let b = 0; b <= budget; b++) {
                dp[i][b] = dp[i - 1][b];
                if (gain > 0 && b >= cost) {
                    dp[i][b] = Math.max(dp[i][b], dp[i - 1][b - cost] + gain);
                }
            }
        }

        return dp[n][budget];
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot B)$
- Space complexity: $O(n \cdot B)$

> Where $n$ is the number of stocks and $B$ is the initial `budget`.

---

## 2. Dynamic Programming (Space Optimized)

### Intuition

In the 2D table, row `i` only depends on row `i - 1` at indices `b` and `b - cost` (both `<= b`). Therefore, we can collapse the entire table into a single 1D array `dp` of length `budget + 1`. By iterating the budget `b` downward from `budget` to `cost`, `dp[b - cost]` still holds the value from the previous stock, ensuring each stock is used at most once—even when `cost` is `0`.

### Algorithm

1. Initialize a 1D array `dp` of size `budget + 1` with `0`.
2. For each stock `(cost, sale)` in `(present, future)`:
   - Compute `gain = sale - cost`.
   - If `gain <= 0` or `cost > budget`, skip this stock.
   - For `b` from `budget` down to `cost`:
     - Update `dp[b] = max(dp[b], dp[b - cost] + gain)`.
3. Return `dp[budget]`.

::tabs-start

```python
class Solution:
    def maximumProfit(self, present: List[int], future: List[int], budget: int) -> int:
        dp = [0] * (budget + 1)

        for cost, sale in zip(present, future):
            gain = sale - cost
            if gain <= 0 or cost > budget:
                continue
            for b in range(budget, cost - 1, -1):
                dp[b] = max(dp[b], dp[b - cost] + gain)

        return dp[budget]
```

```java
class Solution {
    public int maximumProfit(int[] present, int[] future, int budget) {
        int[] dp = new int[budget + 1];

        for (int i = 0; i < present.length; i++) {
            int cost = present[i];
            int gain = future[i] - cost;
            if (gain <= 0 || cost > budget) {
                continue;
            }
            for (int b = budget; b >= cost; b--) {
                dp[b] = Math.max(dp[b], dp[b - cost] + gain);
            }
        }

        return dp[budget];
    }
}
```

```cpp
class Solution {
public:
    int maximumProfit(vector<int>& present, vector<int>& future, int budget) {
        vector<int> dp(budget + 1, 0);

        for (int i = 0; i < (int)present.size(); i++) {
            int cost = present[i];
            int gain = future[i] - cost;
            if (gain <= 0 || cost > budget) {
                continue;
            }
            for (int b = budget; b >= cost; b--) {
                dp[b] = max(dp[b], dp[b - cost] + gain);
            }
        }

        return dp[budget];
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} present
     * @param {number[]} future
     * @param {number} budget
     * @return {number}
     */
    maximumProfit(present, future, budget) {
        const dp = Array(budget + 1).fill(0);

        for (let i = 0; i < present.length; i++) {
            const cost = present[i];
            const gain = future[i] - cost;
            if (gain <= 0 || cost > budget) {
                continue;
            }
            for (let b = budget; b >= cost; b--) {
                dp[b] = Math.max(dp[b], dp[b - cost] + gain);
            }
        }

        return dp[budget];
    }
}
```

```csharp
public class Solution {
    public int MaximumProfit(int[] present, int[] future, int budget) {
        int[] dp = new int[budget + 1];

        for (int i = 0; i < present.Length; i++) {
            int cost = present[i];
            int gain = future[i] - cost;
            if (gain <= 0 || cost > budget) {
                continue;
            }
            for (int b = budget; b >= cost; b--) {
                dp[b] = Math.Max(dp[b], dp[b - cost] + gain);
            }
        }

        return dp[budget];
    }
}
```

```go
func maximumProfit(present []int, future []int, budget int) int {
    dp := make([]int, budget+1)

    for i, cost := range present {
        gain := future[i] - cost
        if gain <= 0 || cost > budget {
            continue
        }
        for b := budget; b >= cost; b-- {
            candidate := dp[b-cost] + gain
            if candidate > dp[b] {
                dp[b] = candidate
            }
        }
    }

    return dp[budget]
}
```

```kotlin
class Solution {
    fun maximumProfit(present: IntArray, future: IntArray, budget: Int): Int {
        val dp = IntArray(budget + 1)

        for (i in present.indices) {
            val cost = present[i]
            val gain = future[i] - cost
            if (gain <= 0 || cost > budget) {
                continue
            }
            for (b in budget downTo cost) {
                dp[b] = maxOf(dp[b], dp[b - cost] + gain)
            }
        }

        return dp[budget]
    }
}
```

```swift
class Solution {
    func maximumProfit(_ present: [Int], _ future: [Int], _ budget: Int) -> Int {
        var dp = Array(repeating: 0, count: budget + 1)

        for i in present.indices {
            let cost = present[i]
            let gain = future[i] - cost
            if gain <= 0 || cost > budget {
                continue
            }
            for b in stride(from: budget, through: cost, by: -1) {
                dp[b] = max(dp[b], dp[b - cost] + gain)
            }
        }

        return dp[budget]
    }
}
```

```rust
impl Solution {
    pub fn maximum_profit(present: Vec<i32>, future: Vec<i32>, budget: i32) -> i32 {
        let budget = budget as usize;
        let mut dp = vec![0; budget + 1];

        for i in 0..present.len() {
            let cost = present[i] as usize;
            let gain = future[i] - present[i];
            if gain <= 0 || cost > budget {
                continue;
            }
            for b in (cost..=budget).rev() {
                dp[b] = dp[b].max(dp[b - cost] + gain);
            }
        }

        dp[budget]
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} present
     * @param {number[]} future
     * @param {number} budget
     * @return {number}
     */
    maximumProfit(present: number[], future: number[], budget: number): number {
        const dp: number[] = Array(budget + 1).fill(0);

        for (let i = 0; i < present.length; i++) {
            const cost = present[i];
            const gain = future[i] - cost;
            if (gain <= 0 || cost > budget) {
                continue;
            }
            for (let b = budget; b >= cost; b--) {
                dp[b] = Math.max(dp[b], dp[b - cost] + gain);
            }
        }

        return dp[budget];
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot B)$
- Space complexity: $O(B)$

> Where $n$ is the number of stocks and $B$ is the initial `budget`.

---

## Common Pitfalls

### Iterating the Budget Forward in 1D DP

Iterating `b` from `cost` up to `budget` allows the same stock to be purchased multiple times because `dp[b - cost]` may already include the current stock. Always iterate `b` backward from `budget` down to `cost` to enforce the at-most-once constraint.

### Mishandling Zero-Cost Stocks or Zero Budget

A stock can have `present[i] == 0` while `future[i] > 0`, and `budget` itself can be `0`. Returning `0` early when `budget == 0` or skipping `cost == 0` stocks misses free profitable shares—each zero-cost stock can still be purchased once and adds its `future[i]` directly to the profit.

### Sorting Greedily by Profit-to-Cost Ratio

Because stocks cannot be bought fractionally, greedily selecting stocks by highest `gain / cost` or highest `gain` fails on discrete budget combinations (for example, choosing one stock costing `6` for profit `6` instead of two stocks costing `4` and `3` for profit `4 + 4 = 8` with `budget = 7`).
