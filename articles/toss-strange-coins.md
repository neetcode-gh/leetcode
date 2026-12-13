## Prerequisites

Before attempting this problem, you should be comfortable with:

- **2D Dynamic Programming** - Tracking states over a prefix of items and a running count (similar to 0/1 Knapsack)
- **Basic Probability** - Combining probabilities of independent events (multiplying probabilities) and mutually exclusive outcomes (adding probabilities)
- **Space Optimization in DP** - Compressing a 2D DP table into a 1D array by iterating in reverse order

---

## 1. Dynamic Programming (Top-Down)

### Intuition

Each coin toss is independent and has only two mutually exclusive outcomes: heads with probability `prob[i]` or tails with probability `1 - prob[i]`. To find the probability of observing `heads` heads from the remaining coins starting at index `i`, we branch on both outcomes for coin `i` and add their weighted probabilities. Since different sequences of earlier tosses can reach the same `(i, heads)` pair, memoizing the result of each state avoids redundant exponential recomputation.

### Algorithm

1. Define `dfs(i, heads)` as the probability of getting exactly `heads` heads using coins `i` through `n - 1`.
2. Base cases:
   - If `heads < 0` or `heads > n - i`, it is impossible to reach the required count, so return `0.0`.
   - If `i == n`, all coins have been tossed and `heads` must be `0`, so return `1.0`.
3. If `memo[i][heads]` is already computed (not `-1.0`), return it.
4. Compute `prob[i] * dfs(i + 1, heads - 1) + (1 - prob[i]) * dfs(i + 1, heads)`, store it in `memo[i][heads]`, and return it.
5. Call `dfs(0, target)`.

::tabs-start

```python
class Solution:
    def probabilityOfHeads(self, prob: List[float], target: int) -> float:
        n = len(prob)
        sys.setrecursionlimit(max(2000, n + 100))
        memo = [[-1.0] * (target + 1) for _ in range(n)]

        def dfs(i: int, heads: int) -> float:
            if heads < 0 or heads > n - i:
                return 0.0
            if i == n:
                return 1.0
            if memo[i][heads] != -1.0:
                return memo[i][heads]

            res = prob[i] * dfs(i + 1, heads - 1) + (1.0 - prob[i]) * dfs(i + 1, heads)
            memo[i][heads] = res
            return res

        return dfs(0, target)
```

```java
class Solution {
    public double probabilityOfHeads(double[] prob, int target) {
        int n = prob.length;
        double[][] memo = new double[n][target + 1];
        for (int i = 0; i < n; i++) {
            Arrays.fill(memo[i], -1.0);
        }
        return dfs(prob, 0, target, memo);
    }

    private double dfs(double[] prob, int i, int heads, double[][] memo) {
        int n = prob.length;
        if (heads < 0 || heads > n - i) {
            return 0.0;
        }
        if (i == n) {
            return 1.0;
        }
        if (memo[i][heads] != -1.0) {
            return memo[i][heads];
        }

        double res = prob[i] * dfs(prob, i + 1, heads - 1, memo)
            + (1.0 - prob[i]) * dfs(prob, i + 1, heads, memo);
        memo[i][heads] = res;
        return res;
    }
}
```

```cpp
class Solution {
public:
    double probabilityOfHeads(vector<double>& prob, int target) {
        int n = prob.size();
        vector<vector<double>> memo(n, vector<double>(target + 1, -1.0));
        return dfs(prob, 0, target, memo);
    }

private:
    double dfs(const vector<double>& prob, int i, int heads, vector<vector<double>>& memo) {
        int n = prob.size();
        if (heads < 0 || heads > n - i) {
            return 0.0;
        }
        if (i == n) {
            return 1.0;
        }
        if (memo[i][heads] != -1.0) {
            return memo[i][heads];
        }

        double res = prob[i] * dfs(prob, i + 1, heads - 1, memo)
            + (1.0 - prob[i]) * dfs(prob, i + 1, heads, memo);
        return memo[i][heads] = res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} prob
     * @param {number} target
     * @return {number}
     */
    probabilityOfHeads(prob, target) {
        const n = prob.length;
        const memo = Array.from({ length: n }, () =>
            new Float64Array(target + 1).fill(-1.0),
        );

        const dfs = (i, heads) => {
            if (heads < 0 || heads > n - i) return 0.0;
            if (i === n) return 1.0;
            if (memo[i][heads] !== -1.0) return memo[i][heads];

            const res =
                prob[i] * dfs(i + 1, heads - 1) +
                (1.0 - prob[i]) * dfs(i + 1, heads);
            memo[i][heads] = res;
            return res;
        };

        return dfs(0, target);
    }
}
```

```csharp
public class Solution {
    public double ProbabilityOfHeads(double[] prob, int target) {
        int n = prob.Length;
        double[,] memo = new double[n, target + 1];
        for (int i = 0; i < n; i++) {
            for (int j = 0; j <= target; j++) {
                memo[i, j] = -1.0;
            }
        }
        return Dfs(prob, 0, target, memo);
    }

    private double Dfs(double[] prob, int i, int heads, double[,] memo) {
        int n = prob.Length;
        if (heads < 0 || heads > n - i) {
            return 0.0;
        }
        if (i == n) {
            return 1.0;
        }
        if (memo[i, heads] != -1.0) {
            return memo[i, heads];
        }

        double res = prob[i] * Dfs(prob, i + 1, heads - 1, memo)
            + (1.0 - prob[i]) * Dfs(prob, i + 1, heads, memo);
        memo[i, heads] = res;
        return res;
    }
}
```

```go
func probabilityOfHeads(prob []float64, target int) float64 {
    n := len(prob)
    memo := make([][]float64, n)
    for i := 0; i < n; i++ {
        memo[i] = make([]float64, target+1)
        for j := 0; j <= target; j++ {
            memo[i][j] = -1.0
        }
    }

    var dfs func(i, heads int) float64
    dfs = func(i, heads int) float64 {
        if heads < 0 || heads > n-i {
            return 0.0
        }
        if i == n {
            return 1.0
        }
        if memo[i][heads] != -1.0 {
            return memo[i][heads]
        }

        res := prob[i]*dfs(i+1, heads-1) + (1.0-prob[i])*dfs(i+1, heads)
        memo[i][heads] = res
        return res
    }

    return dfs(0, target)
}
```

```kotlin
class Solution {
    fun probabilityOfHeads(prob: DoubleArray, target: Int): Double {
        val n = prob.size
        val memo = Array(n) { DoubleArray(target + 1) { -1.0 } }

        fun dfs(i: Int, heads: Int): Double {
            if (heads < 0 || heads > n - i) return 0.0
            if (i == n) return 1.0
            if (memo[i][heads] != -1.0) return memo[i][heads]

            val res = prob[i] * dfs(i + 1, heads - 1) +
                (1.0 - prob[i]) * dfs(i + 1, heads)
            memo[i][heads] = res
            return res
        }

        return dfs(0, target)
    }
}
```

```swift
class Solution {
    func probabilityOfHeads(_ prob: [Double], _ target: Int) -> Double {
        let n = prob.count
        var memo = Array(repeating: Array(repeating: -1.0, count: target + 1), count: n)

        func dfs(_ i: Int, _ heads: Int) -> Double {
            if heads < 0 || heads > n - i { return 0.0 }
            if i == n { return 1.0 }
            if memo[i][heads] != -1.0 { return memo[i][heads] }

            let res = prob[i] * dfs(i + 1, heads - 1) +
                (1.0 - prob[i]) * dfs(i + 1, heads)
            memo[i][heads] = res
            return res
        }

        return dfs(0, target)
    }
}
```

```rust
impl Solution {
    pub fn probability_of_heads(prob: Vec<f64>, target: i32) -> f64 {
        let n = prob.len();
        let t = target as usize;
        let mut memo = vec![vec![-1.0; t + 1]; n];
        Self::dfs(&prob, 0, t, &mut memo)
    }

    fn dfs(prob: &[f64], i: usize, heads: usize, memo: &mut Vec<Vec<f64>>) -> f64 {
        let n = prob.len();
        if heads > n - i {
            return 0.0;
        }
        if i == n {
            return 1.0;
        }
        if memo[i][heads] != -1.0 {
            return memo[i][heads];
        }

        let mut res = (1.0 - prob[i]) * Self::dfs(prob, i + 1, heads, memo);
        if heads > 0 {
            res += prob[i] * Self::dfs(prob, i + 1, heads - 1, memo);
        }
        memo[i][heads] = res;
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} prob
     * @param {number} target
     * @return {number}
     */
    probabilityOfHeads(prob: number[], target: number): number {
        const n = prob.length;
        const memo: Float64Array[] = Array.from({ length: n }, () =>
            new Float64Array(target + 1).fill(-1.0),
        );

        const dfs = (i: number, heads: number): number => {
            if (heads < 0 || heads > n - i) return 0.0;
            if (i === n) return 1.0;
            if (memo[i][heads] !== -1.0) return memo[i][heads];

            const res =
                prob[i] * dfs(i + 1, heads - 1) +
                (1.0 - prob[i]) * dfs(i + 1, heads);
            memo[i][heads] = res;
            return res;
        };

        return dfs(0, target);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot t)$
- Space complexity: $O(n \cdot t)$

> Where $n$ is the length of `prob` and $t$ is `target`.

---

## 2. Dynamic Programming (Bottom-Up)

### Intuition

We can eliminate recursion overhead by filling a 2D table iteratively. Let `dp[i][h]` be the probability of getting exactly `h` heads after tossing the first `i` coins. With `0` coins tossed, getting `0` heads is certain (`dp[0][0] = 1.0`), and any positive head count has probability `0.0`. When coin `i` (with heads probability `p = prob[i - 1]`) is tossed, we reach `h` heads either by having `h` heads already and tossing tails, or by having `h - 1` heads and tossing heads.

### Algorithm

1. Allocate a 2D table `dp` of size `(n + 1) x (target + 1)` initialized to `0.0`, and set `dp[0][0] = 1.0`.
2. For each coin `i` from `1` to `n`:
   - Let `p = prob[i - 1]`.
   - Set `dp[i][0] = dp[i - 1][0] * (1.0 - p)`.
   - For `h` from `1` to `min(i, target)`:
     - Set `dp[i][h] = dp[i - 1][h] * (1.0 - p) + dp[i - 1][h - 1] * p`.
3. Return `dp[n][target]`.

::tabs-start

```python
class Solution:
    def probabilityOfHeads(self, prob: List[float], target: int) -> float:
        n = len(prob)
        dp = [[0.0] * (target + 1) for _ in range(n + 1)]
        dp[0][0] = 1.0

        for i in range(1, n + 1):
            p = prob[i - 1]
            dp[i][0] = dp[i - 1][0] * (1.0 - p)
            for h in range(1, min(i, target) + 1):
                dp[i][h] = dp[i - 1][h] * (1.0 - p) + dp[i - 1][h - 1] * p

        return dp[n][target]
```

```java
class Solution {
    public double probabilityOfHeads(double[] prob, int target) {
        int n = prob.length;
        double[][] dp = new double[n + 1][target + 1];
        dp[0][0] = 1.0;

        for (int i = 1; i <= n; i++) {
            double p = prob[i - 1];
            dp[i][0] = dp[i - 1][0] * (1.0 - p);
            int limit = Math.min(i, target);
            for (int h = 1; h <= limit; h++) {
                dp[i][h] = dp[i - 1][h] * (1.0 - p) + dp[i - 1][h - 1] * p;
            }
        }

        return dp[n][target];
    }
}
```

```cpp
class Solution {
public:
    double probabilityOfHeads(vector<double>& prob, int target) {
        int n = prob.size();
        vector<vector<double>> dp(n + 1, vector<double>(target + 1, 0.0));
        dp[0][0] = 1.0;

        for (int i = 1; i <= n; i++) {
            double p = prob[i - 1];
            dp[i][0] = dp[i - 1][0] * (1.0 - p);
            int limit = min(i, target);
            for (int h = 1; h <= limit; h++) {
                dp[i][h] = dp[i - 1][h] * (1.0 - p) + dp[i - 1][h - 1] * p;
            }
        }

        return dp[n][target];
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} prob
     * @param {number} target
     * @return {number}
     */
    probabilityOfHeads(prob, target) {
        const n = prob.length;
        const dp = Array.from({ length: n + 1 }, () =>
            new Float64Array(target + 1),
        );
        dp[0][0] = 1.0;

        for (let i = 1; i <= n; i++) {
            const p = prob[i - 1];
            dp[i][0] = dp[i - 1][0] * (1.0 - p);
            const limit = Math.min(i, target);
            for (let h = 1; h <= limit; h++) {
                dp[i][h] = dp[i - 1][h] * (1.0 - p) + dp[i - 1][h - 1] * p;
            }
        }

        return dp[n][target];
    }
}
```

```csharp
public class Solution {
    public double ProbabilityOfHeads(double[] prob, int target) {
        int n = prob.Length;
        double[][] dp = new double[n + 1][];
        for (int i = 0; i <= n; i++) {
            dp[i] = new double[target + 1];
        }
        dp[0][0] = 1.0;

        for (int i = 1; i <= n; i++) {
            double p = prob[i - 1];
            dp[i][0] = dp[i - 1][0] * (1.0 - p);
            int limit = Math.Min(i, target);
            for (int h = 1; h <= limit; h++) {
                dp[i][h] = dp[i - 1][h] * (1.0 - p) + dp[i - 1][h - 1] * p;
            }
        }

        return dp[n][target];
    }
}
```

```go
func probabilityOfHeads(prob []float64, target int) float64 {
    n := len(prob)
    dp := make([][]float64, n+1)
    for i := 0; i <= n; i++ {
        dp[i] = make([]float64, target+1)
    }
    dp[0][0] = 1.0

    for i := 1; i <= n; i++ {
        p := prob[i-1]
        dp[i][0] = dp[i-1][0] * (1.0 - p)
        limit := i
        if target < limit {
            limit = target
        }
        for h := 1; h <= limit; h++ {
            dp[i][h] = dp[i-1][h]*(1.0-p) + dp[i-1][h-1]*p
        }
    }

    return dp[n][target]
}
```

```kotlin
class Solution {
    fun probabilityOfHeads(prob: DoubleArray, target: Int): Double {
        val n = prob.size
        val dp = Array(n + 1) { DoubleArray(target + 1) }
        dp[0][0] = 1.0

        for (i in 1..n) {
            val p = prob[i - 1]
            dp[i][0] = dp[i - 1][0] * (1.0 - p)
            val limit = minOf(i, target)
            for (h in 1..limit) {
                dp[i][h] = dp[i - 1][h] * (1.0 - p) + dp[i - 1][h - 1] * p
            }
        }

        return dp[n][target]
    }
}
```

```swift
class Solution {
    func probabilityOfHeads(_ prob: [Double], _ target: Int) -> Double {
        let n = prob.count
        var dp = Array(repeating: Array(repeating: 0.0, count: target + 1), count: n + 1)
        dp[0][0] = 1.0

        for i in 1...n {
            let p = prob[i - 1]
            dp[i][0] = dp[i - 1][0] * (1.0 - p)
            let limit = min(i, target)
            if limit >= 1 {
                for h in 1...limit {
                    dp[i][h] = dp[i - 1][h] * (1.0 - p) + dp[i - 1][h - 1] * p
                }
            }
        }

        return dp[n][target]
    }
}
```

```rust
impl Solution {
    pub fn probability_of_heads(prob: Vec<f64>, target: i32) -> f64 {
        let n = prob.len();
        let t = target as usize;
        let mut dp = vec![vec![0.0; t + 1]; n + 1];
        dp[0][0] = 1.0;

        for i in 1..=n {
            let p = prob[i - 1];
            dp[i][0] = dp[i - 1][0] * (1.0 - p);
            let limit = i.min(t);
            for h in 1..=limit {
                dp[i][h] = dp[i - 1][h] * (1.0 - p) + dp[i - 1][h - 1] * p;
            }
        }

        dp[n][t]
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} prob
     * @param {number} target
     * @return {number}
     */
    probabilityOfHeads(prob: number[], target: number): number {
        const n = prob.length;
        const dp: Float64Array[] = Array.from({ length: n + 1 }, () =>
            new Float64Array(target + 1),
        );
        dp[0][0] = 1.0;

        for (let i = 1; i <= n; i++) {
            const p = prob[i - 1];
            dp[i][0] = dp[i - 1][0] * (1.0 - p);
            const limit = Math.min(i, target);
            for (let h = 1; h <= limit; h++) {
                dp[i][h] = dp[i - 1][h] * (1.0 - p) + dp[i - 1][h - 1] * p;
            }
        }

        return dp[n][target];
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot t)$
- Space complexity: $O(n \cdot t)$

> Where $n$ is the length of `prob` and $t$ is `target`.

---

## 3. Dynamic Programming (Space Optimized)

### Intuition

Notice that row `i` in the 2D table depends only on row `i - 1`, specifically at columns `h` and `h - 1`. We can keep a single 1D array `dp` of length `target + 1` and update `h` in reverse order from `target` down to `1` for each coin. Iterating backward guarantees that when we compute `dp[h]`, `dp[h - 1]` still holds its value from the previous coin rather than the current one.

### Algorithm

1. Allocate a 1D array `dp` of size `target + 1` initialized to `0.0`, and set `dp[0] = 1.0`.
2. For each probability `p` in `prob`:
   - For `h` from `target` down to `1`:
     - Update `dp[h] = dp[h] * (1.0 - p) + dp[h - 1] * p`.
   - Update `dp[0] *= (1.0 - p)`.
3. Return `dp[target]`.

::tabs-start

```python
class Solution:
    def probabilityOfHeads(self, prob: List[float], target: int) -> float:
        dp = [1.0] + [0.0] * target

        for p in prob:
            for h in range(target, 0, -1):
                dp[h] = dp[h] * (1.0 - p) + dp[h - 1] * p
            dp[0] *= 1.0 - p

        return dp[target]
```

```java
class Solution {
    public double probabilityOfHeads(double[] prob, int target) {
        double[] dp = new double[target + 1];
        dp[0] = 1.0;

        for (double p : prob) {
            for (int h = target; h > 0; h--) {
                dp[h] = dp[h] * (1.0 - p) + dp[h - 1] * p;
            }
            dp[0] *= 1.0 - p;
        }

        return dp[target];
    }
}
```

```cpp
class Solution {
public:
    double probabilityOfHeads(vector<double>& prob, int target) {
        vector<double> dp(target + 1, 0.0);
        dp[0] = 1.0;

        for (double p : prob) {
            for (int h = target; h > 0; h--) {
                dp[h] = dp[h] * (1.0 - p) + dp[h - 1] * p;
            }
            dp[0] *= 1.0 - p;
        }

        return dp[target];
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} prob
     * @param {number} target
     * @return {number}
     */
    probabilityOfHeads(prob, target) {
        const dp = new Float64Array(target + 1);
        dp[0] = 1.0;

        for (const p of prob) {
            for (let h = target; h > 0; h--) {
                dp[h] = dp[h] * (1.0 - p) + dp[h - 1] * p;
            }
            dp[0] *= 1.0 - p;
        }

        return dp[target];
    }
}
```

```csharp
public class Solution {
    public double ProbabilityOfHeads(double[] prob, int target) {
        double[] dp = new double[target + 1];
        dp[0] = 1.0;

        foreach (double p in prob) {
            for (int h = target; h > 0; h--) {
                dp[h] = dp[h] * (1.0 - p) + dp[h - 1] * p;
            }
            dp[0] *= 1.0 - p;
        }

        return dp[target];
    }
}
```

```go
func probabilityOfHeads(prob []float64, target int) float64 {
    dp := make([]float64, target+1)
    dp[0] = 1.0

    for _, p := range prob {
        for h := target; h > 0; h-- {
            dp[h] = dp[h]*(1.0-p) + dp[h-1]*p
        }
        dp[0] *= 1.0 - p
    }

    return dp[target]
}
```

```kotlin
class Solution {
    fun probabilityOfHeads(prob: DoubleArray, target: Int): Double {
        val dp = DoubleArray(target + 1)
        dp[0] = 1.0

        for (p in prob) {
            for (h in target downTo 1) {
                dp[h] = dp[h] * (1.0 - p) + dp[h - 1] * p
            }
            dp[0] *= 1.0 - p
        }

        return dp[target]
    }
}
```

```swift
class Solution {
    func probabilityOfHeads(_ prob: [Double], _ target: Int) -> Double {
        var dp = Array(repeating: 0.0, count: target + 1)
        dp[0] = 1.0

        for p in prob {
            for h in stride(from: target, through: 1, by: -1) {
                dp[h] = dp[h] * (1.0 - p) + dp[h - 1] * p
            }
            dp[0] *= 1.0 - p
        }

        return dp[target]
    }
}
```

```rust
impl Solution {
    pub fn probability_of_heads(prob: Vec<f64>, target: i32) -> f64 {
        let t = target as usize;
        let mut dp = vec![0.0; t + 1];
        dp[0] = 1.0;

        for p in prob {
            for h in (1..=t).rev() {
                dp[h] = dp[h] * (1.0 - p) + dp[h - 1] * p;
            }
            dp[0] *= 1.0 - p;
        }

        dp[t]
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} prob
     * @param {number} target
     * @return {number}
     */
    probabilityOfHeads(prob: number[], target: number): number {
        const dp = new Float64Array(target + 1);
        dp[0] = 1.0;

        for (const p of prob) {
            for (let h = target; h > 0; h--) {
                dp[h] = dp[h] * (1.0 - p) + dp[h - 1] * p;
            }
            dp[0] *= 1.0 - p;
        }

        return dp[target];
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot t)$
- Space complexity: $O(t)$

> Where $n$ is the length of `prob` and $t$ is `target`.

---

## Common Pitfalls

### Iterating Forward in the 1D Space-Optimized DP

Updating `h` from `1` to `target` overwrites `dp[h - 1]` with the new coin's result before `dp[h]` reads it, effectively allowing the same coin to contribute multiple heads. Always iterate `h` downward from `target` to `1`, and update `dp[0]` afterward.

### Using `0.0` as the Unvisited Sentinel in Top-Down Memoization

A valid probability can legitimately be `0.0` (for example, when `prob[i] == 0.0` or `prob[i] == 1.0`). Initializing the memo table with `0.0` causes those states to be recomputed repeatedly and can lead to TLE; use `-1.0` instead so computed `0.0` values are properly cached.

### Hitting the Recursion Limit in Python

Because `prob.length` can be as large as `1000`, top-down recursion reaches depth `1001`, exceeding Python's default recursion limit of `1000`. Either increase the recursion limit or prefer the bottom-up iterative solutions.
