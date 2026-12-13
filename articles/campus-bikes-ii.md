## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Bitmask Dynamic Programming** - Representing a subset of chosen items as an integer bitmask of length $m$
- **Bitwise Operations** - Checking, setting, and counting set bits (`mask & (1 << j)`, `mask | (1 << j)`, popcount)
- **Manhattan Distance** - Computing grid distance as $|x_1 - x_2| + |y_1 - y_2|$

---

## 1. Dynamic Programming (Top-Down)

### Intuition

Because `bikes.length <= 10`, we can represent the set of already assigned bikes using a single integer bitmask of length `m`, where bit `j` is `1` if bike `j` has been taken. If we assign bikes to workers one by one in order `0, 1, ..., n - 1`, the minimum remaining distance depends only on `mask` (the current worker index `i` is uniquely determined by the number of set bits in `mask`). Trying every available bike `j` for worker `i` and memoizing by `mask` reduces the factorial search space of $m!$ permutations down to at most $2^m$ distinct subproblems.

### Algorithm

1. Allocate a `memo` array of size `1 << m` initialized to `-1`.
2. Define `dfs(worker, mask)` returning the minimum total distance to assign workers `worker..n - 1` given the used bikes in `mask`:
   - If `worker == n`, all workers have bikes, so return `0`.
   - If `memo[mask] != -1`, return `memo[mask]`.
   - Initialize `best` to a large sentinel value (`INF`).
   - For each bike `j` from `0` to `m - 1`:
     - If bit `j` is unset in `mask`, compute the Manhattan distance between `workers[worker]` and `bikes[j]` plus `dfs(worker + 1, mask | (1 << j))`, and minimize `best`.
   - Store and return `memo[mask] = best`.
3. Return `dfs(0, 0)`.

::tabs-start

```python
class Solution:
    def assignBikes(self, workers: List[List[int]], bikes: List[List[int]]) -> int:
        n, m = len(workers), len(bikes)
        memo = [-1] * (1 << m)

        def dfs(worker: int, mask: int) -> int:
            if worker == n:
                return 0
            if memo[mask] != -1:
                return memo[mask]

            best = float("inf")
            wx, wy = workers[worker]
            for j in range(m):
                if not (mask & (1 << j)):
                    cost = abs(wx - bikes[j][0]) + abs(wy - bikes[j][1])
                    best = min(best, cost + dfs(worker + 1, mask | (1 << j)))

            memo[mask] = best
            return best

        return dfs(0, 0)
```

```java
class Solution {
    public int assignBikes(int[][] workers, int[][] bikes) {
        int m = bikes.length;
        int[] memo = new int[1 << m];
        Arrays.fill(memo, -1);
        return dfs(workers, bikes, 0, 0, memo);
    }

    private int dfs(int[][] workers, int[][] bikes, int worker, int mask, int[] memo) {
        if (worker == workers.length) {
            return 0;
        }
        if (memo[mask] != -1) {
            return memo[mask];
        }

        int best = Integer.MAX_VALUE;
        for (int j = 0; j < bikes.length; j++) {
            if ((mask & (1 << j)) == 0) {
                int cost = Math.abs(workers[worker][0] - bikes[j][0])
                    + Math.abs(workers[worker][1] - bikes[j][1]);
                best = Math.min(best, cost + dfs(workers, bikes, worker + 1, mask | (1 << j), memo));
            }
        }

        memo[mask] = best;
        return best;
    }
}
```

```cpp
class Solution {
public:
    int assignBikes(vector<vector<int>>& workers, vector<vector<int>>& bikes) {
        int m = bikes.size();
        vector<int> memo(1 << m, -1);
        return dfs(workers, bikes, 0, 0, memo);
    }

private:
    int dfs(const vector<vector<int>>& workers, const vector<vector<int>>& bikes,
            int worker, int mask, vector<int>& memo) {
        if (worker == (int)workers.size()) {
            return 0;
        }
        if (memo[mask] != -1) {
            return memo[mask];
        }

        int best = INT_MAX;
        for (int j = 0; j < (int)bikes.size(); j++) {
            if ((mask & (1 << j)) == 0) {
                int cost = abs(workers[worker][0] - bikes[j][0])
                    + abs(workers[worker][1] - bikes[j][1]);
                best = min(best, cost + dfs(workers, bikes, worker + 1, mask | (1 << j), memo));
            }
        }

        return memo[mask] = best;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} workers
     * @param {number[][]} bikes
     * @return {number}
     */
    assignBikes(workers, bikes) {
        const n = workers.length;
        const m = bikes.length;
        const memo = new Int32Array(1 << m).fill(-1);

        const dfs = (worker, mask) => {
            if (worker === n) return 0;
            if (memo[mask] !== -1) return memo[mask];

            let best = Infinity;
            for (let j = 0; j < m; j++) {
                if ((mask & (1 << j)) === 0) {
                    const cost =
                        Math.abs(workers[worker][0] - bikes[j][0]) +
                        Math.abs(workers[worker][1] - bikes[j][1]);
                    best = Math.min(best, cost + dfs(worker + 1, mask | (1 << j)));
                }
            }

            memo[mask] = best;
            return best;
        };

        return dfs(0, 0);
    }
}
```

```csharp
public class Solution {
    public int AssignBikes(int[][] workers, int[][] bikes) {
        int m = bikes.Length;
        int[] memo = new int[1 << m];
        for (int i = 0; i < memo.Length; i++) {
            memo[i] = -1;
        }
        return Dfs(workers, bikes, 0, 0, memo);
    }

    private int Dfs(int[][] workers, int[][] bikes, int worker, int mask, int[] memo) {
        if (worker == workers.Length) {
            return 0;
        }
        if (memo[mask] != -1) {
            return memo[mask];
        }

        int best = int.MaxValue;
        for (int j = 0; j < bikes.Length; j++) {
            if ((mask & (1 << j)) == 0) {
                int cost = Math.Abs(workers[worker][0] - bikes[j][0])
                    + Math.Abs(workers[worker][1] - bikes[j][1]);
                best = Math.Min(best, cost + Dfs(workers, bikes, worker + 1, mask | (1 << j), memo));
            }
        }

        memo[mask] = best;
        return best;
    }
}
```

```go
func assignBikes(workers [][]int, bikes [][]int) int {
    n, m := len(workers), len(bikes)
    memo := make([]int, 1<<m)
    for i := range memo {
        memo[i] = -1
    }

    abs := func(x int) int {
        if x < 0 {
            return -x
        }
        return x
    }

    var dfs func(worker, mask int) int
    dfs = func(worker, mask int) int {
        if worker == n {
            return 0
        }
        if memo[mask] != -1 {
            return memo[mask]
        }

        best := 1_000_000_000
        for j := 0; j < m; j++ {
            if mask&(1<<j) == 0 {
                cost := abs(workers[worker][0]-bikes[j][0]) + abs(workers[worker][1]-bikes[j][1])
                cand := cost + dfs(worker+1, mask|(1<<j))
                if cand < best {
                    best = cand
                }
            }
        }

        memo[mask] = best
        return best
    }

    return dfs(0, 0)
}
```

```kotlin
class Solution {
    fun assignBikes(workers: Array<IntArray>, bikes: Array<IntArray>): Int {
        val n = workers.size
        val m = bikes.size
        val memo = IntArray(1 shl m) { -1 }

        fun dfs(worker: Int, mask: Int): Int {
            if (worker == n) return 0
            if (memo[mask] != -1) return memo[mask]

            var best = Int.MAX_VALUE
            for (j in 0 until m) {
                if ((mask and (1 shl j)) == 0) {
                    val cost = abs(workers[worker][0] - bikes[j][0]) +
                        abs(workers[worker][1] - bikes[j][1])
                    best = minOf(best, cost + dfs(worker + 1, mask or (1 shl j)))
                }
            }

            memo[mask] = best
            return best
        }

        return dfs(0, 0)
    }
}
```

```swift
class Solution {
    func assignBikes(_ workers: [[Int]], _ bikes: [[Int]]) -> Int {
        let n = workers.count
        let m = bikes.count
        var memo = Array(repeating: -1, count: 1 << m)

        func dfs(_ worker: Int, _ mask: Int) -> Int {
            if worker == n { return 0 }
            if memo[mask] != -1 { return memo[mask] }

            var best = Int.max
            for j in 0..<m where (mask & (1 << j)) == 0 {
                let cost = abs(workers[worker][0] - bikes[j][0]) +
                    abs(workers[worker][1] - bikes[j][1])
                best = min(best, cost + dfs(worker + 1, mask | (1 << j)))
            }

            memo[mask] = best
            return best
        }

        return dfs(0, 0)
    }
}
```

```rust
impl Solution {
    pub fn assign_bikes(workers: Vec<Vec<i32>>, bikes: Vec<Vec<i32>>) -> i32 {
        let m = bikes.len();
        let mut memo = vec![-1; 1 << m];
        Self::dfs(&workers, &bikes, 0, 0, &mut memo)
    }

    fn dfs(
        workers: &[Vec<i32>],
        bikes: &[Vec<i32>],
        worker: usize,
        mask: usize,
        memo: &mut [i32],
    ) -> i32 {
        if worker == workers.len() {
            return 0;
        }
        if memo[mask] != -1 {
            return memo[mask];
        }

        let mut best = i32::MAX;
        for j in 0..bikes.len() {
            if mask & (1 << j) == 0 {
                let cost = (workers[worker][0] - bikes[j][0]).abs()
                    + (workers[worker][1] - bikes[j][1]).abs();
                best = best.min(cost + Self::dfs(workers, bikes, worker + 1, mask | (1 << j), memo));
            }
        }

        memo[mask] = best;
        best
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} workers
     * @param {number[][]} bikes
     * @return {number}
     */
    assignBikes(workers: number[][], bikes: number[][]): number {
        const n = workers.length;
        const m = bikes.length;
        const memo = new Int32Array(1 << m).fill(-1);

        const dfs = (worker: number, mask: number): number => {
            if (worker === n) return 0;
            if (memo[mask] !== -1) return memo[mask];

            let best = Infinity;
            for (let j = 0; j < m; j++) {
                if ((mask & (1 << j)) === 0) {
                    const cost =
                        Math.abs(workers[worker][0] - bikes[j][0]) +
                        Math.abs(workers[worker][1] - bikes[j][1]);
                    best = Math.min(best, cost + dfs(worker + 1, mask | (1 << j)));
                }
            }

            memo[mask] = best;
            return best;
        };

        return dfs(0, 0);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \cdot 2^m)$
- Space complexity: $O(2^m)$

> Where $m$ is the number of bikes (`bikes.length`).

---

## 2. Dynamic Programming (Bottom-Up)

### Intuition

We can compute the same bitmask DP iteratively in increasing order of `mask`. Since setting an unused bit always produces a strictly larger integer (`mask | (1 << j) > mask`), processing masks from `0` to `(1 << m) - 1` guarantees that `dp[mask]` is finalized before we push transitions out of it. For any `mask`, the count of set bits `i = popcount(mask)` tells us how many workers have already been matched: if `i == n`, `dp[mask]` is a candidate final answer; if `i < n`, we assign worker `i` to each unused bike `j` and relax `dp[mask | (1 << j)]`.

### Algorithm

1. Allocate `dp` of size `1 << m` initialized to `INF` (`1_000_000_000`), and set `dp[0] = 0`. Initialize `ans = INF`.
2. Iterate `mask` from `0` to `(1 << m) - 1`:
   - Compute `i`, the number of set bits in `mask`.
   - If `i == n`, update `ans = min(ans, dp[mask])` and continue.
   - If `i > n`, continue.
   - For each bike `j` from `0` to `m - 1`:
     - If bit `j` is unset in `mask`, let `nextMask = mask | (1 << j)` and `cost = |workers[i][0] - bikes[j][0]| + |workers[i][1] - bikes[j][1]|`.
     - Update `dp[nextMask] = min(dp[nextMask], dp[mask] + cost)`.
3. Return `ans`.

::tabs-start

```python
class Solution:
    def assignBikes(self, workers: List[List[int]], bikes: List[List[int]]) -> int:
        n, m = len(workers), len(bikes)
        INF = 10**9
        dp = [INF] * (1 << m)
        dp[0] = 0
        ans = INF

        for mask in range(1 << m):
            i = mask.bit_count()
            if i == n:
                ans = min(ans, dp[mask])
                continue
            if i > n:
                continue

            wx, wy = workers[i]
            for j in range(m):
                if not (mask & (1 << j)):
                    cost = abs(wx - bikes[j][0]) + abs(wy - bikes[j][1])
                    nxt = mask | (1 << j)
                    dp[nxt] = min(dp[nxt], dp[mask] + cost)

        return ans
```

```java
class Solution {
    public int assignBikes(int[][] workers, int[][] bikes) {
        int n = workers.length;
        int m = bikes.length;
        int INF = 1_000_000_000;
        int[] dp = new int[1 << m];
        Arrays.fill(dp, INF);
        dp[0] = 0;
        int ans = INF;

        for (int mask = 0; mask < (1 << m); mask++) {
            int i = Integer.bitCount(mask);
            if (i == n) {
                ans = Math.min(ans, dp[mask]);
                continue;
            }
            if (i > n) {
                continue;
            }

            for (int j = 0; j < m; j++) {
                if ((mask & (1 << j)) == 0) {
                    int nextMask = mask | (1 << j);
                    int cost = Math.abs(workers[i][0] - bikes[j][0])
                        + Math.abs(workers[i][1] - bikes[j][1]);
                    dp[nextMask] = Math.min(dp[nextMask], dp[mask] + cost);
                }
            }
        }

        return ans;
    }
}
```

```cpp
class Solution {
public:
    int assignBikes(vector<vector<int>>& workers, vector<vector<int>>& bikes) {
        int n = workers.size();
        int m = bikes.size();
        const int INF = 1e9;
        vector<int> dp(1 << m, INF);
        dp[0] = 0;
        int ans = INF;

        for (int mask = 0; mask < (1 << m); mask++) {
            int i = __builtin_popcount(unsigned(mask));
            if (i == n) {
                ans = min(ans, dp[mask]);
                continue;
            }
            if (i > n) {
                continue;
            }

            for (int j = 0; j < m; j++) {
                if ((mask & (1 << j)) == 0) {
                    int nextMask = mask | (1 << j);
                    int cost = abs(workers[i][0] - bikes[j][0])
                        + abs(workers[i][1] - bikes[j][1]);
                    dp[nextMask] = min(dp[nextMask], dp[mask] + cost);
                }
            }
        }

        return ans;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} workers
     * @param {number[][]} bikes
     * @return {number}
     */
    assignBikes(workers, bikes) {
        const n = workers.length;
        const m = bikes.length;
        const INF = 1e9;
        const dp = new Int32Array(1 << m).fill(INF);
        const count = new Int32Array(1 << m);
        dp[0] = 0;
        let ans = INF;

        for (let mask = 0; mask < 1 << m; mask++) {
            if (mask > 0) {
                count[mask] = count[mask >> 1] + (mask & 1);
            }
            const i = count[mask];
            if (i === n) {
                ans = Math.min(ans, dp[mask]);
                continue;
            }
            if (i > n) continue;

            for (let j = 0; j < m; j++) {
                if ((mask & (1 << j)) === 0) {
                    const nextMask = mask | (1 << j);
                    const cost =
                        Math.abs(workers[i][0] - bikes[j][0]) +
                        Math.abs(workers[i][1] - bikes[j][1]);
                    dp[nextMask] = Math.min(dp[nextMask], dp[mask] + cost);
                }
            }
        }

        return ans;
    }
}
```

```csharp
public class Solution {
    public int AssignBikes(int[][] workers, int[][] bikes) {
        int n = workers.Length;
        int m = bikes.Length;
        int INF = 1_000_000_000;
        int[] dp = new int[1 << m];
        for (int i = 0; i < dp.Length; i++) {
            dp[i] = INF;
        }
        int[] count = new int[1 << m];
        dp[0] = 0;
        int ans = INF;

        for (int mask = 0; mask < (1 << m); mask++) {
            if (mask > 0) {
                count[mask] = count[mask >> 1] + (mask & 1);
            }
            int i = count[mask];
            if (i == n) {
                ans = Math.Min(ans, dp[mask]);
                continue;
            }
            if (i > n) {
                continue;
            }

            for (int j = 0; j < m; j++) {
                if ((mask & (1 << j)) == 0) {
                    int nextMask = mask | (1 << j);
                    int cost = Math.Abs(workers[i][0] - bikes[j][0])
                        + Math.Abs(workers[i][1] - bikes[j][1]);
                    dp[nextMask] = Math.Min(dp[nextMask], dp[mask] + cost);
                }
            }
        }

        return ans;
    }
}
```

```go
func assignBikes(workers [][]int, bikes [][]int) int {
    n, m := len(workers), len(bikes)
    const inf = 1_000_000_000
    dp := make([]int, 1<<m)
    for i := range dp {
        dp[i] = inf
    }
    dp[0] = 0
    ans := inf

    abs := func(x int) int {
        if x < 0 {
            return -x
        }
        return x
    }

    for mask := 0; mask < (1 << m); mask++ {
        i := bits.OnesCount(uint(mask))
        if i == n {
            if dp[mask] < ans {
                ans = dp[mask]
            }
            continue
        }
        if i > n {
            continue
        }

        for j := 0; j < m; j++ {
            if mask&(1<<j) == 0 {
                nextMask := mask | (1 << j)
                cost := abs(workers[i][0]-bikes[j][0]) + abs(workers[i][1]-bikes[j][1])
                if dp[mask]+cost < dp[nextMask] {
                    dp[nextMask] = dp[mask] + cost
                }
            }
        }
    }

    return ans
}
```

```kotlin
class Solution {
    fun assignBikes(workers: Array<IntArray>, bikes: Array<IntArray>): Int {
        val n = workers.size
        val m = bikes.size
        val inf = 1_000_000_000
        val dp = IntArray(1 shl m) { inf }
        dp[0] = 0
        var ans = inf

        for (mask in 0 until (1 shl m)) {
            val i = Integer.bitCount(mask)
            if (i == n) {
                ans = minOf(ans, dp[mask])
                continue
            }
            if (i > n) continue

            for (j in 0 until m) {
                if ((mask and (1 shl j)) == 0) {
                    val nextMask = mask or (1 shl j)
                    val cost = abs(workers[i][0] - bikes[j][0]) +
                        abs(workers[i][1] - bikes[j][1])
                    dp[nextMask] = minOf(dp[nextMask], dp[mask] + cost)
                }
            }
        }

        return ans
    }
}
```

```swift
class Solution {
    func assignBikes(_ workers: [[Int]], _ bikes: [[Int]]) -> Int {
        let n = workers.count
        let m = bikes.count
        let inf = 1_000_000_000
        var dp = Array(repeating: inf, count: 1 << m)
        dp[0] = 0
        var ans = inf

        for mask in 0..<(1 << m) {
            let i = mask.nonzeroBitCount
            if i == n {
                ans = min(ans, dp[mask])
                continue
            }
            if i > n { continue }

            for j in 0..<m where (mask & (1 << j)) == 0 {
                let nextMask = mask | (1 << j)
                let cost = abs(workers[i][0] - bikes[j][0]) +
                    abs(workers[i][1] - bikes[j][1])
                dp[nextMask] = min(dp[nextMask], dp[mask] + cost)
            }
        }

        return ans
    }
}
```

```rust
impl Solution {
    pub fn assign_bikes(workers: Vec<Vec<i32>>, bikes: Vec<Vec<i32>>) -> i32 {
        let (n, m) = (workers.len(), bikes.len());
        const INF: i32 = 1_000_000_000;
        let mut dp = vec![INF; 1 << m];
        dp[0] = 0;
        let mut ans = INF;

        for mask in 0usize..(1 << m) {
            let i = mask.count_ones() as usize;
            if i == n {
                ans = ans.min(dp[mask]);
                continue;
            }
            if i > n {
                continue;
            }

            for j in 0..m {
                if mask & (1 << j) == 0 {
                    let next_mask = mask | (1 << j);
                    let cost = (workers[i][0] - bikes[j][0]).abs()
                        + (workers[i][1] - bikes[j][1]).abs();
                    dp[next_mask] = dp[next_mask].min(dp[mask] + cost);
                }
            }
        }

        ans
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} workers
     * @param {number[][]} bikes
     * @return {number}
     */
    assignBikes(workers: number[][], bikes: number[][]): number {
        const n = workers.length;
        const m = bikes.length;
        const INF = 1e9;
        const dp = new Int32Array(1 << m).fill(INF);
        const count = new Int32Array(1 << m);
        dp[0] = 0;
        let ans = INF;

        for (let mask = 0; mask < 1 << m; mask++) {
            if (mask > 0) {
                count[mask] = count[mask >> 1] + (mask & 1);
            }
            const i = count[mask];
            if (i === n) {
                ans = Math.min(ans, dp[mask]);
                continue;
            }
            if (i > n) continue;

            for (let j = 0; j < m; j++) {
                if ((mask & (1 << j)) === 0) {
                    const nextMask = mask | (1 << j);
                    const cost =
                        Math.abs(workers[i][0] - bikes[j][0]) +
                        Math.abs(workers[i][1] - bikes[j][1]);
                    dp[nextMask] = Math.min(dp[nextMask], dp[mask] + cost);
                }
            }
        }

        return ans;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \cdot 2^m)$
- Space complexity: $O(2^m)$

> Where $m$ is the number of bikes (`bikes.length`).

---

## Common Pitfalls

### Greedy Assignment Fails

Assigning each worker to their closest available bike (or repeatedly picking the globally closest worker-bike pair, as in Campus Bikes I) does not guarantee the minimum total Manhattan distance. A locally optimal choice can force another worker onto a much farther bike, so we must explore combinations via DP or shortest-path search.

### Integer Overflow When Adding to `INT_MAX`

In bottom-up DP, initializing `dp` to `INT_MAX` and then computing `dp[mask] + cost` causes signed integer overflow on unreachable or uninitialized states in C++, Java, C#, Kotlin, and Rust. Use a safe sentinel like `1_000_000_000` (far above the maximum possible total distance of `10 * 1998 = 19980`).

### Returning `dp[(1 << m) - 1]` When `workers.length < bikes.length`

Because there can be more bikes than workers, not every bike is used in the final assignment. Returning `dp[(1 << m) - 1]` only works when `n == m`; instead, take the minimum over all masks whose set-bit count equals `n`.
