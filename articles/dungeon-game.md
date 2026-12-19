## Prerequisites

Before attempting this problem, you should be comfortable with:

- **2D Dynamic Programming** - Each room's answer depends on the rooms to its right and below it
- **Recursion with Memoization** - The top-down solution caches the answer for every room so it is computed once
- **Working Backwards** - Health requirements are easiest to compute from the princess's room back to the start

---

## 1. Dynamic Programming (Top-Down)

### Intuition

It is tempting to walk from the start and track the best health so far, but that does not work: a path with a high running total may still dip dangerously low later, and a path with a low total may never dip at all. What matters is the lowest point along the way, and that depends on what lies ahead.

So we reverse the question. Let `dfs(i, j)` be the **minimum health the knight must have when entering room `(i, j)`** to survive from there to the princess. The knight can only go right or down, so the answer for a room depends only on the two rooms after it.

From room `(i, j)` the knight continues to whichever neighbor needs less health, call it `need`. Entering the room changes health by `dungeon[i][j]`, so the knight needs `need - dungeon[i][j]` on arrival. If the room is a big orb, this can be zero or negative, but the knight must always have at least `1` health, so we clamp the result to `1`. At the princess's room there is nothing after it, so the knight only needs to survive that room itself: `max(1, 1 - dungeon[i][j])`.

Many paths share the same rooms, so we memoize each `(i, j)`.

### Algorithm

1. Let `m` and `n` be the numbers of rows and columns, and create a cache for each room.
2. Define `dfs(i, j)`:
    - If `i` or `j` is outside the grid, return a very large value so that the move is never chosen.
    - If `(i, j)` is the bottom-right room, return `max(1, 1 - dungeon[i][j])`.
    - If the room is cached, return the cached value.
    - Let `need = min(dfs(i + 1, j), dfs(i, j + 1))`.
    - Cache and return `max(1, need - dungeon[i][j])`.
3. Return `dfs(0, 0)`.

::tabs-start

```python
class Solution:
    def calculateMinimumHP(self, dungeon: List[List[int]]) -> int:
        m, n = len(dungeon), len(dungeon[0])
        INF = float('inf')
        memo = {}

        def dfs(i, j):
            if i == m or j == n:
                return INF
            if i == m - 1 and j == n - 1:
                return max(1, 1 - dungeon[i][j])
            if (i, j) in memo:
                return memo[(i, j)]

            need = min(dfs(i + 1, j), dfs(i, j + 1))
            memo[(i, j)] = max(1, need - dungeon[i][j])
            return memo[(i, j)]

        return dfs(0, 0)
```

```java
public class Solution {
    private int[][] memo;
    private static final int INF = 1 << 30;

    public int calculateMinimumHP(int[][] dungeon) {
        int m = dungeon.length, n = dungeon[0].length;
        memo = new int[m][n];
        return dfs(0, 0, dungeon, m, n);
    }

    private int dfs(int i, int j, int[][] dungeon, int m, int n) {
        if (i == m || j == n) return INF;
        if (i == m - 1 && j == n - 1) {
            return Math.max(1, 1 - dungeon[i][j]);
        }
        if (memo[i][j] != 0) return memo[i][j];

        int need = Math.min(dfs(i + 1, j, dungeon, m, n),
                            dfs(i, j + 1, dungeon, m, n));
        memo[i][j] = Math.max(1, need - dungeon[i][j]);
        return memo[i][j];
    }
}
```

```cpp
class Solution {
public:
    vector<vector<int>> memo;
    const int INF = 1 << 30;

    int calculateMinimumHP(vector<vector<int>>& dungeon) {
        int m = dungeon.size(), n = dungeon[0].size();
        memo.assign(m, vector<int>(n, 0));
        return dfs(0, 0, dungeon, m, n);
    }

    int dfs(int i, int j, vector<vector<int>>& dungeon, int m, int n) {
        if (i == m || j == n) return INF;
        if (i == m - 1 && j == n - 1) {
            return max(1, 1 - dungeon[i][j]);
        }
        if (memo[i][j] != 0) return memo[i][j];

        int need = min(dfs(i + 1, j, dungeon, m, n),
                       dfs(i, j + 1, dungeon, m, n));
        memo[i][j] = max(1, need - dungeon[i][j]);
        return memo[i][j];
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} dungeon
     * @return {number}
     */
    calculateMinimumHP(dungeon) {
        const m = dungeon.length,
            n = dungeon[0].length;
        const memo = Array.from({ length: m }, () => new Array(n).fill(0));

        const dfs = (i, j) => {
            if (i === m || j === n) return Infinity;
            if (i === m - 1 && j === n - 1) {
                return Math.max(1, 1 - dungeon[i][j]);
            }
            if (memo[i][j] !== 0) return memo[i][j];

            const need = Math.min(dfs(i + 1, j), dfs(i, j + 1));
            memo[i][j] = Math.max(1, need - dungeon[i][j]);
            return memo[i][j];
        };

        return dfs(0, 0);
    }
}
```

```csharp
public class Solution {
    private int[,] memo;
    private const int INF = 1 << 30;

    public int CalculateMinimumHP(int[][] dungeon) {
        int m = dungeon.Length, n = dungeon[0].Length;
        memo = new int[m, n];
        return Dfs(0, 0, dungeon, m, n);
    }

    private int Dfs(int i, int j, int[][] dungeon, int m, int n) {
        if (i == m || j == n) return INF;
        if (i == m - 1 && j == n - 1) {
            return Math.Max(1, 1 - dungeon[i][j]);
        }
        if (memo[i, j] != 0) return memo[i, j];

        int need = Math.Min(Dfs(i + 1, j, dungeon, m, n),
                            Dfs(i, j + 1, dungeon, m, n));
        memo[i, j] = Math.Max(1, need - dungeon[i][j]);
        return memo[i, j];
    }
}
```

```go
func calculateMinimumHP(dungeon [][]int) int {
    m, n := len(dungeon), len(dungeon[0])
    const INF = 1 << 30
    memo := make([][]int, m)
    for i := range memo {
        memo[i] = make([]int, n)
    }

    var dfs func(i, j int) int
    dfs = func(i, j int) int {
        if i == m || j == n {
            return INF
        }
        if i == m-1 && j == n-1 {
            return max(1, 1-dungeon[i][j])
        }
        if memo[i][j] != 0 {
            return memo[i][j]
        }

        need := min(dfs(i+1, j), dfs(i, j+1))
        memo[i][j] = max(1, need-dungeon[i][j])
        return memo[i][j]
    }

    return dfs(0, 0)
}

func max(a, b int) int {
    if a > b {
        return a
    }
    return b
}

func min(a, b int) int {
    if a < b {
        return a
    }
    return b
}
```

```kotlin
class Solution {
    fun calculateMinimumHP(dungeon: Array<IntArray>): Int {
        val m = dungeon.size
        val n = dungeon[0].size
        val INF = 1 shl 30
        val memo = Array(m) { IntArray(n) }

        fun dfs(i: Int, j: Int): Int {
            if (i == m || j == n) return INF
            if (i == m - 1 && j == n - 1) {
                return maxOf(1, 1 - dungeon[i][j])
            }
            if (memo[i][j] != 0) return memo[i][j]

            val need = minOf(dfs(i + 1, j), dfs(i, j + 1))
            memo[i][j] = maxOf(1, need - dungeon[i][j])
            return memo[i][j]
        }

        return dfs(0, 0)
    }
}
```

```swift
class Solution {
    func calculateMinimumHP(_ dungeon: [[Int]]) -> Int {
        let m = dungeon.count, n = dungeon[0].count
        let INF = 1 << 30
        var memo = Array(repeating: Array(repeating: 0, count: n), count: m)

        func dfs(_ i: Int, _ j: Int) -> Int {
            if i == m || j == n { return INF }
            if i == m - 1 && j == n - 1 {
                return max(1, 1 - dungeon[i][j])
            }
            if memo[i][j] != 0 { return memo[i][j] }

            let need = min(dfs(i + 1, j), dfs(i, j + 1))
            memo[i][j] = max(1, need - dungeon[i][j])
            return memo[i][j]
        }

        return dfs(0, 0)
    }
}
```

```rust
impl Solution {
    pub fn calculate_minimum_hp(dungeon: Vec<Vec<i32>>) -> i32 {
        let m = dungeon.len();
        let n = dungeon[0].len();
        let mut memo = vec![vec![0; n]; m];

        fn dfs(i: usize, j: usize, dungeon: &Vec<Vec<i32>>, memo: &mut Vec<Vec<i32>>, m: usize, n: usize) -> i32 {
            if i == m || j == n {
                return 1 << 30;
            }
            if i == m - 1 && j == n - 1 {
                return 1.max(1 - dungeon[i][j]);
            }
            if memo[i][j] != 0 {
                return memo[i][j];
            }

            let need = dfs(i + 1, j, dungeon, memo, m, n)
                .min(dfs(i, j + 1, dungeon, memo, m, n));
            memo[i][j] = 1.max(need - dungeon[i][j]);
            memo[i][j]
        }

        dfs(0, 0, &dungeon, &mut memo, m, n)
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} dungeon
     * @return {number}
     */
    calculateMinimumHP(dungeon: number[][]): number {
        const m = dungeon.length,
            n = dungeon[0].length;
        const memo: number[][] = Array.from({ length: m }, () => new Array(n).fill(0));

        const dfs = (i: number, j: number): number => {
            if (i === m || j === n) return Infinity;
            if (i === m - 1 && j === n - 1) {
                return Math.max(1, 1 - dungeon[i][j]);
            }
            if (memo[i][j] !== 0) return memo[i][j];

            const need = Math.min(dfs(i + 1, j), dfs(i, j + 1));
            memo[i][j] = Math.max(1, need - dungeon[i][j]);
            return memo[i][j];
        };

        return dfs(0, 0);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m * n)$
- Space complexity: $O(m * n)$

> Where $m$ is the number of rows and $n$ is the number of columns in `dungeon`.

---

## 2. Dynamic Programming (Bottom-Up, Space Optimized)

### Intuition

The top-down recursion fills each room from the two rooms after it, so we can fill the table directly in reverse order: from the bottom-right room to the top-left, row by row. Room `(i, j)` needs only the value below it and the value to its right.

That means a single row is enough. While we process row `i` from right to left, `dp[j]` still holds the value for the room below (row `i + 1`), and `dp[j + 1]` already holds the value for the room to the right (row `i`). We overwrite `dp[j]` with the new value.

To avoid special-casing the princess's room, pretend the knight steps from it onto an imaginary room that needs exactly `1` health, and treat everything outside the grid as unreachable (infinite). Then the same formula `max(1, min(down, right) - dungeon[i][j])` works in every room.

### Algorithm

1. Create `dp` of size `n + 1` filled with a very large value.
2. Set `dp[n - 1] = 1`, the health needed after leaving the princess's room.
3. For each row `i` from `m - 1` down to `0`:
    - For each column `j` from `n - 1` down to `0`:
        - Let `need = min(dp[j], dp[j + 1]) - dungeon[i][j]`, where `dp[j]` is the room below and `dp[j + 1]` the room to the right.
        - Set `dp[j] = max(1, need)`.
4. Return `dp[0]`.

::tabs-start

```python
class Solution:
    def calculateMinimumHP(self, dungeon: List[List[int]]) -> int:
        m, n = len(dungeon), len(dungeon[0])
        dp = [float('inf')] * (n + 1)
        dp[n - 1] = 1

        for i in range(m - 1, -1, -1):
            for j in range(n - 1, -1, -1):
                need = min(dp[j], dp[j + 1]) - dungeon[i][j]
                dp[j] = max(1, need)

        return dp[0]
```

```java
public class Solution {
    public int calculateMinimumHP(int[][] dungeon) {
        int m = dungeon.length, n = dungeon[0].length;
        int[] dp = new int[n + 1];
        Arrays.fill(dp, Integer.MAX_VALUE);
        dp[n - 1] = 1;

        for (int i = m - 1; i >= 0; i--) {
            for (int j = n - 1; j >= 0; j--) {
                int need = Math.min(dp[j], dp[j + 1]) - dungeon[i][j];
                dp[j] = Math.max(1, need);
            }
        }

        return dp[0];
    }
}
```

```cpp
class Solution {
public:
    int calculateMinimumHP(vector<vector<int>>& dungeon) {
        int m = dungeon.size(), n = dungeon[0].size();
        vector<int> dp(n + 1, INT_MAX);
        dp[n - 1] = 1;

        for (int i = m - 1; i >= 0; i--) {
            for (int j = n - 1; j >= 0; j--) {
                int need = min(dp[j], dp[j + 1]) - dungeon[i][j];
                dp[j] = max(1, need);
            }
        }

        return dp[0];
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} dungeon
     * @return {number}
     */
    calculateMinimumHP(dungeon) {
        const m = dungeon.length,
            n = dungeon[0].length;
        const dp = new Array(n + 1).fill(Infinity);
        dp[n - 1] = 1;

        for (let i = m - 1; i >= 0; i--) {
            for (let j = n - 1; j >= 0; j--) {
                const need = Math.min(dp[j], dp[j + 1]) - dungeon[i][j];
                dp[j] = Math.max(1, need);
            }
        }

        return dp[0];
    }
}
```

```csharp
public class Solution {
    public int CalculateMinimumHP(int[][] dungeon) {
        int m = dungeon.Length, n = dungeon[0].Length;
        int[] dp = new int[n + 1];
        Array.Fill(dp, int.MaxValue);
        dp[n - 1] = 1;

        for (int i = m - 1; i >= 0; i--) {
            for (int j = n - 1; j >= 0; j--) {
                int need = Math.Min(dp[j], dp[j + 1]) - dungeon[i][j];
                dp[j] = Math.Max(1, need);
            }
        }

        return dp[0];
    }
}
```

```go
func calculateMinimumHP(dungeon [][]int) int {
    m, n := len(dungeon), len(dungeon[0])
    dp := make([]int, n+1)
    for j := range dp {
        dp[j] = math.MaxInt32
    }
    dp[n-1] = 1

    for i := m - 1; i >= 0; i-- {
        for j := n - 1; j >= 0; j-- {
            need := dp[j]
            if dp[j+1] < need {
                need = dp[j+1]
            }
            need -= dungeon[i][j]
            if need < 1 {
                need = 1
            }
            dp[j] = need
        }
    }

    return dp[0]
}
```

```kotlin
class Solution {
    fun calculateMinimumHP(dungeon: Array<IntArray>): Int {
        val m = dungeon.size
        val n = dungeon[0].size
        val dp = IntArray(n + 1) { Int.MAX_VALUE }
        dp[n - 1] = 1

        for (i in m - 1 downTo 0) {
            for (j in n - 1 downTo 0) {
                val need = minOf(dp[j], dp[j + 1]) - dungeon[i][j]
                dp[j] = maxOf(1, need)
            }
        }

        return dp[0]
    }
}
```

```swift
class Solution {
    func calculateMinimumHP(_ dungeon: [[Int]]) -> Int {
        let m = dungeon.count, n = dungeon[0].count
        var dp = Array(repeating: Int.max, count: n + 1)
        dp[n - 1] = 1

        for i in stride(from: m - 1, through: 0, by: -1) {
            for j in stride(from: n - 1, through: 0, by: -1) {
                let need = min(dp[j], dp[j + 1]) - dungeon[i][j]
                dp[j] = max(1, need)
            }
        }

        return dp[0]
    }
}
```

```rust
impl Solution {
    pub fn calculate_minimum_hp(dungeon: Vec<Vec<i32>>) -> i32 {
        let m = dungeon.len();
        let n = dungeon[0].len();
        let mut dp = vec![i32::MAX; n + 1];
        dp[n - 1] = 1;

        for i in (0..m).rev() {
            for j in (0..n).rev() {
                let need = dp[j].min(dp[j + 1]) - dungeon[i][j];
                dp[j] = 1.max(need);
            }
        }

        dp[0]
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} dungeon
     * @return {number}
     */
    calculateMinimumHP(dungeon: number[][]): number {
        const m = dungeon.length,
            n = dungeon[0].length;
        const dp: number[] = new Array(n + 1).fill(Infinity);
        dp[n - 1] = 1;

        for (let i = m - 1; i >= 0; i--) {
            for (let j = n - 1; j >= 0; j--) {
                const need = Math.min(dp[j], dp[j + 1]) - dungeon[i][j];
                dp[j] = Math.max(1, need);
            }
        }

        return dp[0];
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m * n)$
- Space complexity: $O(n)$

> Where $m$ is the number of rows and $n$ is the number of columns in `dungeon`.

---

## Common Pitfalls

### Computing the Answer Forward from the Start

A forward pass that keeps the best running health cannot tell which path will dip lowest later, and choosing the greedy larger total can give a wrong answer. The requirement for a room only becomes known once the rooms after it are known, so the table must be filled from the princess backward.

### Forgetting the Minimum of 1

When a room has a large positive value, `need - dungeon[i][j]` can be zero or negative. The knight is still dead at `0` health, so every value must be clamped to at least `1`. This also covers the princess's room: even a room worth `1000` still requires `1` health on entry.

### Overflow with the Sentinel Value

Out-of-grid neighbors are given a huge value so they are never the minimum. In the 1D table, at least one neighbor is always real, so subtracting `dungeon[i][j]` from the minimum stays safe. Using a sentinel near the integer limit and then adding to it elsewhere could overflow.
