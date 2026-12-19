## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Best Time to Buy and Sell Stock (one transaction)** - The idea of buying low and selling later, tracking the best result so far
- **Dynamic Programming (Multiple States)** - Keeping separate answers for "holding a share" and "not holding a share"
- **Space Optimization in DP** - Replacing a table with arrays that are updated in place when only the previous row is needed

---

## 1. Dynamic Programming (2-D Table)

### Intuition

At the start of any day we are either holding a share or not, and we have some number of transactions left. Define two tables over `(i, t)`, where `i` is the day we are about to process and `t` is how many transactions we may still complete:

- `free[i][t]`: best future profit when we hold nothing.
- `hold[i][t]`: best future profit when we hold one share.

On each day we can do nothing, or make the one move that is allowed in the current state. Buying moves from `free` to `hold`. Selling moves from `hold` to `free` and finishes a transaction, so it uses up one unit of `t`. Counting a transaction when it is completed means a held share never needs more than the current `t`. We fill the tables from the last day backward, because each day only depends on the next one.

### Algorithm

1. Create `free` and `hold` tables with `n + 1` rows and `k + 1` columns, filled with `0`. Row `n` (after the last day) stays all zeros.
2. For `i` from `n - 1` down to `0`, and for `t` from `1` to `k`:
    - `free[i][t] = max(free[i + 1][t], hold[i + 1][t] - prices[i])`.
    - `hold[i][t] = max(hold[i + 1][t], free[i + 1][t - 1] + prices[i])`.
3. Return `free[0][k]`.

::tabs-start

```python
class Solution:
    def maxProfit(self, k: int, prices: List[int]) -> int:
        n = len(prices)
        free = [[0] * (k + 1) for _ in range(n + 1)]
        hold = [[0] * (k + 1) for _ in range(n + 1)]

        for i in range(n - 1, -1, -1):
            for t in range(1, k + 1):
                free[i][t] = max(free[i + 1][t], hold[i + 1][t] - prices[i])
                hold[i][t] = max(hold[i + 1][t], free[i + 1][t - 1] + prices[i])

        return free[0][k]
```

```java
public class Solution {
    public int maxProfit(int k, int[] prices) {
        int n = prices.length;
        int[][] free = new int[n + 1][k + 1];
        int[][] hold = new int[n + 1][k + 1];

        for (int i = n - 1; i >= 0; i--) {
            for (int t = 1; t <= k; t++) {
                free[i][t] = Math.max(free[i + 1][t], hold[i + 1][t] - prices[i]);
                hold[i][t] = Math.max(hold[i + 1][t], free[i + 1][t - 1] + prices[i]);
            }
        }

        return free[0][k];
    }
}
```

```cpp
class Solution {
public:
    int maxProfit(int k, vector<int>& prices) {
        int n = prices.size();
        vector<vector<int>> free(n + 1, vector<int>(k + 1, 0));
        vector<vector<int>> hold(n + 1, vector<int>(k + 1, 0));

        for (int i = n - 1; i >= 0; i--) {
            for (int t = 1; t <= k; t++) {
                free[i][t] = max(free[i + 1][t], hold[i + 1][t] - prices[i]);
                hold[i][t] = max(hold[i + 1][t], free[i + 1][t - 1] + prices[i]);
            }
        }

        return free[0][k];
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} k
     * @param {number[]} prices
     * @return {number}
     */
    maxProfit(k, prices) {
        const n = prices.length;
        const free = Array.from({ length: n + 1 }, () => new Array(k + 1).fill(0));
        const hold = Array.from({ length: n + 1 }, () => new Array(k + 1).fill(0));

        for (let i = n - 1; i >= 0; i--) {
            for (let t = 1; t <= k; t++) {
                free[i][t] = Math.max(free[i + 1][t], hold[i + 1][t] - prices[i]);
                hold[i][t] = Math.max(hold[i + 1][t], free[i + 1][t - 1] + prices[i]);
            }
        }

        return free[0][k];
    }
}
```

```csharp
public class Solution {
    public int MaxProfit(int k, int[] prices) {
        int n = prices.Length;
        int[,] free = new int[n + 1, k + 1];
        int[,] hold = new int[n + 1, k + 1];

        for (int i = n - 1; i >= 0; i--) {
            for (int t = 1; t <= k; t++) {
                free[i, t] = Math.Max(free[i + 1, t], hold[i + 1, t] - prices[i]);
                hold[i, t] = Math.Max(hold[i + 1, t], free[i + 1, t - 1] + prices[i]);
            }
        }

        return free[0, k];
    }
}
```

```go
func maxProfit(k int, prices []int) int {
    n := len(prices)
    free := make([][]int, n+1)
    hold := make([][]int, n+1)
    for i := range free {
        free[i] = make([]int, k+1)
        hold[i] = make([]int, k+1)
    }

    for i := n - 1; i >= 0; i-- {
        for t := 1; t <= k; t++ {
            free[i][t] = free[i+1][t]
            if hold[i+1][t]-prices[i] > free[i][t] {
                free[i][t] = hold[i+1][t] - prices[i]
            }
            hold[i][t] = hold[i+1][t]
            if free[i+1][t-1]+prices[i] > hold[i][t] {
                hold[i][t] = free[i+1][t-1] + prices[i]
            }
        }
    }

    return free[0][k]
}
```

```kotlin
class Solution {
    fun maxProfit(k: Int, prices: IntArray): Int {
        val n = prices.size
        val free = Array(n + 1) { IntArray(k + 1) }
        val hold = Array(n + 1) { IntArray(k + 1) }

        for (i in n - 1 downTo 0) {
            for (t in 1..k) {
                free[i][t] = maxOf(free[i + 1][t], hold[i + 1][t] - prices[i])
                hold[i][t] = maxOf(hold[i + 1][t], free[i + 1][t - 1] + prices[i])
            }
        }

        return free[0][k]
    }
}
```

```swift
class Solution {
    func maxProfit(_ k: Int, _ prices: [Int]) -> Int {
        let n = prices.count
        var free = Array(repeating: Array(repeating: 0, count: k + 1), count: n + 1)
        var hold = Array(repeating: Array(repeating: 0, count: k + 1), count: n + 1)

        for i in stride(from: n - 1, through: 0, by: -1) {
            for t in 1...k {
                free[i][t] = max(free[i + 1][t], hold[i + 1][t] - prices[i])
                hold[i][t] = max(hold[i + 1][t], free[i + 1][t - 1] + prices[i])
            }
        }

        return free[0][k]
    }
}
```

```rust
impl Solution {
    pub fn max_profit(k: i32, prices: Vec<i32>) -> i32 {
        let n = prices.len();
        let k = k as usize;
        let mut free = vec![vec![0; k + 1]; n + 1];
        let mut hold = vec![vec![0; k + 1]; n + 1];

        for i in (0..n).rev() {
            for t in 1..=k {
                free[i][t] = free[i + 1][t].max(hold[i + 1][t] - prices[i]);
                hold[i][t] = hold[i + 1][t].max(free[i + 1][t - 1] + prices[i]);
            }
        }

        free[0][k]
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} k
     * @param {number[]} prices
     * @return {number}
     */
    maxProfit(k: number, prices: number[]): number {
        const n = prices.length;
        const free: number[][] = Array.from({ length: n + 1 }, () => new Array(k + 1).fill(0));
        const hold: number[][] = Array.from({ length: n + 1 }, () => new Array(k + 1).fill(0));

        for (let i = n - 1; i >= 0; i--) {
            for (let t = 1; t <= k; t++) {
                free[i][t] = Math.max(free[i + 1][t], hold[i + 1][t] - prices[i]);
                hold[i][t] = Math.max(hold[i + 1][t], free[i + 1][t - 1] + prices[i]);
            }
        }

        return free[0][k];
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot k)$
- Space complexity: $O(n \cdot k)$

> Where $n$ is the length of `prices` and $k$ is the maximum number of transactions.

---

## 2. Dynamic Programming (Space Optimized)

### Intuition

Walking forward through the days, we only need the best balance for each transaction number. For transaction number `t` keep two values:

- `buy[t]`: best balance right after buying for the `t`-th time.
- `sell[t]`: best balance right after selling for the `t`-th time.

The `t`-th purchase starts from the balance after the `(t - 1)`-th sale, and the `t`-th sale starts from the `t`-th purchase. Both only depend on values for the same day, so two arrays of size `k + 1` replace the whole table. `sell[0]` stays `0`, meaning no transactions and no profit.

### Algorithm

1. Create `buy` of size `k + 1` filled with `-prices[0]`, and `sell` of size `k + 1` filled with `0`.
2. For each price `p`, for `t` from `1` to `k`:
    - `buy[t] = max(buy[t], sell[t - 1] - p)`.
    - `sell[t] = max(sell[t], buy[t] + p)`.
3. Return `sell[k]`.

::tabs-start

```python
class Solution:
    def maxProfit(self, k: int, prices: List[int]) -> int:
        buy = [-prices[0]] * (k + 1)
        sell = [0] * (k + 1)

        for p in prices:
            for t in range(1, k + 1):
                buy[t] = max(buy[t], sell[t - 1] - p)
                sell[t] = max(sell[t], buy[t] + p)

        return sell[k]
```

```java
public class Solution {
    public int maxProfit(int k, int[] prices) {
        int[] buy = new int[k + 1];
        int[] sell = new int[k + 1];
        java.util.Arrays.fill(buy, -prices[0]);

        for (int p : prices) {
            for (int t = 1; t <= k; t++) {
                buy[t] = Math.max(buy[t], sell[t - 1] - p);
                sell[t] = Math.max(sell[t], buy[t] + p);
            }
        }

        return sell[k];
    }
}
```

```cpp
class Solution {
public:
    int maxProfit(int k, vector<int>& prices) {
        vector<int> buy(k + 1, -prices[0]);
        vector<int> sell(k + 1, 0);

        for (int p : prices) {
            for (int t = 1; t <= k; t++) {
                buy[t] = max(buy[t], sell[t - 1] - p);
                sell[t] = max(sell[t], buy[t] + p);
            }
        }

        return sell[k];
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} k
     * @param {number[]} prices
     * @return {number}
     */
    maxProfit(k, prices) {
        const buy = new Array(k + 1).fill(-prices[0]);
        const sell = new Array(k + 1).fill(0);

        for (const p of prices) {
            for (let t = 1; t <= k; t++) {
                buy[t] = Math.max(buy[t], sell[t - 1] - p);
                sell[t] = Math.max(sell[t], buy[t] + p);
            }
        }

        return sell[k];
    }
}
```

```csharp
public class Solution {
    public int MaxProfit(int k, int[] prices) {
        int[] buy = new int[k + 1];
        int[] sell = new int[k + 1];
        Array.Fill(buy, -prices[0]);

        foreach (int p in prices) {
            for (int t = 1; t <= k; t++) {
                buy[t] = Math.Max(buy[t], sell[t - 1] - p);
                sell[t] = Math.Max(sell[t], buy[t] + p);
            }
        }

        return sell[k];
    }
}
```

```go
func maxProfit(k int, prices []int) int {
    buy := make([]int, k+1)
    sell := make([]int, k+1)
    for t := range buy {
        buy[t] = -prices[0]
    }

    for _, p := range prices {
        for t := 1; t <= k; t++ {
            if sell[t-1]-p > buy[t] {
                buy[t] = sell[t-1] - p
            }
            if buy[t]+p > sell[t] {
                sell[t] = buy[t] + p
            }
        }
    }

    return sell[k]
}
```

```kotlin
class Solution {
    fun maxProfit(k: Int, prices: IntArray): Int {
        val buy = IntArray(k + 1) { -prices[0] }
        val sell = IntArray(k + 1)

        for (p in prices) {
            for (t in 1..k) {
                buy[t] = maxOf(buy[t], sell[t - 1] - p)
                sell[t] = maxOf(sell[t], buy[t] + p)
            }
        }

        return sell[k]
    }
}
```

```swift
class Solution {
    func maxProfit(_ k: Int, _ prices: [Int]) -> Int {
        var buy = Array(repeating: -prices[0], count: k + 1)
        var sell = Array(repeating: 0, count: k + 1)

        for p in prices {
            for t in 1...k {
                buy[t] = max(buy[t], sell[t - 1] - p)
                sell[t] = max(sell[t], buy[t] + p)
            }
        }

        return sell[k]
    }
}
```

```rust
impl Solution {
    pub fn max_profit(k: i32, prices: Vec<i32>) -> i32 {
        let k = k as usize;
        let mut buy = vec![-prices[0]; k + 1];
        let mut sell = vec![0; k + 1];

        for &p in &prices {
            for t in 1..=k {
                buy[t] = buy[t].max(sell[t - 1] - p);
                sell[t] = sell[t].max(buy[t] + p);
            }
        }

        sell[k]
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} k
     * @param {number[]} prices
     * @return {number}
     */
    maxProfit(k: number, prices: number[]): number {
        const buy: number[] = new Array(k + 1).fill(-prices[0]);
        const sell: number[] = new Array(k + 1).fill(0);

        for (const p of prices) {
            for (let t = 1; t <= k; t++) {
                buy[t] = Math.max(buy[t], sell[t - 1] - p);
                sell[t] = Math.max(sell[t], buy[t] + p);
            }
        }

        return sell[k];
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot k)$
- Space complexity: $O(k)$

> Where $n$ is the length of `prices` and $k$ is the maximum number of transactions.

---

## Common Pitfalls

### Counting the Transaction at the Wrong Moment

A transaction is a buy followed by a sell. If you spend a unit of `t` on both the buy and the sell, you effectively halve the allowed number of transactions. Charge it once, either at the buy or at the sell, and use the same convention for every state.

### Starting the Buy States at Zero

Buying costs money, so a buy state that starts at `0` would claim a free share and produce profit out of nothing. Initialize the buy values to `-prices[0]` (or negative infinity) so only real purchases count.

### Mixing Up the Transaction Index in the Transition

The `t`-th purchase must build on the profit after `t - 1` completed transactions, `sell[t - 1]`, not `sell[t]`. Using the wrong index lets a purchase reuse a transaction that was already spent, which overstates the answer when `k` is small.
