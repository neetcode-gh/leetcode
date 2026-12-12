## 1. Simulation

::tabs-start

```python
class Solution:
    def countUnguarded(self, m: int, n: int, guards: List[List[int]], walls: List[List[int]]) -> int:
        # 0: empty, 1: guard, 2: wall, 3: guarded
        grid = [[0] * n for _ in range(m)]
        for r, c in guards:
            grid[r][c] = 1
        for r, c in walls:
            grid[r][c] = 2

        directions = [(1, 0), (-1, 0), (0, 1), (0, -1)]
        for r, c in guards:
            for dr, dc in directions:
                row, col = r + dr, c + dc
                while 0 <= row < m and 0 <= col < n and grid[row][col] not in (1, 2):
                    grid[row][col] = 3
                    row += dr
                    col += dc

        res = 0
        for r in range(m):
            for c in range(n):
                if grid[r][c] == 0:
                    res += 1
        return res
```

```java
public class Solution {
    public int countUnguarded(int m, int n, int[][] guards, int[][] walls) {
        // 0: empty, 1: guard, 2: wall, 3: guarded
        int[][] grid = new int[m][n];
        for (int[] g : guards) {
            grid[g[0]][g[1]] = 1;
        }
        for (int[] w : walls) {
            grid[w[0]][w[1]] = 2;
        }

        int[][] directions = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
        for (int[] g : guards) {
            for (int[] d : directions) {
                int row = g[0] + d[0], col = g[1] + d[1];
                while (row >= 0 && row < m && col >= 0 && col < n &&
                       grid[row][col] != 1 && grid[row][col] != 2) {
                    grid[row][col] = 3;
                    row += d[0];
                    col += d[1];
                }
            }
        }

        int res = 0;
        for (int r = 0; r < m; r++) {
            for (int c = 0; c < n; c++) {
                if (grid[r][c] == 0) {
                    res++;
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
    int countUnguarded(int m, int n, vector<vector<int>>& guards, vector<vector<int>>& walls) {
        // 0: empty, 1: guard, 2: wall, 3: guarded
        vector<vector<int>> grid(m, vector<int>(n, 0));
        for (auto& g : guards) {
            grid[g[0]][g[1]] = 1;
        }
        for (auto& w : walls) {
            grid[w[0]][w[1]] = 2;
        }

        int directions[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
        for (auto& g : guards) {
            for (auto& d : directions) {
                int row = g[0] + d[0], col = g[1] + d[1];
                while (row >= 0 && row < m && col >= 0 && col < n &&
                       grid[row][col] != 1 && grid[row][col] != 2) {
                    grid[row][col] = 3;
                    row += d[0];
                    col += d[1];
                }
            }
        }

        int res = 0;
        for (int r = 0; r < m; r++) {
            for (int c = 0; c < n; c++) {
                if (grid[r][c] == 0) {
                    res++;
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
     * @param {number[][]} guards
     * @param {number[][]} walls
     * @return {number}
     */
    countUnguarded(m, n, guards, walls) {
        // 0: empty, 1: guard, 2: wall, 3: guarded
        const grid = Array.from({ length: m }, () => new Array(n).fill(0));
        for (const [r, c] of guards) {
            grid[r][c] = 1;
        }
        for (const [r, c] of walls) {
            grid[r][c] = 2;
        }

        const directions = [
            [1, 0],
            [-1, 0],
            [0, 1],
            [0, -1],
        ];
        for (const [r, c] of guards) {
            for (const [dr, dc] of directions) {
                let row = r + dr,
                    col = c + dc;
                while (
                    row >= 0 &&
                    row < m &&
                    col >= 0 &&
                    col < n &&
                    grid[row][col] !== 1 &&
                    grid[row][col] !== 2
                ) {
                    grid[row][col] = 3;
                    row += dr;
                    col += dc;
                }
            }
        }

        let res = 0;
        for (let r = 0; r < m; r++) {
            for (let c = 0; c < n; c++) {
                if (grid[r][c] === 0) {
                    res++;
                }
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int CountUnguarded(int m, int n, int[][] guards, int[][] walls) {
        // 0: empty, 1: guard, 2: wall, 3: guarded
        int[,] grid = new int[m, n];
        foreach (var g in guards) {
            grid[g[0], g[1]] = 1;
        }
        foreach (var w in walls) {
            grid[w[0], w[1]] = 2;
        }

        int[][] directions = {
            new int[] { 1, 0 }, new int[] { -1, 0 },
            new int[] { 0, 1 }, new int[] { 0, -1 }
        };
        foreach (var g in guards) {
            foreach (var d in directions) {
                int row = g[0] + d[0], col = g[1] + d[1];
                while (row >= 0 && row < m && col >= 0 && col < n &&
                       grid[row, col] != 1 && grid[row, col] != 2) {
                    grid[row, col] = 3;
                    row += d[0];
                    col += d[1];
                }
            }
        }

        int res = 0;
        for (int r = 0; r < m; r++) {
            for (int c = 0; c < n; c++) {
                if (grid[r, c] == 0) {
                    res++;
                }
            }
        }
        return res;
    }
}
```

```go
func countUnguarded(m int, n int, guards [][]int, walls [][]int) int {
    // 0: empty, 1: guard, 2: wall, 3: guarded
    grid := make([][]int, m)
    for r := range grid {
        grid[r] = make([]int, n)
    }
    for _, g := range guards {
        grid[g[0]][g[1]] = 1
    }
    for _, w := range walls {
        grid[w[0]][w[1]] = 2
    }

    directions := [][2]int{{1, 0}, {-1, 0}, {0, 1}, {0, -1}}
    for _, g := range guards {
        for _, d := range directions {
            row, col := g[0]+d[0], g[1]+d[1]
            for row >= 0 && row < m && col >= 0 && col < n &&
                grid[row][col] != 1 && grid[row][col] != 2 {
                grid[row][col] = 3
                row += d[0]
                col += d[1]
            }
        }
    }

    res := 0
    for r := 0; r < m; r++ {
        for c := 0; c < n; c++ {
            if grid[r][c] == 0 {
                res++
            }
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun countUnguarded(m: Int, n: Int, guards: Array<IntArray>, walls: Array<IntArray>): Int {
        // 0: empty, 1: guard, 2: wall, 3: guarded
        val grid = Array(m) { IntArray(n) }
        for (g in guards) {
            grid[g[0]][g[1]] = 1
        }
        for (w in walls) {
            grid[w[0]][w[1]] = 2
        }

        val directions = arrayOf(intArrayOf(1, 0), intArrayOf(-1, 0), intArrayOf(0, 1), intArrayOf(0, -1))
        for (g in guards) {
            for (d in directions) {
                var row = g[0] + d[0]
                var col = g[1] + d[1]
                while (row in 0 until m && col in 0 until n &&
                       grid[row][col] != 1 && grid[row][col] != 2) {
                    grid[row][col] = 3
                    row += d[0]
                    col += d[1]
                }
            }
        }

        var res = 0
        for (r in 0 until m) {
            for (c in 0 until n) {
                if (grid[r][c] == 0) {
                    res++
                }
            }
        }
        return res
    }
}
```

```swift
class Solution {
    func countUnguarded(_ m: Int, _ n: Int, _ guards: [[Int]], _ walls: [[Int]]) -> Int {
        // 0: empty, 1: guard, 2: wall, 3: guarded
        var grid = [[Int]](repeating: [Int](repeating: 0, count: n), count: m)
        for g in guards {
            grid[g[0]][g[1]] = 1
        }
        for w in walls {
            grid[w[0]][w[1]] = 2
        }

        let directions = [(1, 0), (-1, 0), (0, 1), (0, -1)]
        for g in guards {
            for (dr, dc) in directions {
                var row = g[0] + dr, col = g[1] + dc
                while row >= 0 && row < m && col >= 0 && col < n &&
                      grid[row][col] != 1 && grid[row][col] != 2 {
                    grid[row][col] = 3
                    row += dr
                    col += dc
                }
            }
        }

        var res = 0
        for r in 0..<m {
            for c in 0..<n {
                if grid[r][c] == 0 {
                    res += 1
                }
            }
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn count_unguarded(m: i32, n: i32, guards: Vec<Vec<i32>>, walls: Vec<Vec<i32>>) -> i32 {
        // 0: empty, 1: guard, 2: wall, 3: guarded
        let (m, n) = (m as usize, n as usize);
        let mut grid = vec![vec![0u8; n]; m];
        for g in &guards {
            grid[g[0] as usize][g[1] as usize] = 1;
        }
        for w in &walls {
            grid[w[0] as usize][w[1] as usize] = 2;
        }

        let directions = [(1i32, 0i32), (-1, 0), (0, 1), (0, -1)];
        for g in &guards {
            for &(dr, dc) in &directions {
                let mut row = g[0] + dr;
                let mut col = g[1] + dc;
                while row >= 0 && row < m as i32 && col >= 0 && col < n as i32 {
                    let cell = grid[row as usize][col as usize];
                    if cell == 1 || cell == 2 {
                        break;
                    }
                    grid[row as usize][col as usize] = 3;
                    row += dr;
                    col += dc;
                }
            }
        }

        let mut res = 0;
        for r in 0..m {
            for c in 0..n {
                if grid[r][c] == 0 {
                    res += 1;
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
     * @param {number[][]} guards
     * @param {number[][]} walls
     * @return {number}
     */
    countUnguarded(m: number, n: number, guards: number[][], walls: number[][]): number {
        // 0: empty, 1: guard, 2: wall, 3: guarded
        const grid: number[][] = Array.from({ length: m }, () => new Array(n).fill(0));
        for (const [r, c] of guards) {
            grid[r][c] = 1;
        }
        for (const [r, c] of walls) {
            grid[r][c] = 2;
        }

        const directions = [
            [1, 0],
            [-1, 0],
            [0, 1],
            [0, -1],
        ];
        for (const [r, c] of guards) {
            for (const [dr, dc] of directions) {
                let row = r + dr,
                    col = c + dc;
                while (
                    row >= 0 &&
                    row < m &&
                    col >= 0 &&
                    col < n &&
                    grid[row][col] !== 1 &&
                    grid[row][col] !== 2
                ) {
                    grid[row][col] = 3;
                    row += dr;
                    col += dc;
                }
            }
        }

        let res = 0;
        for (let r = 0; r < m; r++) {
            for (let c = 0; c < n; c++) {
                if (grid[r][c] === 0) {
                    res++;
                }
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m * n + g * (m + n))$
- Space complexity: $O(m * n)$

> Where $m$ and $n$ are the dimensions of the grid and $g$ is the number of guards.

---

## 2. Iteration

::tabs-start

```python
class Solution:
    def countUnguarded(self, m: int, n: int, guards: List[List[int]], walls: List[List[int]]) -> int:
        # 0: empty, 1: guard, 2: wall, 3: guarded
        grid = [[0] * n for _ in range(m)]
        for r, c in guards:
            grid[r][c] = 1
        for r, c in walls:
            grid[r][c] = 2

        def visit(r, c, seen):
            if grid[r][c] == 1:
                return True
            if grid[r][c] == 2:
                return False
            if seen:
                grid[r][c] = 3
            return seen

        for r in range(m):
            seen = False
            for c in range(n):
                seen = visit(r, c, seen)
            seen = False
            for c in range(n - 1, -1, -1):
                seen = visit(r, c, seen)

        for c in range(n):
            seen = False
            for r in range(m):
                seen = visit(r, c, seen)
            seen = False
            for r in range(m - 1, -1, -1):
                seen = visit(r, c, seen)

        res = 0
        for r in range(m):
            for c in range(n):
                if grid[r][c] == 0:
                    res += 1
        return res
```

```java
public class Solution {
    private int[][] grid;

    public int countUnguarded(int m, int n, int[][] guards, int[][] walls) {
        // 0: empty, 1: guard, 2: wall, 3: guarded
        grid = new int[m][n];
        for (int[] g : guards) {
            grid[g[0]][g[1]] = 1;
        }
        for (int[] w : walls) {
            grid[w[0]][w[1]] = 2;
        }

        for (int r = 0; r < m; r++) {
            boolean seen = false;
            for (int c = 0; c < n; c++) {
                seen = visit(r, c, seen);
            }
            seen = false;
            for (int c = n - 1; c >= 0; c--) {
                seen = visit(r, c, seen);
            }
        }

        for (int c = 0; c < n; c++) {
            boolean seen = false;
            for (int r = 0; r < m; r++) {
                seen = visit(r, c, seen);
            }
            seen = false;
            for (int r = m - 1; r >= 0; r--) {
                seen = visit(r, c, seen);
            }
        }

        int res = 0;
        for (int r = 0; r < m; r++) {
            for (int c = 0; c < n; c++) {
                if (grid[r][c] == 0) {
                    res++;
                }
            }
        }
        return res;
    }

    private boolean visit(int r, int c, boolean seen) {
        if (grid[r][c] == 1) {
            return true;
        }
        if (grid[r][c] == 2) {
            return false;
        }
        if (seen) {
            grid[r][c] = 3;
        }
        return seen;
    }
}
```

```cpp
class Solution {
    vector<vector<int>> grid;

    bool visit(int r, int c, bool seen) {
        if (grid[r][c] == 1) {
            return true;
        }
        if (grid[r][c] == 2) {
            return false;
        }
        if (seen) {
            grid[r][c] = 3;
        }
        return seen;
    }

public:
    int countUnguarded(int m, int n, vector<vector<int>>& guards, vector<vector<int>>& walls) {
        // 0: empty, 1: guard, 2: wall, 3: guarded
        grid.assign(m, vector<int>(n, 0));
        for (auto& g : guards) {
            grid[g[0]][g[1]] = 1;
        }
        for (auto& w : walls) {
            grid[w[0]][w[1]] = 2;
        }

        for (int r = 0; r < m; r++) {
            bool seen = false;
            for (int c = 0; c < n; c++) {
                seen = visit(r, c, seen);
            }
            seen = false;
            for (int c = n - 1; c >= 0; c--) {
                seen = visit(r, c, seen);
            }
        }

        for (int c = 0; c < n; c++) {
            bool seen = false;
            for (int r = 0; r < m; r++) {
                seen = visit(r, c, seen);
            }
            seen = false;
            for (int r = m - 1; r >= 0; r--) {
                seen = visit(r, c, seen);
            }
        }

        int res = 0;
        for (int r = 0; r < m; r++) {
            for (int c = 0; c < n; c++) {
                if (grid[r][c] == 0) {
                    res++;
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
     * @param {number[][]} guards
     * @param {number[][]} walls
     * @return {number}
     */
    countUnguarded(m, n, guards, walls) {
        // 0: empty, 1: guard, 2: wall, 3: guarded
        const grid = Array.from({ length: m }, () => new Array(n).fill(0));
        for (const [r, c] of guards) {
            grid[r][c] = 1;
        }
        for (const [r, c] of walls) {
            grid[r][c] = 2;
        }

        const visit = (r, c, seen) => {
            if (grid[r][c] === 1) {
                return true;
            }
            if (grid[r][c] === 2) {
                return false;
            }
            if (seen) {
                grid[r][c] = 3;
            }
            return seen;
        };

        for (let r = 0; r < m; r++) {
            let seen = false;
            for (let c = 0; c < n; c++) {
                seen = visit(r, c, seen);
            }
            seen = false;
            for (let c = n - 1; c >= 0; c--) {
                seen = visit(r, c, seen);
            }
        }

        for (let c = 0; c < n; c++) {
            let seen = false;
            for (let r = 0; r < m; r++) {
                seen = visit(r, c, seen);
            }
            seen = false;
            for (let r = m - 1; r >= 0; r--) {
                seen = visit(r, c, seen);
            }
        }

        let res = 0;
        for (let r = 0; r < m; r++) {
            for (let c = 0; c < n; c++) {
                if (grid[r][c] === 0) {
                    res++;
                }
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    private int[,] grid;

    public int CountUnguarded(int m, int n, int[][] guards, int[][] walls) {
        // 0: empty, 1: guard, 2: wall, 3: guarded
        grid = new int[m, n];
        foreach (var g in guards) {
            grid[g[0], g[1]] = 1;
        }
        foreach (var w in walls) {
            grid[w[0], w[1]] = 2;
        }

        for (int r = 0; r < m; r++) {
            bool seen = false;
            for (int c = 0; c < n; c++) {
                seen = Visit(r, c, seen);
            }
            seen = false;
            for (int c = n - 1; c >= 0; c--) {
                seen = Visit(r, c, seen);
            }
        }

        for (int c = 0; c < n; c++) {
            bool seen = false;
            for (int r = 0; r < m; r++) {
                seen = Visit(r, c, seen);
            }
            seen = false;
            for (int r = m - 1; r >= 0; r--) {
                seen = Visit(r, c, seen);
            }
        }

        int res = 0;
        for (int r = 0; r < m; r++) {
            for (int c = 0; c < n; c++) {
                if (grid[r, c] == 0) {
                    res++;
                }
            }
        }
        return res;
    }

    private bool Visit(int r, int c, bool seen) {
        if (grid[r, c] == 1) {
            return true;
        }
        if (grid[r, c] == 2) {
            return false;
        }
        if (seen) {
            grid[r, c] = 3;
        }
        return seen;
    }
}
```

```go
func countUnguarded(m int, n int, guards [][]int, walls [][]int) int {
    // 0: empty, 1: guard, 2: wall, 3: guarded
    grid := make([][]int, m)
    for r := range grid {
        grid[r] = make([]int, n)
    }
    for _, g := range guards {
        grid[g[0]][g[1]] = 1
    }
    for _, w := range walls {
        grid[w[0]][w[1]] = 2
    }

    visit := func(r, c int, seen bool) bool {
        if grid[r][c] == 1 {
            return true
        }
        if grid[r][c] == 2 {
            return false
        }
        if seen {
            grid[r][c] = 3
        }
        return seen
    }

    for r := 0; r < m; r++ {
        seen := false
        for c := 0; c < n; c++ {
            seen = visit(r, c, seen)
        }
        seen = false
        for c := n - 1; c >= 0; c-- {
            seen = visit(r, c, seen)
        }
    }

    for c := 0; c < n; c++ {
        seen := false
        for r := 0; r < m; r++ {
            seen = visit(r, c, seen)
        }
        seen = false
        for r := m - 1; r >= 0; r-- {
            seen = visit(r, c, seen)
        }
    }

    res := 0
    for r := 0; r < m; r++ {
        for c := 0; c < n; c++ {
            if grid[r][c] == 0 {
                res++
            }
        }
    }
    return res
}
```

```kotlin
class Solution {
    private lateinit var grid: Array<IntArray>

    fun countUnguarded(m: Int, n: Int, guards: Array<IntArray>, walls: Array<IntArray>): Int {
        // 0: empty, 1: guard, 2: wall, 3: guarded
        grid = Array(m) { IntArray(n) }
        for (g in guards) {
            grid[g[0]][g[1]] = 1
        }
        for (w in walls) {
            grid[w[0]][w[1]] = 2
        }

        for (r in 0 until m) {
            var seen = false
            for (c in 0 until n) {
                seen = visit(r, c, seen)
            }
            seen = false
            for (c in n - 1 downTo 0) {
                seen = visit(r, c, seen)
            }
        }

        for (c in 0 until n) {
            var seen = false
            for (r in 0 until m) {
                seen = visit(r, c, seen)
            }
            seen = false
            for (r in m - 1 downTo 0) {
                seen = visit(r, c, seen)
            }
        }

        var res = 0
        for (r in 0 until m) {
            for (c in 0 until n) {
                if (grid[r][c] == 0) {
                    res++
                }
            }
        }
        return res
    }

    private fun visit(r: Int, c: Int, seen: Boolean): Boolean {
        if (grid[r][c] == 1) {
            return true
        }
        if (grid[r][c] == 2) {
            return false
        }
        if (seen) {
            grid[r][c] = 3
        }
        return seen
    }
}
```

```swift
class Solution {
    private var grid = [[Int]]()

    func countUnguarded(_ m: Int, _ n: Int, _ guards: [[Int]], _ walls: [[Int]]) -> Int {
        // 0: empty, 1: guard, 2: wall, 3: guarded
        grid = [[Int]](repeating: [Int](repeating: 0, count: n), count: m)
        for g in guards {
            grid[g[0]][g[1]] = 1
        }
        for w in walls {
            grid[w[0]][w[1]] = 2
        }

        for r in 0..<m {
            var seen = false
            for c in 0..<n {
                seen = visit(r, c, seen)
            }
            seen = false
            for c in stride(from: n - 1, through: 0, by: -1) {
                seen = visit(r, c, seen)
            }
        }

        for c in 0..<n {
            var seen = false
            for r in 0..<m {
                seen = visit(r, c, seen)
            }
            seen = false
            for r in stride(from: m - 1, through: 0, by: -1) {
                seen = visit(r, c, seen)
            }
        }

        var res = 0
        for r in 0..<m {
            for c in 0..<n {
                if grid[r][c] == 0 {
                    res += 1
                }
            }
        }
        return res
    }

    private func visit(_ r: Int, _ c: Int, _ seen: Bool) -> Bool {
        if grid[r][c] == 1 {
            return true
        }
        if grid[r][c] == 2 {
            return false
        }
        if seen {
            grid[r][c] = 3
        }
        return seen
    }
}
```

```rust
impl Solution {
    pub fn count_unguarded(m: i32, n: i32, guards: Vec<Vec<i32>>, walls: Vec<Vec<i32>>) -> i32 {
        // 0: empty, 1: guard, 2: wall, 3: guarded
        let (m, n) = (m as usize, n as usize);
        let mut grid = vec![vec![0u8; n]; m];
        for g in &guards {
            grid[g[0] as usize][g[1] as usize] = 1;
        }
        for w in &walls {
            grid[w[0] as usize][w[1] as usize] = 2;
        }

        fn visit(grid: &mut Vec<Vec<u8>>, r: usize, c: usize, seen: bool) -> bool {
            if grid[r][c] == 1 {
                return true;
            }
            if grid[r][c] == 2 {
                return false;
            }
            if seen {
                grid[r][c] = 3;
            }
            seen
        }

        for r in 0..m {
            let mut seen = false;
            for c in 0..n {
                seen = visit(&mut grid, r, c, seen);
            }
            seen = false;
            for c in (0..n).rev() {
                seen = visit(&mut grid, r, c, seen);
            }
        }

        for c in 0..n {
            let mut seen = false;
            for r in 0..m {
                seen = visit(&mut grid, r, c, seen);
            }
            seen = false;
            for r in (0..m).rev() {
                seen = visit(&mut grid, r, c, seen);
            }
        }

        let mut res = 0;
        for r in 0..m {
            for c in 0..n {
                if grid[r][c] == 0 {
                    res += 1;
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
     * @param {number[][]} guards
     * @param {number[][]} walls
     * @return {number}
     */
    countUnguarded(m: number, n: number, guards: number[][], walls: number[][]): number {
        // 0: empty, 1: guard, 2: wall, 3: guarded
        const grid: number[][] = Array.from({ length: m }, () => new Array(n).fill(0));
        for (const [r, c] of guards) {
            grid[r][c] = 1;
        }
        for (const [r, c] of walls) {
            grid[r][c] = 2;
        }

        const visit = (r: number, c: number, seen: boolean): boolean => {
            if (grid[r][c] === 1) {
                return true;
            }
            if (grid[r][c] === 2) {
                return false;
            }
            if (seen) {
                grid[r][c] = 3;
            }
            return seen;
        };

        for (let r = 0; r < m; r++) {
            let seen = false;
            for (let c = 0; c < n; c++) {
                seen = visit(r, c, seen);
            }
            seen = false;
            for (let c = n - 1; c >= 0; c--) {
                seen = visit(r, c, seen);
            }
        }

        for (let c = 0; c < n; c++) {
            let seen = false;
            for (let r = 0; r < m; r++) {
                seen = visit(r, c, seen);
            }
            seen = false;
            for (let r = m - 1; r >= 0; r--) {
                seen = visit(r, c, seen);
            }
        }

        let res = 0;
        for (let r = 0; r < m; r++) {
            for (let c = 0; c < n; c++) {
                if (grid[r][c] === 0) {
                    res++;
                }
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m * n)$
- Space complexity: $O(m * n)$

> Where $m$ and $n$ are the dimensions of the grid.
