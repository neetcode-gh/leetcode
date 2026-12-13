## Prerequisites

Before attempting this problem, you should be comfortable with:

- **0/1 Knapsack / Subset Sum DP** - Counting subsets of items that sum to a target value
- **Dynamic Programming (Memoization & Tabulation)** - Caching subproblem results top-down and building tables bottom-up
- **Space Optimization** - Iterating backwards over a 1D DP array to avoid reusing the same item twice

---

## 1. Dynamic Programming (Top-Down)

### Intuition

A row containing $t$ triangles requires $2t$ leaning cards plus $t - 1$ horizontal cards between neighboring triangles, for a total cost of $3t - 1$ cards. Because each triangle in the row above must rest on a horizontal card below it, a row with $t$ triangles can support at most $t - 1$ triangles directly above it.

This means the triangle counts from bottom to top must be strictly decreasing, so every row in a valid house has a distinct cost from the arithmetic sequence $\{2, 5, 8, 11, \dots\}$. Conversely, any subset of distinct costs from this sequence that sums to $n$ uniquely forms one valid house by placing larger rows below smaller ones. The problem therefore reduces to counting 0/1 subset sums equal to $n$.

### Algorithm

1. Generate the list `costs` of all valid row costs `2, 5, 8, ...` up to `n`.
2. Let `m` be the length of `costs`, and create a memoization table `memo[m][n + 1]` initialized to `-1`.
3. Define `dfs(i, rem)` as the number of ways to form `rem` cards using a subset of `costs[i..]`:
   - If `rem == 0`, return `1`.
   - If `i == m` or `costs[i] > rem`, return `0` (all remaining costs are even larger).
   - If `memo[i][rem] != -1`, return `memo[i][rem]`.
   - Compute `memo[i][rem] = dfs(i + 1, rem) + dfs(i + 1, rem - costs[i])` (skip or take row `i`) and return it.
4. Return `dfs(0, n)`.

::tabs-start

```python
class Solution:
    def houseOfCards(self, n: int) -> int:
        costs = list(range(2, n + 1, 3))
        m = len(costs)
        memo = [[-1] * (n + 1) for _ in range(m)]

        def dfs(i: int, rem: int) -> int:
            if rem == 0:
                return 1
            if i == m or costs[i] > rem:
                return 0
            if memo[i][rem] != -1:
                return memo[i][rem]

            memo[i][rem] = dfs(i + 1, rem) + dfs(i + 1, rem - costs[i])
            return memo[i][rem]

        return dfs(0, n)
```

```java
public class Solution {
    public int houseOfCards(int n) {
        List<Integer> costs = new ArrayList<>();
        for (int cost = 2; cost <= n; cost += 3) {
            costs.add(cost);
        }

        int m = costs.size();
        int[][] memo = new int[m][n + 1];
        for (int[] row : memo) {
            Arrays.fill(row, -1);
        }

        return dfs(0, n, costs, memo);
    }

    private int dfs(int i, int rem, List<Integer> costs, int[][] memo) {
        if (rem == 0) {
            return 1;
        }
        if (i == costs.size() || costs.get(i) > rem) {
            return 0;
        }
        if (memo[i][rem] != -1) {
            return memo[i][rem];
        }

        memo[i][rem] = dfs(i + 1, rem, costs, memo)
            + dfs(i + 1, rem - costs.get(i), costs, memo);
        return memo[i][rem];
    }
}
```

```cpp
class Solution {
public:
    int houseOfCards(int n) {
        vector<int> costs;
        for (int cost = 2; cost <= n; cost += 3) {
            costs.push_back(cost);
        }

        int m = costs.size();
        vector<vector<int>> memo(m, vector<int>(n + 1, -1));
        return dfs(0, n, costs, memo);
    }

private:
    int dfs(int i, int rem, const vector<int>& costs, vector<vector<int>>& memo) {
        if (rem == 0) {
            return 1;
        }
        if (i == (int)costs.size() || costs[i] > rem) {
            return 0;
        }
        if (memo[i][rem] != -1) {
            return memo[i][rem];
        }

        memo[i][rem] = dfs(i + 1, rem, costs, memo)
            + dfs(i + 1, rem - costs[i], costs, memo);
        return memo[i][rem];
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @return {number}
     */
    houseOfCards(n) {
        const costs = [];
        for (let cost = 2; cost <= n; cost += 3) {
            costs.push(cost);
        }

        const m = costs.length;
        const memo = Array.from({ length: m }, () => Array(n + 1).fill(-1));

        const dfs = (i, rem) => {
            if (rem === 0) {
                return 1;
            }
            if (i === m || costs[i] > rem) {
                return 0;
            }
            if (memo[i][rem] !== -1) {
                return memo[i][rem];
            }

            memo[i][rem] = dfs(i + 1, rem) + dfs(i + 1, rem - costs[i]);
            return memo[i][rem];
        };

        return dfs(0, n);
    }
}
```

```csharp
public class Solution {
    public int HouseOfCards(int n) {
        List<int> costs = new List<int>();
        for (int cost = 2; cost <= n; cost += 3) {
            costs.Add(cost);
        }

        int m = costs.Count;
        int[,] memo = new int[m, n + 1];
        for (int i = 0; i < m; i++) {
            for (int j = 0; j <= n; j++) {
                memo[i, j] = -1;
            }
        }

        return Dfs(0, n, costs, memo);
    }

    private int Dfs(int i, int rem, List<int> costs, int[,] memo) {
        if (rem == 0) {
            return 1;
        }
        if (i == costs.Count || costs[i] > rem) {
            return 0;
        }
        if (memo[i, rem] != -1) {
            return memo[i, rem];
        }

        memo[i, rem] = Dfs(i + 1, rem, costs, memo)
            + Dfs(i + 1, rem - costs[i], costs, memo);
        return memo[i, rem];
    }
}
```

```go
func houseOfCards(n int) int {
    costs := []int{}
    for cost := 2; cost <= n; cost += 3 {
        costs = append(costs, cost)
    }

    m := len(costs)
    memo := make([][]int, m)
    for i := range memo {
        memo[i] = make([]int, n+1)
        for j := range memo[i] {
            memo[i][j] = -1
        }
    }

    var dfs func(i, rem int) int
    dfs = func(i, rem int) int {
        if rem == 0 {
            return 1
        }
        if i == m || costs[i] > rem {
            return 0
        }
        if memo[i][rem] != -1 {
            return memo[i][rem]
        }

        memo[i][rem] = dfs(i+1, rem) + dfs(i+1, rem-costs[i])
        return memo[i][rem]
    }

    return dfs(0, n)
}
```

```kotlin
class Solution {
    fun houseOfCards(n: Int): Int {
        val costs = ArrayList<Int>()
        var cost = 2
        while (cost <= n) {
            costs.add(cost)
            cost += 3
        }

        val m = costs.size
        val memo = Array(m) { IntArray(n + 1) { -1 } }

        fun dfs(i: Int, rem: Int): Int {
            if (rem == 0) return 1
            if (i == m || costs[i] > rem) return 0
            if (memo[i][rem] != -1) return memo[i][rem]

            memo[i][rem] = dfs(i + 1, rem) + dfs(i + 1, rem - costs[i])
            return memo[i][rem]
        }

        return dfs(0, n)
    }
}
```

```swift
class Solution {
    func houseOfCards(_ n: Int) -> Int {
        var costs = [Int]()
        var cost = 2
        while cost <= n {
            costs.append(cost)
            cost += 3
        }

        let m = costs.count
        var memo = Array(repeating: Array(repeating: -1, count: n + 1), count: m)

        func dfs(_ i: Int, _ rem: Int) -> Int {
            if rem == 0 {
                return 1
            }
            if i == m || costs[i] > rem {
                return 0
            }
            if memo[i][rem] != -1 {
                return memo[i][rem]
            }

            memo[i][rem] = dfs(i + 1, rem) + dfs(i + 1, rem - costs[i])
            return memo[i][rem]
        }

        return dfs(0, n)
    }
}
```

```rust
impl Solution {
    pub fn house_of_cards(n: i32) -> i32 {
        let n = n as usize;
        let mut costs = Vec::new();
        let mut cost = 2;
        while cost <= n {
            costs.push(cost);
            cost += 3;
        }

        let m = costs.len();
        let mut memo = vec![vec![-1; n + 1]; m];

        fn dfs(i: usize, rem: usize, costs: &[usize], memo: &mut Vec<Vec<i32>>) -> i32 {
            if rem == 0 {
                return 1;
            }
            if i == costs.len() || costs[i] > rem {
                return 0;
            }
            if memo[i][rem] != -1 {
                return memo[i][rem];
            }

            let res = dfs(i + 1, rem, costs, memo) + dfs(i + 1, rem - costs[i], costs, memo);
            memo[i][rem] = res;
            res
        }

        dfs(0, n, &costs, &mut memo)
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @return {number}
     */
    houseOfCards(n: number): number {
        const costs: number[] = [];
        for (let cost = 2; cost <= n; cost += 3) {
            costs.push(cost);
        }

        const m = costs.length;
        const memo: number[][] = Array.from({ length: m }, () => Array(n + 1).fill(-1));

        const dfs = (i: number, rem: number): number => {
            if (rem === 0) {
                return 1;
            }
            if (i === m || costs[i] > rem) {
                return 0;
            }
            if (memo[i][rem] !== -1) {
                return memo[i][rem];
            }

            memo[i][rem] = dfs(i + 1, rem) + dfs(i + 1, rem - costs[i]);
            return memo[i][rem];
        };

        return dfs(0, n);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^2)$
- Space complexity: $O(n^2)$

> Where $n$ is the number of cards, and there are $\lfloor(n + 1) / 3\rfloor = O(n)$ possible row costs.

---

## 2. Dynamic Programming (Bottom-Up)

### Intuition

We can convert the top-down recursion directly into an iterative 2D table. Let `dp[i][total]` be the number of ways to build a valid house using exactly `total` cards with a subset of the first `i` row costs (`costs[0..i-1]`).

For each row cost `c = costs[i - 1]`, we either exclude that row (`dp[i - 1][total]`) or include it when `total >= c` (`dp[i - 1][total - c]`). Building the table iteratively avoids recursion overhead.

### Algorithm

1. Build the list `costs` of all valid row costs `2, 5, 8, ...` up to `n`, and let `m` be its length.
2. Create a 2D array `dp` of size `(m + 1) x (n + 1)` initialized to `0`, with base case `dp[0][0] = 1`.
3. For `i` from `1` to `m`:
   - Let `c = costs[i - 1]`.
   - For `total` from `0` to `n`:
     - Set `dp[i][total] = dp[i - 1][total]`.
     - If `total >= c`, add `dp[i - 1][total - c]` to `dp[i][total]`.
4. Return `dp[m][n]`.

::tabs-start

```python
class Solution:
    def houseOfCards(self, n: int) -> int:
        costs = list(range(2, n + 1, 3))
        m = len(costs)
        dp = [[0] * (n + 1) for _ in range(m + 1)]
        dp[0][0] = 1

        for i in range(1, m + 1):
            c = costs[i - 1]
            for total in range(n + 1):
                dp[i][total] = dp[i - 1][total]
                if total >= c:
                    dp[i][total] += dp[i - 1][total - c]

        return dp[m][n]
```

```java
public class Solution {
    public int houseOfCards(int n) {
        List<Integer> costs = new ArrayList<>();
        for (int cost = 2; cost <= n; cost += 3) {
            costs.add(cost);
        }

        int m = costs.size();
        int[][] dp = new int[m + 1][n + 1];
        dp[0][0] = 1;

        for (int i = 1; i <= m; i++) {
            int c = costs.get(i - 1);
            for (int total = 0; total <= n; total++) {
                dp[i][total] = dp[i - 1][total];
                if (total >= c) {
                    dp[i][total] += dp[i - 1][total - c];
                }
            }
        }

        return dp[m][n];
    }
}
```

```cpp
class Solution {
public:
    int houseOfCards(int n) {
        vector<int> costs;
        for (int cost = 2; cost <= n; cost += 3) {
            costs.push_back(cost);
        }

        int m = costs.size();
        vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));
        dp[0][0] = 1;

        for (int i = 1; i <= m; i++) {
            int c = costs[i - 1];
            for (int total = 0; total <= n; total++) {
                dp[i][total] = dp[i - 1][total];
                if (total >= c) {
                    dp[i][total] += dp[i - 1][total - c];
                }
            }
        }

        return dp[m][n];
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @return {number}
     */
    houseOfCards(n) {
        const costs = [];
        for (let cost = 2; cost <= n; cost += 3) {
            costs.push(cost);
        }

        const m = costs.length;
        const dp = Array.from({ length: m + 1 }, () => Array(n + 1).fill(0));
        dp[0][0] = 1;

        for (let i = 1; i <= m; i++) {
            const c = costs[i - 1];
            for (let total = 0; total <= n; total++) {
                dp[i][total] = dp[i - 1][total];
                if (total >= c) {
                    dp[i][total] += dp[i - 1][total - c];
                }
            }
        }

        return dp[m][n];
    }
}
```

```csharp
public class Solution {
    public int HouseOfCards(int n) {
        List<int> costs = new List<int>();
        for (int cost = 2; cost <= n; cost += 3) {
            costs.Add(cost);
        }

        int m = costs.Count;
        int[,] dp = new int[m + 1, n + 1];
        dp[0, 0] = 1;

        for (int i = 1; i <= m; i++) {
            int c = costs[i - 1];
            for (int total = 0; total <= n; total++) {
                dp[i, total] = dp[i - 1, total];
                if (total >= c) {
                    dp[i, total] += dp[i - 1, total - c];
                }
            }
        }

        return dp[m, n];
    }
}
```

```go
func houseOfCards(n int) int {
    costs := []int{}
    for cost := 2; cost <= n; cost += 3 {
        costs = append(costs, cost)
    }

    m := len(costs)
    dp := make([][]int, m+1)
    for i := range dp {
        dp[i] = make([]int, n+1)
    }
    dp[0][0] = 1

    for i := 1; i <= m; i++ {
        c := costs[i-1]
        for total := 0; total <= n; total++ {
            dp[i][total] = dp[i-1][total]
            if total >= c {
                dp[i][total] += dp[i-1][total-c]
            }
        }
    }

    return dp[m][n]
}
```

```kotlin
class Solution {
    fun houseOfCards(n: Int): Int {
        val costs = ArrayList<Int>()
        var cost = 2
        while (cost <= n) {
            costs.add(cost)
            cost += 3
        }

        val m = costs.size
        val dp = Array(m + 1) { IntArray(n + 1) }
        dp[0][0] = 1

        for (i in 1..m) {
            val c = costs[i - 1]
            for (total in 0..n) {
                dp[i][total] = dp[i - 1][total]
                if (total >= c) {
                    dp[i][total] += dp[i - 1][total - c]
                }
            }
        }

        return dp[m][n]
    }
}
```

```swift
class Solution {
    func houseOfCards(_ n: Int) -> Int {
        var costs = [Int]()
        var cost = 2
        while cost <= n {
            costs.append(cost)
            cost += 3
        }

        let m = costs.count
        var dp = Array(repeating: Array(repeating: 0, count: n + 1), count: m + 1)
        dp[0][0] = 1

        if m > 0 {
            for i in 1...m {
                let c = costs[i - 1]
                for total in 0...n {
                    dp[i][total] = dp[i - 1][total]
                    if total >= c {
                        dp[i][total] += dp[i - 1][total - c]
                    }
                }
            }
        }

        return dp[m][n]
    }
}
```

```rust
impl Solution {
    pub fn house_of_cards(n: i32) -> i32 {
        let n = n as usize;
        let mut costs = Vec::new();
        let mut cost = 2;
        while cost <= n {
            costs.push(cost);
            cost += 3;
        }

        let m = costs.len();
        let mut dp = vec![vec![0; n + 1]; m + 1];
        dp[0][0] = 1;

        for i in 1..=m {
            let c = costs[i - 1];
            for total in 0..=n {
                dp[i][total] = dp[i - 1][total];
                if total >= c {
                    dp[i][total] += dp[i - 1][total - c];
                }
            }
        }

        dp[m][n]
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @return {number}
     */
    houseOfCards(n: number): number {
        const costs: number[] = [];
        for (let cost = 2; cost <= n; cost += 3) {
            costs.push(cost);
        }

        const m = costs.length;
        const dp: number[][] = Array.from({ length: m + 1 }, () => Array(n + 1).fill(0));
        dp[0][0] = 1;

        for (let i = 1; i <= m; i++) {
            const c = costs[i - 1];
            for (let total = 0; total <= n; total++) {
                dp[i][total] = dp[i - 1][total];
                if (total >= c) {
                    dp[i][total] += dp[i - 1][total - c];
                }
            }
        }

        return dp[m][n];
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^2)$
- Space complexity: $O(n^2)$

> Where $n$ is the number of cards.

---

## 3. Dynamic Programming (Space Optimized)

### Intuition

Notice that row `i` in the 2D DP table only depends on row `i - 1`. We can collapse the table into a single 1D array `dp` of length `n + 1` and generate each row cost `cost = 2, 5, 8, ...` on the fly without storing the `costs` list.

To ensure each row cost is used at most once (preserving the strictly decreasing triangle count requirement), we iterate `total` backwards from `n` down to `cost`. That way, `dp[total - cost]` still holds the value from the previous iteration before the current row cost was considered.

### Algorithm

1. Create a 1D array `dp` of size `n + 1` initialized to `0`, and set `dp[0] = 1`.
2. Loop `cost` starting at `2`, stepping by `3`, while `cost <= n`:
   - Loop `total` backwards from `n` down to `cost`:
     - Update `dp[total] += dp[total - cost]`.
3. Return `dp[n]`.

::tabs-start

```python
class Solution:
    def houseOfCards(self, n: int) -> int:
        dp = [0] * (n + 1)
        dp[0] = 1

        for cost in range(2, n + 1, 3):
            for total in range(n, cost - 1, -1):
                dp[total] += dp[total - cost]

        return dp[n]
```

```java
public class Solution {
    public int houseOfCards(int n) {
        int[] dp = new int[n + 1];
        dp[0] = 1;

        for (int cost = 2; cost <= n; cost += 3) {
            for (int total = n; total >= cost; total--) {
                dp[total] += dp[total - cost];
            }
        }

        return dp[n];
    }
}
```

```cpp
class Solution {
public:
    int houseOfCards(int n) {
        vector<int> dp(n + 1, 0);
        dp[0] = 1;

        for (int cost = 2; cost <= n; cost += 3) {
            for (int total = n; total >= cost; total--) {
                dp[total] += dp[total - cost];
            }
        }

        return dp[n];
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @return {number}
     */
    houseOfCards(n) {
        const dp = Array(n + 1).fill(0);
        dp[0] = 1;

        for (let cost = 2; cost <= n; cost += 3) {
            for (let total = n; total >= cost; total--) {
                dp[total] += dp[total - cost];
            }
        }

        return dp[n];
    }
}
```

```csharp
public class Solution {
    public int HouseOfCards(int n) {
        int[] dp = new int[n + 1];
        dp[0] = 1;

        for (int cost = 2; cost <= n; cost += 3) {
            for (int total = n; total >= cost; total--) {
                dp[total] += dp[total - cost];
            }
        }

        return dp[n];
    }
}
```

```go
func houseOfCards(n int) int {
    dp := make([]int, n+1)
    dp[0] = 1

    for cost := 2; cost <= n; cost += 3 {
        for total := n; total >= cost; total-- {
            dp[total] += dp[total-cost]
        }
    }

    return dp[n]
}
```

```kotlin
class Solution {
    fun houseOfCards(n: Int): Int {
        val dp = IntArray(n + 1)
        dp[0] = 1

        var cost = 2
        while (cost <= n) {
            for (total in n downTo cost) {
                dp[total] += dp[total - cost]
            }
            cost += 3
        }

        return dp[n]
    }
}
```

```swift
class Solution {
    func houseOfCards(_ n: Int) -> Int {
        var dp = Array(repeating: 0, count: n + 1)
        dp[0] = 1

        var cost = 2
        while cost <= n {
            for total in stride(from: n, through: cost, by: -1) {
                dp[total] += dp[total - cost]
            }
            cost += 3
        }

        return dp[n]
    }
}
```

```rust
impl Solution {
    pub fn house_of_cards(n: i32) -> i32 {
        let n = n as usize;
        let mut dp = vec![0; n + 1];
        dp[0] = 1;

        let mut cost = 2;
        while cost <= n {
            for total in (cost..=n).rev() {
                dp[total] += dp[total - cost];
            }
            cost += 3;
        }

        dp[n]
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @return {number}
     */
    houseOfCards(n: number): number {
        const dp: number[] = Array(n + 1).fill(0);
        dp[0] = 1;

        for (let cost = 2; cost <= n; cost += 3) {
            for (let total = n; total >= cost; total--) {
                dp[total] += dp[total - cost];
            }
        }

        return dp[n];
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^2)$
- Space complexity: $O(n)$

> Where $n$ is the number of cards.

---

## Common Pitfalls

### Iterating Forward in the 1D DP Loop

Updating `dp[total] += dp[total - cost]` from `cost` up to `n` turns the transition into an unbounded knapsack, allowing the same row size to appear multiple times. That violates the rule that every upper row must have strictly fewer triangles than the row beneath it; always iterate `total` backwards from `n` down to `cost`.

### Miscounting Horizontal Cards in a Row

A row of $t$ triangles has $t - 1$ horizontal cards between adjacent triangles, not $t$ horizontal cards. Using $3t$ instead of $3t - 1$ shifts every row cost by `1` and misses valid houses such as `n = 2` (one triangle, zero horizontal cards) and `n = 5` (two triangles, one horizontal card).
