## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Backtracking** - Exploring valid paths of length `m` through `n` on a graph while marking and unmarking visited nodes
- **Grid Symmetry** - Grouping equivalent starting cells (corners, edges, center) to cut redundant computation
- **Bitmask Dynamic Programming** - Encoding a visited set of small size (`9` keys) into an integer mask to memoize or tabulate overlapping subproblems

---

## 1. Backtracking with Symmetry

### Intuition

Moving directly from key `a` to key `b` on the `3 x 3` grid is invalid only when the straight line between them passes through the center of an unvisited intermediate key `mid`. There are only 8 such pairs (counting both directions): horizontal edges `(1, 3)`, `(4, 6)`, `(7, 9)`, vertical edges `(1, 7)`, `(2, 8)`, `(3, 9)`, and diagonals `(1, 9)`, `(3, 7)`. Storing these required intermediate keys in a `10 x 10` `skip` table makes every transition check $O(1)$.

We can also exploit the rotational symmetry of the `3 x 3` keypad:

- Corners `{1, 3, 7, 9}` are symmetric, so we run DFS from `1` and multiply by `4`.
- Edges `{2, 4, 6, 8}` are symmetric, so we run DFS from `2` and multiply by `4`.
- The center `{5}` is unique and computed once.

### Algorithm

1. If `m > n`, return `0`.
2. Build a `10 x 10` `skip` table initialized to `0` and populate the 8 pairs that pass through a middle key.
3. Allocate a boolean `visited` array of size `10`.
4. Define `dfs(cur, length)`:
    - Initialize `count = 1` if `length >= m`, else `0`.
    - If `length == n`, return `count`.
    - Mark `visited[cur] = true`.
    - For `nxt` from `1` to `9`:
        - Let `mid = skip[cur][nxt]`.
        - If `!visited[nxt]` and (`mid == 0` or `visited[mid]`), add `dfs(nxt, length + 1)` to `count`.
    - Mark `visited[cur] = false` and return `count`.
5. Return `dfs(1, 1) * 4 + dfs(2, 1) * 4 + dfs(5, 1)`.

::tabs-start

```python
class Solution:
    def numberOfPatterns(self, m: int, n: int) -> int:
        if m > n:
            return 0

        skip = [[0] * 10 for _ in range(10)]
        skip[1][3] = skip[3][1] = 2
        skip[4][6] = skip[6][4] = 5
        skip[7][9] = skip[9][7] = 8
        skip[1][7] = skip[7][1] = 4
        skip[2][8] = skip[8][2] = 5
        skip[3][9] = skip[9][3] = 6
        skip[1][9] = skip[9][1] = skip[3][7] = skip[7][3] = 5

        visited = [False] * 10

        def dfs(cur: int, length: int) -> int:
            count = 1 if length >= m else 0
            if length == n:
                return count

            visited[cur] = True
            for nxt in range(1, 10):
                mid = skip[cur][nxt]
                if not visited[nxt] and (mid == 0 or visited[mid]):
                    count += dfs(nxt, length + 1)
            visited[cur] = False
            return count

        return dfs(1, 1) * 4 + dfs(2, 1) * 4 + dfs(5, 1)
```

```java
public class Solution {
    public int numberOfPatterns(int m, int n) {
        if (m > n) {
            return 0;
        }

        int[][] skip = new int[10][10];
        skip[1][3] = skip[3][1] = 2;
        skip[4][6] = skip[6][4] = 5;
        skip[7][9] = skip[9][7] = 8;
        skip[1][7] = skip[7][1] = 4;
        skip[2][8] = skip[8][2] = 5;
        skip[3][9] = skip[9][3] = 6;
        skip[1][9] = skip[9][1] = skip[3][7] = skip[7][3] = 5;

        boolean[] visited = new boolean[10];
        return dfs(1, 1, m, n, skip, visited) * 4 +
               dfs(2, 1, m, n, skip, visited) * 4 +
               dfs(5, 1, m, n, skip, visited);
    }

    private int dfs(int cur, int length, int m, int n, int[][] skip, boolean[] visited) {
        int count = (length >= m) ? 1 : 0;
        if (length == n) {
            return count;
        }

        visited[cur] = true;
        for (int nxt = 1; nxt <= 9; nxt++) {
            int mid = skip[cur][nxt];
            if (!visited[nxt] && (mid == 0 || visited[mid])) {
                count += dfs(nxt, length + 1, m, n, skip, visited);
            }
        }
        visited[cur] = false;
        return count;
    }
}
```

```cpp
class Solution {
public:
    int numberOfPatterns(int m, int n) {
        if (m > n) {
            return 0;
        }

        int skip[10][10] = {};
        skip[1][3] = skip[3][1] = 2;
        skip[4][6] = skip[6][4] = 5;
        skip[7][9] = skip[9][7] = 8;
        skip[1][7] = skip[7][1] = 4;
        skip[2][8] = skip[8][2] = 5;
        skip[3][9] = skip[9][3] = 6;
        skip[1][9] = skip[9][1] = skip[3][7] = skip[7][3] = 5;

        bool visited[10] = {};
        return dfs(1, 1, m, n, skip, visited) * 4 +
               dfs(2, 1, m, n, skip, visited) * 4 +
               dfs(5, 1, m, n, skip, visited);
    }

private:
    int dfs(int cur, int length, int m, int n, int skip[10][10], bool visited[10]) {
        int count = (length >= m) ? 1 : 0;
        if (length == n) {
            return count;
        }

        visited[cur] = true;
        for (int nxt = 1; nxt <= 9; nxt++) {
            int mid = skip[cur][nxt];
            if (!visited[nxt] && (mid == 0 || visited[mid])) {
                count += dfs(nxt, length + 1, m, n, skip, visited);
            }
        }
        visited[cur] = false;
        return count;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} m
     * @param {number} n
     * @return {number}
     */
    numberOfPatterns(m, n) {
        if (m > n) {
            return 0;
        }

        const skip = Array.from({ length: 10 }, () => new Array(10).fill(0));
        skip[1][3] = skip[3][1] = 2;
        skip[4][6] = skip[6][4] = 5;
        skip[7][9] = skip[9][7] = 8;
        skip[1][7] = skip[7][1] = 4;
        skip[2][8] = skip[8][2] = 5;
        skip[3][9] = skip[9][3] = 6;
        skip[1][9] = skip[9][1] = skip[3][7] = skip[7][3] = 5;

        const visited = new Array(10).fill(false);

        const dfs = (cur, length) => {
            let count = length >= m ? 1 : 0;
            if (length === n) {
                return count;
            }

            visited[cur] = true;
            for (let nxt = 1; nxt <= 9; nxt++) {
                const mid = skip[cur][nxt];
                if (!visited[nxt] && (mid === 0 || visited[mid])) {
                    count += dfs(nxt, length + 1);
                }
            }
            visited[cur] = false;
            return count;
        };

        return dfs(1, 1) * 4 + dfs(2, 1) * 4 + dfs(5, 1);
    }
}
```

```csharp
public class Solution {
    public int NumberOfPatterns(int m, int n) {
        if (m > n) {
            return 0;
        }

        int[,] skip = new int[10, 10];
        skip[1, 3] = skip[3, 1] = 2;
        skip[4, 6] = skip[6, 4] = 5;
        skip[7, 9] = skip[9, 7] = 8;
        skip[1, 7] = skip[7, 1] = 4;
        skip[2, 8] = skip[8, 2] = 5;
        skip[3, 9] = skip[9, 3] = 6;
        skip[1, 9] = skip[9, 1] = skip[3, 7] = skip[7, 3] = 5;

        bool[] visited = new bool[10];
        return Dfs(1, 1, m, n, skip, visited) * 4 +
               Dfs(2, 1, m, n, skip, visited) * 4 +
               Dfs(5, 1, m, n, skip, visited);
    }

    private int Dfs(int cur, int length, int m, int n, int[,] skip, bool[] visited) {
        int count = length >= m ? 1 : 0;
        if (length == n) {
            return count;
        }

        visited[cur] = true;
        for (int nxt = 1; nxt <= 9; nxt++) {
            int mid = skip[cur, nxt];
            if (!visited[nxt] && (mid == 0 || visited[mid])) {
                count += Dfs(nxt, length + 1, m, n, skip, visited);
            }
        }
        visited[cur] = false;
        return count;
    }
}
```

```go
func numberOfPatterns(m int, n int) int {
    if m > n {
        return 0
    }

    var skip [10][10]int
    skip[1][3], skip[3][1] = 2, 2
    skip[4][6], skip[6][4] = 5, 5
    skip[7][9], skip[9][7] = 8, 8
    skip[1][7], skip[7][1] = 4, 4
    skip[2][8], skip[8][2] = 5, 5
    skip[3][9], skip[9][3] = 6, 6
    skip[1][9], skip[9][1], skip[3][7], skip[7][3] = 5, 5, 5, 5

    var visited [10]bool

    var dfs func(cur, length int) int
    dfs = func(cur, length int) int {
        count := 0
        if length >= m {
            count = 1
        }
        if length == n {
            return count
        }

        visited[cur] = true
        for nxt := 1; nxt <= 9; nxt++ {
            mid := skip[cur][nxt]
            if !visited[nxt] && (mid == 0 || visited[mid]) {
                count += dfs(nxt, length+1)
            }
        }
        visited[cur] = false
        return count
    }

    return dfs(1, 1)*4 + dfs(2, 1)*4 + dfs(5, 1)
}
```

```kotlin
class Solution {
    fun numberOfPatterns(m: Int, n: Int): Int {
        if (m > n) {
            return 0
        }

        val skip = Array(10) { IntArray(10) }
        skip[1][3] = 2; skip[3][1] = 2
        skip[4][6] = 5; skip[6][4] = 5
        skip[7][9] = 8; skip[9][7] = 8
        skip[1][7] = 4; skip[7][1] = 4
        skip[2][8] = 5; skip[8][2] = 5
        skip[3][9] = 6; skip[9][3] = 6
        skip[1][9] = 5; skip[9][1] = 5; skip[3][7] = 5; skip[7][3] = 5

        val visited = BooleanArray(10)

        fun dfs(cur: Int, length: Int): Int {
            var count = if (length >= m) 1 else 0
            if (length == n) {
                return count
            }

            visited[cur] = true
            for (nxt in 1..9) {
                val mid = skip[cur][nxt]
                if (!visited[nxt] && (mid == 0 || visited[mid])) {
                    count += dfs(nxt, length + 1)
                }
            }
            visited[cur] = false
            return count
        }

        return dfs(1, 1) * 4 + dfs(2, 1) * 4 + dfs(5, 1)
    }
}
```

```swift
class Solution {
    func numberOfPatterns(_ m: Int, _ n: Int) -> Int {
        if m > n {
            return 0
        }

        var skip = Array(repeating: Array(repeating: 0, count: 10), count: 10)
        skip[1][3] = 2; skip[3][1] = 2
        skip[4][6] = 5; skip[6][4] = 5
        skip[7][9] = 8; skip[9][7] = 8
        skip[1][7] = 4; skip[7][1] = 4
        skip[2][8] = 5; skip[8][2] = 5
        skip[3][9] = 6; skip[9][3] = 6
        skip[1][9] = 5; skip[9][1] = 5; skip[3][7] = 5; skip[7][3] = 5

        var visited = [Bool](repeating: false, count: 10)

        func dfs(_ cur: Int, _ length: Int) -> Int {
            var count = length >= m ? 1 : 0
            if length == n {
                return count
            }

            visited[cur] = true
            for nxt in 1...9 {
                let mid = skip[cur][nxt]
                if !visited[nxt] && (mid == 0 || visited[mid]) {
                    count += dfs(nxt, length + 1)
                }
            }
            visited[cur] = false
            return count
        }

        return dfs(1, 1) * 4 + dfs(2, 1) * 4 + dfs(5, 1)
    }
}
```

```rust
impl Solution {
    pub fn number_of_patterns(m: i32, n: i32) -> i32 {
        if m > n {
            return 0;
        }

        let mut skip = [[0usize; 10]; 10];
        skip[1][3] = 2; skip[3][1] = 2;
        skip[4][6] = 5; skip[6][4] = 5;
        skip[7][9] = 8; skip[9][7] = 8;
        skip[1][7] = 4; skip[7][1] = 4;
        skip[2][8] = 5; skip[8][2] = 5;
        skip[3][9] = 6; skip[9][3] = 6;
        skip[1][9] = 5; skip[9][1] = 5; skip[3][7] = 5; skip[7][3] = 5;

        let mut visited = [false; 10];
        Self::dfs(1, 1, m, n, &skip, &mut visited) * 4
            + Self::dfs(2, 1, m, n, &skip, &mut visited) * 4
            + Self::dfs(5, 1, m, n, &skip, &mut visited)
    }

    fn dfs(
        cur: usize,
        length: i32,
        m: i32,
        n: i32,
        skip: &[[usize; 10]; 10],
        visited: &mut [bool; 10],
    ) -> i32 {
        let mut count = if length >= m { 1 } else { 0 };
        if length == n {
            return count;
        }

        visited[cur] = true;
        for nxt in 1..=9 {
            let mid = skip[cur][nxt];
            if !visited[nxt] && (mid == 0 || visited[mid]) {
                count += Self::dfs(nxt, length + 1, m, n, skip, visited);
            }
        }
        visited[cur] = false;
        count
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} m
     * @param {number} n
     * @return {number}
     */
    numberOfPatterns(m: number, n: number): number {
        if (m > n) {
            return 0;
        }

        const skip: number[][] = Array.from({ length: 10 }, () =>
            new Array(10).fill(0),
        );
        skip[1][3] = skip[3][1] = 2;
        skip[4][6] = skip[6][4] = 5;
        skip[7][9] = skip[9][7] = 8;
        skip[1][7] = skip[7][1] = 4;
        skip[2][8] = skip[8][2] = 5;
        skip[3][9] = skip[9][3] = 6;
        skip[1][9] = skip[9][1] = skip[3][7] = skip[7][3] = 5;

        const visited: boolean[] = new Array(10).fill(false);

        const dfs = (cur: number, length: number): number => {
            let count = length >= m ? 1 : 0;
            if (length === n) {
                return count;
            }

            visited[cur] = true;
            for (let nxt = 1; nxt <= 9; nxt++) {
                const mid = skip[cur][nxt];
                if (!visited[nxt] && (mid === 0 || visited[mid])) {
                    count += dfs(nxt, length + 1);
                }
            }
            visited[cur] = false;
            return count;
        };

        return dfs(1, 1) * 4 + dfs(2, 1) * 4 + dfs(5, 1);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(K!)$
- Space complexity: $O(K)$

> Where $K = 9$ is the number of keys on the lock screen (or $O(1)$ since the grid size is fixed at $3 \times 3$).

---

## 2. Dynamic Programming (Top-Down)

### Intuition

Two different partial paths that have visited the exact same set of keys and end at the same current key `cur` always have the same number of valid continuations. For example, `1 -> 2 -> 5` and `2 -> 1 -> 5` leave the exact same remaining keys and constraints.

Since there are only `9` keys, we can represent the visited set as a 9-bit integer `mask` (bit `k - 1` indicates whether key `k` has been visited). Notice that the current pattern length is determined uniquely by the number of set bits in `mask`, so `(cur, mask)` completely defines the subproblem—reducing the search space to at most `9 * 512 = 4608` states.

### Algorithm

1. If `m > n`, return `0`.
2. Build the `10 x 10` `skip` table and a `10 x 512` `memo` table initialized to `-1`.
3. Define `dfs(cur, mask, length)` where bit `cur - 1` is already set in `mask`:
    - If `memo[cur][mask] != -1`, return `memo[cur][mask]`.
    - Set `count = 1` if `length >= m`, else `0`.
    - If `length < n`, iterate `nxt` from `1` to `9`:
        - Let `bit = 1 << (nxt - 1)` and `mid = skip[cur][nxt]`.
        - If `(mask & bit) == 0` and (`mid == 0` or `(mask & (1 << (mid - 1))) != 0`), add `dfs(nxt, mask | bit, length + 1)` to `count`.
    - Store `memo[cur][mask] = count` and return `count`.
4. Return `dfs(1, 1 << 0, 1) * 4 + dfs(2, 1 << 1, 1) * 4 + dfs(5, 1 << 4, 1)`.

::tabs-start

```python
class Solution:
    def numberOfPatterns(self, m: int, n: int) -> int:
        if m > n:
            return 0

        skip = [[0] * 10 for _ in range(10)]
        skip[1][3] = skip[3][1] = 2
        skip[4][6] = skip[6][4] = 5
        skip[7][9] = skip[9][7] = 8
        skip[1][7] = skip[7][1] = 4
        skip[2][8] = skip[8][2] = 5
        skip[3][9] = skip[9][3] = 6
        skip[1][9] = skip[9][1] = skip[3][7] = skip[7][3] = 5

        memo = [[-1] * (1 << 9) for _ in range(10)]

        def dfs(cur: int, mask: int, length: int) -> int:
            if memo[cur][mask] != -1:
                return memo[cur][mask]

            count = 1 if length >= m else 0
            if length < n:
                for nxt in range(1, 10):
                    bit = 1 << (nxt - 1)
                    mid = skip[cur][nxt]
                    if not (mask & bit) and (mid == 0 or (mask & (1 << (mid - 1)))):
                        count += dfs(nxt, mask | bit, length + 1)

            memo[cur][mask] = count
            return count

        return (
            dfs(1, 1 << 0, 1) * 4
            + dfs(2, 1 << 1, 1) * 4
            + dfs(5, 1 << 4, 1)
        )
```

```java
public class Solution {
    public int numberOfPatterns(int m, int n) {
        if (m > n) {
            return 0;
        }

        int[][] skip = new int[10][10];
        skip[1][3] = skip[3][1] = 2;
        skip[4][6] = skip[6][4] = 5;
        skip[7][9] = skip[9][7] = 8;
        skip[1][7] = skip[7][1] = 4;
        skip[2][8] = skip[8][2] = 5;
        skip[3][9] = skip[9][3] = 6;
        skip[1][9] = skip[9][1] = skip[3][7] = skip[7][3] = 5;

        int[][] memo = new int[10][1 << 9];
        for (int[] row : memo) {
            Arrays.fill(row, -1);
        }

        return dfs(1, 1 << 0, 1, m, n, skip, memo) * 4 +
               dfs(2, 1 << 1, 1, m, n, skip, memo) * 4 +
               dfs(5, 1 << 4, 1, m, n, skip, memo);
    }

    private int dfs(int cur, int mask, int length, int m, int n, int[][] skip, int[][] memo) {
        if (memo[cur][mask] != -1) {
            return memo[cur][mask];
        }

        int count = (length >= m) ? 1 : 0;
        if (length < n) {
            for (int nxt = 1; nxt <= 9; nxt++) {
                int bit = 1 << (nxt - 1);
                int mid = skip[cur][nxt];
                if ((mask & bit) == 0 && (mid == 0 || (mask & (1 << (mid - 1))) != 0)) {
                    count += dfs(nxt, mask | bit, length + 1, m, n, skip, memo);
                }
            }
        }

        memo[cur][mask] = count;
        return count;
    }
}
```

```cpp
class Solution {
public:
    int numberOfPatterns(int m, int n) {
        if (m > n) {
            return 0;
        }

        int skip[10][10] = {};
        skip[1][3] = skip[3][1] = 2;
        skip[4][6] = skip[6][4] = 5;
        skip[7][9] = skip[9][7] = 8;
        skip[1][7] = skip[7][1] = 4;
        skip[2][8] = skip[8][2] = 5;
        skip[3][9] = skip[9][3] = 6;
        skip[1][9] = skip[9][1] = skip[3][7] = skip[7][3] = 5;

        vector<vector<int>> memo(10, vector<int>(1 << 9, -1));
        return dfs(1, 1 << 0, 1, m, n, skip, memo) * 4 +
               dfs(2, 1 << 1, 1, m, n, skip, memo) * 4 +
               dfs(5, 1 << 4, 1, m, n, skip, memo);
    }

private:
    int dfs(
        int cur,
        int mask,
        int length,
        int m,
        int n,
        int skip[10][10],
        vector<vector<int>>& memo
    ) {
        if (memo[cur][mask] != -1) {
            return memo[cur][mask];
        }

        int count = (length >= m) ? 1 : 0;
        if (length < n) {
            for (int nxt = 1; nxt <= 9; nxt++) {
                int bit = 1 << (nxt - 1);
                int mid = skip[cur][nxt];
                if ((mask & bit) == 0 && (mid == 0 || (mask & (1 << (mid - 1))) != 0)) {
                    count += dfs(nxt, mask | bit, length + 1, m, n, skip, memo);
                }
            }
        }

        return memo[cur][mask] = count;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} m
     * @param {number} n
     * @return {number}
     */
    numberOfPatterns(m, n) {
        if (m > n) {
            return 0;
        }

        const skip = Array.from({ length: 10 }, () => new Array(10).fill(0));
        skip[1][3] = skip[3][1] = 2;
        skip[4][6] = skip[6][4] = 5;
        skip[7][9] = skip[9][7] = 8;
        skip[1][7] = skip[7][1] = 4;
        skip[2][8] = skip[8][2] = 5;
        skip[3][9] = skip[9][3] = 6;
        skip[1][9] = skip[9][1] = skip[3][7] = skip[7][3] = 5;

        const memo = Array.from({ length: 10 }, () => new Int32Array(1 << 9).fill(-1));

        const dfs = (cur, mask, length) => {
            if (memo[cur][mask] !== -1) {
                return memo[cur][mask];
            }

            let count = length >= m ? 1 : 0;
            if (length < n) {
                for (let nxt = 1; nxt <= 9; nxt++) {
                    const bit = 1 << (nxt - 1);
                    const mid = skip[cur][nxt];
                    if ((mask & bit) === 0 && (mid === 0 || (mask & (1 << (mid - 1))) !== 0)) {
                        count += dfs(nxt, mask | bit, length + 1);
                    }
                }
            }

            memo[cur][mask] = count;
            return count;
        };

        return dfs(1, 1 << 0, 1) * 4 + dfs(2, 1 << 1, 1) * 4 + dfs(5, 1 << 4, 1);
    }
}
```

```csharp
public class Solution {
    public int NumberOfPatterns(int m, int n) {
        if (m > n) {
            return 0;
        }

        int[,] skip = new int[10, 10];
        skip[1, 3] = skip[3, 1] = 2;
        skip[4, 6] = skip[6, 4] = 5;
        skip[7, 9] = skip[9, 7] = 8;
        skip[1, 7] = skip[7, 1] = 4;
        skip[2, 8] = skip[8, 2] = 5;
        skip[3, 9] = skip[9, 3] = 6;
        skip[1, 9] = skip[9, 1] = skip[3, 7] = skip[7, 3] = 5;

        int[,] memo = new int[10, 1 << 9];
        for (int i = 0; i < 10; i++) {
            for (int j = 0; j < (1 << 9); j++) {
                memo[i, j] = -1;
            }
        }

        return Dfs(1, 1 << 0, 1, m, n, skip, memo) * 4 +
               Dfs(2, 1 << 1, 1, m, n, skip, memo) * 4 +
               Dfs(5, 1 << 4, 1, m, n, skip, memo);
    }

    private int Dfs(int cur, int mask, int length, int m, int n, int[,] skip, int[,] memo) {
        if (memo[cur, mask] != -1) {
            return memo[cur, mask];
        }

        int count = length >= m ? 1 : 0;
        if (length < n) {
            for (int nxt = 1; nxt <= 9; nxt++) {
                int bit = 1 << (nxt - 1);
                int mid = skip[cur, nxt];
                if ((mask & bit) == 0 && (mid == 0 || (mask & (1 << (mid - 1))) != 0)) {
                    count += Dfs(nxt, mask | bit, length + 1, m, n, skip, memo);
                }
            }
        }

        memo[cur, mask] = count;
        return count;
    }
}
```

```go
func numberOfPatterns(m int, n int) int {
    if m > n {
        return 0
    }

    var skip [10][10]int
    skip[1][3], skip[3][1] = 2, 2
    skip[4][6], skip[6][4] = 5, 5
    skip[7][9], skip[9][7] = 8, 8
    skip[1][7], skip[7][1] = 4, 4
    skip[2][8], skip[8][2] = 5, 5
    skip[3][9], skip[9][3] = 6, 6
    skip[1][9], skip[9][1], skip[3][7], skip[7][3] = 5, 5, 5, 5

    var memo [10][1 << 9]int
    for i := range memo {
        for j := range memo[i] {
            memo[i][j] = -1
        }
    }

    var dfs func(cur, mask, length int) int
    dfs = func(cur, mask, length int) int {
        if memo[cur][mask] != -1 {
            return memo[cur][mask]
        }

        count := 0
        if length >= m {
            count = 1
        }
        if length < n {
            for nxt := 1; nxt <= 9; nxt++ {
                bit := 1 << (nxt - 1)
                mid := skip[cur][nxt]
                if mask&bit == 0 && (mid == 0 || mask&(1<<(mid-1)) != 0) {
                    count += dfs(nxt, mask|bit, length+1)
                }
            }
        }

        memo[cur][mask] = count
        return count
    }

    return dfs(1, 1<<0, 1)*4 + dfs(2, 1<<1, 1)*4 + dfs(5, 1<<4, 1)
}
```

```kotlin
class Solution {
    fun numberOfPatterns(m: Int, n: Int): Int {
        if (m > n) {
            return 0
        }

        val skip = Array(10) { IntArray(10) }
        skip[1][3] = 2; skip[3][1] = 2
        skip[4][6] = 5; skip[6][4] = 5
        skip[7][9] = 8; skip[9][7] = 8
        skip[1][7] = 4; skip[7][1] = 4
        skip[2][8] = 5; skip[8][2] = 5
        skip[3][9] = 6; skip[9][3] = 6
        skip[1][9] = 5; skip[9][1] = 5; skip[3][7] = 5; skip[7][3] = 5

        val memo = Array(10) { IntArray(1 shl 9) { -1 } }

        fun dfs(cur: Int, mask: Int, length: Int): Int {
            if (memo[cur][mask] != -1) {
                return memo[cur][mask]
            }

            var count = if (length >= m) 1 else 0
            if (length < n) {
                for (nxt in 1..9) {
                    val bit = 1 shl (nxt - 1)
                    val mid = skip[cur][nxt]
                    if ((mask and bit) == 0 && (mid == 0 || (mask and (1 shl (mid - 1))) != 0)) {
                        count += dfs(nxt, mask or bit, length + 1)
                    }
                }
            }

            memo[cur][mask] = count
            return count
        }

        return dfs(1, 1 shl 0, 1) * 4 + dfs(2, 1 shl 1, 1) * 4 + dfs(5, 1 shl 4, 1)
    }
}
```

```swift
class Solution {
    func numberOfPatterns(_ m: Int, _ n: Int) -> Int {
        if m > n {
            return 0
        }

        var skip = Array(repeating: Array(repeating: 0, count: 10), count: 10)
        skip[1][3] = 2; skip[3][1] = 2
        skip[4][6] = 5; skip[6][4] = 5
        skip[7][9] = 8; skip[9][7] = 8
        skip[1][7] = 4; skip[7][1] = 4
        skip[2][8] = 5; skip[8][2] = 5
        skip[3][9] = 6; skip[9][3] = 6
        skip[1][9] = 5; skip[9][1] = 5; skip[3][7] = 5; skip[7][3] = 5

        var memo = Array(repeating: Array(repeating: -1, count: 1 << 9), count: 10)

        func dfs(_ cur: Int, _ mask: Int, _ length: Int) -> Int {
            if memo[cur][mask] != -1 {
                return memo[cur][mask]
            }

            var count = length >= m ? 1 : 0
            if length < n {
                for nxt in 1...9 {
                    let bit = 1 << (nxt - 1)
                    let mid = skip[cur][nxt]
                    if (mask & bit) == 0 && (mid == 0 || (mask & (1 << (mid - 1))) != 0) {
                        count += dfs(nxt, mask | bit, length + 1)
                    }
                }
            }

            memo[cur][mask] = count
            return count
        }

        return dfs(1, 1 << 0, 1) * 4 + dfs(2, 1 << 1, 1) * 4 + dfs(5, 1 << 4, 1)
    }
}
```

```rust
impl Solution {
    pub fn number_of_patterns(m: i32, n: i32) -> i32 {
        if m > n {
            return 0;
        }

        let mut skip = [[0usize; 10]; 10];
        skip[1][3] = 2; skip[3][1] = 2;
        skip[4][6] = 5; skip[6][4] = 5;
        skip[7][9] = 8; skip[9][7] = 8;
        skip[1][7] = 4; skip[7][1] = 4;
        skip[2][8] = 5; skip[8][2] = 5;
        skip[3][9] = 6; skip[9][3] = 6;
        skip[1][9] = 5; skip[9][1] = 5; skip[3][7] = 5; skip[7][3] = 5;

        let mut memo = [[-1i32; 1 << 9]; 10];
        Self::dfs(1, 1 << 0, 1, m, n, &skip, &mut memo) * 4
            + Self::dfs(2, 1 << 1, 1, m, n, &skip, &mut memo) * 4
            + Self::dfs(5, 1 << 4, 1, m, n, &skip, &mut memo)
    }

    fn dfs(
        cur: usize,
        mask: usize,
        length: i32,
        m: i32,
        n: i32,
        skip: &[[usize; 10]; 10],
        memo: &mut [[i32; 1 << 9]; 10],
    ) -> i32 {
        if memo[cur][mask] != -1 {
            return memo[cur][mask];
        }

        let mut count = if length >= m { 1 } else { 0 };
        if length < n {
            for nxt in 1..=9 {
                let bit = 1 << (nxt - 1);
                let mid = skip[cur][nxt];
                if (mask & bit) == 0 && (mid == 0 || (mask & (1 << (mid - 1))) != 0) {
                    count += Self::dfs(nxt, mask | bit, length + 1, m, n, skip, memo);
                }
            }
        }

        memo[cur][mask] = count;
        count
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} m
     * @param {number} n
     * @return {number}
     */
    numberOfPatterns(m: number, n: number): number {
        if (m > n) {
            return 0;
        }

        const skip: number[][] = Array.from({ length: 10 }, () =>
            new Array(10).fill(0),
        );
        skip[1][3] = skip[3][1] = 2;
        skip[4][6] = skip[6][4] = 5;
        skip[7][9] = skip[9][7] = 8;
        skip[1][7] = skip[7][1] = 4;
        skip[2][8] = skip[8][2] = 5;
        skip[3][9] = skip[9][3] = 6;
        skip[1][9] = skip[9][1] = skip[3][7] = skip[7][3] = 5;

        const memo: Int32Array[] = Array.from({ length: 10 }, () =>
            new Int32Array(1 << 9).fill(-1),
        );

        const dfs = (cur: number, mask: number, length: number): number => {
            if (memo[cur][mask] !== -1) {
                return memo[cur][mask];
            }

            let count = length >= m ? 1 : 0;
            if (length < n) {
                for (let nxt = 1; nxt <= 9; nxt++) {
                    const bit = 1 << (nxt - 1);
                    const mid = skip[cur][nxt];
                    if ((mask & bit) === 0 && (mid === 0 || (mask & (1 << (mid - 1))) !== 0)) {
                        count += dfs(nxt, mask | bit, length + 1);
                    }
                }
            }

            memo[cur][mask] = count;
            return count;
        };

        return dfs(1, 1 << 0, 1) * 4 + dfs(2, 1 << 1, 1) * 4 + dfs(5, 1 << 4, 1);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(K^2 \cdot 2^K)$
- Space complexity: $O(K \cdot 2^K)$

> Where $K = 9$ is the number of keys on the lock screen (effectively $O(1)$ for the fixed $3 \times 3$ grid, with at most $9 \cdot 2^9$ DP states and $9$ transitions per state).

---

## 3. Dynamic Programming (Bottom-Up)

### Intuition

We can eliminate recursion altogether by tabulating `dp[mask][cur]`, the number of valid unlock patterns that have visited the exact set of 0-indexed keys in `mask` and currently end at key `cur`.

Every transition adds one unvisited key `nxt`, producing `mask | (1 << nxt) > mask`. Because the next mask is always strictly greater than the current mask, iterating `mask` from `1` up to `511` processes all states in topological order. Whenever the number of set bits in `mask` lies in `[m, n]`, we add `dp[mask][cur]` directly to our answer.

### Algorithm

1. If `m > n`, return `0`.
2. Build a `9 x 9` `skip` table initialized to `-1` for 0-indexed keys `0..8` and populate the 8 pairs that pass through a middle key.
3. Precompute `popcount[mask]` for `0 <= mask < 512` using `popcount[mask] = popcount[mask >> 1] + (mask & 1)`.
4. Allocate `dp[512][9]` initialized to `0`, and set `dp[1 << i][i] = 1` for `0 <= i < 9`.
5. Initialize `res = 0`. Iterate `mask` from `1` to `511`:
    - Let `length = popcount[mask]`. If `length > n`, continue.
    - For `cur` from `0` to `8`:
        - Let `ways = dp[mask][cur]`. If `ways == 0`, continue.
        - If `length >= m`, add `ways` to `res`.
        - If `length == n`, continue.
        - For `nxt` from `0` to `8`:
            - If `(mask & (1 << nxt)) != 0`, continue.
            - Let `mid = skip[cur][nxt]`.
            - If `mid == -1` or `(mask & (1 << mid)) != 0`, add `ways` to `dp[mask | (1 << nxt)][nxt]`.
6. Return `res`.

::tabs-start

```python
class Solution:
    def numberOfPatterns(self, m: int, n: int) -> int:
        if m > n:
            return 0

        skip = [[-1] * 9 for _ in range(9)]
        skip[0][2] = skip[2][0] = 1
        skip[3][5] = skip[5][3] = 4
        skip[6][8] = skip[8][6] = 7
        skip[0][6] = skip[6][0] = 3
        skip[1][7] = skip[7][1] = 4
        skip[2][8] = skip[8][2] = 5
        skip[0][8] = skip[8][0] = skip[2][6] = skip[6][2] = 4

        total_masks = 1 << 9
        popcount = [0] * total_masks
        for mask in range(1, total_masks):
            popcount[mask] = popcount[mask >> 1] + (mask & 1)

        dp = [[0] * 9 for _ in range(total_masks)]
        for i in range(9):
            dp[1 << i][i] = 1

        res = 0
        for mask in range(1, total_masks):
            length = popcount[mask]
            if length > n:
                continue
            for cur in range(9):
                ways = dp[mask][cur]
                if ways == 0:
                    continue
                if length >= m:
                    res += ways
                if length == n:
                    continue
                for nxt in range(9):
                    if mask & (1 << nxt):
                        continue
                    mid = skip[cur][nxt]
                    if mid == -1 or (mask & (1 << mid)):
                        dp[mask | (1 << nxt)][nxt] += ways

        return res
```

```java
public class Solution {
    public int numberOfPatterns(int m, int n) {
        if (m > n) {
            return 0;
        }

        int[][] skip = new int[9][9];
        for (int[] row : skip) {
            Arrays.fill(row, -1);
        }
        skip[0][2] = skip[2][0] = 1;
        skip[3][5] = skip[5][3] = 4;
        skip[6][8] = skip[8][6] = 7;
        skip[0][6] = skip[6][0] = 3;
        skip[1][7] = skip[7][1] = 4;
        skip[2][8] = skip[8][2] = 5;
        skip[0][8] = skip[8][0] = skip[2][6] = skip[6][2] = 4;

        int totalMasks = 1 << 9;
        int[] popcount = new int[totalMasks];
        for (int mask = 1; mask < totalMasks; mask++) {
            popcount[mask] = popcount[mask >> 1] + (mask & 1);
        }

        int[][] dp = new int[totalMasks][9];
        for (int i = 0; i < 9; i++) {
            dp[1 << i][i] = 1;
        }

        int res = 0;
        for (int mask = 1; mask < totalMasks; mask++) {
            int length = popcount[mask];
            if (length > n) {
                continue;
            }
            for (int cur = 0; cur < 9; cur++) {
                int ways = dp[mask][cur];
                if (ways == 0) {
                    continue;
                }
                if (length >= m) {
                    res += ways;
                }
                if (length == n) {
                    continue;
                }
                for (int nxt = 0; nxt < 9; nxt++) {
                    if ((mask & (1 << nxt)) != 0) {
                        continue;
                    }
                    int mid = skip[cur][nxt];
                    if (mid == -1 || (mask & (1 << mid)) != 0) {
                        dp[mask | (1 << nxt)][nxt] += ways;
                    }
                }
            }
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int numberOfPatterns(int m, int n) {
        if (m > n) {
            return 0;
        }

        int skip[9][9];
        for (int i = 0; i < 9; i++) {
            for (int j = 0; j < 9; j++) {
                skip[i][j] = -1;
            }
        }
        skip[0][2] = skip[2][0] = 1;
        skip[3][5] = skip[5][3] = 4;
        skip[6][8] = skip[8][6] = 7;
        skip[0][6] = skip[6][0] = 3;
        skip[1][7] = skip[7][1] = 4;
        skip[2][8] = skip[8][2] = 5;
        skip[0][8] = skip[8][0] = skip[2][6] = skip[6][2] = 4;

        const int totalMasks = 1 << 9;
        int popcount[totalMasks] = {};
        for (int mask = 1; mask < totalMasks; mask++) {
            popcount[mask] = popcount[mask >> 1] + (mask & 1);
        }

        int dp[totalMasks][9] = {};
        for (int i = 0; i < 9; i++) {
            dp[1 << i][i] = 1;
        }

        int res = 0;
        for (int mask = 1; mask < totalMasks; mask++) {
            int length = popcount[mask];
            if (length > n) {
                continue;
            }
            for (int cur = 0; cur < 9; cur++) {
                int ways = dp[mask][cur];
                if (ways == 0) {
                    continue;
                }
                if (length >= m) {
                    res += ways;
                }
                if (length == n) {
                    continue;
                }
                for (int nxt = 0; nxt < 9; nxt++) {
                    if (mask & (1 << nxt)) {
                        continue;
                    }
                    int mid = skip[cur][nxt];
                    if (mid == -1 || (mask & (1 << mid))) {
                        dp[mask | (1 << nxt)][nxt] += ways;
                    }
                }
            }
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} m
     * @param {number} n
     * @return {number}
     */
    numberOfPatterns(m, n) {
        if (m > n) {
            return 0;
        }

        const skip = Array.from({ length: 9 }, () => new Array(9).fill(-1));
        skip[0][2] = skip[2][0] = 1;
        skip[3][5] = skip[5][3] = 4;
        skip[6][8] = skip[8][6] = 7;
        skip[0][6] = skip[6][0] = 3;
        skip[1][7] = skip[7][1] = 4;
        skip[2][8] = skip[8][2] = 5;
        skip[0][8] = skip[8][0] = skip[2][6] = skip[6][2] = 4;

        const totalMasks = 1 << 9;
        const popcount = new Int32Array(totalMasks);
        for (let mask = 1; mask < totalMasks; mask++) {
            popcount[mask] = popcount[mask >> 1] + (mask & 1);
        }

        const dp = Array.from({ length: totalMasks }, () => new Int32Array(9));
        for (let i = 0; i < 9; i++) {
            dp[1 << i][i] = 1;
        }

        let res = 0;
        for (let mask = 1; mask < totalMasks; mask++) {
            const length = popcount[mask];
            if (length > n) {
                continue;
            }
            for (let cur = 0; cur < 9; cur++) {
                const ways = dp[mask][cur];
                if (ways === 0) {
                    continue;
                }
                if (length >= m) {
                    res += ways;
                }
                if (length === n) {
                    continue;
                }
                for (let nxt = 0; nxt < 9; nxt++) {
                    if (mask & (1 << nxt)) {
                        continue;
                    }
                    const mid = skip[cur][nxt];
                    if (mid === -1 || (mask & (1 << mid)) !== 0) {
                        dp[mask | (1 << nxt)][nxt] += ways;
                    }
                }
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int NumberOfPatterns(int m, int n) {
        if (m > n) {
            return 0;
        }

        int[,] skip = new int[9, 9];
        for (int i = 0; i < 9; i++) {
            for (int j = 0; j < 9; j++) {
                skip[i, j] = -1;
            }
        }
        skip[0, 2] = skip[2, 0] = 1;
        skip[3, 5] = skip[5, 3] = 4;
        skip[6, 8] = skip[8, 6] = 7;
        skip[0, 6] = skip[6, 0] = 3;
        skip[1, 7] = skip[7, 1] = 4;
        skip[2, 8] = skip[8, 2] = 5;
        skip[0, 8] = skip[8, 0] = skip[2, 6] = skip[6, 2] = 4;

        int totalMasks = 1 << 9;
        int[] popcount = new int[totalMasks];
        for (int mask = 1; mask < totalMasks; mask++) {
            popcount[mask] = popcount[mask >> 1] + (mask & 1);
        }

        int[,] dp = new int[totalMasks, 9];
        for (int i = 0; i < 9; i++) {
            dp[1 << i, i] = 1;
        }

        int res = 0;
        for (int mask = 1; mask < totalMasks; mask++) {
            int length = popcount[mask];
            if (length > n) {
                continue;
            }
            for (int cur = 0; cur < 9; cur++) {
                int ways = dp[mask, cur];
                if (ways == 0) {
                    continue;
                }
                if (length >= m) {
                    res += ways;
                }
                if (length == n) {
                    continue;
                }
                for (int nxt = 0; nxt < 9; nxt++) {
                    if ((mask & (1 << nxt)) != 0) {
                        continue;
                    }
                    int mid = skip[cur, nxt];
                    if (mid == -1 || (mask & (1 << mid)) != 0) {
                        dp[mask | (1 << nxt), nxt] += ways;
                    }
                }
            }
        }

        return res;
    }
}
```

```go
func numberOfPatterns(m int, n int) int {
    if m > n {
        return 0
    }

    var skip [9][9]int
    for i := 0; i < 9; i++ {
        for j := 0; j < 9; j++ {
            skip[i][j] = -1
        }
    }
    skip[0][2], skip[2][0] = 1, 1
    skip[3][5], skip[5][3] = 4, 4
    skip[6][8], skip[8][6] = 7, 7
    skip[0][6], skip[6][0] = 3, 3
    skip[1][7], skip[7][1] = 4, 4
    skip[2][8], skip[8][2] = 5, 5
    skip[0][8], skip[8][0], skip[2][6], skip[6][2] = 4, 4, 4, 4

    const totalMasks = 1 << 9
    var popcount [totalMasks]int
    for mask := 1; mask < totalMasks; mask++ {
        popcount[mask] = popcount[mask>>1] + (mask & 1)
    }

    var dp [totalMasks][9]int
    for i := 0; i < 9; i++ {
        dp[1<<i][i] = 1
    }

    res := 0
    for mask := 1; mask < totalMasks; mask++ {
        length := popcount[mask]
        if length > n {
            continue
        }
        for cur := 0; cur < 9; cur++ {
            ways := dp[mask][cur]
            if ways == 0 {
                continue
            }
            if length >= m {
                res += ways
            }
            if length == n {
                continue
            }
            for nxt := 0; nxt < 9; nxt++ {
                if mask&(1<<nxt) != 0 {
                    continue
                }
                mid := skip[cur][nxt]
                if mid == -1 || mask&(1<<mid) != 0 {
                    dp[mask|(1<<nxt)][nxt] += ways
                }
            }
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun numberOfPatterns(m: Int, n: Int): Int {
        if (m > n) {
            return 0
        }

        val skip = Array(9) { IntArray(9) { -1 } }
        skip[0][2] = 1; skip[2][0] = 1
        skip[3][5] = 4; skip[5][3] = 4
        skip[6][8] = 7; skip[8][6] = 7
        skip[0][6] = 3; skip[6][0] = 3
        skip[1][7] = 4; skip[7][1] = 4
        skip[2][8] = 5; skip[8][2] = 5
        skip[0][8] = 4; skip[8][0] = 4; skip[2][6] = 4; skip[6][2] = 4

        val totalMasks = 1 shl 9
        val popcount = IntArray(totalMasks)
        for (mask in 1 until totalMasks) {
            popcount[mask] = popcount[mask shr 1] + (mask and 1)
        }

        val dp = Array(totalMasks) { IntArray(9) }
        for (i in 0 until 9) {
            dp[1 shl i][i] = 1
        }

        var res = 0
        for (mask in 1 until totalMasks) {
            val length = popcount[mask]
            if (length > n) {
                continue
            }
            for (cur in 0 until 9) {
                val ways = dp[mask][cur]
                if (ways == 0) {
                    continue
                }
                if (length >= m) {
                    res += ways
                }
                if (length == n) {
                    continue
                }
                for (nxt in 0 until 9) {
                    if ((mask and (1 shl nxt)) != 0) {
                        continue
                    }
                    val mid = skip[cur][nxt]
                    if (mid == -1 || (mask and (1 shl mid)) != 0) {
                        dp[mask or (1 shl nxt)][nxt] += ways
                    }
                }
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func numberOfPatterns(_ m: Int, _ n: Int) -> Int {
        if m > n {
            return 0
        }

        var skip = Array(repeating: Array(repeating: -1, count: 9), count: 9)
        skip[0][2] = 1; skip[2][0] = 1
        skip[3][5] = 4; skip[5][3] = 4
        skip[6][8] = 7; skip[8][6] = 7
        skip[0][6] = 3; skip[6][0] = 3
        skip[1][7] = 4; skip[7][1] = 4
        skip[2][8] = 5; skip[8][2] = 5
        skip[0][8] = 4; skip[8][0] = 4; skip[2][6] = 4; skip[6][2] = 4

        let totalMasks = 1 << 9
        var popcount = [Int](repeating: 0, count: totalMasks)
        for mask in 1..<totalMasks {
            popcount[mask] = popcount[mask >> 1] + (mask & 1)
        }

        var dp = Array(repeating: Array(repeating: 0, count: 9), count: totalMasks)
        for i in 0..<9 {
            dp[1 << i][i] = 1
        }

        var res = 0
        for mask in 1..<totalMasks {
            let length = popcount[mask]
            if length > n {
                continue
            }
            for cur in 0..<9 {
                let ways = dp[mask][cur]
                if ways == 0 {
                    continue
                }
                if length >= m {
                    res += ways
                }
                if length == n {
                    continue
                }
                for nxt in 0..<9 {
                    if (mask & (1 << nxt)) != 0 {
                        continue
                    }
                    let mid = skip[cur][nxt]
                    if mid == -1 || (mask & (1 << mid)) != 0 {
                        dp[mask | (1 << nxt)][nxt] += ways
                    }
                }
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn number_of_patterns(m: i32, n: i32) -> i32 {
        if m > n {
            return 0;
        }

        let mut skip = [[-1i32; 9]; 9];
        skip[0][2] = 1; skip[2][0] = 1;
        skip[3][5] = 4; skip[5][3] = 4;
        skip[6][8] = 7; skip[8][6] = 7;
        skip[0][6] = 3; skip[6][0] = 3;
        skip[1][7] = 4; skip[7][1] = 4;
        skip[2][8] = 5; skip[8][2] = 5;
        skip[0][8] = 4; skip[8][0] = 4; skip[2][6] = 4; skip[6][2] = 4;

        const TOTAL_MASKS: usize = 1 << 9;
        let mut popcount = [0i32; TOTAL_MASKS];
        for mask in 1..TOTAL_MASKS {
            popcount[mask] = popcount[mask >> 1] + (mask as i32 & 1);
        }

        let mut dp = [[0i32; 9]; TOTAL_MASKS];
        for i in 0..9 {
            dp[1 << i][i] = 1;
        }

        let mut res = 0;
        for mask in 1..TOTAL_MASKS {
            let length = popcount[mask];
            if length > n {
                continue;
            }
            for cur in 0..9 {
                let ways = dp[mask][cur];
                if ways == 0 {
                    continue;
                }
                if length >= m {
                    res += ways;
                }
                if length == n {
                    continue;
                }
                for nxt in 0..9 {
                    if (mask & (1 << nxt)) != 0 {
                        continue;
                    }
                    let mid = skip[cur][nxt];
                    if mid == -1 || (mask & (1 << (mid as usize))) != 0 {
                        dp[mask | (1 << nxt)][nxt] += ways;
                    }
                }
            }
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} m
     * @param {number} n
     * @return {number}
     */
    numberOfPatterns(m: number, n: number): number {
        if (m > n) {
            return 0;
        }

        const skip: number[][] = Array.from({ length: 9 }, () =>
            new Array(9).fill(-1),
        );
        skip[0][2] = skip[2][0] = 1;
        skip[3][5] = skip[5][3] = 4;
        skip[6][8] = skip[8][6] = 7;
        skip[0][6] = skip[6][0] = 3;
        skip[1][7] = skip[7][1] = 4;
        skip[2][8] = skip[8][2] = 5;
        skip[0][8] = skip[8][0] = skip[2][6] = skip[6][2] = 4;

        const totalMasks = 1 << 9;
        const popcount = new Int32Array(totalMasks);
        for (let mask = 1; mask < totalMasks; mask++) {
            popcount[mask] = popcount[mask >> 1] + (mask & 1);
        }

        const dp: Int32Array[] = Array.from(
            { length: totalMasks },
            () => new Int32Array(9),
        );
        for (let i = 0; i < 9; i++) {
            dp[1 << i][i] = 1;
        }

        let res = 0;
        for (let mask = 1; mask < totalMasks; mask++) {
            const length = popcount[mask];
            if (length > n) {
                continue;
            }
            for (let cur = 0; cur < 9; cur++) {
                const ways = dp[mask][cur];
                if (ways === 0) {
                    continue;
                }
                if (length >= m) {
                    res += ways;
                }
                if (length === n) {
                    continue;
                }
                for (let nxt = 0; nxt < 9; nxt++) {
                    if (mask & (1 << nxt)) {
                        continue;
                    }
                    const mid = skip[cur][nxt];
                    if (mid === -1 || (mask & (1 << mid)) !== 0) {
                        dp[mask | (1 << nxt)][nxt] += ways;
                    }
                }
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(K^2 \cdot 2^K)$
- Space complexity: $O(K \cdot 2^K)$

> Where $K = 9$ is the number of keys on the lock screen (effectively $O(1)$ for the fixed $3 \times 3$ grid).

---

## Common Pitfalls

### Blocking Knight Moves That Do Not Cross a Dot Center

Only straight-line jumps whose segment passes directly through the *center* of another dot are restricted (for example, `1 -> 3` crosses `2`, and `1 -> 9` crosses `5`). Knight-like moves such as `1 -> 6`, `2 -> 9`, or `1 -> 8` do not pass through any dot's center and are always valid without visiting intermediate keys.

### Disallowing Jumps Over Already-Visited Dots

A jump such as `1 -> 3` is **allowed** once key `2` has already been visited earlier in the pattern (for example, `[2, 1, 3]`). Permanently forbidding jumps between non-adjacent keys instead of checking whether `skip[cur][nxt]` has been visited will severely undercount valid patterns.

### Inconsistent Bit Indexing in the Visited Mask

Keys are numbered `1` through `9`, while a 9-bit mask uses bits `0` through `8`. Mixing `1 << key` and `1 << (key - 1)` causes out-of-bounds table accesses or wrong visited checks; stick consistently to either `0`-indexed keys (`0..8`) or `1`-indexed keys shifted by `key - 1`.
