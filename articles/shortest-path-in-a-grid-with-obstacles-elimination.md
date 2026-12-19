## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Breadth-First Search (BFS)** - Finding shortest paths in an unweighted grid by exploring it level by level
- **Grid Traversal** - Moving in four directions while staying inside the bounds
- **State Space Search** - Extending a BFS node with extra information (here, how many removals are left) so that the same cell can be visited in different states

---

## 1. Breadth First Search (Visited by Cell and Removals Left)

### Intuition

A plain BFS over cells is not enough: reaching a cell with `3` removals left is very different from reaching it with `0` left, because the first visit can still tunnel through walls later. So the node we search over is the triple `(row, col, remain)`, where `remain` is how many obstacles we may still remove.

Every move costs exactly one step, so BFS over these states finds the fewest steps. Stepping onto an obstacle lowers `remain` by one, and a move is only allowed when `remain` stays non-negative. The first time BFS pops the bottom-right cell, in any state, the current step count is the answer. If the search runs out of states, the target is unreachable.

### Algorithm

1. Let `visited[r][c][remain]` record whether the state has been seen. Mark `(0, 0, k)` as visited and put it in the first frontier.
2. Set `steps = 0`. While the frontier is not empty:
    - For each state in the frontier, if its cell is the bottom-right cell, return `steps`.
    - Otherwise try the four neighbors inside the grid. The neighbor's remaining removals are `remain - grid[nr][nc]`.
    - If that value is non-negative and the state is not visited, mark it visited and add it to the next frontier.
    - After the whole frontier is processed, replace it with the next one and increase `steps`.
3. If the frontier empties without reaching the target, return `-1`.

::tabs-start

```python
class Solution:
    def shortestPath(self, grid: List[List[int]], k: int) -> int:
        ROWS, COLS = len(grid), len(grid[0])
        visited = [[[False] * (k + 1) for _ in range(COLS)] for _ in range(ROWS)]
        visited[0][0][k] = True
        frontier = [(0, 0, k)]
        steps = 0

        while frontier:
            nxt = []
            for r, c, remain in frontier:
                if r == ROWS - 1 and c == COLS - 1:
                    return steps
                for nr, nc in ((r + 1, c), (r - 1, c), (r, c + 1), (r, c - 1)):
                    if 0 <= nr < ROWS and 0 <= nc < COLS:
                        left = remain - grid[nr][nc]
                        if left >= 0 and not visited[nr][nc][left]:
                            visited[nr][nc][left] = True
                            nxt.append((nr, nc, left))
            frontier = nxt
            steps += 1

        return -1
```

```java
public class Solution {
    public int shortestPath(int[][] grid, int k) {
        int rows = grid.length, cols = grid[0].length;
        int[][] dirs = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
        boolean[][][] visited = new boolean[rows][cols][k + 1];
        visited[0][0][k] = true;

        Queue<int[]> q = new LinkedList<>();
        q.add(new int[]{0, 0, k});
        int steps = 0;

        while (!q.isEmpty()) {
            for (int size = q.size(); size > 0; size--) {
                int[] cur = q.poll();
                int r = cur[0], c = cur[1], remain = cur[2];
                if (r == rows - 1 && c == cols - 1) {
                    return steps;
                }
                for (int[] d : dirs) {
                    int nr = r + d[0], nc = c + d[1];
                    if (nr < 0 || nr >= rows || nc < 0 || nc >= cols) {
                        continue;
                    }
                    int left = remain - grid[nr][nc];
                    if (left >= 0 && !visited[nr][nc][left]) {
                        visited[nr][nc][left] = true;
                        q.add(new int[]{nr, nc, left});
                    }
                }
            }
            steps++;
        }

        return -1;
    }
}
```

```cpp
class Solution {
public:
    int shortestPath(vector<vector<int>>& grid, int k) {
        int rows = grid.size(), cols = grid[0].size();
        int dirs[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
        vector<vector<vector<bool>>> visited(
            rows, vector<vector<bool>>(cols, vector<bool>(k + 1, false)));
        visited[0][0][k] = true;

        queue<array<int, 3>> q;
        q.push({0, 0, k});
        int steps = 0;

        while (!q.empty()) {
            for (int size = q.size(); size > 0; size--) {
                array<int, 3> cur = q.front();
                q.pop();
                int r = cur[0], c = cur[1], remain = cur[2];
                if (r == rows - 1 && c == cols - 1) {
                    return steps;
                }
                for (auto& d : dirs) {
                    int nr = r + d[0], nc = c + d[1];
                    if (nr < 0 || nr >= rows || nc < 0 || nc >= cols) {
                        continue;
                    }
                    int left = remain - grid[nr][nc];
                    if (left >= 0 && !visited[nr][nc][left]) {
                        visited[nr][nc][left] = true;
                        q.push({nr, nc, left});
                    }
                }
            }
            steps++;
        }

        return -1;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} grid
     * @param {number} k
     * @return {number}
     */
    shortestPath(grid, k) {
        const rows = grid.length, cols = grid[0].length;
        const dirs = [[1, 0], [-1, 0], [0, 1], [0, -1]];
        const visited = Array.from({ length: rows }, () =>
            Array.from({ length: cols }, () => new Array(k + 1).fill(false)),
        );
        visited[0][0][k] = true;

        let frontier = [[0, 0, k]];
        let steps = 0;

        while (frontier.length > 0) {
            const next = [];
            for (const [r, c, remain] of frontier) {
                if (r === rows - 1 && c === cols - 1) {
                    return steps;
                }
                for (const [dr, dc] of dirs) {
                    const nr = r + dr, nc = c + dc;
                    if (nr < 0 || nr >= rows || nc < 0 || nc >= cols) {
                        continue;
                    }
                    const left = remain - grid[nr][nc];
                    if (left >= 0 && !visited[nr][nc][left]) {
                        visited[nr][nc][left] = true;
                        next.push([nr, nc, left]);
                    }
                }
            }
            frontier = next;
            steps++;
        }

        return -1;
    }
}
```

```csharp
public class Solution {
    public int ShortestPath(int[][] grid, int k) {
        int rows = grid.Length, cols = grid[0].Length;
        int[][] dirs = new int[][] {
            new int[] {1, 0}, new int[] {-1, 0}, new int[] {0, 1}, new int[] {0, -1}
        };
        bool[,,] visited = new bool[rows, cols, k + 1];
        visited[0, 0, k] = true;

        Queue<int[]> q = new Queue<int[]>();
        q.Enqueue(new int[] {0, 0, k});
        int steps = 0;

        while (q.Count > 0) {
            for (int size = q.Count; size > 0; size--) {
                int[] cur = q.Dequeue();
                int r = cur[0], c = cur[1], remain = cur[2];
                if (r == rows - 1 && c == cols - 1) {
                    return steps;
                }
                foreach (int[] d in dirs) {
                    int nr = r + d[0], nc = c + d[1];
                    if (nr < 0 || nr >= rows || nc < 0 || nc >= cols) {
                        continue;
                    }
                    int left = remain - grid[nr][nc];
                    if (left >= 0 && !visited[nr, nc, left]) {
                        visited[nr, nc, left] = true;
                        q.Enqueue(new int[] {nr, nc, left});
                    }
                }
            }
            steps++;
        }

        return -1;
    }
}
```

```go
func shortestPath(grid [][]int, k int) int {
    rows, cols := len(grid), len(grid[0])
    dirs := [][2]int{{1, 0}, {-1, 0}, {0, 1}, {0, -1}}
    visited := make([][][]bool, rows)
    for r := range visited {
        visited[r] = make([][]bool, cols)
        for c := range visited[r] {
            visited[r][c] = make([]bool, k+1)
        }
    }
    visited[0][0][k] = true

    frontier := [][3]int{{0, 0, k}}
    steps := 0

    for len(frontier) > 0 {
        next := [][3]int{}
        for _, cur := range frontier {
            r, c, remain := cur[0], cur[1], cur[2]
            if r == rows-1 && c == cols-1 {
                return steps
            }
            for _, d := range dirs {
                nr, nc := r+d[0], c+d[1]
                if nr < 0 || nr >= rows || nc < 0 || nc >= cols {
                    continue
                }
                left := remain - grid[nr][nc]
                if left >= 0 && !visited[nr][nc][left] {
                    visited[nr][nc][left] = true
                    next = append(next, [3]int{nr, nc, left})
                }
            }
        }
        frontier = next
        steps++
    }

    return -1
}
```

```kotlin
class Solution {
    fun shortestPath(grid: Array<IntArray>, k: Int): Int {
        val rows = grid.size
        val cols = grid[0].size
        val dirs = arrayOf(intArrayOf(1, 0), intArrayOf(-1, 0), intArrayOf(0, 1), intArrayOf(0, -1))
        val visited = Array(rows) { Array(cols) { BooleanArray(k + 1) } }
        visited[0][0][k] = true

        val q = ArrayDeque<IntArray>()
        q.add(intArrayOf(0, 0, k))
        var steps = 0

        while (q.isNotEmpty()) {
            repeat(q.size) {
                val (r, c, remain) = q.removeFirst()
                if (r == rows - 1 && c == cols - 1) {
                    return steps
                }
                for (d in dirs) {
                    val nr = r + d[0]
                    val nc = c + d[1]
                    if (nr < 0 || nr >= rows || nc < 0 || nc >= cols) {
                        continue
                    }
                    val left = remain - grid[nr][nc]
                    if (left >= 0 && !visited[nr][nc][left]) {
                        visited[nr][nc][left] = true
                        q.add(intArrayOf(nr, nc, left))
                    }
                }
            }
            steps++
        }

        return -1
    }
}
```

```swift
class Solution {
    func shortestPath(_ grid: [[Int]], _ k: Int) -> Int {
        let rows = grid.count, cols = grid[0].count
        let dirs = [(1, 0), (-1, 0), (0, 1), (0, -1)]
        var visited = [[[Bool]]](
            repeating: [[Bool]](repeating: [Bool](repeating: false, count: k + 1), count: cols),
            count: rows
        )
        visited[0][0][k] = true

        var frontier = [(0, 0, k)]
        var steps = 0

        while !frontier.isEmpty {
            var next = [(Int, Int, Int)]()
            for (r, c, remain) in frontier {
                if r == rows - 1 && c == cols - 1 {
                    return steps
                }
                for (dr, dc) in dirs {
                    let nr = r + dr, nc = c + dc
                    if nr < 0 || nr >= rows || nc < 0 || nc >= cols {
                        continue
                    }
                    let left = remain - grid[nr][nc]
                    if left >= 0 && !visited[nr][nc][left] {
                        visited[nr][nc][left] = true
                        next.append((nr, nc, left))
                    }
                }
            }
            frontier = next
            steps += 1
        }

        return -1
    }
}
```

```rust
impl Solution {
    pub fn shortest_path(grid: Vec<Vec<i32>>, k: i32) -> i32 {
        let rows = grid.len();
        let cols = grid[0].len();
        let k = k as usize;
        let dirs: [(i32, i32); 4] = [(1, 0), (-1, 0), (0, 1), (0, -1)];
        let mut visited = vec![vec![vec![false; k + 1]; cols]; rows];
        visited[0][0][k] = true;

        let mut frontier: Vec<(usize, usize, usize)> = vec![(0, 0, k)];
        let mut steps = 0;

        while !frontier.is_empty() {
            let mut next = Vec::new();
            for &(r, c, remain) in &frontier {
                if r == rows - 1 && c == cols - 1 {
                    return steps;
                }
                for &(dr, dc) in &dirs {
                    let nr = r as i32 + dr;
                    let nc = c as i32 + dc;
                    if nr < 0 || nr >= rows as i32 || nc < 0 || nc >= cols as i32 {
                        continue;
                    }
                    let (nr, nc) = (nr as usize, nc as usize);
                    let cost = grid[nr][nc] as usize;
                    if cost > remain {
                        continue;
                    }
                    let left = remain - cost;
                    if !visited[nr][nc][left] {
                        visited[nr][nc][left] = true;
                        next.push((nr, nc, left));
                    }
                }
            }
            frontier = next;
            steps += 1;
        }

        -1
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} grid
     * @param {number} k
     * @return {number}
     */
    shortestPath(grid: number[][], k: number): number {
        const rows = grid.length, cols = grid[0].length;
        const dirs: number[][] = [[1, 0], [-1, 0], [0, 1], [0, -1]];
        const visited: boolean[][][] = Array.from({ length: rows }, () =>
            Array.from({ length: cols }, () => new Array(k + 1).fill(false)),
        );
        visited[0][0][k] = true;

        let frontier: number[][] = [[0, 0, k]];
        let steps = 0;

        while (frontier.length > 0) {
            const next: number[][] = [];
            for (const [r, c, remain] of frontier) {
                if (r === rows - 1 && c === cols - 1) {
                    return steps;
                }
                for (const [dr, dc] of dirs) {
                    const nr = r + dr, nc = c + dc;
                    if (nr < 0 || nr >= rows || nc < 0 || nc >= cols) {
                        continue;
                    }
                    const left = remain - grid[nr][nc];
                    if (left >= 0 && !visited[nr][nc][left]) {
                        visited[nr][nc][left] = true;
                        next.push([nr, nc, left]);
                    }
                }
            }
            frontier = next;
            steps++;
        }

        return -1;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \cdot n \cdot k)$
- Space complexity: $O(m \cdot n \cdot k)$

> Where $m$ is the number of rows, $n$ is the number of columns, and $k$ is the number of obstacles we may remove.

---

## 2. BFS with Best Remaining Removals per Cell

### Intuition

Having more removals left is never worse: if we reach a cell with `5` removals left, every continuation available with `3` is also available with `5`. So for each cell we only need to remember the **largest** `remain` we have arrived with, and a new arrival is worth queuing only if it beats that record. This prunes dominated states and shrinks the visited table to $m \cdot n$ integers.

A second observation gives a shortcut. The row-and-column route from the top-left to the bottom-right has `m + n - 1` cells, and the two end cells are empty, so it crosses at most `m + n - 3` obstacles. If `k` is at least that large, we can walk straight through and the answer is `m + n - 2`. When `k` is smaller, the BFS below only has to consider fewer than `m + n` different `remain` values per cell.

### Algorithm

1. If `k >= m + n - 3`, return `m + n - 2`.
2. Create `best[r][c]` filled with `-1` (meaning "never reached"), and set `best[0][0] = k`.
3. Run a level-by-level BFS from `(0, 0, k)`. When processing a state at the bottom-right cell, return the current `steps`.
4. For each neighbor inside the grid, compute `left = remain - grid[nr][nc]`.
    - If `left > best[nr][nc]`, store it in `best[nr][nc]` and queue `(nr, nc, left)`.
    - A negative `left` is never greater than `-1`, so impossible moves are skipped automatically.
5. After each full level, increase `steps`. If the queue empties, return `-1`.

::tabs-start

```python
class Solution:
    def shortestPath(self, grid: List[List[int]], k: int) -> int:
        ROWS, COLS = len(grid), len(grid[0])
        if k >= ROWS + COLS - 3:
            return ROWS + COLS - 2

        best = [[-1] * COLS for _ in range(ROWS)]
        best[0][0] = k
        q = deque([(0, 0, k)])
        steps = 0

        while q:
            for _ in range(len(q)):
                r, c, remain = q.popleft()
                if r == ROWS - 1 and c == COLS - 1:
                    return steps
                for nr, nc in ((r + 1, c), (r - 1, c), (r, c + 1), (r, c - 1)):
                    if 0 <= nr < ROWS and 0 <= nc < COLS:
                        left = remain - grid[nr][nc]
                        if left > best[nr][nc]:
                            best[nr][nc] = left
                            q.append((nr, nc, left))
            steps += 1

        return -1
```

```java
public class Solution {
    public int shortestPath(int[][] grid, int k) {
        int rows = grid.length, cols = grid[0].length;
        if (k >= rows + cols - 3) {
            return rows + cols - 2;
        }

        int[][] dirs = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
        int[][] best = new int[rows][cols];
        for (int[] row : best) {
            Arrays.fill(row, -1);
        }
        best[0][0] = k;

        Queue<int[]> q = new LinkedList<>();
        q.add(new int[]{0, 0, k});
        int steps = 0;

        while (!q.isEmpty()) {
            for (int size = q.size(); size > 0; size--) {
                int[] cur = q.poll();
                int r = cur[0], c = cur[1], remain = cur[2];
                if (r == rows - 1 && c == cols - 1) {
                    return steps;
                }
                for (int[] d : dirs) {
                    int nr = r + d[0], nc = c + d[1];
                    if (nr < 0 || nr >= rows || nc < 0 || nc >= cols) {
                        continue;
                    }
                    int left = remain - grid[nr][nc];
                    if (left > best[nr][nc]) {
                        best[nr][nc] = left;
                        q.add(new int[]{nr, nc, left});
                    }
                }
            }
            steps++;
        }

        return -1;
    }
}
```

```cpp
class Solution {
public:
    int shortestPath(vector<vector<int>>& grid, int k) {
        int rows = grid.size(), cols = grid[0].size();
        if (k >= rows + cols - 3) {
            return rows + cols - 2;
        }

        int dirs[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
        vector<vector<int>> best(rows, vector<int>(cols, -1));
        best[0][0] = k;

        queue<array<int, 3>> q;
        q.push({0, 0, k});
        int steps = 0;

        while (!q.empty()) {
            for (int size = q.size(); size > 0; size--) {
                array<int, 3> cur = q.front();
                q.pop();
                int r = cur[0], c = cur[1], remain = cur[2];
                if (r == rows - 1 && c == cols - 1) {
                    return steps;
                }
                for (auto& d : dirs) {
                    int nr = r + d[0], nc = c + d[1];
                    if (nr < 0 || nr >= rows || nc < 0 || nc >= cols) {
                        continue;
                    }
                    int left = remain - grid[nr][nc];
                    if (left > best[nr][nc]) {
                        best[nr][nc] = left;
                        q.push({nr, nc, left});
                    }
                }
            }
            steps++;
        }

        return -1;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} grid
     * @param {number} k
     * @return {number}
     */
    shortestPath(grid, k) {
        const rows = grid.length, cols = grid[0].length;
        if (k >= rows + cols - 3) {
            return rows + cols - 2;
        }

        const dirs = [[1, 0], [-1, 0], [0, 1], [0, -1]];
        const best = Array.from({ length: rows }, () => new Array(cols).fill(-1));
        best[0][0] = k;

        let frontier = [[0, 0, k]];
        let steps = 0;

        while (frontier.length > 0) {
            const next = [];
            for (const [r, c, remain] of frontier) {
                if (r === rows - 1 && c === cols - 1) {
                    return steps;
                }
                for (const [dr, dc] of dirs) {
                    const nr = r + dr, nc = c + dc;
                    if (nr < 0 || nr >= rows || nc < 0 || nc >= cols) {
                        continue;
                    }
                    const left = remain - grid[nr][nc];
                    if (left > best[nr][nc]) {
                        best[nr][nc] = left;
                        next.push([nr, nc, left]);
                    }
                }
            }
            frontier = next;
            steps++;
        }

        return -1;
    }
}
```

```csharp
public class Solution {
    public int ShortestPath(int[][] grid, int k) {
        int rows = grid.Length, cols = grid[0].Length;
        if (k >= rows + cols - 3) {
            return rows + cols - 2;
        }

        int[][] dirs = new int[][] {
            new int[] {1, 0}, new int[] {-1, 0}, new int[] {0, 1}, new int[] {0, -1}
        };
        int[,] best = new int[rows, cols];
        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                best[r, c] = -1;
            }
        }
        best[0, 0] = k;

        Queue<int[]> q = new Queue<int[]>();
        q.Enqueue(new int[] {0, 0, k});
        int steps = 0;

        while (q.Count > 0) {
            for (int size = q.Count; size > 0; size--) {
                int[] cur = q.Dequeue();
                int r = cur[0], c = cur[1], remain = cur[2];
                if (r == rows - 1 && c == cols - 1) {
                    return steps;
                }
                foreach (int[] d in dirs) {
                    int nr = r + d[0], nc = c + d[1];
                    if (nr < 0 || nr >= rows || nc < 0 || nc >= cols) {
                        continue;
                    }
                    int left = remain - grid[nr][nc];
                    if (left > best[nr, nc]) {
                        best[nr, nc] = left;
                        q.Enqueue(new int[] {nr, nc, left});
                    }
                }
            }
            steps++;
        }

        return -1;
    }
}
```

```go
func shortestPath(grid [][]int, k int) int {
    rows, cols := len(grid), len(grid[0])
    if k >= rows+cols-3 {
        return rows + cols - 2
    }

    dirs := [][2]int{{1, 0}, {-1, 0}, {0, 1}, {0, -1}}
    best := make([][]int, rows)
    for r := range best {
        best[r] = make([]int, cols)
        for c := range best[r] {
            best[r][c] = -1
        }
    }
    best[0][0] = k

    frontier := [][3]int{{0, 0, k}}
    steps := 0

    for len(frontier) > 0 {
        next := [][3]int{}
        for _, cur := range frontier {
            r, c, remain := cur[0], cur[1], cur[2]
            if r == rows-1 && c == cols-1 {
                return steps
            }
            for _, d := range dirs {
                nr, nc := r+d[0], c+d[1]
                if nr < 0 || nr >= rows || nc < 0 || nc >= cols {
                    continue
                }
                left := remain - grid[nr][nc]
                if left > best[nr][nc] {
                    best[nr][nc] = left
                    next = append(next, [3]int{nr, nc, left})
                }
            }
        }
        frontier = next
        steps++
    }

    return -1
}
```

```kotlin
class Solution {
    fun shortestPath(grid: Array<IntArray>, k: Int): Int {
        val rows = grid.size
        val cols = grid[0].size
        if (k >= rows + cols - 3) {
            return rows + cols - 2
        }

        val dirs = arrayOf(intArrayOf(1, 0), intArrayOf(-1, 0), intArrayOf(0, 1), intArrayOf(0, -1))
        val best = Array(rows) { IntArray(cols) { -1 } }
        best[0][0] = k

        val q = ArrayDeque<IntArray>()
        q.add(intArrayOf(0, 0, k))
        var steps = 0

        while (q.isNotEmpty()) {
            repeat(q.size) {
                val (r, c, remain) = q.removeFirst()
                if (r == rows - 1 && c == cols - 1) {
                    return steps
                }
                for (d in dirs) {
                    val nr = r + d[0]
                    val nc = c + d[1]
                    if (nr < 0 || nr >= rows || nc < 0 || nc >= cols) {
                        continue
                    }
                    val left = remain - grid[nr][nc]
                    if (left > best[nr][nc]) {
                        best[nr][nc] = left
                        q.add(intArrayOf(nr, nc, left))
                    }
                }
            }
            steps++
        }

        return -1
    }
}
```

```swift
class Solution {
    func shortestPath(_ grid: [[Int]], _ k: Int) -> Int {
        let rows = grid.count, cols = grid[0].count
        if k >= rows + cols - 3 {
            return rows + cols - 2
        }

        let dirs = [(1, 0), (-1, 0), (0, 1), (0, -1)]
        var best = [[Int]](repeating: [Int](repeating: -1, count: cols), count: rows)
        best[0][0] = k

        var frontier = [(0, 0, k)]
        var steps = 0

        while !frontier.isEmpty {
            var next = [(Int, Int, Int)]()
            for (r, c, remain) in frontier {
                if r == rows - 1 && c == cols - 1 {
                    return steps
                }
                for (dr, dc) in dirs {
                    let nr = r + dr, nc = c + dc
                    if nr < 0 || nr >= rows || nc < 0 || nc >= cols {
                        continue
                    }
                    let left = remain - grid[nr][nc]
                    if left > best[nr][nc] {
                        best[nr][nc] = left
                        next.append((nr, nc, left))
                    }
                }
            }
            frontier = next
            steps += 1
        }

        return -1
    }
}
```

```rust
impl Solution {
    pub fn shortest_path(grid: Vec<Vec<i32>>, k: i32) -> i32 {
        let rows = grid.len();
        let cols = grid[0].len();
        if k >= rows as i32 + cols as i32 - 3 {
            return rows as i32 + cols as i32 - 2;
        }

        let dirs: [(i32, i32); 4] = [(1, 0), (-1, 0), (0, 1), (0, -1)];
        let mut best = vec![vec![-1; cols]; rows];
        best[0][0] = k;

        let mut frontier: Vec<(usize, usize, i32)> = vec![(0, 0, k)];
        let mut steps = 0;

        while !frontier.is_empty() {
            let mut next = Vec::new();
            for &(r, c, remain) in &frontier {
                if r == rows - 1 && c == cols - 1 {
                    return steps;
                }
                for &(dr, dc) in &dirs {
                    let nr = r as i32 + dr;
                    let nc = c as i32 + dc;
                    if nr < 0 || nr >= rows as i32 || nc < 0 || nc >= cols as i32 {
                        continue;
                    }
                    let (nr, nc) = (nr as usize, nc as usize);
                    let left = remain - grid[nr][nc];
                    if left > best[nr][nc] {
                        best[nr][nc] = left;
                        next.push((nr, nc, left));
                    }
                }
            }
            frontier = next;
            steps += 1;
        }

        -1
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} grid
     * @param {number} k
     * @return {number}
     */
    shortestPath(grid: number[][], k: number): number {
        const rows = grid.length, cols = grid[0].length;
        if (k >= rows + cols - 3) {
            return rows + cols - 2;
        }

        const dirs: number[][] = [[1, 0], [-1, 0], [0, 1], [0, -1]];
        const best: number[][] = Array.from({ length: rows }, () =>
            new Array(cols).fill(-1),
        );
        best[0][0] = k;

        let frontier: number[][] = [[0, 0, k]];
        let steps = 0;

        while (frontier.length > 0) {
            const next: number[][] = [];
            for (const [r, c, remain] of frontier) {
                if (r === rows - 1 && c === cols - 1) {
                    return steps;
                }
                for (const [dr, dc] of dirs) {
                    const nr = r + dr, nc = c + dc;
                    if (nr < 0 || nr >= rows || nc < 0 || nc >= cols) {
                        continue;
                    }
                    const left = remain - grid[nr][nc];
                    if (left > best[nr][nc]) {
                        best[nr][nc] = left;
                        next.push([nr, nc, left]);
                    }
                }
            }
            frontier = next;
            steps++;
        }

        return -1;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \cdot n \cdot \min(k, m + n))$
- Space complexity: $O(m \cdot n \cdot \min(k, m + n))$

> Where $m$ is the number of rows, $n$ is the number of columns, and $k$ is the number of obstacles we may remove. A cell can be queued once for each strictly larger `remain` value, and the shortcut keeps `k` below `m + n - 3` whenever the BFS runs.

---

## Common Pitfalls

### Tracking Only Visited Cells

Marking a cell as visited the first time it is reached ignores how many removals were left. A later arrival with more removals left may be the only one that can break through a wall ahead. The search state must include `remain`, or at least keep the best `remain` per cell.

### Checking for a Negative `remain` Too Late

The cost of a move depends on the cell being entered. Compute `left = remain - grid[nr][nc]` and skip the move when `left` is negative before reading `visited[nr][nc][left]`. Checking afterward indexes the table with `-1`, which crashes or reads the wrong entry depending on the language (Python silently reads the entry for `k` removals). Because the start cell is empty, `remain` begins at exactly `k`.

### Forgetting the Trivial Cases

A grid with a single cell needs `0` steps, and a large `k` means the shortest route is just the Manhattan path. Returning `rows + cols - 2` early handles both and avoids allocating a huge state table when `k` is far bigger than any path needs.
