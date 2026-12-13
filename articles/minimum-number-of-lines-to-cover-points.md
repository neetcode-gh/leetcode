## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Collinearity via Cross Product** - Checking whether three points lie on the same line using exact integer arithmetic without division
- **Bitmask Representation** - Representing subsets of up to `10` points as integers and clearing covered points with bitwise operations
- **Bitmask Dynamic Programming** - Solving subset cover problems over `2^n` states using memoization and tabulation

---

## 1. Backtracking

### Intuition

Every uncovered point must eventually be covered by at least one chosen line. To avoid generating the same set of lines in different orders, we always pick the lowest-indexed uncovered point `i` first.

If `i` is the only remaining uncovered point, we need `1` more line. Otherwise, any line covering only `i` can always be rotated to also pass through another uncovered point `j`, strictly improving or matching its coverage. So we try every uncovered point `j > i`, form the line through `points[i]` and `points[j]`, remove all uncovered points collinear with them using the cross product `(x_j - x_i) * (y_k - y_i) == (y_j - y_i) * (x_k - x_i)`, and recurse on the remaining points. Because each step removes at least `2` points, the search tree has at most $(n - 1)!! \le 945$ leaves for $n \le 10$.

### Algorithm

1. Define a recursive function `dfs(mask)` returning the minimum lines needed to cover all points whose bits are set in `mask`:
   - If `mask == 0`, return `0`.
   - If `mask & (mask - 1) == 0` (only one point remains), return `1`.
   - Find the index `i` of the lowest set bit in `mask` and initialize `res = n`.
   - For every `j` from `i + 1` to `n - 1` where bit `j` is set in `mask`:
     - Compute `dx = points[j][0] - points[i][0]` and `dy = points[j][1] - points[i][1]`.
     - Start with `nxt = mask` and clear every set bit `k >= i` that satisfies `dx * (points[k][1] - points[i][1]) == dy * (points[k][0] - points[i][0])`.
     - Update `res = min(res, 1 + dfs(nxt))`.
   - Return `res`.
2. Return `dfs((1 << n) - 1)`.

::tabs-start

```python
class Solution:
    def minimumLines(self, points: List[List[int]]) -> int:
        n = len(points)

        def dfs(mask: int) -> int:
            if mask == 0:
                return 0
            if (mask & (mask - 1)) == 0:
                return 1

            i = (mask & -mask).bit_length() - 1
            res = n
            for j in range(i + 1, n):
                if mask & (1 << j):
                    dx = points[j][0] - points[i][0]
                    dy = points[j][1] - points[i][1]
                    nxt = mask
                    for k in range(i, n):
                        if (nxt & (1 << k)) and (
                            dx * (points[k][1] - points[i][1])
                            == dy * (points[k][0] - points[i][0])
                        ):
                            nxt ^= 1 << k
                    res = min(res, 1 + dfs(nxt))
            return res

        return dfs((1 << n) - 1)
```

```java
public class Solution {
    public int minimumLines(int[][] points) {
        int n = points.length;
        return dfs((1 << n) - 1, points);
    }

    private int dfs(int mask, int[][] points) {
        if (mask == 0) {
            return 0;
        }
        if ((mask & (mask - 1)) == 0) {
            return 1;
        }

        int n = points.length;
        int i = Integer.numberOfTrailingZeros(mask);
        int res = n;

        for (int j = i + 1; j < n; j++) {
            if ((mask & (1 << j)) != 0) {
                int dx = points[j][0] - points[i][0];
                int dy = points[j][1] - points[i][1];
                int nxt = mask;
                for (int k = i; k < n; k++) {
                    if ((nxt & (1 << k)) != 0
                        && dx * (points[k][1] - points[i][1])
                            == dy * (points[k][0] - points[i][0])) {
                        nxt ^= (1 << k);
                    }
                }
                res = Math.min(res, 1 + dfs(nxt, points));
            }
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int minimumLines(vector<vector<int>>& points) {
        int n = points.size();
        return dfs((1 << n) - 1, points);
    }

private:
    int dfs(int mask, const vector<vector<int>>& points) {
        if (mask == 0) {
            return 0;
        }
        if ((mask & (mask - 1)) == 0) {
            return 1;
        }

        int n = points.size();
        int i = __builtin_ctz(mask);
        int res = n;

        for (int j = i + 1; j < n; j++) {
            if (mask & (1 << j)) {
                int dx = points[j][0] - points[i][0];
                int dy = points[j][1] - points[i][1];
                int nxt = mask;
                for (int k = i; k < n; k++) {
                    if ((nxt & (1 << k))
                        && dx * (points[k][1] - points[i][1])
                            == dy * (points[k][0] - points[i][0])) {
                        nxt ^= (1 << k);
                    }
                }
                res = min(res, 1 + dfs(nxt, points));
            }
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} points
     * @return {number}
     */
    minimumLines(points) {
        const n = points.length;

        const dfs = (mask) => {
            if (mask === 0) {
                return 0;
            }
            if ((mask & (mask - 1)) === 0) {
                return 1;
            }

            let i = 0;
            while ((mask & (1 << i)) === 0) {
                i++;
            }

            let res = n;
            for (let j = i + 1; j < n; j++) {
                if ((mask & (1 << j)) !== 0) {
                    const dx = points[j][0] - points[i][0];
                    const dy = points[j][1] - points[i][1];
                    let nxt = mask;
                    for (let k = i; k < n; k++) {
                        if (
                            (nxt & (1 << k)) !== 0 &&
                            dx * (points[k][1] - points[i][1]) ===
                                dy * (points[k][0] - points[i][0])
                        ) {
                            nxt ^= 1 << k;
                        }
                    }
                    res = Math.min(res, 1 + dfs(nxt));
                }
            }
            return res;
        };

        return dfs((1 << n) - 1);
    }
}
```

```csharp
public class Solution {
    public int MinimumLines(int[][] points) {
        int n = points.Length;
        return Dfs((1 << n) - 1, points);
    }

    private int Dfs(int mask, int[][] points) {
        if (mask == 0) {
            return 0;
        }
        if ((mask & (mask - 1)) == 0) {
            return 1;
        }

        int n = points.Length;
        int i = 0;
        while ((mask & (1 << i)) == 0) {
            i++;
        }

        int res = n;
        for (int j = i + 1; j < n; j++) {
            if ((mask & (1 << j)) != 0) {
                int dx = points[j][0] - points[i][0];
                int dy = points[j][1] - points[i][1];
                int nxt = mask;
                for (int k = i; k < n; k++) {
                    if ((nxt & (1 << k)) != 0
                        && dx * (points[k][1] - points[i][1])
                            == dy * (points[k][0] - points[i][0])) {
                        nxt ^= (1 << k);
                    }
                }
                res = Math.Min(res, 1 + Dfs(nxt, points));
            }
        }

        return res;
    }
}
```

```go
func minimumLines(points [][]int) int {
    n := len(points)

    var dfs func(mask int) int
    dfs = func(mask int) int {
        if mask == 0 {
            return 0
        }
        if mask&(mask-1) == 0 {
            return 1
        }

        i := 0
        for mask&(1<<i) == 0 {
            i++
        }

        res := n
        for j := i + 1; j < n; j++ {
            if mask&(1<<j) != 0 {
                dx := points[j][0] - points[i][0]
                dy := points[j][1] - points[i][1]
                nxt := mask
                for k := i; k < n; k++ {
                    if nxt&(1<<k) != 0 &&
                        dx*(points[k][1]-points[i][1]) == dy*(points[k][0]-points[i][0]) {
                        nxt ^= 1 << k
                    }
                }
                cand := 1 + dfs(nxt)
                if cand < res {
                    res = cand
                }
            }
        }
        return res
    }

    return dfs((1 << n) - 1)
}
```

```kotlin
class Solution {
    fun minimumLines(points: Array<IntArray>): Int {
        val n = points.size

        fun dfs(mask: Int): Int {
            if (mask == 0) return 0
            if ((mask and (mask - 1)) == 0) return 1

            val i = Integer.numberOfTrailingZeros(mask)
            var res = n
            for (j in i + 1 until n) {
                if ((mask and (1 shl j)) != 0) {
                    val dx = points[j][0] - points[i][0]
                    val dy = points[j][1] - points[i][1]
                    var nxt = mask
                    for (k in i until n) {
                        if ((nxt and (1 shl k)) != 0 &&
                            dx * (points[k][1] - points[i][1]) == dy * (points[k][0] - points[i][0])
                        ) {
                            nxt = nxt xor (1 shl k)
                        }
                    }
                    res = minOf(res, 1 + dfs(nxt))
                }
            }
            return res
        }

        return dfs((1 shl n) - 1)
    }
}
```

```swift
class Solution {
    func minimumLines(_ points: [[Int]]) -> Int {
        let n = points.count

        func dfs(_ mask: Int) -> Int {
            if mask == 0 {
                return 0
            }
            if (mask & (mask - 1)) == 0 {
                return 1
            }

            let i = mask.trailingZeroBitCount
            var res = n
            for j in (i + 1)..<n {
                if (mask & (1 << j)) != 0 {
                    let dx = points[j][0] - points[i][0]
                    let dy = points[j][1] - points[i][1]
                    var nxt = mask
                    for k in i..<n {
                        if (nxt & (1 << k)) != 0
                            && dx * (points[k][1] - points[i][1]) == dy * (points[k][0] - points[i][0])
                        {
                            nxt ^= (1 << k)
                        }
                    }
                    res = min(res, 1 + dfs(nxt))
                }
            }
            return res
        }

        return dfs((1 << n) - 1)
    }
}
```

```rust
impl Solution {
    pub fn minimum_lines(points: Vec<Vec<i32>>) -> i32 {
        let n = points.len();

        fn dfs(mask: usize, points: &[Vec<i32>]) -> i32 {
            if mask == 0 {
                return 0;
            }
            if (mask & (mask - 1)) == 0 {
                return 1;
            }

            let n = points.len();
            let i = mask.trailing_zeros() as usize;
            let mut res = n as i32;

            for j in (i + 1)..n {
                if (mask & (1 << j)) != 0 {
                    let dx = points[j][0] - points[i][0];
                    let dy = points[j][1] - points[i][1];
                    let mut nxt = mask;
                    for k in i..n {
                        if (nxt & (1 << k)) != 0
                            && dx * (points[k][1] - points[i][1])
                                == dy * (points[k][0] - points[i][0])
                        {
                            nxt ^= 1 << k;
                        }
                    }
                    res = res.min(1 + dfs(nxt, points));
                }
            }
            res
        }

        dfs((1usize << n) - 1, &points)
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} points
     * @return {number}
     */
    minimumLines(points: number[][]): number {
        const n = points.length;

        const dfs = (mask: number): number => {
            if (mask === 0) {
                return 0;
            }
            if ((mask & (mask - 1)) === 0) {
                return 1;
            }

            let i = 0;
            while ((mask & (1 << i)) === 0) {
                i++;
            }

            let res = n;
            for (let j = i + 1; j < n; j++) {
                if ((mask & (1 << j)) !== 0) {
                    const dx = points[j][0] - points[i][0];
                    const dy = points[j][1] - points[i][1];
                    let nxt = mask;
                    for (let k = i; k < n; k++) {
                        if (
                            (nxt & (1 << k)) !== 0 &&
                            dx * (points[k][1] - points[i][1]) ===
                                dy * (points[k][0] - points[i][0])
                        ) {
                            nxt ^= 1 << k;
                        }
                    }
                    res = Math.min(res, 1 + dfs(nxt));
                }
            }
            return res;
        };

        return dfs((1 << n) - 1);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot (n - 1)!!)$
- Space complexity: $O(n)$

> Where $n$ is the number of points, and $(n - 1)!! = (n - 1)(n - 3) \cdots$ is the double factorial.

---

## 2. Dynamic Programming (Top-Down)

### Intuition

Plain backtracking recomputes collinearity checks repeatedly and revisits identical subsets of remaining points along different line-selection paths. We can improve both issues at once:

First, precompute `lines[i][j]` as the bitmask of every point lying on the line through `points[i]` and `points[j]`. Removing all points on that line from `mask` then becomes a single $O(1)$ bitwise operation `mask & ~lines[i][j]`. Second, cache the result of `dfs(mask)` in a `memo` array of size `2^n`, ensuring each subset of uncovered points is solved at most once.

### Algorithm

1. Precompute an `n x n` matrix `lines`: for every pair `0 <= i < j < n`, set bit `k` in `lines[i][j]` for each `k` collinear with `points[i]` and `points[j]`.
2. Create a memoization array `memo` of size `1 << n` initialized to `-1`, with `memo[0] = 0`.
3. Define `dfs(mask)`:
   - If `memo[mask] != -1`, return `memo[mask]`.
   - Find the index `i` of the lowest set bit in `mask`.
   - Initialize `res = 1 + dfs(mask ^ (1 << i))` (covering only point `i`).
   - For each `j` from `i + 1` to `n - 1` where bit `j` is set in `mask`:
     - Update `res = min(res, 1 + dfs(mask & ~lines[i][j]))`.
   - Store `memo[mask] = res` and return it.
4. Return `dfs((1 << n) - 1)`.

::tabs-start

```python
class Solution:
    def minimumLines(self, points: List[List[int]]) -> int:
        n = len(points)
        lines = [[0] * n for _ in range(n)]
        for i in range(n):
            for j in range(i + 1, n):
                dx = points[j][0] - points[i][0]
                dy = points[j][1] - points[i][1]
                for k in range(n):
                    if dx * (points[k][1] - points[i][1]) == dy * (points[k][0] - points[i][0]):
                        lines[i][j] |= 1 << k

        memo = [-1] * (1 << n)
        memo[0] = 0

        def dfs(mask: int) -> int:
            if memo[mask] != -1:
                return memo[mask]

            i = (mask & -mask).bit_length() - 1
            res = 1 + dfs(mask ^ (1 << i))
            for j in range(i + 1, n):
                if mask & (1 << j):
                    res = min(res, 1 + dfs(mask & ~lines[i][j]))
            memo[mask] = res
            return res

        return dfs((1 << n) - 1)
```

```java
public class Solution {
    public int minimumLines(int[][] points) {
        int n = points.length;
        int[][] lines = new int[n][n];
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                int dx = points[j][0] - points[i][0];
                int dy = points[j][1] - points[i][1];
                for (int k = 0; k < n; k++) {
                    if (dx * (points[k][1] - points[i][1]) == dy * (points[k][0] - points[i][0])) {
                        lines[i][j] |= (1 << k);
                    }
                }
            }
        }

        int[] memo = new int[1 << n];
        Arrays.fill(memo, -1);
        memo[0] = 0;
        return dfs((1 << n) - 1, n, lines, memo);
    }

    private int dfs(int mask, int n, int[][] lines, int[] memo) {
        if (memo[mask] != -1) {
            return memo[mask];
        }

        int i = Integer.numberOfTrailingZeros(mask);
        int res = 1 + dfs(mask ^ (1 << i), n, lines, memo);
        for (int j = i + 1; j < n; j++) {
            if ((mask & (1 << j)) != 0) {
                res = Math.min(res, 1 + dfs(mask & ~lines[i][j], n, lines, memo));
            }
        }
        memo[mask] = res;
        return res;
    }
}
```

```cpp
class Solution {
public:
    int minimumLines(vector<vector<int>>& points) {
        int n = points.size();
        vector<vector<int>> lines(n, vector<int>(n, 0));
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                int dx = points[j][0] - points[i][0];
                int dy = points[j][1] - points[i][1];
                for (int k = 0; k < n; k++) {
                    if (dx * (points[k][1] - points[i][1]) == dy * (points[k][0] - points[i][0])) {
                        lines[i][j] |= (1 << k);
                    }
                }
            }
        }

        vector<int> memo(1 << n, -1);
        memo[0] = 0;
        return dfs((1 << n) - 1, n, lines, memo);
    }

private:
    int dfs(int mask, int n, const vector<vector<int>>& lines, vector<int>& memo) {
        if (memo[mask] != -1) {
            return memo[mask];
        }

        int i = __builtin_ctz(mask);
        int res = 1 + dfs(mask ^ (1 << i), n, lines, memo);
        for (int j = i + 1; j < n; j++) {
            if (mask & (1 << j)) {
                res = min(res, 1 + dfs(mask & ~lines[i][j], n, lines, memo));
            }
        }
        memo[mask] = res;
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} points
     * @return {number}
     */
    minimumLines(points) {
        const n = points.length;
        const lines = Array.from({ length: n }, () => Array(n).fill(0));
        for (let i = 0; i < n; i++) {
            for (let j = i + 1; j < n; j++) {
                const dx = points[j][0] - points[i][0];
                const dy = points[j][1] - points[i][1];
                for (let k = 0; k < n; k++) {
                    if (
                        dx * (points[k][1] - points[i][1]) ===
                        dy * (points[k][0] - points[i][0])
                    ) {
                        lines[i][j] |= 1 << k;
                    }
                }
            }
        }

        const memo = Array(1 << n).fill(-1);
        memo[0] = 0;

        const dfs = (mask) => {
            if (memo[mask] !== -1) {
                return memo[mask];
            }

            let i = 0;
            while ((mask & (1 << i)) === 0) {
                i++;
            }

            let res = 1 + dfs(mask ^ (1 << i));
            for (let j = i + 1; j < n; j++) {
                if ((mask & (1 << j)) !== 0) {
                    res = Math.min(res, 1 + dfs(mask & ~lines[i][j]));
                }
            }
            memo[mask] = res;
            return res;
        };

        return dfs((1 << n) - 1);
    }
}
```

```csharp
public class Solution {
    public int MinimumLines(int[][] points) {
        int n = points.Length;
        int[,] lines = new int[n, n];
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                int dx = points[j][0] - points[i][0];
                int dy = points[j][1] - points[i][1];
                for (int k = 0; k < n; k++) {
                    if (dx * (points[k][1] - points[i][1]) == dy * (points[k][0] - points[i][0])) {
                        lines[i, j] |= (1 << k);
                    }
                }
            }
        }

        int[] memo = new int[1 << n];
        Array.Fill(memo, -1);
        memo[0] = 0;
        return Dfs((1 << n) - 1, n, lines, memo);
    }

    private int Dfs(int mask, int n, int[,] lines, int[] memo) {
        if (memo[mask] != -1) {
            return memo[mask];
        }

        int i = 0;
        while ((mask & (1 << i)) == 0) {
            i++;
        }

        int res = 1 + Dfs(mask ^ (1 << i), n, lines, memo);
        for (int j = i + 1; j < n; j++) {
            if ((mask & (1 << j)) != 0) {
                res = Math.Min(res, 1 + Dfs(mask & ~lines[i, j], n, lines, memo));
            }
        }
        memo[mask] = res;
        return res;
    }
}
```

```go
func minimumLines(points [][]int) int {
    n := len(points)
    lines := make([][]int, n)
    for i := 0; i < n; i++ {
        lines[i] = make([]int, n)
    }

    for i := 0; i < n; i++ {
        for j := i + 1; j < n; j++ {
            dx := points[j][0] - points[i][0]
            dy := points[j][1] - points[i][1]
            for k := 0; k < n; k++ {
                if dx*(points[k][1]-points[i][1]) == dy*(points[k][0]-points[i][0]) {
                    lines[i][j] |= 1 << k
                }
            }
        }
    }

    memo := make([]int, 1<<n)
    for m := range memo {
        memo[m] = -1
    }
    memo[0] = 0

    var dfs func(mask int) int
    dfs = func(mask int) int {
        if memo[mask] != -1 {
            return memo[mask]
        }

        i := 0
        for mask&(1<<i) == 0 {
            i++
        }

        res := 1 + dfs(mask^(1<<i))
        for j := i + 1; j < n; j++ {
            if mask&(1<<j) != 0 {
                cand := 1 + dfs(mask&^lines[i][j])
                if cand < res {
                    res = cand
                }
            }
        }
        memo[mask] = res
        return res
    }

    return dfs((1 << n) - 1)
}
```

```kotlin
class Solution {
    fun minimumLines(points: Array<IntArray>): Int {
        val n = points.size
        val lines = Array(n) { IntArray(n) }
        for (i in 0 until n) {
            for (j in i + 1 until n) {
                val dx = points[j][0] - points[i][0]
                val dy = points[j][1] - points[i][1]
                for (k in 0 until n) {
                    if (dx * (points[k][1] - points[i][1]) == dy * (points[k][0] - points[i][0])) {
                        lines[i][j] = lines[i][j] or (1 shl k)
                    }
                }
            }
        }

        val memo = IntArray(1 shl n) { -1 }
        memo[0] = 0

        fun dfs(mask: Int): Int {
            if (memo[mask] != -1) return memo[mask]

            val i = Integer.numberOfTrailingZeros(mask)
            var res = 1 + dfs(mask xor (1 shl i))
            for (j in i + 1 until n) {
                if ((mask and (1 shl j)) != 0) {
                    res = minOf(res, 1 + dfs(mask and lines[i][j].inv()))
                }
            }
            memo[mask] = res
            return res
        }

        return dfs((1 shl n) - 1)
    }
}
```

```swift
class Solution {
    func minimumLines(_ points: [[Int]]) -> Int {
        let n = points.count
        var lines = Array(repeating: Array(repeating: 0, count: n), count: n)
        for i in 0..<n {
            for j in (i + 1)..<n {
                let dx = points[j][0] - points[i][0]
                let dy = points[j][1] - points[i][1]
                for k in 0..<n {
                    if dx * (points[k][1] - points[i][1]) == dy * (points[k][0] - points[i][0]) {
                        lines[i][j] |= (1 << k)
                    }
                }
            }
        }

        var memo = Array(repeating: -1, count: 1 << n)
        memo[0] = 0

        func dfs(_ mask: Int) -> Int {
            if memo[mask] != -1 {
                return memo[mask]
            }

            let i = mask.trailingZeroBitCount
            var res = 1 + dfs(mask ^ (1 << i))
            for j in (i + 1)..<n {
                if (mask & (1 << j)) != 0 {
                    res = min(res, 1 + dfs(mask & ~lines[i][j]))
                }
            }
            memo[mask] = res
            return res
        }

        return dfs((1 << n) - 1)
    }
}
```

```rust
impl Solution {
    pub fn minimum_lines(points: Vec<Vec<i32>>) -> i32 {
        let n = points.len();
        let mut lines = vec![vec![0usize; n]; n];
        for i in 0..n {
            for j in (i + 1)..n {
                let dx = points[j][0] - points[i][0];
                let dy = points[j][1] - points[i][1];
                for k in 0..n {
                    if dx * (points[k][1] - points[i][1]) == dy * (points[k][0] - points[i][0]) {
                        lines[i][j] |= 1 << k;
                    }
                }
            }
        }

        let mut memo = vec![-1; 1 << n];
        memo[0] = 0;

        fn dfs(mask: usize, n: usize, lines: &[Vec<usize>], memo: &mut [i32]) -> i32 {
            if memo[mask] != -1 {
                return memo[mask];
            }

            let i = mask.trailing_zeros() as usize;
            let mut res = 1 + dfs(mask ^ (1 << i), n, lines, memo);
            for j in (i + 1)..n {
                if (mask & (1 << j)) != 0 {
                    res = res.min(1 + dfs(mask & !lines[i][j], n, lines, memo));
                }
            }
            memo[mask] = res;
            res
        }

        dfs((1usize << n) - 1, n, &lines, &mut memo)
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} points
     * @return {number}
     */
    minimumLines(points: number[][]): number {
        const n = points.length;
        const lines: number[][] = Array.from({ length: n }, () => Array(n).fill(0));
        for (let i = 0; i < n; i++) {
            for (let j = i + 1; j < n; j++) {
                const dx = points[j][0] - points[i][0];
                const dy = points[j][1] - points[i][1];
                for (let k = 0; k < n; k++) {
                    if (
                        dx * (points[k][1] - points[i][1]) ===
                        dy * (points[k][0] - points[i][0])
                    ) {
                        lines[i][j] |= 1 << k;
                    }
                }
            }
        }

        const memo: number[] = Array(1 << n).fill(-1);
        memo[0] = 0;

        const dfs = (mask: number): number => {
            if (memo[mask] !== -1) {
                return memo[mask];
            }

            let i = 0;
            while ((mask & (1 << i)) === 0) {
                i++;
            }

            let res = 1 + dfs(mask ^ (1 << i));
            for (let j = i + 1; j < n; j++) {
                if ((mask & (1 << j)) !== 0) {
                    res = Math.min(res, 1 + dfs(mask & ~lines[i][j]));
                }
            }
            memo[mask] = res;
            return res;
        };

        return dfs((1 << n) - 1);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^3 + n \cdot 2^n)$
- Space complexity: $O(n^2 + 2^n)$

> Where $n$ is the number of points.

---

## 3. Dynamic Programming (Bottom-Up)

### Intuition

Every transition from `mask` clears at least one bit, so the target submask is strictly smaller than `mask` as an integer. This guarantees that iterating `mask` from `1` up to `(1 << n) - 1` computes every needed subproblem before it is referenced, removing recursion overhead completely.

For each `mask`, we find its lowest set bit `i` and compare covering only `i` (`1 + dp[mask ^ (1 << i)]`) against every line through `i` and another set point `j > i` (`1 + dp[mask & ~lines[i][j]]`).

### Algorithm

1. Precompute the `n x n` collinearity bitmask matrix `lines[i][j]` for all `0 <= i < j < n`.
2. Initialize an array `dp` of size `1 << n` with `dp[0] = 0`.
3. For `mask` from `1` to `(1 << n) - 1`:
   - Find the index `i` of the lowest set bit in `mask`.
   - Set `dp[mask] = 1 + dp[mask ^ (1 << i)]`.
   - For `j` from `i + 1` to `n - 1`:
     - If bit `j` is set in `mask`, set `dp[mask] = min(dp[mask], 1 + dp[mask & ~lines[i][j]])`.
4. Return `dp[(1 << n) - 1]`.

::tabs-start

```python
class Solution:
    def minimumLines(self, points: List[List[int]]) -> int:
        n = len(points)
        lines = [[0] * n for _ in range(n)]
        for i in range(n):
            for j in range(i + 1, n):
                dx = points[j][0] - points[i][0]
                dy = points[j][1] - points[i][1]
                for k in range(n):
                    if dx * (points[k][1] - points[i][1]) == dy * (points[k][0] - points[i][0]):
                        lines[i][j] |= 1 << k

        dp = [0] * (1 << n)
        for mask in range(1, 1 << n):
            i = (mask & -mask).bit_length() - 1
            dp[mask] = 1 + dp[mask ^ (1 << i)]
            for j in range(i + 1, n):
                if mask & (1 << j):
                    dp[mask] = min(dp[mask], 1 + dp[mask & ~lines[i][j]])

        return dp[(1 << n) - 1]
```

```java
public class Solution {
    public int minimumLines(int[][] points) {
        int n = points.length;
        int[][] lines = new int[n][n];
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                int dx = points[j][0] - points[i][0];
                int dy = points[j][1] - points[i][1];
                for (int k = 0; k < n; k++) {
                    if (dx * (points[k][1] - points[i][1]) == dy * (points[k][0] - points[i][0])) {
                        lines[i][j] |= (1 << k);
                    }
                }
            }
        }

        int[] dp = new int[1 << n];
        for (int mask = 1; mask < (1 << n); mask++) {
            int i = Integer.numberOfTrailingZeros(mask);
            dp[mask] = 1 + dp[mask ^ (1 << i)];
            for (int j = i + 1; j < n; j++) {
                if ((mask & (1 << j)) != 0) {
                    dp[mask] = Math.min(dp[mask], 1 + dp[mask & ~lines[i][j]]);
                }
            }
        }

        return dp[(1 << n) - 1];
    }
}
```

```cpp
class Solution {
public:
    int minimumLines(vector<vector<int>>& points) {
        int n = points.size();
        vector<vector<int>> lines(n, vector<int>(n, 0));
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                int dx = points[j][0] - points[i][0];
                int dy = points[j][1] - points[i][1];
                for (int k = 0; k < n; k++) {
                    if (dx * (points[k][1] - points[i][1]) == dy * (points[k][0] - points[i][0])) {
                        lines[i][j] |= (1 << k);
                    }
                }
            }
        }

        vector<int> dp(1 << n, 0);
        for (int mask = 1; mask < (1 << n); mask++) {
            int i = __builtin_ctz(mask);
            dp[mask] = 1 + dp[mask ^ (1 << i)];
            for (int j = i + 1; j < n; j++) {
                if (mask & (1 << j)) {
                    dp[mask] = min(dp[mask], 1 + dp[mask & ~lines[i][j]]);
                }
            }
        }

        return dp[(1 << n) - 1];
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} points
     * @return {number}
     */
    minimumLines(points) {
        const n = points.length;
        const lines = Array.from({ length: n }, () => Array(n).fill(0));
        for (let i = 0; i < n; i++) {
            for (let j = i + 1; j < n; j++) {
                const dx = points[j][0] - points[i][0];
                const dy = points[j][1] - points[i][1];
                for (let k = 0; k < n; k++) {
                    if (
                        dx * (points[k][1] - points[i][1]) ===
                        dy * (points[k][0] - points[i][0])
                    ) {
                        lines[i][j] |= 1 << k;
                    }
                }
            }
        }

        const dp = Array(1 << n).fill(0);
        for (let mask = 1; mask < (1 << n); mask++) {
            let i = 0;
            while ((mask & (1 << i)) === 0) {
                i++;
            }
            dp[mask] = 1 + dp[mask ^ (1 << i)];
            for (let j = i + 1; j < n; j++) {
                if ((mask & (1 << j)) !== 0) {
                    dp[mask] = Math.min(dp[mask], 1 + dp[mask & ~lines[i][j]]);
                }
            }
        }

        return dp[(1 << n) - 1];
    }
}
```

```csharp
public class Solution {
    public int MinimumLines(int[][] points) {
        int n = points.Length;
        int[,] lines = new int[n, n];
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                int dx = points[j][0] - points[i][0];
                int dy = points[j][1] - points[i][1];
                for (int k = 0; k < n; k++) {
                    if (dx * (points[k][1] - points[i][1]) == dy * (points[k][0] - points[i][0])) {
                        lines[i, j] |= (1 << k);
                    }
                }
            }
        }

        int[] dp = new int[1 << n];
        for (int mask = 1; mask < (1 << n); mask++) {
            int i = 0;
            while ((mask & (1 << i)) == 0) {
                i++;
            }
            dp[mask] = 1 + dp[mask ^ (1 << i)];
            for (int j = i + 1; j < n; j++) {
                if ((mask & (1 << j)) != 0) {
                    dp[mask] = Math.Min(dp[mask], 1 + dp[mask & ~lines[i, j]]);
                }
            }
        }

        return dp[(1 << n) - 1];
    }
}
```

```go
func minimumLines(points [][]int) int {
    n := len(points)
    lines := make([][]int, n)
    for i := 0; i < n; i++ {
        lines[i] = make([]int, n)
    }

    for i := 0; i < n; i++ {
        for j := i + 1; j < n; j++ {
            dx := points[j][0] - points[i][0]
            dy := points[j][1] - points[i][1]
            for k := 0; k < n; k++ {
                if dx*(points[k][1]-points[i][1]) == dy*(points[k][0]-points[i][0]) {
                    lines[i][j] |= 1 << k
                }
            }
        }
    }

    dp := make([]int, 1<<n)
    for mask := 1; mask < (1 << n); mask++ {
        i := 0
        for mask&(1<<i) == 0 {
            i++
        }
        dp[mask] = 1 + dp[mask^(1<<i)]
        for j := i + 1; j < n; j++ {
            if mask&(1<<j) != 0 {
                cand := 1 + dp[mask&^lines[i][j]]
                if cand < dp[mask] {
                    dp[mask] = cand
                }
            }
        }
    }

    return dp[(1<<n)-1]
}
```

```kotlin
class Solution {
    fun minimumLines(points: Array<IntArray>): Int {
        val n = points.size
        val lines = Array(n) { IntArray(n) }
        for (i in 0 until n) {
            for (j in i + 1 until n) {
                val dx = points[j][0] - points[i][0]
                val dy = points[j][1] - points[i][1]
                for (k in 0 until n) {
                    if (dx * (points[k][1] - points[i][1]) == dy * (points[k][0] - points[i][0])) {
                        lines[i][j] = lines[i][j] or (1 shl k)
                    }
                }
            }
        }

        val dp = IntArray(1 shl n)
        for (mask in 1 until (1 shl n)) {
            val i = Integer.numberOfTrailingZeros(mask)
            dp[mask] = 1 + dp[mask xor (1 shl i)]
            for (j in i + 1 until n) {
                if ((mask and (1 shl j)) != 0) {
                    dp[mask] = minOf(dp[mask], 1 + dp[mask and lines[i][j].inv()])
                }
            }
        }

        return dp[(1 shl n) - 1]
    }
}
```

```swift
class Solution {
    func minimumLines(_ points: [[Int]]) -> Int {
        let n = points.count
        var lines = Array(repeating: Array(repeating: 0, count: n), count: n)
        for i in 0..<n {
            for j in (i + 1)..<n {
                let dx = points[j][0] - points[i][0]
                let dy = points[j][1] - points[i][1]
                for k in 0..<n {
                    if dx * (points[k][1] - points[i][1]) == dy * (points[k][0] - points[i][0]) {
                        lines[i][j] |= (1 << k)
                    }
                }
            }
        }

        var dp = Array(repeating: 0, count: 1 << n)
        for mask in 1..<(1 << n) {
            let i = mask.trailingZeroBitCount
            dp[mask] = 1 + dp[mask ^ (1 << i)]
            for j in (i + 1)..<n {
                if (mask & (1 << j)) != 0 {
                    dp[mask] = min(dp[mask], 1 + dp[mask & ~lines[i][j]])
                }
            }
        }

        return dp[(1 << n) - 1]
    }
}
```

```rust
impl Solution {
    pub fn minimum_lines(points: Vec<Vec<i32>>) -> i32 {
        let n = points.len();
        let mut lines = vec![vec![0usize; n]; n];
        for i in 0..n {
            for j in (i + 1)..n {
                let dx = points[j][0] - points[i][0];
                let dy = points[j][1] - points[i][1];
                for k in 0..n {
                    if dx * (points[k][1] - points[i][1]) == dy * (points[k][0] - points[i][0]) {
                        lines[i][j] |= 1 << k;
                    }
                }
            }
        }

        let mut dp = vec![0; 1 << n];
        for mask in 1usize..(1 << n) {
            let i = mask.trailing_zeros() as usize;
            dp[mask] = 1 + dp[mask ^ (1 << i)];
            for j in (i + 1)..n {
                if (mask & (1 << j)) != 0 {
                    dp[mask] = dp[mask].min(1 + dp[mask & !lines[i][j]]);
                }
            }
        }

        dp[(1 << n) - 1]
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} points
     * @return {number}
     */
    minimumLines(points: number[][]): number {
        const n = points.length;
        const lines: number[][] = Array.from({ length: n }, () => Array(n).fill(0));
        for (let i = 0; i < n; i++) {
            for (let j = i + 1; j < n; j++) {
                const dx = points[j][0] - points[i][0];
                const dy = points[j][1] - points[i][1];
                for (let k = 0; k < n; k++) {
                    if (
                        dx * (points[k][1] - points[i][1]) ===
                        dy * (points[k][0] - points[i][0])
                    ) {
                        lines[i][j] |= 1 << k;
                    }
                }
            }
        }

        const dp: number[] = Array(1 << n).fill(0);
        for (let mask = 1; mask < (1 << n); mask++) {
            let i = 0;
            while ((mask & (1 << i)) === 0) {
                i++;
            }
            dp[mask] = 1 + dp[mask ^ (1 << i)];
            for (let j = i + 1; j < n; j++) {
                if ((mask & (1 << j)) !== 0) {
                    dp[mask] = Math.min(dp[mask], 1 + dp[mask & ~lines[i][j]]);
                }
            }
        }

        return dp[(1 << n) - 1];
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^3 + n \cdot 2^n)$
- Space complexity: $O(n^2 + 2^n)$

> Where $n$ is the number of points.

---

## Common Pitfalls

### Using Floating-Point Slopes for Collinearity

Computing `(y2 - y1) / (x2 - x1)` both crashes on vertical lines (`x2 == x1`) and suffers from floating-point rounding errors. Comparing the integer cross product `(x2 - x1) * (y3 - y1) == (y2 - y1) * (x3 - x1)` handles vertical and horizontal lines automatically with exact precision.

### Greedily Picking the Line with the Most Points

It is tempting to always pick the line covering the largest number of uncovered points and repeat, but greedy set cover can fail. For example, a star-like layout where one line cuts across three points that each belong to separate pairs can force more lines than pairing them differently. Exploring subsets via backtracking or bitmask DP guarantees the global minimum.
