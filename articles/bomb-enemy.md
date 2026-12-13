## Prerequisites

Before attempting this problem, you should be comfortable with:

- **2D Grid Traversal** - Iterating across rows and columns in forward and reverse directions
- **Prefix & Suffix Accumulation** - Maintaining running counts along segments separated by obstacles
- **Dynamic Programming (Space Optimization)** - Caching reusable subproblem results across adjacent cells to eliminate repeated scans

---

## 1. Dynamic Programming (Four-Direction Sweeps)

### Intuition

Scanning all four directions from every empty cell `'0'` takes $O(m \cdot n \cdot (m + n))$ time, which is too slow for a `500 x 500` grid because cells along the same wall-free segment are recounted over and over. Instead, we can accumulate the number of reachable enemies for every empty cell in four linear sweeps: left-to-right and right-to-left across each row, then top-to-bottom and bottom-to-top down each column. During each sweep, a single running counter tracks how many enemies lie behind us since the last wall `'W'`, resetting to `0` whenever we hit a wall and adding its count to every empty cell `'0'` we pass.

### Algorithm

1. Allocate an `m x n` integer table `kills` initialized to `0`, and set `ans = 0`.
2. For each row `i` from `0` to `m - 1`:
   - Sweep left-to-right with `cnt = 0`: reset `cnt = 0` on `'W'`, increment `cnt` on `'E'`, and add `cnt` to `kills[i][j]` on `'0'`.
   - Sweep right-to-left with `cnt = 0` using the same rule.
3. For each column `j` from `0` to `n - 1`:
   - Sweep top-to-bottom with `cnt = 0` using the same rule.
   - Sweep bottom-to-top with `cnt = 0`; on each `'0'`, add `cnt` to `kills[i][j]` and update `ans = max(ans, kills[i][j])`.
4. Return `ans`.

::tabs-start

```python
class Solution:
    def maxKilledEnemies(self, grid: List[List[str]]) -> int:
        m, n = len(grid), len(grid[0])
        kills = [[0] * n for _ in range(m)]

        for i in range(m):
            cnt = 0
            for j in range(n):
                if grid[i][j] == "W":
                    cnt = 0
                elif grid[i][j] == "E":
                    cnt += 1
                else:
                    kills[i][j] += cnt

            cnt = 0
            for j in range(n - 1, -1, -1):
                if grid[i][j] == "W":
                    cnt = 0
                elif grid[i][j] == "E":
                    cnt += 1
                else:
                    kills[i][j] += cnt

        ans = 0
        for j in range(n):
            cnt = 0
            for i in range(m):
                if grid[i][j] == "W":
                    cnt = 0
                elif grid[i][j] == "E":
                    cnt += 1
                else:
                    kills[i][j] += cnt

            cnt = 0
            for i in range(m - 1, -1, -1):
                if grid[i][j] == "W":
                    cnt = 0
                elif grid[i][j] == "E":
                    cnt += 1
                else:
                    kills[i][j] += cnt
                    ans = max(ans, kills[i][j])

        return ans
```

```java
class Solution {
    public int maxKilledEnemies(char[][] grid) {
        int m = grid.length;
        int n = grid[0].length;
        int[][] kills = new int[m][n];

        for (int i = 0; i < m; i++) {
            int cnt = 0;
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 'W') {
                    cnt = 0;
                } else if (grid[i][j] == 'E') {
                    cnt++;
                } else {
                    kills[i][j] += cnt;
                }
            }

            cnt = 0;
            for (int j = n - 1; j >= 0; j--) {
                if (grid[i][j] == 'W') {
                    cnt = 0;
                } else if (grid[i][j] == 'E') {
                    cnt++;
                } else {
                    kills[i][j] += cnt;
                }
            }
        }

        int ans = 0;
        for (int j = 0; j < n; j++) {
            int cnt = 0;
            for (int i = 0; i < m; i++) {
                if (grid[i][j] == 'W') {
                    cnt = 0;
                } else if (grid[i][j] == 'E') {
                    cnt++;
                } else {
                    kills[i][j] += cnt;
                }
            }

            cnt = 0;
            for (int i = m - 1; i >= 0; i--) {
                if (grid[i][j] == 'W') {
                    cnt = 0;
                } else if (grid[i][j] == 'E') {
                    cnt++;
                } else {
                    kills[i][j] += cnt;
                    ans = Math.max(ans, kills[i][j]);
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
    int maxKilledEnemies(vector<vector<char>>& grid) {
        int m = grid.size();
        int n = grid[0].size();
        vector<vector<int>> kills(m, vector<int>(n, 0));

        for (int i = 0; i < m; i++) {
            int cnt = 0;
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 'W') {
                    cnt = 0;
                } else if (grid[i][j] == 'E') {
                    cnt++;
                } else {
                    kills[i][j] += cnt;
                }
            }

            cnt = 0;
            for (int j = n - 1; j >= 0; j--) {
                if (grid[i][j] == 'W') {
                    cnt = 0;
                } else if (grid[i][j] == 'E') {
                    cnt++;
                } else {
                    kills[i][j] += cnt;
                }
            }
        }

        int ans = 0;
        for (int j = 0; j < n; j++) {
            int cnt = 0;
            for (int i = 0; i < m; i++) {
                if (grid[i][j] == 'W') {
                    cnt = 0;
                } else if (grid[i][j] == 'E') {
                    cnt++;
                } else {
                    kills[i][j] += cnt;
                }
            }

            cnt = 0;
            for (int i = m - 1; i >= 0; i--) {
                if (grid[i][j] == 'W') {
                    cnt = 0;
                } else if (grid[i][j] == 'E') {
                    cnt++;
                } else {
                    kills[i][j] += cnt;
                    ans = max(ans, kills[i][j]);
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
     * @param {string[][]} grid
     * @return {number}
     */
    maxKilledEnemies(grid) {
        const m = grid.length;
        const n = grid[0].length;
        const kills = Array.from({ length: m }, () => new Int32Array(n));

        for (let i = 0; i < m; i++) {
            let cnt = 0;
            for (let j = 0; j < n; j++) {
                if (grid[i][j] === 'W') {
                    cnt = 0;
                } else if (grid[i][j] === 'E') {
                    cnt++;
                } else {
                    kills[i][j] += cnt;
                }
            }

            cnt = 0;
            for (let j = n - 1; j >= 0; j--) {
                if (grid[i][j] === 'W') {
                    cnt = 0;
                } else if (grid[i][j] === 'E') {
                    cnt++;
                } else {
                    kills[i][j] += cnt;
                }
            }
        }

        let ans = 0;
        for (let j = 0; j < n; j++) {
            let cnt = 0;
            for (let i = 0; i < m; i++) {
                if (grid[i][j] === 'W') {
                    cnt = 0;
                } else if (grid[i][j] === 'E') {
                    cnt++;
                } else {
                    kills[i][j] += cnt;
                }
            }

            cnt = 0;
            for (let i = m - 1; i >= 0; i--) {
                if (grid[i][j] === 'W') {
                    cnt = 0;
                } else if (grid[i][j] === 'E') {
                    cnt++;
                } else {
                    kills[i][j] += cnt;
                    ans = Math.max(ans, kills[i][j]);
                }
            }
        }

        return ans;
    }
}
```

```csharp
public class Solution {
    public int MaxKilledEnemies(char[][] grid) {
        int m = grid.Length;
        int n = grid[0].Length;
        int[][] kills = new int[m][];
        for (int i = 0; i < m; i++) {
            kills[i] = new int[n];
        }

        for (int i = 0; i < m; i++) {
            int cnt = 0;
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 'W') {
                    cnt = 0;
                } else if (grid[i][j] == 'E') {
                    cnt++;
                } else {
                    kills[i][j] += cnt;
                }
            }

            cnt = 0;
            for (int j = n - 1; j >= 0; j--) {
                if (grid[i][j] == 'W') {
                    cnt = 0;
                } else if (grid[i][j] == 'E') {
                    cnt++;
                } else {
                    kills[i][j] += cnt;
                }
            }
        }

        int ans = 0;
        for (int j = 0; j < n; j++) {
            int cnt = 0;
            for (int i = 0; i < m; i++) {
                if (grid[i][j] == 'W') {
                    cnt = 0;
                } else if (grid[i][j] == 'E') {
                    cnt++;
                } else {
                    kills[i][j] += cnt;
                }
            }

            cnt = 0;
            for (int i = m - 1; i >= 0; i--) {
                if (grid[i][j] == 'W') {
                    cnt = 0;
                } else if (grid[i][j] == 'E') {
                    cnt++;
                } else {
                    kills[i][j] += cnt;
                    ans = Math.Max(ans, kills[i][j]);
                }
            }
        }

        return ans;
    }
}
```

```go
func maxKilledEnemies(grid [][]byte) int {
    m, n := len(grid), len(grid[0])
    kills := make([][]int, m)
    for i := 0; i < m; i++ {
        kills[i] = make([]int, n)
    }

    for i := 0; i < m; i++ {
        cnt := 0
        for j := 0; j < n; j++ {
            if grid[i][j] == 'W' {
                cnt = 0
            } else if grid[i][j] == 'E' {
                cnt++
            } else {
                kills[i][j] += cnt
            }
        }

        cnt = 0
        for j := n - 1; j >= 0; j-- {
            if grid[i][j] == 'W' {
                cnt = 0
            } else if grid[i][j] == 'E' {
                cnt++
            } else {
                kills[i][j] += cnt
            }
        }
    }

    ans := 0
    for j := 0; j < n; j++ {
        cnt := 0
        for i := 0; i < m; i++ {
            if grid[i][j] == 'W' {
                cnt = 0
            } else if grid[i][j] == 'E' {
                cnt++
            } else {
                kills[i][j] += cnt
            }
        }

        cnt = 0
        for i := m - 1; i >= 0; i-- {
            if grid[i][j] == 'W' {
                cnt = 0
            } else if grid[i][j] == 'E' {
                cnt++
            } else {
                kills[i][j] += cnt
                if kills[i][j] > ans {
                    ans = kills[i][j]
                }
            }
        }
    }

    return ans
}
```

```kotlin
class Solution {
    fun maxKilledEnemies(grid: Array<CharArray>): Int {
        val m = grid.size
        val n = grid[0].size
        val kills = Array(m) { IntArray(n) }

        for (i in 0 until m) {
            var cnt = 0
            for (j in 0 until n) {
                when (grid[i][j]) {
                    'W' -> cnt = 0
                    'E' -> cnt++
                    else -> kills[i][j] += cnt
                }
            }

            cnt = 0
            for (j in n - 1 downTo 0) {
                when (grid[i][j]) {
                    'W' -> cnt = 0
                    'E' -> cnt++
                    else -> kills[i][j] += cnt
                }
            }
        }

        var ans = 0
        for (j in 0 until n) {
            var cnt = 0
            for (i in 0 until m) {
                when (grid[i][j]) {
                    'W' -> cnt = 0
                    'E' -> cnt++
                    else -> kills[i][j] += cnt
                }
            }

            cnt = 0
            for (i in m - 1 downTo 0) {
                when (grid[i][j]) {
                    'W' -> cnt = 0
                    'E' -> cnt++
                    else -> {
                        kills[i][j] += cnt
                        ans = maxOf(ans, kills[i][j])
                    }
                }
            }
        }

        return ans
    }
}
```

```swift
class Solution {
    func maxKilledEnemies(_ grid: [[Character]]) -> Int {
        let m = grid.count
        let n = grid[0].count
        var kills = Array(repeating: Array(repeating: 0, count: n), count: m)

        for i in 0..<m {
            var cnt = 0
            for j in 0..<n {
                if grid[i][j] == "W" {
                    cnt = 0
                } else if grid[i][j] == "E" {
                    cnt += 1
                } else {
                    kills[i][j] += cnt
                }
            }

            cnt = 0
            for j in stride(from: n - 1, through: 0, by: -1) {
                if grid[i][j] == "W" {
                    cnt = 0
                } else if grid[i][j] == "E" {
                    cnt += 1
                } else {
                    kills[i][j] += cnt
                }
            }
        }

        var ans = 0
        for j in 0..<n {
            var cnt = 0
            for i in 0..<m {
                if grid[i][j] == "W" {
                    cnt = 0
                } else if grid[i][j] == "E" {
                    cnt += 1
                } else {
                    kills[i][j] += cnt
                }
            }

            cnt = 0
            for i in stride(from: m - 1, through: 0, by: -1) {
                if grid[i][j] == "W" {
                    cnt = 0
                } else if grid[i][j] == "E" {
                    cnt += 1
                } else {
                    kills[i][j] += cnt
                    ans = max(ans, kills[i][j])
                }
            }
        }

        return ans
    }
}
```

```rust
impl Solution {
    pub fn max_killed_enemies(grid: Vec<Vec<char>>) -> i32 {
        let (m, n) = (grid.len(), grid[0].len());
        let mut kills = vec![vec![0i32; n]; m];

        for i in 0..m {
            let mut cnt = 0;
            for j in 0..n {
                match grid[i][j] {
                    'W' => cnt = 0,
                    'E' => cnt += 1,
                    _ => kills[i][j] += cnt,
                }
            }

            cnt = 0;
            for j in (0..n).rev() {
                match grid[i][j] {
                    'W' => cnt = 0,
                    'E' => cnt += 1,
                    _ => kills[i][j] += cnt,
                }
            }
        }

        let mut ans = 0;
        for j in 0..n {
            let mut cnt = 0;
            for i in 0..m {
                match grid[i][j] {
                    'W' => cnt = 0,
                    'E' => cnt += 1,
                    _ => kills[i][j] += cnt,
                }
            }

            cnt = 0;
            for i in (0..m).rev() {
                match grid[i][j] {
                    'W' => cnt = 0,
                    'E' => cnt += 1,
                    _ => {
                        kills[i][j] += cnt;
                        ans = ans.max(kills[i][j]);
                    }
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
     * @param {string[][]} grid
     * @return {number}
     */
    maxKilledEnemies(grid: string[][]): number {
        const m = grid.length;
        const n = grid[0].length;
        const kills: Int32Array[] = Array.from(
            { length: m },
            () => new Int32Array(n),
        );

        for (let i = 0; i < m; i++) {
            let cnt = 0;
            for (let j = 0; j < n; j++) {
                if (grid[i][j] === 'W') {
                    cnt = 0;
                } else if (grid[i][j] === 'E') {
                    cnt++;
                } else {
                    kills[i][j] += cnt;
                }
            }

            cnt = 0;
            for (let j = n - 1; j >= 0; j--) {
                if (grid[i][j] === 'W') {
                    cnt = 0;
                } else if (grid[i][j] === 'E') {
                    cnt++;
                } else {
                    kills[i][j] += cnt;
                }
            }
        }

        let ans = 0;
        for (let j = 0; j < n; j++) {
            let cnt = 0;
            for (let i = 0; i < m; i++) {
                if (grid[i][j] === 'W') {
                    cnt = 0;
                } else if (grid[i][j] === 'E') {
                    cnt++;
                } else {
                    kills[i][j] += cnt;
                }
            }

            cnt = 0;
            for (let i = m - 1; i >= 0; i--) {
                if (grid[i][j] === 'W') {
                    cnt = 0;
                } else if (grid[i][j] === 'E') {
                    cnt++;
                } else {
                    kills[i][j] += cnt;
                    ans = Math.max(ans, kills[i][j]);
                }
            }
        }

        return ans;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \cdot n)$
- Space complexity: $O(m \cdot n)$

> Where $m$ is the number of rows and $n$ is the number of columns in `grid`.

---

## 2. Dynamic Programming (Space Optimized)

### Intuition

Every cell inside the same contiguous wall-free horizontal segment shares the exact same row enemy count, and every cell inside the same contiguous wall-free vertical segment shares the exact same column enemy count. Traversing the grid row by row, we only need to compute a horizontal segment's enemy count once—at its leftmost cell (`j == 0` or right after a wall `grid[i][j - 1] == 'W'`)—and store it in a single scalar `rowHits`. Similarly, we compute each column segment's enemy count once—at its topmost cell (`i == 0` or right below a wall `grid[i - 1][j] == 'W'`)—and store it in a 1D array `colHits[j]`. Because each cell is scanned at most once horizontally and once vertically, the total runtime remains $O(m \cdot n)$ while extra space drops to $O(n)$.

### Algorithm

1. Allocate a 1D array `colHits` of size `n` initialized to `0`, and set `ans = 0`.
2. For each row `i` from `0` to `m - 1`:
   - Initialize `rowHits = 0`.
   - For each column `j` from `0` to `n - 1`:
     - If `j == 0` or `grid[i][j - 1] == 'W'`, reset `rowHits = 0` and scan right from `j` until hitting `'W'` or `n`, counting `'E'` cells.
     - If `i == 0` or `grid[i - 1][j] == 'W'`, reset `colHits[j] = 0` and scan down from `i` until hitting `'W'` or `m`, counting `'E'` cells.
     - If `grid[i][j] == '0'`, update `ans = max(ans, rowHits + colHits[j])`.
3. Return `ans`.

::tabs-start

```python
class Solution:
    def maxKilledEnemies(self, grid: List[List[str]]) -> int:
        m, n = len(grid), len(grid[0])
        col_hits = [0] * n
        ans = 0

        for i in range(m):
            row_hits = 0
            for j in range(n):
                if j == 0 or grid[i][j - 1] == "W":
                    row_hits = 0
                    k = j
                    while k < n and grid[i][k] != "W":
                        if grid[i][k] == "E":
                            row_hits += 1
                        k += 1

                if i == 0 or grid[i - 1][j] == "W":
                    col_hits[j] = 0
                    k = i
                    while k < m and grid[k][j] != "W":
                        if grid[k][j] == "E":
                            col_hits[j] += 1
                        k += 1

                if grid[i][j] == "0":
                    ans = max(ans, row_hits + col_hits[j])

        return ans
```

```java
class Solution {
    public int maxKilledEnemies(char[][] grid) {
        int m = grid.length;
        int n = grid[0].length;
        int[] colHits = new int[n];
        int ans = 0;

        for (int i = 0; i < m; i++) {
            int rowHits = 0;
            for (int j = 0; j < n; j++) {
                if (j == 0 || grid[i][j - 1] == 'W') {
                    rowHits = 0;
                    for (int k = j; k < n && grid[i][k] != 'W'; k++) {
                        if (grid[i][k] == 'E') {
                            rowHits++;
                        }
                    }
                }

                if (i == 0 || grid[i - 1][j] == 'W') {
                    colHits[j] = 0;
                    for (int k = i; k < m && grid[k][j] != 'W'; k++) {
                        if (grid[k][j] == 'E') {
                            colHits[j]++;
                        }
                    }
                }

                if (grid[i][j] == '0') {
                    ans = Math.max(ans, rowHits + colHits[j]);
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
    int maxKilledEnemies(vector<vector<char>>& grid) {
        int m = grid.size();
        int n = grid[0].size();
        vector<int> colHits(n, 0);
        int ans = 0;

        for (int i = 0; i < m; i++) {
            int rowHits = 0;
            for (int j = 0; j < n; j++) {
                if (j == 0 || grid[i][j - 1] == 'W') {
                    rowHits = 0;
                    for (int k = j; k < n && grid[i][k] != 'W'; k++) {
                        if (grid[i][k] == 'E') {
                            rowHits++;
                        }
                    }
                }

                if (i == 0 || grid[i - 1][j] == 'W') {
                    colHits[j] = 0;
                    for (int k = i; k < m && grid[k][j] != 'W'; k++) {
                        if (grid[k][j] == 'E') {
                            colHits[j]++;
                        }
                    }
                }

                if (grid[i][j] == '0') {
                    ans = max(ans, rowHits + colHits[j]);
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
     * @param {string[][]} grid
     * @return {number}
     */
    maxKilledEnemies(grid) {
        const m = grid.length;
        const n = grid[0].length;
        const colHits = new Int32Array(n);
        let ans = 0;

        for (let i = 0; i < m; i++) {
            let rowHits = 0;
            for (let j = 0; j < n; j++) {
                if (j === 0 || grid[i][j - 1] === 'W') {
                    rowHits = 0;
                    for (let k = j; k < n && grid[i][k] !== 'W'; k++) {
                        if (grid[i][k] === 'E') rowHits++;
                    }
                }

                if (i === 0 || grid[i - 1][j] === 'W') {
                    colHits[j] = 0;
                    for (let k = i; k < m && grid[k][j] !== 'W'; k++) {
                        if (grid[k][j] === 'E') colHits[j]++;
                    }
                }

                if (grid[i][j] === '0') {
                    ans = Math.max(ans, rowHits + colHits[j]);
                }
            }
        }

        return ans;
    }
}
```

```csharp
public class Solution {
    public int MaxKilledEnemies(char[][] grid) {
        int m = grid.Length;
        int n = grid[0].Length;
        int[] colHits = new int[n];
        int ans = 0;

        for (int i = 0; i < m; i++) {
            int rowHits = 0;
            for (int j = 0; j < n; j++) {
                if (j == 0 || grid[i][j - 1] == 'W') {
                    rowHits = 0;
                    for (int k = j; k < n && grid[i][k] != 'W'; k++) {
                        if (grid[i][k] == 'E') {
                            rowHits++;
                        }
                    }
                }

                if (i == 0 || grid[i - 1][j] == 'W') {
                    colHits[j] = 0;
                    for (int k = i; k < m && grid[k][j] != 'W'; k++) {
                        if (grid[k][j] == 'E') {
                            colHits[j]++;
                        }
                    }
                }

                if (grid[i][j] == '0') {
                    ans = Math.Max(ans, rowHits + colHits[j]);
                }
            }
        }

        return ans;
    }
}
```

```go
func maxKilledEnemies(grid [][]byte) int {
    m, n := len(grid), len(grid[0])
    colHits := make([]int, n)
    ans := 0

    for i := 0; i < m; i++ {
        rowHits := 0
        for j := 0; j < n; j++ {
            if j == 0 || grid[i][j-1] == 'W' {
                rowHits = 0
                for k := j; k < n && grid[i][k] != 'W'; k++ {
                    if grid[i][k] == 'E' {
                        rowHits++
                    }
                }
            }

            if i == 0 || grid[i-1][j] == 'W' {
                colHits[j] = 0
                for k := i; k < m && grid[k][j] != 'W'; k++ {
                    if grid[k][j] == 'E' {
                        colHits[j]++
                    }
                }
            }

            if grid[i][j] == '0' && rowHits+colHits[j] > ans {
                ans = rowHits + colHits[j]
            }
        }
    }

    return ans
}
```

```kotlin
class Solution {
    fun maxKilledEnemies(grid: Array<CharArray>): Int {
        val m = grid.size
        val n = grid[0].size
        val colHits = IntArray(n)
        var ans = 0

        for (i in 0 until m) {
            var rowHits = 0
            for (j in 0 until n) {
                if (j == 0 || grid[i][j - 1] == 'W') {
                    rowHits = 0
                    var k = j
                    while (k < n && grid[i][k] != 'W') {
                        if (grid[i][k] == 'E') rowHits++
                        k++
                    }
                }

                if (i == 0 || grid[i - 1][j] == 'W') {
                    colHits[j] = 0
                    var k = i
                    while (k < m && grid[k][j] != 'W') {
                        if (grid[k][j] == 'E') colHits[j]++
                        k++
                    }
                }

                if (grid[i][j] == '0') {
                    ans = maxOf(ans, rowHits + colHits[j])
                }
            }
        }

        return ans
    }
}
```

```swift
class Solution {
    func maxKilledEnemies(_ grid: [[Character]]) -> Int {
        let m = grid.count
        let n = grid[0].count
        var colHits = Array(repeating: 0, count: n)
        var ans = 0

        for i in 0..<m {
            var rowHits = 0
            for j in 0..<n {
                if j == 0 || grid[i][j - 1] == "W" {
                    rowHits = 0
                    var k = j
                    while k < n && grid[i][k] != "W" {
                        if grid[i][k] == "E" { rowHits += 1 }
                        k += 1
                    }
                }

                if i == 0 || grid[i - 1][j] == "W" {
                    colHits[j] = 0
                    var k = i
                    while k < m && grid[k][j] != "W" {
                        if grid[k][j] == "E" { colHits[j] += 1 }
                        k += 1
                    }
                }

                if grid[i][j] == "0" {
                    ans = max(ans, rowHits + colHits[j])
                }
            }
        }

        return ans
    }
}
```

```rust
impl Solution {
    pub fn max_killed_enemies(grid: Vec<Vec<char>>) -> i32 {
        let (m, n) = (grid.len(), grid[0].len());
        let mut col_hits = vec![0i32; n];
        let mut ans = 0;

        for i in 0..m {
            let mut row_hits = 0;
            for j in 0..n {
                if j == 0 || grid[i][j - 1] == 'W' {
                    row_hits = 0;
                    let mut k = j;
                    while k < n && grid[i][k] != 'W' {
                        if grid[i][k] == 'E' {
                            row_hits += 1;
                        }
                        k += 1;
                    }
                }

                if i == 0 || grid[i - 1][j] == 'W' {
                    col_hits[j] = 0;
                    let mut k = i;
                    while k < m && grid[k][j] != 'W' {
                        if grid[k][j] == 'E' {
                            col_hits[j] += 1;
                        }
                        k += 1;
                    }
                }

                if grid[i][j] == '0' {
                    ans = ans.max(row_hits + col_hits[j]);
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
     * @param {string[][]} grid
     * @return {number}
     */
    maxKilledEnemies(grid: string[][]): number {
        const m = grid.length;
        const n = grid[0].length;
        const colHits = new Int32Array(n);
        let ans = 0;

        for (let i = 0; i < m; i++) {
            let rowHits = 0;
            for (let j = 0; j < n; j++) {
                if (j === 0 || grid[i][j - 1] === 'W') {
                    rowHits = 0;
                    for (let k = j; k < n && grid[i][k] !== 'W'; k++) {
                        if (grid[i][k] === 'E') rowHits++;
                    }
                }

                if (i === 0 || grid[i - 1][j] === 'W') {
                    colHits[j] = 0;
                    for (let k = i; k < m && grid[k][j] !== 'W'; k++) {
                        if (grid[k][j] === 'E') colHits[j]++;
                    }
                }

                if (grid[i][j] === '0') {
                    ans = Math.max(ans, rowHits + colHits[j]);
                }
            }
        }

        return ans;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \cdot n)$
- Space complexity: $O(n)$

> Where $m$ is the number of rows and $n$ is the number of columns in `grid`.

---

## Common Pitfalls

### Placing a Bomb on an Enemy Cell

A bomb can only be placed on an empty cell `'0'`, never on an enemy `'E'` or a wall `'W'`. Forgetting the `grid[i][j] == '0'` check returns a non-zero answer on grids filled entirely with enemies (where the correct answer is `0`) and overcounts positions occupied by enemies.

### Stopping the Blast at Enemies

Only walls `'W'` block the explosion; enemies `'E'` do not stop the blast from continuing down the same row or column. Breaking out of the segment scan on `'E'` instead of only on `'W'` misses every enemy behind the first one.

### Recomputing Only When the Current Cell Is Empty

In the space-optimized solution, if you guard the `rowHits` and `colHits[j]` recomputations inside `if (grid[i][j] == '0')`, then a segment that begins with an `'E'` right after a wall (or at index `0`) will never trigger a recomputation for the empty cells that follow it. Always recompute whenever `j == 0 || grid[i][j - 1] == 'W'` (and `i == 0 || grid[i - 1][j] == 'W'`), regardless of the current cell's value.
