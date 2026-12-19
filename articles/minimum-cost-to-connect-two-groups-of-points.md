## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Bitmasks** - Representing which points of the second group already have a link using bits of an integer
- **Dynamic Programming (Memoization)** - Caching results for repeated `(row, mask)` states
- **Greedy Choices** - Covering leftover points with their cheapest available link

---

## 1. Recursion

### Intuition

Every point in the first group needs at least one link, so let's give each point of the first group exactly one "main" link and decide which point of the second group it goes to. After all of them have chosen, some points in the second group may still have no link. Those points can be fixed by linking them to whichever point of the first group is cheapest for that column, because extra links on the first group are allowed and never hurt coverage of the other points.

So we process the first group one point at a time, remember which points of the second group are already covered with a bitmask, and when every point of the first group has chosen, add the cheapest link `minCol[j]` for each uncovered column `j`.

### Algorithm

1. Let `m` be the number of points in the first group and `n` the number in the second. For each column `j`, compute `minCol[j]`, the smallest `cost[i][j]` over all rows.
2. Define `dfs(i, mask)` as the minimum cost to finish once points `0..i-1` of the first group have chosen their link and `mask` records the covered second-group points.
3. If `i == m`, return the sum of `minCol[j]` over every `j` not in `mask`.
4. Otherwise, try each column `j`:
    - Candidate cost is `cost[i][j] + dfs(i + 1, mask | (1 << j))`.
5. Return the minimum candidate, and start with `dfs(0, 0)`.

::tabs-start

```python
class Solution:
    def connectTwoGroups(self, cost: List[List[int]]) -> int:
        m, n = len(cost), len(cost[0])
        min_col = [min(cost[i][j] for i in range(m)) for j in range(n)]

        def dfs(i, mask):
            if i == m:
                return sum(min_col[j] for j in range(n) if not mask & (1 << j))

            res = float("inf")
            for j in range(n):
                res = min(res, cost[i][j] + dfs(i + 1, mask | (1 << j)))
            return res

        return dfs(0, 0)
```

```java
public class Solution {
    public int connectTwoGroups(List<List<Integer>> cost) {
        int m = cost.size();
        int n = cost.get(0).size();
        int[] minCol = new int[n];
        Arrays.fill(minCol, Integer.MAX_VALUE);
        for (List<Integer> row : cost) {
            for (int j = 0; j < n; j++) {
                minCol[j] = Math.min(minCol[j], row.get(j));
            }
        }
        return dfs(0, 0, cost, minCol, m, n);
    }

    private int dfs(int i, int mask, List<List<Integer>> cost, int[] minCol, int m, int n) {
        if (i == m) {
            int extra = 0;
            for (int j = 0; j < n; j++) {
                if ((mask & (1 << j)) == 0) {
                    extra += minCol[j];
                }
            }
            return extra;
        }

        int res = Integer.MAX_VALUE;
        for (int j = 0; j < n; j++) {
            res = Math.min(res, cost.get(i).get(j) + dfs(i + 1, mask | (1 << j), cost, minCol, m, n));
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    int connectTwoGroups(vector<vector<int>>& cost) {
        int m = cost.size();
        int n = cost[0].size();
        vector<int> minCol(n, INT_MAX);
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                minCol[j] = min(minCol[j], cost[i][j]);
            }
        }
        return dfs(0, 0, cost, minCol);
    }

private:
    int dfs(int i, int mask, vector<vector<int>>& cost, vector<int>& minCol) {
        int m = cost.size();
        int n = cost[0].size();
        if (i == m) {
            int extra = 0;
            for (int j = 0; j < n; j++) {
                if (!(mask & (1 << j))) {
                    extra += minCol[j];
                }
            }
            return extra;
        }

        int res = INT_MAX;
        for (int j = 0; j < n; j++) {
            res = min(res, cost[i][j] + dfs(i + 1, mask | (1 << j), cost, minCol));
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} cost
     * @return {number}
     */
    connectTwoGroups(cost) {
        const m = cost.length;
        const n = cost[0].length;
        const minCol = new Array(n).fill(Infinity);
        for (let i = 0; i < m; i++) {
            for (let j = 0; j < n; j++) {
                minCol[j] = Math.min(minCol[j], cost[i][j]);
            }
        }

        const dfs = (i, mask) => {
            if (i === m) {
                let extra = 0;
                for (let j = 0; j < n; j++) {
                    if (!(mask & (1 << j))) {
                        extra += minCol[j];
                    }
                }
                return extra;
            }

            let res = Infinity;
            for (let j = 0; j < n; j++) {
                res = Math.min(res, cost[i][j] + dfs(i + 1, mask | (1 << j)));
            }
            return res;
        };

        return dfs(0, 0);
    }
}
```

```csharp
public class Solution {
    public int ConnectTwoGroups(IList<IList<int>> cost) {
        int m = cost.Count;
        int n = cost[0].Count;
        int[] minCol = new int[n];
        Array.Fill(minCol, int.MaxValue);
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                minCol[j] = Math.Min(minCol[j], cost[i][j]);
            }
        }
        return Dfs(0, 0, cost, minCol, m, n);
    }

    private int Dfs(int i, int mask, IList<IList<int>> cost, int[] minCol, int m, int n) {
        if (i == m) {
            int extra = 0;
            for (int j = 0; j < n; j++) {
                if ((mask & (1 << j)) == 0) {
                    extra += minCol[j];
                }
            }
            return extra;
        }

        int res = int.MaxValue;
        for (int j = 0; j < n; j++) {
            res = Math.Min(res, cost[i][j] + Dfs(i + 1, mask | (1 << j), cost, minCol, m, n));
        }
        return res;
    }
}
```

```go
func connectTwoGroups(cost [][]int) int {
    m, n := len(cost), len(cost[0])
    minCol := make([]int, n)
    for j := 0; j < n; j++ {
        minCol[j] = cost[0][j]
        for i := 1; i < m; i++ {
            if cost[i][j] < minCol[j] {
                minCol[j] = cost[i][j]
            }
        }
    }

    var dfs func(i, mask int) int
    dfs = func(i, mask int) int {
        if i == m {
            extra := 0
            for j := 0; j < n; j++ {
                if mask&(1<<j) == 0 {
                    extra += minCol[j]
                }
            }
            return extra
        }

        res := math.MaxInt32
        for j := 0; j < n; j++ {
            if v := cost[i][j] + dfs(i+1, mask|(1<<j)); v < res {
                res = v
            }
        }
        return res
    }

    return dfs(0, 0)
}
```

```kotlin
class Solution {
    fun connectTwoGroups(cost: List<List<Int>>): Int {
        val m = cost.size
        val n = cost[0].size
        val minCol = IntArray(n) { j -> cost.minOf { it[j] } }

        fun dfs(i: Int, mask: Int): Int {
            if (i == m) {
                var extra = 0
                for (j in 0 until n) {
                    if (mask and (1 shl j) == 0) {
                        extra += minCol[j]
                    }
                }
                return extra
            }

            var res = Int.MAX_VALUE
            for (j in 0 until n) {
                res = minOf(res, cost[i][j] + dfs(i + 1, mask or (1 shl j)))
            }
            return res
        }

        return dfs(0, 0)
    }
}
```

```swift
class Solution {
    func connectTwoGroups(_ cost: [[Int]]) -> Int {
        let m = cost.count
        let n = cost[0].count
        var minCol = [Int](repeating: Int.max, count: n)
        for i in 0..<m {
            for j in 0..<n {
                minCol[j] = min(minCol[j], cost[i][j])
            }
        }

        func dfs(_ i: Int, _ mask: Int) -> Int {
            if i == m {
                var extra = 0
                for j in 0..<n where mask & (1 << j) == 0 {
                    extra += minCol[j]
                }
                return extra
            }

            var res = Int.max
            for j in 0..<n {
                res = min(res, cost[i][j] + dfs(i + 1, mask | (1 << j)))
            }
            return res
        }

        return dfs(0, 0)
    }
}
```

```rust
impl Solution {
    pub fn connect_two_groups(cost: Vec<Vec<i32>>) -> i32 {
        let n = cost[0].len();
        let min_col: Vec<i32> = (0..n)
            .map(|j| cost.iter().map(|row| row[j]).min().unwrap())
            .collect();
        Self::dfs(0, 0, &cost, &min_col)
    }

    fn dfs(i: usize, mask: usize, cost: &Vec<Vec<i32>>, min_col: &Vec<i32>) -> i32 {
        let n = min_col.len();
        if i == cost.len() {
            let mut extra = 0;
            for j in 0..n {
                if mask & (1 << j) == 0 {
                    extra += min_col[j];
                }
            }
            return extra;
        }

        let mut res = i32::MAX;
        for j in 0..n {
            res = res.min(cost[i][j] + Self::dfs(i + 1, mask | (1 << j), cost, min_col));
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} cost
     * @return {number}
     */
    connectTwoGroups(cost: number[][]): number {
        const m = cost.length;
        const n = cost[0].length;
        const minCol: number[] = new Array(n).fill(Infinity);
        for (let i = 0; i < m; i++) {
            for (let j = 0; j < n; j++) {
                minCol[j] = Math.min(minCol[j], cost[i][j]);
            }
        }

        const dfs = (i: number, mask: number): number => {
            if (i === m) {
                let extra = 0;
                for (let j = 0; j < n; j++) {
                    if (!(mask & (1 << j))) {
                        extra += minCol[j];
                    }
                }
                return extra;
            }

            let res = Infinity;
            for (let j = 0; j < n; j++) {
                res = Math.min(res, cost[i][j] + dfs(i + 1, mask | (1 << j)));
            }
            return res;
        };

        return dfs(0, 0);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^m \cdot n)$
- Space complexity: $O(m)$

> Where $m$ is the number of points in the first group and $n$ is the number of points in the second group.

---

## 2. Dynamic Programming (Top-Down)

### Intuition

The recursion repeats work: after the first `i` points have chosen their links, the only thing the future cares about is which columns are covered, not how we got there. There are `m` rows and `2^n` possible masks, so we cache the answer for each `(i, mask)` pair. Each state tries `n` columns, so the total work drops from exponential in `m` to $O(m \cdot 2^n \cdot n)$.

### Algorithm

1. Compute `minCol` as before and create `memo[i][mask]` filled with `-1` (not computed).
2. In `dfs(i, mask)`, if `memo[i][mask]` is set, return it.
3. Base case `i == m`: return the sum of `minCol[j]` for every column `j` not in `mask`.
4. Otherwise take the minimum over `j` of `cost[i][j] + dfs(i + 1, mask | (1 << j))`, store it in `memo[i][mask]`, and return it.
5. Return `dfs(0, 0)`.

::tabs-start

```python
class Solution:
    def connectTwoGroups(self, cost: List[List[int]]) -> int:
        m, n = len(cost), len(cost[0])
        min_col = [min(cost[i][j] for i in range(m)) for j in range(n)]
        memo = [[-1] * (1 << n) for _ in range(m)]

        def dfs(i, mask):
            if i == m:
                return sum(min_col[j] for j in range(n) if not mask & (1 << j))
            if memo[i][mask] != -1:
                return memo[i][mask]

            res = float("inf")
            for j in range(n):
                res = min(res, cost[i][j] + dfs(i + 1, mask | (1 << j)))

            memo[i][mask] = res
            return res

        return dfs(0, 0)
```

```java
public class Solution {
    public int connectTwoGroups(List<List<Integer>> cost) {
        int m = cost.size();
        int n = cost.get(0).size();
        int[] minCol = new int[n];
        Arrays.fill(minCol, Integer.MAX_VALUE);
        for (List<Integer> row : cost) {
            for (int j = 0; j < n; j++) {
                minCol[j] = Math.min(minCol[j], row.get(j));
            }
        }
        int[][] memo = new int[m][1 << n];
        for (int[] row : memo) {
            Arrays.fill(row, -1);
        }
        return dfs(0, 0, cost, minCol, memo, m, n);
    }

    private int dfs(int i, int mask, List<List<Integer>> cost, int[] minCol, int[][] memo, int m, int n) {
        if (i == m) {
            int extra = 0;
            for (int j = 0; j < n; j++) {
                if ((mask & (1 << j)) == 0) {
                    extra += minCol[j];
                }
            }
            return extra;
        }
        if (memo[i][mask] != -1) {
            return memo[i][mask];
        }

        int res = Integer.MAX_VALUE;
        for (int j = 0; j < n; j++) {
            res = Math.min(res, cost.get(i).get(j) + dfs(i + 1, mask | (1 << j), cost, minCol, memo, m, n));
        }

        memo[i][mask] = res;
        return res;
    }
}
```

```cpp
class Solution {
public:
    int connectTwoGroups(vector<vector<int>>& cost) {
        int m = cost.size();
        int n = cost[0].size();
        vector<int> minCol(n, INT_MAX);
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                minCol[j] = min(minCol[j], cost[i][j]);
            }
        }
        vector<vector<int>> memo(m, vector<int>(1 << n, -1));
        return dfs(0, 0, cost, minCol, memo);
    }

private:
    int dfs(int i, int mask, vector<vector<int>>& cost, vector<int>& minCol, vector<vector<int>>& memo) {
        int m = cost.size();
        int n = cost[0].size();
        if (i == m) {
            int extra = 0;
            for (int j = 0; j < n; j++) {
                if (!(mask & (1 << j))) {
                    extra += minCol[j];
                }
            }
            return extra;
        }
        if (memo[i][mask] != -1) {
            return memo[i][mask];
        }

        int res = INT_MAX;
        for (int j = 0; j < n; j++) {
            res = min(res, cost[i][j] + dfs(i + 1, mask | (1 << j), cost, minCol, memo));
        }

        memo[i][mask] = res;
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} cost
     * @return {number}
     */
    connectTwoGroups(cost) {
        const m = cost.length;
        const n = cost[0].length;
        const minCol = new Array(n).fill(Infinity);
        for (let i = 0; i < m; i++) {
            for (let j = 0; j < n; j++) {
                minCol[j] = Math.min(minCol[j], cost[i][j]);
            }
        }
        const memo = Array.from({ length: m }, () => new Array(1 << n).fill(-1));

        const dfs = (i, mask) => {
            if (i === m) {
                let extra = 0;
                for (let j = 0; j < n; j++) {
                    if (!(mask & (1 << j))) {
                        extra += minCol[j];
                    }
                }
                return extra;
            }
            if (memo[i][mask] !== -1) {
                return memo[i][mask];
            }

            let res = Infinity;
            for (let j = 0; j < n; j++) {
                res = Math.min(res, cost[i][j] + dfs(i + 1, mask | (1 << j)));
            }

            memo[i][mask] = res;
            return res;
        };

        return dfs(0, 0);
    }
}
```

```csharp
public class Solution {
    public int ConnectTwoGroups(IList<IList<int>> cost) {
        int m = cost.Count;
        int n = cost[0].Count;
        int[] minCol = new int[n];
        Array.Fill(minCol, int.MaxValue);
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                minCol[j] = Math.Min(minCol[j], cost[i][j]);
            }
        }
        int[][] memo = new int[m][];
        for (int i = 0; i < m; i++) {
            memo[i] = new int[1 << n];
            Array.Fill(memo[i], -1);
        }
        return Dfs(0, 0, cost, minCol, memo, m, n);
    }

    private int Dfs(int i, int mask, IList<IList<int>> cost, int[] minCol, int[][] memo, int m, int n) {
        if (i == m) {
            int extra = 0;
            for (int j = 0; j < n; j++) {
                if ((mask & (1 << j)) == 0) {
                    extra += minCol[j];
                }
            }
            return extra;
        }
        if (memo[i][mask] != -1) {
            return memo[i][mask];
        }

        int res = int.MaxValue;
        for (int j = 0; j < n; j++) {
            res = Math.Min(res, cost[i][j] + Dfs(i + 1, mask | (1 << j), cost, minCol, memo, m, n));
        }

        memo[i][mask] = res;
        return res;
    }
}
```

```go
func connectTwoGroups(cost [][]int) int {
    m, n := len(cost), len(cost[0])
    minCol := make([]int, n)
    for j := 0; j < n; j++ {
        minCol[j] = cost[0][j]
        for i := 1; i < m; i++ {
            if cost[i][j] < minCol[j] {
                minCol[j] = cost[i][j]
            }
        }
    }
    memo := make([][]int, m)
    for i := range memo {
        memo[i] = make([]int, 1<<n)
        for mask := range memo[i] {
            memo[i][mask] = -1
        }
    }

    var dfs func(i, mask int) int
    dfs = func(i, mask int) int {
        if i == m {
            extra := 0
            for j := 0; j < n; j++ {
                if mask&(1<<j) == 0 {
                    extra += minCol[j]
                }
            }
            return extra
        }
        if memo[i][mask] != -1 {
            return memo[i][mask]
        }

        res := math.MaxInt32
        for j := 0; j < n; j++ {
            if v := cost[i][j] + dfs(i+1, mask|(1<<j)); v < res {
                res = v
            }
        }

        memo[i][mask] = res
        return res
    }

    return dfs(0, 0)
}
```

```kotlin
class Solution {
    fun connectTwoGroups(cost: List<List<Int>>): Int {
        val m = cost.size
        val n = cost[0].size
        val minCol = IntArray(n) { j -> cost.minOf { it[j] } }
        val memo = Array(m) { IntArray(1 shl n) { -1 } }

        fun dfs(i: Int, mask: Int): Int {
            if (i == m) {
                var extra = 0
                for (j in 0 until n) {
                    if (mask and (1 shl j) == 0) {
                        extra += minCol[j]
                    }
                }
                return extra
            }
            if (memo[i][mask] != -1) {
                return memo[i][mask]
            }

            var res = Int.MAX_VALUE
            for (j in 0 until n) {
                res = minOf(res, cost[i][j] + dfs(i + 1, mask or (1 shl j)))
            }

            memo[i][mask] = res
            return res
        }

        return dfs(0, 0)
    }
}
```

```swift
class Solution {
    func connectTwoGroups(_ cost: [[Int]]) -> Int {
        let m = cost.count
        let n = cost[0].count
        var minCol = [Int](repeating: Int.max, count: n)
        for i in 0..<m {
            for j in 0..<n {
                minCol[j] = min(minCol[j], cost[i][j])
            }
        }
        var memo = Array(repeating: Array(repeating: -1, count: 1 << n), count: m)

        func dfs(_ i: Int, _ mask: Int) -> Int {
            if i == m {
                var extra = 0
                for j in 0..<n where mask & (1 << j) == 0 {
                    extra += minCol[j]
                }
                return extra
            }
            if memo[i][mask] != -1 {
                return memo[i][mask]
            }

            var res = Int.max
            for j in 0..<n {
                res = min(res, cost[i][j] + dfs(i + 1, mask | (1 << j)))
            }

            memo[i][mask] = res
            return res
        }

        return dfs(0, 0)
    }
}
```

```rust
impl Solution {
    pub fn connect_two_groups(cost: Vec<Vec<i32>>) -> i32 {
        let n = cost[0].len();
        let min_col: Vec<i32> = (0..n)
            .map(|j| cost.iter().map(|row| row[j]).min().unwrap())
            .collect();
        let mut memo = vec![vec![-1; 1 << n]; cost.len()];
        Self::dfs(0, 0, &cost, &min_col, &mut memo)
    }

    fn dfs(i: usize, mask: usize, cost: &Vec<Vec<i32>>, min_col: &Vec<i32>, memo: &mut Vec<Vec<i32>>) -> i32 {
        let n = min_col.len();
        if i == cost.len() {
            let mut extra = 0;
            for j in 0..n {
                if mask & (1 << j) == 0 {
                    extra += min_col[j];
                }
            }
            return extra;
        }
        if memo[i][mask] != -1 {
            return memo[i][mask];
        }

        let mut res = i32::MAX;
        for j in 0..n {
            res = res.min(cost[i][j] + Self::dfs(i + 1, mask | (1 << j), cost, min_col, memo));
        }

        memo[i][mask] = res;
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} cost
     * @return {number}
     */
    connectTwoGroups(cost: number[][]): number {
        const m = cost.length;
        const n = cost[0].length;
        const minCol: number[] = new Array(n).fill(Infinity);
        for (let i = 0; i < m; i++) {
            for (let j = 0; j < n; j++) {
                minCol[j] = Math.min(minCol[j], cost[i][j]);
            }
        }
        const memo: number[][] = Array.from({ length: m }, () => new Array(1 << n).fill(-1));

        const dfs = (i: number, mask: number): number => {
            if (i === m) {
                let extra = 0;
                for (let j = 0; j < n; j++) {
                    if (!(mask & (1 << j))) {
                        extra += minCol[j];
                    }
                }
                return extra;
            }
            if (memo[i][mask] !== -1) {
                return memo[i][mask];
            }

            let res = Infinity;
            for (let j = 0; j < n; j++) {
                res = Math.min(res, cost[i][j] + dfs(i + 1, mask | (1 << j)));
            }

            memo[i][mask] = res;
            return res;
        };

        return dfs(0, 0);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \cdot n \cdot 2^n)$
- Space complexity: $O(m \cdot 2^n)$

> Where $m$ is the number of points in the first group and $n$ is the number of points in the second group.

---

## 3. Dynamic Programming (Bottom-Up, Space Optimized)

### Intuition

The memoized solution only ever looks one row ahead, so we can fill the table iteratively from the first row to the last and keep only the current row of masks. `dp[mask]` is the cheapest cost for the rows processed so far such that exactly the columns in `mask` have a link from those rows (each row contributing exactly one link). After the last row, every mask is completed by paying `minCol[j]` for each column `j` still missing from it, and the answer is the cheapest completed mask.

### Algorithm

1. Compute `minCol` and set `dp[0] = 0`, with every other entry infinite.
2. For each row of `cost`:
    - Create `nextDp` filled with infinity.
    - For every reachable `mask` and every column `j`, set `nextDp[mask | (1 << j)] = min(nextDp[mask | (1 << j)], dp[mask] + cost[i][j])`.
    - Replace `dp` with `nextDp`.
3. For each `mask`, compute `extra`, the sum of `minCol[j]` over columns not in `mask`, and take the minimum of `dp[mask] + extra`.
4. Return that minimum.

::tabs-start

```python
class Solution:
    def connectTwoGroups(self, cost: List[List[int]]) -> int:
        n = len(cost[0])
        full = 1 << n
        min_col = [min(row[j] for row in cost) for j in range(n)]
        INF = float("inf")
        dp = [INF] * full
        dp[0] = 0

        for row in cost:
            next_dp = [INF] * full
            for mask in range(full):
                if dp[mask] == INF:
                    continue
                for j in range(n):
                    new_mask = mask | (1 << j)
                    next_dp[new_mask] = min(next_dp[new_mask], dp[mask] + row[j])
            dp = next_dp

        res = INF
        for mask in range(full):
            extra = sum(min_col[j] for j in range(n) if not mask & (1 << j))
            res = min(res, dp[mask] + extra)
        return res
```

```java
public class Solution {
    public int connectTwoGroups(List<List<Integer>> cost) {
        int n = cost.get(0).size();
        int full = 1 << n;
        int[] minCol = new int[n];
        Arrays.fill(minCol, Integer.MAX_VALUE);
        for (List<Integer> row : cost) {
            for (int j = 0; j < n; j++) {
                minCol[j] = Math.min(minCol[j], row.get(j));
            }
        }

        int INF = Integer.MAX_VALUE / 2;
        int[] dp = new int[full];
        Arrays.fill(dp, INF);
        dp[0] = 0;
        for (List<Integer> row : cost) {
            int[] next = new int[full];
            Arrays.fill(next, INF);
            for (int mask = 0; mask < full; mask++) {
                if (dp[mask] == INF) {
                    continue;
                }
                for (int j = 0; j < n; j++) {
                    int newMask = mask | (1 << j);
                    next[newMask] = Math.min(next[newMask], dp[mask] + row.get(j));
                }
            }
            dp = next;
        }

        int res = INF;
        for (int mask = 0; mask < full; mask++) {
            int extra = 0;
            for (int j = 0; j < n; j++) {
                if ((mask & (1 << j)) == 0) {
                    extra += minCol[j];
                }
            }
            res = Math.min(res, dp[mask] + extra);
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    int connectTwoGroups(vector<vector<int>>& cost) {
        int n = cost[0].size();
        int full = 1 << n;
        vector<int> minCol(n, INT_MAX);
        for (auto& row : cost) {
            for (int j = 0; j < n; j++) {
                minCol[j] = min(minCol[j], row[j]);
            }
        }

        int INF = INT_MAX / 2;
        vector<int> dp(full, INF);
        dp[0] = 0;
        for (auto& row : cost) {
            vector<int> next(full, INF);
            for (int mask = 0; mask < full; mask++) {
                if (dp[mask] == INF) {
                    continue;
                }
                for (int j = 0; j < n; j++) {
                    int newMask = mask | (1 << j);
                    next[newMask] = min(next[newMask], dp[mask] + row[j]);
                }
            }
            dp = next;
        }

        int res = INF;
        for (int mask = 0; mask < full; mask++) {
            int extra = 0;
            for (int j = 0; j < n; j++) {
                if (!(mask & (1 << j))) {
                    extra += minCol[j];
                }
            }
            res = min(res, dp[mask] + extra);
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} cost
     * @return {number}
     */
    connectTwoGroups(cost) {
        const n = cost[0].length;
        const full = 1 << n;
        const minCol = new Array(n).fill(Infinity);
        for (const row of cost) {
            for (let j = 0; j < n; j++) {
                minCol[j] = Math.min(minCol[j], row[j]);
            }
        }

        let dp = new Array(full).fill(Infinity);
        dp[0] = 0;
        for (const row of cost) {
            const next = new Array(full).fill(Infinity);
            for (let mask = 0; mask < full; mask++) {
                if (dp[mask] === Infinity) {
                    continue;
                }
                for (let j = 0; j < n; j++) {
                    const newMask = mask | (1 << j);
                    next[newMask] = Math.min(next[newMask], dp[mask] + row[j]);
                }
            }
            dp = next;
        }

        let res = Infinity;
        for (let mask = 0; mask < full; mask++) {
            let extra = 0;
            for (let j = 0; j < n; j++) {
                if (!(mask & (1 << j))) {
                    extra += minCol[j];
                }
            }
            res = Math.min(res, dp[mask] + extra);
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int ConnectTwoGroups(IList<IList<int>> cost) {
        int n = cost[0].Count;
        int full = 1 << n;
        int[] minCol = new int[n];
        Array.Fill(minCol, int.MaxValue);
        foreach (var row in cost) {
            for (int j = 0; j < n; j++) {
                minCol[j] = Math.Min(minCol[j], row[j]);
            }
        }

        int INF = int.MaxValue / 2;
        int[] dp = new int[full];
        Array.Fill(dp, INF);
        dp[0] = 0;
        foreach (var row in cost) {
            int[] next = new int[full];
            Array.Fill(next, INF);
            for (int mask = 0; mask < full; mask++) {
                if (dp[mask] == INF) {
                    continue;
                }
                for (int j = 0; j < n; j++) {
                    int newMask = mask | (1 << j);
                    next[newMask] = Math.Min(next[newMask], dp[mask] + row[j]);
                }
            }
            dp = next;
        }

        int res = INF;
        for (int mask = 0; mask < full; mask++) {
            int extra = 0;
            for (int j = 0; j < n; j++) {
                if ((mask & (1 << j)) == 0) {
                    extra += minCol[j];
                }
            }
            res = Math.Min(res, dp[mask] + extra);
        }
        return res;
    }
}
```

```go
func connectTwoGroups(cost [][]int) int {
    n := len(cost[0])
    full := 1 << n
    const INF = math.MaxInt32
    minCol := make([]int, n)
    for j := range minCol {
        minCol[j] = INF
    }
    for _, row := range cost {
        for j := 0; j < n; j++ {
            if row[j] < minCol[j] {
                minCol[j] = row[j]
            }
        }
    }

    dp := make([]int, full)
    for mask := range dp {
        dp[mask] = INF
    }
    dp[0] = 0
    for _, row := range cost {
        next := make([]int, full)
        for mask := range next {
            next[mask] = INF
        }
        for mask := 0; mask < full; mask++ {
            if dp[mask] == INF {
                continue
            }
            for j := 0; j < n; j++ {
                newMask := mask | (1 << j)
                if v := dp[mask] + row[j]; v < next[newMask] {
                    next[newMask] = v
                }
            }
        }
        dp = next
    }

    res := INF
    for mask := 0; mask < full; mask++ {
        if dp[mask] == INF {
            continue
        }
        extra := 0
        for j := 0; j < n; j++ {
            if mask&(1<<j) == 0 {
                extra += minCol[j]
            }
        }
        if dp[mask]+extra < res {
            res = dp[mask] + extra
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun connectTwoGroups(cost: List<List<Int>>): Int {
        val n = cost[0].size
        val full = 1 shl n
        val minCol = IntArray(n) { j -> cost.minOf { it[j] } }

        val INF = Int.MAX_VALUE / 2
        var dp = IntArray(full) { INF }
        dp[0] = 0
        for (row in cost) {
            val next = IntArray(full) { INF }
            for (mask in 0 until full) {
                if (dp[mask] == INF) {
                    continue
                }
                for (j in 0 until n) {
                    val newMask = mask or (1 shl j)
                    next[newMask] = minOf(next[newMask], dp[mask] + row[j])
                }
            }
            dp = next
        }

        var res = INF
        for (mask in 0 until full) {
            var extra = 0
            for (j in 0 until n) {
                if (mask and (1 shl j) == 0) {
                    extra += minCol[j]
                }
            }
            res = minOf(res, dp[mask] + extra)
        }
        return res
    }
}
```

```swift
class Solution {
    func connectTwoGroups(_ cost: [[Int]]) -> Int {
        let n = cost[0].count
        let full = 1 << n
        var minCol = [Int](repeating: Int.max, count: n)
        for row in cost {
            for j in 0..<n {
                minCol[j] = min(minCol[j], row[j])
            }
        }

        let INF = Int.max / 2
        var dp = [Int](repeating: INF, count: full)
        dp[0] = 0
        for row in cost {
            var next = [Int](repeating: INF, count: full)
            for mask in 0..<full where dp[mask] != INF {
                for j in 0..<n {
                    let newMask = mask | (1 << j)
                    next[newMask] = min(next[newMask], dp[mask] + row[j])
                }
            }
            dp = next
        }

        var res = INF
        for mask in 0..<full {
            var extra = 0
            for j in 0..<n where mask & (1 << j) == 0 {
                extra += minCol[j]
            }
            res = min(res, dp[mask] + extra)
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn connect_two_groups(cost: Vec<Vec<i32>>) -> i32 {
        let n = cost[0].len();
        let full = 1usize << n;
        let inf = i32::MAX / 2;
        let min_col: Vec<i32> = (0..n)
            .map(|j| cost.iter().map(|row| row[j]).min().unwrap())
            .collect();

        let mut dp = vec![inf; full];
        dp[0] = 0;
        for row in &cost {
            let mut next = vec![inf; full];
            for mask in 0..full {
                if dp[mask] == inf {
                    continue;
                }
                for j in 0..n {
                    let new_mask = mask | (1 << j);
                    next[new_mask] = next[new_mask].min(dp[mask] + row[j]);
                }
            }
            dp = next;
        }

        let mut res = inf;
        for mask in 0..full {
            let mut extra = 0;
            for j in 0..n {
                if mask & (1 << j) == 0 {
                    extra += min_col[j];
                }
            }
            res = res.min(dp[mask] + extra);
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} cost
     * @return {number}
     */
    connectTwoGroups(cost: number[][]): number {
        const n = cost[0].length;
        const full = 1 << n;
        const minCol: number[] = new Array(n).fill(Infinity);
        for (const row of cost) {
            for (let j = 0; j < n; j++) {
                minCol[j] = Math.min(minCol[j], row[j]);
            }
        }

        let dp: number[] = new Array(full).fill(Infinity);
        dp[0] = 0;
        for (const row of cost) {
            const next: number[] = new Array(full).fill(Infinity);
            for (let mask = 0; mask < full; mask++) {
                if (dp[mask] === Infinity) {
                    continue;
                }
                for (let j = 0; j < n; j++) {
                    const newMask = mask | (1 << j);
                    next[newMask] = Math.min(next[newMask], dp[mask] + row[j]);
                }
            }
            dp = next;
        }

        let res = Infinity;
        for (let mask = 0; mask < full; mask++) {
            let extra = 0;
            for (let j = 0; j < n; j++) {
                if (!(mask & (1 << j))) {
                    extra += minCol[j];
                }
            }
            res = Math.min(res, dp[mask] + extra);
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \cdot n \cdot 2^n)$
- Space complexity: $O(2^n)$

> Where $m$ is the number of points in the first group and $n$ is the number of points in the second group.

---

## Common Pitfalls

### Forgetting to Connect the Second Group's Points

Connecting each point of the first group to its cheapest partner is not enough: some points of the second group may be left without any link. The leftover points must be linked too, and the cheapest way is `minCol[j]` for each uncovered column `j`. Skipping this final step returns a cost that is too small.

### Choosing the Wrong Group for the Bitmask

The mask should index the smaller group (`n <= m`), since the table size is $2^n$. Putting the larger group in the mask would make the state space far larger and can exceed the time limit, so always iterate rows over the first group and keep the mask over the second.

### Using a Plain Infinity That Overflows

When adding a transition cost to an unreachable state, `Integer.MAX_VALUE + x` overflows in languages with fixed-width integers. Either skip unreachable states before extending them or use a sentinel such as `MAX_VALUE / 2` so that sums remain valid.
