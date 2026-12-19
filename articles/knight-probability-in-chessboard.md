## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Recursion with Memoization** - Caching results of repeated subproblems keyed by their state
- **Dynamic Programming on a Grid** - Updating a board of values one step at a time
- **Probability** - Multiplying and adding probabilities for independent random choices

---

## 1. Dynamic Programming (Top-Down Memoization)

### Intuition

The knight picks each of its 8 moves with probability `1/8`. Let `dfs(moves, r, c)` be the probability that a knight standing on `(r, c)` with `moves` moves still to make is on the board at the end. Then:

- If `(r, c)` is off the board, the knight is gone, so the probability is `0`.
- If `moves == 0`, the knight is on the board and has nothing left to do, so the probability is `1`.
- Otherwise, the knight takes one of 8 moves, so the probability is the average of `dfs(moves - 1, ...)` over the 8 destinations.

Many different move sequences reach the same cell with the same number of moves left, so we cache each state `(moves, r, c)`. There are at most `(k + 1) * n * n` states and each does 8 steps of work.

### Algorithm

1. Create a cache indexed by `(moves, r, c)`.
2. Define `dfs(moves, r, c)`:
    - If `r` or `c` is outside `[0, n - 1]`, return `0`.
    - If `moves == 0`, return `1`.
    - If the state is cached, return the cached value.
    - Otherwise, sum `dfs(moves - 1, r + dr, c + dc)` over the 8 knight offsets, divide by `8`, cache it and return it.
3. Return `dfs(k, row, column)`.

::tabs-start

```python
class Solution:
    def knightProbability(self, n: int, k: int, row: int, column: int) -> float:
        directions = [(1, 2), (1, -2), (-1, 2), (-1, -2),
                      (2, 1), (2, -1), (-2, 1), (-2, -1)]
        memo = {}

        def dfs(moves, r, c):
            if r < 0 or r >= n or c < 0 or c >= n:
                return 0.0
            if moves == 0:
                return 1.0
            if (moves, r, c) in memo:
                return memo[(moves, r, c)]

            total = 0.0
            for dr, dc in directions:
                total += dfs(moves - 1, r + dr, c + dc)

            memo[(moves, r, c)] = total / 8
            return memo[(moves, r, c)]

        return dfs(k, row, column)
```

```java
public class Solution {
    private static final int[][] DIRECTIONS = {
        {1, 2}, {1, -2}, {-1, 2}, {-1, -2},
        {2, 1}, {2, -1}, {-2, 1}, {-2, -1}
    };

    public double knightProbability(int n, int k, int row, int column) {
        double[][][] memo = new double[k + 1][n][n];
        boolean[][][] seen = new boolean[k + 1][n][n];
        return dfs(n, k, row, column, memo, seen);
    }

    private double dfs(int n, int moves, int r, int c, double[][][] memo, boolean[][][] seen) {
        if (r < 0 || r >= n || c < 0 || c >= n) {
            return 0.0;
        }
        if (moves == 0) {
            return 1.0;
        }
        if (seen[moves][r][c]) {
            return memo[moves][r][c];
        }

        double total = 0.0;
        for (int[] d : DIRECTIONS) {
            total += dfs(n, moves - 1, r + d[0], c + d[1], memo, seen);
        }

        seen[moves][r][c] = true;
        memo[moves][r][c] = total / 8;
        return memo[moves][r][c];
    }
}
```

```cpp
class Solution {
public:
    double knightProbability(int n, int k, int row, int column) {
        vector<vector<vector<double>>> memo(
            k + 1, vector<vector<double>>(n, vector<double>(n, -1.0)));
        return dfs(n, k, row, column, memo);
    }

private:
    const int dirs[8][2] = {{1, 2}, {1, -2}, {-1, 2}, {-1, -2},
                            {2, 1}, {2, -1}, {-2, 1}, {-2, -1}};

    double dfs(int n, int moves, int r, int c,
               vector<vector<vector<double>>>& memo) {
        if (r < 0 || r >= n || c < 0 || c >= n) {
            return 0.0;
        }
        if (moves == 0) {
            return 1.0;
        }
        if (memo[moves][r][c] >= 0) {
            return memo[moves][r][c];
        }

        double total = 0.0;
        for (auto& d : dirs) {
            total += dfs(n, moves - 1, r + d[0], c + d[1], memo);
        }

        return memo[moves][r][c] = total / 8;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @param {number} k
     * @param {number} row
     * @param {number} column
     * @return {number}
     */
    knightProbability(n, k, row, column) {
        const directions = [
            [1, 2], [1, -2], [-1, 2], [-1, -2],
            [2, 1], [2, -1], [-2, 1], [-2, -1],
        ];
        const memo = new Map();

        const dfs = (moves, r, c) => {
            if (r < 0 || r >= n || c < 0 || c >= n) {
                return 0;
            }
            if (moves === 0) {
                return 1;
            }
            const key = (moves * n + r) * n + c;
            if (memo.has(key)) {
                return memo.get(key);
            }

            let total = 0;
            for (const [dr, dc] of directions) {
                total += dfs(moves - 1, r + dr, c + dc);
            }

            memo.set(key, total / 8);
            return total / 8;
        };

        return dfs(k, row, column);
    }
}
```

```csharp
public class Solution {
    private static readonly int[][] Directions = {
        new[] {1, 2}, new[] {1, -2}, new[] {-1, 2}, new[] {-1, -2},
        new[] {2, 1}, new[] {2, -1}, new[] {-2, 1}, new[] {-2, -1}
    };

    public double KnightProbability(int n, int k, int row, int column) {
        var memo = new Dictionary<(int, int, int), double>();
        return Dfs(n, k, row, column, memo);
    }

    private double Dfs(int n, int moves, int r, int c, Dictionary<(int, int, int), double> memo) {
        if (r < 0 || r >= n || c < 0 || c >= n) {
            return 0.0;
        }
        if (moves == 0) {
            return 1.0;
        }
        if (memo.TryGetValue((moves, r, c), out double cached)) {
            return cached;
        }

        double total = 0.0;
        foreach (var d in Directions) {
            total += Dfs(n, moves - 1, r + d[0], c + d[1], memo);
        }

        memo[(moves, r, c)] = total / 8;
        return memo[(moves, r, c)];
    }
}
```

```go
var directions = [8][2]int{
    {1, 2}, {1, -2}, {-1, 2}, {-1, -2},
    {2, 1}, {2, -1}, {-2, 1}, {-2, -1},
}

func knightProbability(n int, k int, row int, column int) float64 {
    memo := make([][][]float64, k+1)
    for m := range memo {
        memo[m] = make([][]float64, n)
        for r := range memo[m] {
            memo[m][r] = make([]float64, n)
            for c := range memo[m][r] {
                memo[m][r][c] = -1
            }
        }
    }
    return knightDfs(n, k, row, column, memo)
}

func knightDfs(n, moves, r, c int, memo [][][]float64) float64 {
    if r < 0 || r >= n || c < 0 || c >= n {
        return 0
    }
    if moves == 0 {
        return 1
    }
    if memo[moves][r][c] >= 0 {
        return memo[moves][r][c]
    }

    total := 0.0
    for _, d := range directions {
        total += knightDfs(n, moves-1, r+d[0], c+d[1], memo)
    }

    memo[moves][r][c] = total / 8
    return memo[moves][r][c]
}
```

```kotlin
class Solution {
    private val directions = arrayOf(
        intArrayOf(1, 2), intArrayOf(1, -2), intArrayOf(-1, 2), intArrayOf(-1, -2),
        intArrayOf(2, 1), intArrayOf(2, -1), intArrayOf(-2, 1), intArrayOf(-2, -1)
    )

    fun knightProbability(n: Int, k: Int, row: Int, column: Int): Double {
        val memo = Array(k + 1) { Array(n) { DoubleArray(n) { -1.0 } } }
        return dfs(n, k, row, column, memo)
    }

    private fun dfs(n: Int, moves: Int, r: Int, c: Int, memo: Array<Array<DoubleArray>>): Double {
        if (r < 0 || r >= n || c < 0 || c >= n) {
            return 0.0
        }
        if (moves == 0) {
            return 1.0
        }
        if (memo[moves][r][c] >= 0) {
            return memo[moves][r][c]
        }

        var total = 0.0
        for (d in directions) {
            total += dfs(n, moves - 1, r + d[0], c + d[1], memo)
        }

        memo[moves][r][c] = total / 8
        return memo[moves][r][c]
    }
}
```

```swift
class Solution {
    private let directions = [
        (1, 2), (1, -2), (-1, 2), (-1, -2),
        (2, 1), (2, -1), (-2, 1), (-2, -1),
    ]

    func knightProbability(_ n: Int, _ k: Int, _ row: Int, _ column: Int) -> Double {
        var memo = Array(
            repeating: Array(repeating: Array(repeating: -1.0, count: n), count: n),
            count: k + 1
        )
        return dfs(n, k, row, column, &memo)
    }

    private func dfs(_ n: Int, _ moves: Int, _ r: Int, _ c: Int, _ memo: inout [[[Double]]]) -> Double {
        if r < 0 || r >= n || c < 0 || c >= n {
            return 0.0
        }
        if moves == 0 {
            return 1.0
        }
        if memo[moves][r][c] >= 0 {
            return memo[moves][r][c]
        }

        var total = 0.0
        for (dr, dc) in directions {
            total += dfs(n, moves - 1, r + dr, c + dc, &memo)
        }

        memo[moves][r][c] = total / 8
        return memo[moves][r][c]
    }
}
```

```rust
impl Solution {
    pub fn knight_probability(n: i32, k: i32, row: i32, column: i32) -> f64 {
        let mut memo = vec![vec![vec![-1.0f64; n as usize]; n as usize]; k as usize + 1];
        Self::dfs(n, k, row, column, &mut memo)
    }

    fn dfs(n: i32, moves: i32, r: i32, c: i32, memo: &mut Vec<Vec<Vec<f64>>>) -> f64 {
        if r < 0 || r >= n || c < 0 || c >= n {
            return 0.0;
        }
        if moves == 0 {
            return 1.0;
        }
        let (m, ru, cu) = (moves as usize, r as usize, c as usize);
        if memo[m][ru][cu] >= 0.0 {
            return memo[m][ru][cu];
        }

        const DIRECTIONS: [(i32, i32); 8] = [
            (1, 2), (1, -2), (-1, 2), (-1, -2),
            (2, 1), (2, -1), (-2, 1), (-2, -1),
        ];
        let mut total = 0.0;
        for (dr, dc) in DIRECTIONS {
            total += Self::dfs(n, moves - 1, r + dr, c + dc, memo);
        }

        memo[m][ru][cu] = total / 8.0;
        memo[m][ru][cu]
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @param {number} k
     * @param {number} row
     * @param {number} column
     * @return {number}
     */
    knightProbability(
        n: number,
        k: number,
        row: number,
        column: number,
    ): number {
        const directions: number[][] = [
            [1, 2], [1, -2], [-1, 2], [-1, -2],
            [2, 1], [2, -1], [-2, 1], [-2, -1],
        ];
        const memo = new Map<number, number>();

        const dfs = (moves: number, r: number, c: number): number => {
            if (r < 0 || r >= n || c < 0 || c >= n) {
                return 0;
            }
            if (moves === 0) {
                return 1;
            }
            const key = (moves * n + r) * n + c;
            const cached = memo.get(key);
            if (cached !== undefined) {
                return cached;
            }

            let total = 0;
            for (const [dr, dc] of directions) {
                total += dfs(moves - 1, r + dr, c + dc);
            }

            memo.set(key, total / 8);
            return total / 8;
        };

        return dfs(k, row, column);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(k \cdot n^2)$
- Space complexity: $O(k \cdot n^2)$

> Where $n$ is the board size and $k$ is the number of moves.

---

## 2. Dynamic Programming (Bottom-Up, Probability Spreading)

### Intuition

Instead of asking "from here, what is the chance of surviving", flip the question around and track where the knight can be. Let `dp[r][c]` be the probability that the knight is on cell `(r, c)` after the moves made so far. At the start, `dp[row][column] = 1`.

For each move, every cell passes `1/8` of its probability to each of its 8 destinations. Destinations off the board are simply dropped, which is how probability "leaks" out when the knight leaves. After `k` moves, the probability that the knight is still on the board is the total of all values in `dp`.

We only need the current board and the next board, so memory is `O(n^2)` regardless of `k`.

### Algorithm

1. Create an `n x n` grid `dp` of zeros and set `dp[row][column] = 1`.
2. Repeat `k` times:
    - Create a new grid `next` of zeros.
    - For every cell `(r, c)` with `dp[r][c] > 0` and each of the 8 offsets `(dr, dc)`:
        - If `(r + dr, c + dc)` is on the board, add `dp[r][c] / 8` to `next[r + dr][c + dc]`.
    - Replace `dp` with `next`.
3. Return the sum of all values in `dp`.

::tabs-start

```python
class Solution:
    def knightProbability(self, n: int, k: int, row: int, column: int) -> float:
        directions = [(1, 2), (1, -2), (-1, 2), (-1, -2),
                      (2, 1), (2, -1), (-2, 1), (-2, -1)]
        dp = [[0.0] * n for _ in range(n)]
        dp[row][column] = 1.0

        for _ in range(k):
            nxt = [[0.0] * n for _ in range(n)]
            for r in range(n):
                for c in range(n):
                    if dp[r][c] == 0:
                        continue
                    for dr, dc in directions:
                        nr, nc = r + dr, c + dc
                        if 0 <= nr < n and 0 <= nc < n:
                            nxt[nr][nc] += dp[r][c] / 8
            dp = nxt

        return sum(sum(line) for line in dp)
```

```java
public class Solution {
    public double knightProbability(int n, int k, int row, int column) {
        int[][] directions = {
            {1, 2}, {1, -2}, {-1, 2}, {-1, -2},
            {2, 1}, {2, -1}, {-2, 1}, {-2, -1}
        };
        double[][] dp = new double[n][n];
        dp[row][column] = 1.0;

        for (int step = 0; step < k; step++) {
            double[][] next = new double[n][n];
            for (int r = 0; r < n; r++) {
                for (int c = 0; c < n; c++) {
                    if (dp[r][c] == 0) {
                        continue;
                    }
                    for (int[] d : directions) {
                        int nr = r + d[0];
                        int nc = c + d[1];
                        if (nr >= 0 && nr < n && nc >= 0 && nc < n) {
                            next[nr][nc] += dp[r][c] / 8;
                        }
                    }
                }
            }
            dp = next;
        }

        double res = 0.0;
        for (double[] line : dp) {
            for (double v : line) {
                res += v;
            }
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    double knightProbability(int n, int k, int row, int column) {
        int directions[8][2] = {{1, 2}, {1, -2}, {-1, 2}, {-1, -2},
                                {2, 1}, {2, -1}, {-2, 1}, {-2, -1}};
        vector<vector<double>> dp(n, vector<double>(n, 0.0));
        dp[row][column] = 1.0;

        for (int step = 0; step < k; step++) {
            vector<vector<double>> next(n, vector<double>(n, 0.0));
            for (int r = 0; r < n; r++) {
                for (int c = 0; c < n; c++) {
                    if (dp[r][c] == 0) {
                        continue;
                    }
                    for (auto& d : directions) {
                        int nr = r + d[0];
                        int nc = c + d[1];
                        if (nr >= 0 && nr < n && nc >= 0 && nc < n) {
                            next[nr][nc] += dp[r][c] / 8;
                        }
                    }
                }
            }
            dp = next;
        }

        double res = 0.0;
        for (auto& line : dp) {
            for (double v : line) {
                res += v;
            }
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @param {number} k
     * @param {number} row
     * @param {number} column
     * @return {number}
     */
    knightProbability(n, k, row, column) {
        const directions = [
            [1, 2], [1, -2], [-1, 2], [-1, -2],
            [2, 1], [2, -1], [-2, 1], [-2, -1],
        ];
        let dp = Array.from({ length: n }, () => new Array(n).fill(0));
        dp[row][column] = 1;

        for (let step = 0; step < k; step++) {
            const next = Array.from({ length: n }, () => new Array(n).fill(0));
            for (let r = 0; r < n; r++) {
                for (let c = 0; c < n; c++) {
                    if (dp[r][c] === 0) {
                        continue;
                    }
                    for (const [dr, dc] of directions) {
                        const nr = r + dr;
                        const nc = c + dc;
                        if (nr >= 0 && nr < n && nc >= 0 && nc < n) {
                            next[nr][nc] += dp[r][c] / 8;
                        }
                    }
                }
            }
            dp = next;
        }

        let res = 0;
        for (const line of dp) {
            for (const v of line) {
                res += v;
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public double KnightProbability(int n, int k, int row, int column) {
        int[][] directions = {
            new[] {1, 2}, new[] {1, -2}, new[] {-1, 2}, new[] {-1, -2},
            new[] {2, 1}, new[] {2, -1}, new[] {-2, 1}, new[] {-2, -1}
        };
        double[,] dp = new double[n, n];
        dp[row, column] = 1.0;

        for (int step = 0; step < k; step++) {
            double[,] next = new double[n, n];
            for (int r = 0; r < n; r++) {
                for (int c = 0; c < n; c++) {
                    if (dp[r, c] == 0) {
                        continue;
                    }
                    foreach (var d in directions) {
                        int nr = r + d[0];
                        int nc = c + d[1];
                        if (nr >= 0 && nr < n && nc >= 0 && nc < n) {
                            next[nr, nc] += dp[r, c] / 8;
                        }
                    }
                }
            }
            dp = next;
        }

        double res = 0.0;
        foreach (double v in dp) {
            res += v;
        }
        return res;
    }
}
```

```go
func knightProbability(n int, k int, row int, column int) float64 {
    directions := [8][2]int{
        {1, 2}, {1, -2}, {-1, 2}, {-1, -2},
        {2, 1}, {2, -1}, {-2, 1}, {-2, -1},
    }
    newGrid := func() [][]float64 {
        grid := make([][]float64, n)
        for i := range grid {
            grid[i] = make([]float64, n)
        }
        return grid
    }

    dp := newGrid()
    dp[row][column] = 1.0

    for step := 0; step < k; step++ {
        next := newGrid()
        for r := 0; r < n; r++ {
            for c := 0; c < n; c++ {
                if dp[r][c] == 0 {
                    continue
                }
                for _, d := range directions {
                    nr, nc := r+d[0], c+d[1]
                    if nr >= 0 && nr < n && nc >= 0 && nc < n {
                        next[nr][nc] += dp[r][c] / 8
                    }
                }
            }
        }
        dp = next
    }

    res := 0.0
    for _, line := range dp {
        for _, v := range line {
            res += v
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun knightProbability(n: Int, k: Int, row: Int, column: Int): Double {
        val directions = arrayOf(
            intArrayOf(1, 2), intArrayOf(1, -2), intArrayOf(-1, 2), intArrayOf(-1, -2),
            intArrayOf(2, 1), intArrayOf(2, -1), intArrayOf(-2, 1), intArrayOf(-2, -1)
        )
        var dp = Array(n) { DoubleArray(n) }
        dp[row][column] = 1.0

        repeat(k) {
            val next = Array(n) { DoubleArray(n) }
            for (r in 0 until n) {
                for (c in 0 until n) {
                    if (dp[r][c] == 0.0) {
                        continue
                    }
                    for (d in directions) {
                        val nr = r + d[0]
                        val nc = c + d[1]
                        if (nr in 0 until n && nc in 0 until n) {
                            next[nr][nc] += dp[r][c] / 8
                        }
                    }
                }
            }
            dp = next
        }

        var res = 0.0
        for (line in dp) {
            for (v in line) {
                res += v
            }
        }
        return res
    }
}
```

```swift
class Solution {
    func knightProbability(_ n: Int, _ k: Int, _ row: Int, _ column: Int) -> Double {
        let directions = [
            (1, 2), (1, -2), (-1, 2), (-1, -2),
            (2, 1), (2, -1), (-2, 1), (-2, -1),
        ]
        var dp = Array(repeating: Array(repeating: 0.0, count: n), count: n)
        dp[row][column] = 1.0

        for _ in 0..<k {
            var next = Array(repeating: Array(repeating: 0.0, count: n), count: n)
            for r in 0..<n {
                for c in 0..<n {
                    if dp[r][c] == 0 {
                        continue
                    }
                    for (dr, dc) in directions {
                        let nr = r + dr
                        let nc = c + dc
                        if nr >= 0 && nr < n && nc >= 0 && nc < n {
                            next[nr][nc] += dp[r][c] / 8
                        }
                    }
                }
            }
            dp = next
        }

        var res = 0.0
        for line in dp {
            for v in line {
                res += v
            }
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn knight_probability(n: i32, k: i32, row: i32, column: i32) -> f64 {
        const DIRECTIONS: [(i32, i32); 8] = [
            (1, 2), (1, -2), (-1, 2), (-1, -2),
            (2, 1), (2, -1), (-2, 1), (-2, -1),
        ];
        let size = n as usize;
        let mut dp = vec![vec![0.0f64; size]; size];
        dp[row as usize][column as usize] = 1.0;

        for _ in 0..k {
            let mut next = vec![vec![0.0f64; size]; size];
            for r in 0..n {
                for c in 0..n {
                    let p = dp[r as usize][c as usize];
                    if p == 0.0 {
                        continue;
                    }
                    for (dr, dc) in DIRECTIONS {
                        let nr = r + dr;
                        let nc = c + dc;
                        if nr >= 0 && nr < n && nc >= 0 && nc < n {
                            next[nr as usize][nc as usize] += p / 8.0;
                        }
                    }
                }
            }
            dp = next;
        }

        dp.iter().map(|line| line.iter().sum::<f64>()).sum()
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @param {number} k
     * @param {number} row
     * @param {number} column
     * @return {number}
     */
    knightProbability(
        n: number,
        k: number,
        row: number,
        column: number,
    ): number {
        const directions: number[][] = [
            [1, 2], [1, -2], [-1, 2], [-1, -2],
            [2, 1], [2, -1], [-2, 1], [-2, -1],
        ];
        let dp: number[][] = Array.from({ length: n }, () => new Array(n).fill(0));
        dp[row][column] = 1;

        for (let step = 0; step < k; step++) {
            const next: number[][] = Array.from({ length: n }, () => new Array(n).fill(0));
            for (let r = 0; r < n; r++) {
                for (let c = 0; c < n; c++) {
                    if (dp[r][c] === 0) {
                        continue;
                    }
                    for (const [dr, dc] of directions) {
                        const nr = r + dr;
                        const nc = c + dc;
                        if (nr >= 0 && nr < n && nc >= 0 && nc < n) {
                            next[nr][nc] += dp[r][c] / 8;
                        }
                    }
                }
            }
            dp = next;
        }

        let res = 0;
        for (const line of dp) {
            for (const v of line) {
                res += v;
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(k \cdot n^2)$
- Space complexity: $O(n^2)$

> Where $n$ is the board size and $k$ is the number of moves.

---

## Common Pitfalls

### Stopping Only When the Moves Run Out

A knight that leaves the board stops moving, and that counts as a failure. Check for an off-board cell **before** checking whether `moves == 0`, otherwise a move that lands off the board on the last step would be counted as a success.

### Dividing by the Wrong Number

Each of the 8 moves has probability `1/8` whether or not it lands on the board. Dividing by the number of *valid* moves from a cell gives the wrong answer (for `n = 3, k = 2` from the corner, it would report `1` instead of `0.0625`, since the knight would never be allowed to leave).

### Skipping the Cache

Without memoization, the recursion explores up to $8^k$ paths, which is hopeless for `k = 100`. Cache on the full state `(moves, row, column)`, not just the cell, because the same cell has different probabilities for different numbers of remaining moves.
