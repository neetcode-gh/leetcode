## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Graph Traversal (BFS / DFS)** - Counting connected components (islands) in a 2D binary grid
- **Graph Connectivity & Articulation Points** - Identifying cut vertices whose removal increases the number of connected components
- **Tarjan's Algorithm** - Computing discovery times (`disc`) and low-link values (`low`) in a single DFS pass

---

## 1. Brute Force (Remove One Cell at a Time)

### Intuition

A key geometric observation bounds the answer to at most `2`: any connected island in a 2D grid has at least one corner-like cell (such as the topmost-leftmost land cell) with at most `2` land neighbors. Removing those neighbors isolates that cell (or clears the entire island if only `2` cells exist), so we never need more than `2` days.

Therefore, only three outcomes are possible:
- `0` days if the grid is already disconnected (`0` islands or at least `2` islands).
- `1` day if changing a single land cell to water leaves the grid with `!= 1` island.
- `2` days otherwise.

Since the grid has at most $30 \times 30 = 900$ cells, we can simply test removing each land cell one by one and recounting the islands.

### Algorithm

1. Write a helper `countIslands(grid)` that uses BFS to count the number of connected components of `1`s without mutating the original grid.
2. If `countIslands(grid) != 1`, the grid is already disconnected, so return `0`.
3. Iterate over every cell `(r, c)` in the grid:
   - If `grid[r][c] == 1`, temporarily set `grid[r][c] = 0`.
   - Recompute `countIslands(grid)` and restore `grid[r][c] = 1`.
   - If the island count is not `1`, return `1`.
4. If no single cell removal disconnects the island, return `2`.

::tabs-start

```python
class Solution:
    def minDays(self, grid: List[List[int]]) -> int:
        rows, cols = len(grid), len(grid[0])
        directions = [(1, 0), (-1, 0), (0, 1), (0, -1)]

        def countIslands() -> int:
            visited = [[False] * cols for _ in range(rows)]
            islands = 0
            for r in range(rows):
                for c in range(cols):
                    if grid[r][c] == 1 and not visited[r][c]:
                        islands += 1
                        queue = [(r, c)]
                        visited[r][c] = True
                        for cr, cc in queue:
                            for dr, dc in directions:
                                nr, nc = cr + dr, cc + dc
                                if (
                                    0 <= nr < rows
                                    and 0 <= nc < cols
                                    and grid[nr][nc] == 1
                                    and not visited[nr][nc]
                                ):
                                    visited[nr][nc] = True
                                    queue.append((nr, nc))
            return islands

        if countIslands() != 1:
            return 0

        for r in range(rows):
            for c in range(cols):
                if grid[r][c] == 1:
                    grid[r][c] = 0
                    disconnected = countIslands() != 1
                    grid[r][c] = 1
                    if disconnected:
                        return 1

        return 2
```

```java
public class Solution {
    private static final int[][] DIRS = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

    public int minDays(int[][] grid) {
        if (countIslands(grid) != 1) {
            return 0;
        }

        int rows = grid.length, cols = grid[0].length;
        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                if (grid[r][c] == 1) {
                    grid[r][c] = 0;
                    boolean disconnected = countIslands(grid) != 1;
                    grid[r][c] = 1;
                    if (disconnected) {
                        return 1;
                    }
                }
            }
        }

        return 2;
    }

    private int countIslands(int[][] grid) {
        int rows = grid.length, cols = grid[0].length;
        boolean[][] visited = new boolean[rows][cols];
        int islands = 0;

        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                if (grid[r][c] == 1 && !visited[r][c]) {
                    islands++;
                    Deque<int[]> queue = new ArrayDeque<>();
                    queue.offer(new int[]{r, c});
                    visited[r][c] = true;
                    while (!queue.isEmpty()) {
                        int[] cur = queue.poll();
                        for (int[] d : DIRS) {
                            int nr = cur[0] + d[0], nc = cur[1] + d[1];
                            if (nr >= 0 && nr < rows && nc >= 0 && nc < cols
                                    && grid[nr][nc] == 1 && !visited[nr][nc]) {
                                visited[nr][nc] = true;
                                queue.offer(new int[]{nr, nc});
                            }
                        }
                    }
                }
            }
        }

        return islands;
    }
}
```

```cpp
class Solution {
public:
    int minDays(vector<vector<int>>& grid) {
        if (countIslands(grid) != 1) {
            return 0;
        }

        int rows = grid.size(), cols = grid[0].size();
        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                if (grid[r][c] == 1) {
                    grid[r][c] = 0;
                    bool disconnected = countIslands(grid) != 1;
                    grid[r][c] = 1;
                    if (disconnected) {
                        return 1;
                    }
                }
            }
        }

        return 2;
    }

private:
    int countIslands(const vector<vector<int>>& grid) {
        int rows = grid.size(), cols = grid[0].size();
        vector<vector<bool>> visited(rows, vector<bool>(cols, false));
        int dirs[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
        int islands = 0;

        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                if (grid[r][c] == 1 && !visited[r][c]) {
                    islands++;
                    queue<pair<int, int>> q;
                    q.push({r, c});
                    visited[r][c] = true;
                    while (!q.empty()) {
                        auto [cr, cc] = q.front();
                        q.pop();
                        for (auto& d : dirs) {
                            int nr = cr + d[0], nc = cc + d[1];
                            if (nr >= 0 && nr < rows && nc >= 0 && nc < cols &&
                                grid[nr][nc] == 1 && !visited[nr][nc]) {
                                visited[nr][nc] = true;
                                q.push({nr, nc});
                            }
                        }
                    }
                }
            }
        }

        return islands;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} grid
     * @return {number}
     */
    minDays(grid) {
        const rows = grid.length;
        const cols = grid[0].length;
        const dirs = [
            [1, 0],
            [-1, 0],
            [0, 1],
            [0, -1],
        ];

        const countIslands = () => {
            const visited = Array.from({ length: rows }, () =>
                Array(cols).fill(false),
            );
            let islands = 0;

            for (let r = 0; r < rows; r++) {
                for (let c = 0; c < cols; c++) {
                    if (grid[r][c] === 1 && !visited[r][c]) {
                        islands++;
                        const queue = [[r, c]];
                        visited[r][c] = true;
                        let head = 0;
                        while (head < queue.length) {
                            const [cr, cc] = queue[head++];
                            for (const [dr, dc] of dirs) {
                                const nr = cr + dr;
                                const nc = cc + dc;
                                if (
                                    nr >= 0 &&
                                    nr < rows &&
                                    nc >= 0 &&
                                    nc < cols &&
                                    grid[nr][nc] === 1 &&
                                    !visited[nr][nc]
                                ) {
                                    visited[nr][nc] = true;
                                    queue.push([nr, nc]);
                                }
                            }
                        }
                    }
                }
            }
            return islands;
        };

        if (countIslands() !== 1) {
            return 0;
        }

        for (let r = 0; r < rows; r++) {
            for (let c = 0; c < cols; c++) {
                if (grid[r][c] === 1) {
                    grid[r][c] = 0;
                    const disconnected = countIslands() !== 1;
                    grid[r][c] = 1;
                    if (disconnected) {
                        return 1;
                    }
                }
            }
        }

        return 2;
    }
}
```

```csharp
public class Solution {
    private static readonly int[][] Dirs = new int[][] {
        new int[] { 1, 0 }, new int[] { -1, 0 },
        new int[] { 0, 1 }, new int[] { 0, -1 }
    };

    public int MinDays(int[][] grid) {
        if (CountIslands(grid) != 1) {
            return 0;
        }

        int rows = grid.Length, cols = grid[0].Length;
        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                if (grid[r][c] == 1) {
                    grid[r][c] = 0;
                    bool disconnected = CountIslands(grid) != 1;
                    grid[r][c] = 1;
                    if (disconnected) {
                        return 1;
                    }
                }
            }
        }

        return 2;
    }

    private int CountIslands(int[][] grid) {
        int rows = grid.Length, cols = grid[0].Length;
        bool[,] visited = new bool[rows, cols];
        int islands = 0;

        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                if (grid[r][c] == 1 && !visited[r, c]) {
                    islands++;
                    var queue = new Queue<(int, int)>();
                    queue.Enqueue((r, c));
                    visited[r, c] = true;
                    while (queue.Count > 0) {
                        var (cr, cc) = queue.Dequeue();
                        foreach (var d in Dirs) {
                            int nr = cr + d[0], nc = cc + d[1];
                            if (nr >= 0 && nr < rows && nc >= 0 && nc < cols &&
                                grid[nr][nc] == 1 && !visited[nr, nc]) {
                                visited[nr, nc] = true;
                                queue.Enqueue((nr, nc));
                            }
                        }
                    }
                }
            }
        }

        return islands;
    }
}
```

```go
func minDays(grid [][]int) int {
    rows, cols := len(grid), len(grid[0])
    dirs := [][2]int{{1, 0}, {-1, 0}, {0, 1}, {0, -1}}

    countIslands := func() int {
        visited := make([][]bool, rows)
        for i := range visited {
            visited[i] = make([]bool, cols)
        }
        islands := 0
        for r := 0; r < rows; r++ {
            for c := 0; c < cols; c++ {
                if grid[r][c] == 1 && !visited[r][c] {
                    islands++
                    queue := [][2]int{{r, c}}
                    visited[r][c] = true
                    for head := 0; head < len(queue); head++ {
                        cr, cc := queue[head][0], queue[head][1]
                        for _, d := range dirs {
                            nr, nc := cr+d[0], cc+d[1]
                            if nr >= 0 && nr < rows && nc >= 0 && nc < cols &&
                                grid[nr][nc] == 1 && !visited[nr][nc] {
                                visited[nr][nc] = true
                                queue = append(queue, [2]int{nr, nc})
                            }
                        }
                    }
                }
            }
        }
        return islands
    }

    if countIslands() != 1 {
        return 0
    }

    for r := 0; r < rows; r++ {
        for c := 0; c < cols; c++ {
            if grid[r][c] == 1 {
                grid[r][c] = 0
                disconnected := countIslands() != 1
                grid[r][c] = 1
                if disconnected {
                    return 1
                }
            }
        }
    }

    return 2
}
```

```kotlin
class Solution {
    fun minDays(grid: Array<IntArray>): Int {
        val rows = grid.size
        val cols = grid[0].size
        val dirs = arrayOf(intArrayOf(1, 0), intArrayOf(-1, 0), intArrayOf(0, 1), intArrayOf(0, -1))

        fun countIslands(): Int {
            val visited = Array(rows) { BooleanArray(cols) }
            var islands = 0
            for (r in 0 until rows) {
                for (c in 0 until cols) {
                    if (grid[r][c] == 1 && !visited[r][c]) {
                        islands++
                        val queue = java.util.ArrayDeque<IntArray>()
                        queue.add(intArrayOf(r, c))
                        visited[r][c] = true
                        while (queue.isNotEmpty()) {
                            val (cr, cc) = queue.poll()
                            for (d in dirs) {
                                val nr = cr + d[0]
                                val nc = cc + d[1]
                                if (nr in 0 until rows && nc in 0 until cols &&
                                    grid[nr][nc] == 1 && !visited[nr][nc]
                                ) {
                                    visited[nr][nc] = true
                                    queue.add(intArrayOf(nr, nc))
                                }
                            }
                        }
                    }
                }
            }
            return islands
        }

        if (countIslands() != 1) {
            return 0
        }

        for (r in 0 until rows) {
            for (c in 0 until cols) {
                if (grid[r][c] == 1) {
                    grid[r][c] = 0
                    val disconnected = countIslands() != 1
                    grid[r][c] = 1
                    if (disconnected) {
                        return 1
                    }
                }
            }
        }

        return 2
    }
}
```

```swift
class Solution {
    func minDays(_ grid: [[Int]]) -> Int {
        var grid = grid
        let rows = grid.count
        let cols = grid[0].count
        let dirs = [(1, 0), (-1, 0), (0, 1), (0, -1)]

        func countIslands() -> Int {
            var visited = Array(repeating: Array(repeating: false, count: cols), count: rows)
            var islands = 0
            for r in 0..<rows {
                for c in 0..<cols {
                    if grid[r][c] == 1 && !visited[r][c] {
                        islands += 1
                        var queue = [(r, c)]
                        visited[r][c] = true
                        var head = 0
                        while head < queue.count {
                            let (cr, cc) = queue[head]
                            head += 1
                            for (dr, dc) in dirs {
                                let nr = cr + dr
                                let nc = cc + dc
                                if nr >= 0 && nr < rows && nc >= 0 && nc < cols &&
                                    grid[nr][nc] == 1 && !visited[nr][nc] {
                                    visited[nr][nc] = true
                                    queue.append((nr, nc))
                                }
                            }
                        }
                    }
                }
            }
            return islands
        }

        if countIslands() != 1 {
            return 0
        }

        for r in 0..<rows {
            for c in 0..<cols {
                if grid[r][c] == 1 {
                    grid[r][c] = 0
                    let disconnected = countIslands() != 1
                    grid[r][c] = 1
                    if disconnected {
                        return 1
                    }
                }
            }
        }

        return 2
    }
}
```

```rust
impl Solution {
    pub fn min_days(mut grid: Vec<Vec<i32>>) -> i32 {
        fn count_islands(grid: &[Vec<i32>]) -> i32 {
            let rows = grid.len();
            let cols = grid[0].len();
            let mut visited = vec![vec![false; cols]; rows];
            let dirs: [(isize, isize); 4] = [(1, 0), (-1, 0), (0, 1), (0, -1)];
            let mut islands = 0;

            for r in 0..rows {
                for c in 0..cols {
                    if grid[r][c] == 1 && !visited[r][c] {
                        islands += 1;
                        let mut queue = std::collections::VecDeque::new();
                        queue.push_back((r, c));
                        visited[r][c] = true;
                        while let Some((cr, cc)) = queue.pop_front() {
                            for &(dr, dc) in &dirs {
                                let nr = cr as isize + dr;
                                let nc = cc as isize + dc;
                                if nr >= 0 && nr < rows as isize && nc >= 0 && nc < cols as isize {
                                    let (nr, nc) = (nr as usize, nc as usize);
                                    if grid[nr][nc] == 1 && !visited[nr][nc] {
                                        visited[nr][nc] = true;
                                        queue.push_back((nr, nc));
                                    }
                                }
                            }
                        }
                    }
                }
            }
            islands
        }

        if count_islands(&grid) != 1 {
            return 0;
        }

        let rows = grid.len();
        let cols = grid[0].len();
        for r in 0..rows {
            for c in 0..cols {
                if grid[r][c] == 1 {
                    grid[r][c] = 0;
                    let disconnected = count_islands(&grid) != 1;
                    grid[r][c] = 1;
                    if disconnected {
                        return 1;
                    }
                }
            }
        }

        2
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} grid
     * @return {number}
     */
    minDays(grid: number[][]): number {
        const rows = grid.length;
        const cols = grid[0].length;
        const dirs = [
            [1, 0],
            [-1, 0],
            [0, 1],
            [0, -1],
        ];

        const countIslands = (): number => {
            const visited: boolean[][] = Array.from({ length: rows }, () =>
                Array(cols).fill(false),
            );
            let islands = 0;

            for (let r = 0; r < rows; r++) {
                for (let c = 0; c < cols; c++) {
                    if (grid[r][c] === 1 && !visited[r][c]) {
                        islands++;
                        const queue: [number, number][] = [[r, c]];
                        visited[r][c] = true;
                        let head = 0;
                        while (head < queue.length) {
                            const [cr, cc] = queue[head++];
                            for (const [dr, dc] of dirs) {
                                const nr = cr + dr;
                                const nc = cc + dc;
                                if (
                                    nr >= 0 &&
                                    nr < rows &&
                                    nc >= 0 &&
                                    nc < cols &&
                                    grid[nr][nc] === 1 &&
                                    !visited[nr][nc]
                                ) {
                                    visited[nr][nc] = true;
                                    queue.push([nr, nc]);
                                }
                            }
                        }
                    }
                }
            }
            return islands;
        };

        if (countIslands() !== 1) {
            return 0;
        }

        for (let r = 0; r < rows; r++) {
            for (let c = 0; c < cols; c++) {
                if (grid[r][c] === 1) {
                    grid[r][c] = 0;
                    const disconnected = countIslands() !== 1;
                    grid[r][c] = 1;
                    if (disconnected) {
                        return 1;
                    }
                }
            }
        }

        return 2;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O((m \cdot n)^2)$
- Space complexity: $O(m \cdot n)$

> Where $m$ is the number of rows and $n$ is the number of columns in `grid`. Each island count takes $O(m \cdot n)$ time, and in the worst case we run it once for every land cell.

---

## 2. Tarjan's Algorithm (Articulation Points)

### Intuition

Instead of repeatedly removing cells and recounting islands, we can solve the problem in a single graph traversal using **Tarjan's algorithm for articulation points**. A single land cell disconnects an island of size at least `2` if and only if that cell is an **articulation point** (cut vertex) of the land graph.

During one DFS pass over all land cells, we track:
- The number of islands (`islands`).
- The total number of land cells (`totalLand`).
- Whether any articulation point exists (`hasArticulationPoint`).

A non-root node $u$ is an articulation point if it has a DFS child $v$ with `low[v] >= disc[u]`, meaning $v$'s subtree cannot reach any ancestor of $u$ without passing through $u$. The DFS root is an articulation point if it has at least `2` children in the DFS tree.

### Algorithm

1. Initialize `disc` and `low` matrices with `-1`, along with `timer = 0`, `islands = 0`, `totalLand = 0`, and `hasArticulationPoint = false`.
2. Scan every cell `(r, c)`. Whenever `grid[r][c] == 1` and `disc[r][c] == -1`:
   - Increment `islands` and run Tarjan's DFS starting from `(r, c)` with no parent `(-1, -1)`.
3. In `dfs(r, c, pr, pc)`:
   - Set `disc[r][c] = low[r][c] = timer++` and increment `totalLand`.
   - Track `children = 0`. For each 4-directional land neighbor `(nr, nc)`:
     - Skip the parent `(pr, pc)`.
     - If `disc[nr][nc] == -1`:
       - Increment `children`, recurse on `(nr, nc)`, and update `low[r][c] = min(low[r][c], low[nr][nc])`.
       - If `(r, c)` is not the root (`pr != -1`) and `low[nr][nc] >= disc[r][c]`, mark `hasArticulationPoint = true`.
     - Else update `low[r][c] = min(low[r][c], disc[nr][nc])`.
   - If `(r, c)` is the root (`pr == -1`) and `children > 1`, mark `hasArticulationPoint = true`.
4. After scanning the grid:
   - If `islands != 1`, return `0`.
   - If `totalLand == 1` or `hasArticulationPoint`, return `1`.
   - Otherwise, return `2`.

::tabs-start

```python
class Solution:
    def minDays(self, grid: List[List[int]]) -> int:
        rows, cols = len(grid), len(grid[0])
        sys.setrecursionlimit(max(2000, rows * cols + 100))

        disc = [[-1] * cols for _ in range(rows)]
        low = [[-1] * cols for _ in range(rows)]
        directions = [(1, 0), (-1, 0), (0, 1), (0, -1)]

        timer = 0
        islands = 0
        totalLand = 0
        hasArticulationPoint = False

        def dfs(r: int, c: int, pr: int, pc: int) -> None:
            nonlocal timer, totalLand, hasArticulationPoint
            disc[r][c] = low[r][c] = timer
            timer += 1
            totalLand += 1
            children = 0

            for dr, dc in directions:
                nr, nc = r + dr, c + dc
                if not (0 <= nr < rows and 0 <= nc < cols) or grid[nr][nc] == 0:
                    continue
                if nr == pr and nc == pc:
                    continue
                if disc[nr][nc] == -1:
                    children += 1
                    dfs(nr, nc, r, c)
                    low[r][c] = min(low[r][c], low[nr][nc])
                    if pr != -1 and low[nr][nc] >= disc[r][c]:
                        hasArticulationPoint = True
                else:
                    low[r][c] = min(low[r][c], disc[nr][nc])

            if pr == -1 and children > 1:
                hasArticulationPoint = True

        for r in range(rows):
            for c in range(cols):
                if grid[r][c] == 1 and disc[r][c] == -1:
                    islands += 1
                    dfs(r, c, -1, -1)

        if islands != 1:
            return 0
        if totalLand == 1 or hasArticulationPoint:
            return 1
        return 2
```

```java
public class Solution {
    private static final int[][] DIRS = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

    public int minDays(int[][] grid) {
        int rows = grid.length, cols = grid[0].length;
        int[][] disc = new int[rows][cols];
        int[][] low = new int[rows][cols];
        for (int r = 0; r < rows; r++) {
            Arrays.fill(disc[r], -1);
            Arrays.fill(low[r], -1);
        }

        // state[0] = timer, state[1] = totalLand, state[2] = hasArticulationPoint (0 or 1)
        int[] state = new int[3];
        int islands = 0;

        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                if (grid[r][c] == 1 && disc[r][c] == -1) {
                    islands++;
                    dfs(grid, r, c, -1, -1, disc, low, state);
                }
            }
        }

        if (islands != 1) {
            return 0;
        }
        if (state[1] == 1 || state[2] == 1) {
            return 1;
        }
        return 2;
    }

    private void dfs(int[][] grid, int r, int c, int pr, int pc,
                     int[][] disc, int[][] low, int[] state) {
        int rows = grid.length, cols = grid[0].length;
        disc[r][c] = low[r][c] = state[0]++;
        state[1]++;
        int children = 0;

        for (int[] d : DIRS) {
            int nr = r + d[0], nc = c + d[1];
            if (nr < 0 || nr >= rows || nc < 0 || nc >= cols || grid[nr][nc] == 0) {
                continue;
            }
            if (nr == pr && nc == pc) {
                continue;
            }
            if (disc[nr][nc] == -1) {
                children++;
                dfs(grid, nr, nc, r, c, disc, low, state);
                low[r][c] = Math.min(low[r][c], low[nr][nc]);
                if (pr != -1 && low[nr][nc] >= disc[r][c]) {
                    state[2] = 1;
                }
            } else {
                low[r][c] = Math.min(low[r][c], disc[nr][nc]);
            }
        }

        if (pr == -1 && children > 1) {
            state[2] = 1;
        }
    }
}
```

```cpp
class Solution {
public:
    int minDays(vector<vector<int>>& grid) {
        int rows = grid.size(), cols = grid[0].size();
        vector<vector<int>> disc(rows, vector<int>(cols, -1));
        vector<vector<int>> low(rows, vector<int>(cols, -1));
        int timer = 0, islands = 0, totalLand = 0;
        bool hasArticulationPoint = false;

        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                if (grid[r][c] == 1 && disc[r][c] == -1) {
                    islands++;
                    dfs(grid, r, c, -1, -1, disc, low, timer, totalLand, hasArticulationPoint);
                }
            }
        }

        if (islands != 1) {
            return 0;
        }
        if (totalLand == 1 || hasArticulationPoint) {
            return 1;
        }
        return 2;
    }

private:
    void dfs(const vector<vector<int>>& grid, int r, int c, int pr, int pc,
             vector<vector<int>>& disc, vector<vector<int>>& low,
             int& timer, int& totalLand, bool& hasArticulationPoint) {
        int rows = grid.size(), cols = grid[0].size();
        static const int dirs[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
        disc[r][c] = low[r][c] = timer++;
        totalLand++;
        int children = 0;

        for (auto& d : dirs) {
            int nr = r + d[0], nc = c + d[1];
            if (nr < 0 || nr >= rows || nc < 0 || nc >= cols || grid[nr][nc] == 0) {
                continue;
            }
            if (nr == pr && nc == pc) {
                continue;
            }
            if (disc[nr][nc] == -1) {
                children++;
                dfs(grid, nr, nc, r, c, disc, low, timer, totalLand, hasArticulationPoint);
                low[r][c] = min(low[r][c], low[nr][nc]);
                if (pr != -1 && low[nr][nc] >= disc[r][c]) {
                    hasArticulationPoint = true;
                }
            } else {
                low[r][c] = min(low[r][c], disc[nr][nc]);
            }
        }

        if (pr == -1 && children > 1) {
            hasArticulationPoint = true;
        }
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} grid
     * @return {number}
     */
    minDays(grid) {
        const rows = grid.length;
        const cols = grid[0].length;
        const disc = Array.from({ length: rows }, () => Array(cols).fill(-1));
        const low = Array.from({ length: rows }, () => Array(cols).fill(-1));
        const dirs = [
            [1, 0],
            [-1, 0],
            [0, 1],
            [0, -1],
        ];

        let timer = 0;
        let islands = 0;
        let totalLand = 0;
        let hasArticulationPoint = false;

        const dfs = (r, c, pr, pc) => {
            disc[r][c] = low[r][c] = timer++;
            totalLand++;
            let children = 0;

            for (const [dr, dc] of dirs) {
                const nr = r + dr;
                const nc = c + dc;
                if (
                    nr < 0 ||
                    nr >= rows ||
                    nc < 0 ||
                    nc >= cols ||
                    grid[nr][nc] === 0
                ) {
                    continue;
                }
                if (nr === pr && nc === pc) {
                    continue;
                }
                if (disc[nr][nc] === -1) {
                    children++;
                    dfs(nr, nc, r, c);
                    low[r][c] = Math.min(low[r][c], low[nr][nc]);
                    if (pr !== -1 && low[nr][nc] >= disc[r][c]) {
                        hasArticulationPoint = true;
                    }
                } else {
                    low[r][c] = Math.min(low[r][c], disc[nr][nc]);
                }
            }

            if (pr === -1 && children > 1) {
                hasArticulationPoint = true;
            }
        };

        for (let r = 0; r < rows; r++) {
            for (let c = 0; c < cols; c++) {
                if (grid[r][c] === 1 && disc[r][c] === -1) {
                    islands++;
                    dfs(r, c, -1, -1);
                }
            }
        }

        if (islands !== 1) {
            return 0;
        }
        if (totalLand === 1 || hasArticulationPoint) {
            return 1;
        }
        return 2;
    }
}
```

```csharp
public class Solution {
    private static readonly int[][] Dirs = new int[][] {
        new int[] { 1, 0 }, new int[] { -1, 0 },
        new int[] { 0, 1 }, new int[] { 0, -1 }
    };

    public int MinDays(int[][] grid) {
        int rows = grid.Length, cols = grid[0].Length;
        int[,] disc = new int[rows, cols];
        int[,] low = new int[rows, cols];
        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                disc[r, c] = -1;
                low[r, c] = -1;
            }
        }

        int timer = 0, islands = 0, totalLand = 0;
        bool hasArticulationPoint = false;

        void Dfs(int r, int c, int pr, int pc) {
            disc[r, c] = low[r, c] = timer++;
            totalLand++;
            int children = 0;

            foreach (var d in Dirs) {
                int nr = r + d[0], nc = c + d[1];
                if (nr < 0 || nr >= rows || nc < 0 || nc >= cols || grid[nr][nc] == 0) {
                    continue;
                }
                if (nr == pr && nc == pc) {
                    continue;
                }
                if (disc[nr, nc] == -1) {
                    children++;
                    Dfs(nr, nc, r, c);
                    low[r, c] = Math.Min(low[r, c], low[nr, nc]);
                    if (pr != -1 && low[nr, nc] >= disc[r, c]) {
                        hasArticulationPoint = true;
                    }
                } else {
                    low[r, c] = Math.Min(low[r, c], disc[nr, nc]);
                }
            }

            if (pr == -1 && children > 1) {
                hasArticulationPoint = true;
            }
        }

        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                if (grid[r][c] == 1 && disc[r, c] == -1) {
                    islands++;
                    Dfs(r, c, -1, -1);
                }
            }
        }

        if (islands != 1) {
            return 0;
        }
        if (totalLand == 1 || hasArticulationPoint) {
            return 1;
        }
        return 2;
    }
}
```

```go
func minDays(grid [][]int) int {
    rows, cols := len(grid), len(grid[0])
    disc := make([][]int, rows)
    low := make([][]int, rows)
    for r := 0; r < rows; r++ {
        disc[r] = make([]int, cols)
        low[r] = make([]int, cols)
        for c := 0; c < cols; c++ {
            disc[r][c] = -1
            low[r][c] = -1
        }
    }

    dirs := [][2]int{{1, 0}, {-1, 0}, {0, 1}, {0, -1}}
    timer, islands, totalLand := 0, 0, 0
    hasArticulationPoint := false

    var dfs func(r, c, pr, pc int)
    dfs = func(r, c, pr, pc int) {
        disc[r][c] = timer
        low[r][c] = timer
        timer++
        totalLand++
        children := 0

        for _, d := range dirs {
            nr, nc := r+d[0], c+d[1]
            if nr < 0 || nr >= rows || nc < 0 || nc >= cols || grid[nr][nc] == 0 {
                continue
            }
            if nr == pr && nc == pc {
                continue
            }
            if disc[nr][nc] == -1 {
                children++
                dfs(nr, nc, r, c)
                if low[nr][nc] < low[r][c] {
                    low[r][c] = low[nr][nc]
                }
                if pr != -1 && low[nr][nc] >= disc[r][c] {
                    hasArticulationPoint = true
                }
            } else if disc[nr][nc] < low[r][c] {
                low[r][c] = disc[nr][nc]
            }
        }

        if pr == -1 && children > 1 {
            hasArticulationPoint = true
        }
    }

    for r := 0; r < rows; r++ {
        for c := 0; c < cols; c++ {
            if grid[r][c] == 1 && disc[r][c] == -1 {
                islands++
                dfs(r, c, -1, -1)
            }
        }
    }

    if islands != 1 {
        return 0
    }
    if totalLand == 1 || hasArticulationPoint {
        return 1
    }
    return 2
}
```

```kotlin
class Solution {
    fun minDays(grid: Array<IntArray>): Int {
        val rows = grid.size
        val cols = grid[0].size
        val disc = Array(rows) { IntArray(cols) { -1 } }
        val low = Array(rows) { IntArray(cols) { -1 } }
        val dirs = arrayOf(intArrayOf(1, 0), intArrayOf(-1, 0), intArrayOf(0, 1), intArrayOf(0, -1))

        var timer = 0
        var islands = 0
        var totalLand = 0
        var hasArticulationPoint = false

        fun dfs(r: Int, c: Int, pr: Int, pc: Int) {
            disc[r][c] = timer
            low[r][c] = timer
            timer++
            totalLand++
            var children = 0

            for (d in dirs) {
                val nr = r + d[0]
                val nc = c + d[1]
                if (nr !in 0 until rows || nc !in 0 until cols || grid[nr][nc] == 0) {
                    continue
                }
                if (nr == pr && nc == pc) {
                    continue
                }
                if (disc[nr][nc] == -1) {
                    children++
                    dfs(nr, nc, r, c)
                    low[r][c] = minOf(low[r][c], low[nr][nc])
                    if (pr != -1 && low[nr][nc] >= disc[r][c]) {
                        hasArticulationPoint = true
                    }
                } else {
                    low[r][c] = minOf(low[r][c], disc[nr][nc])
                }
            }

            if (pr == -1 && children > 1) {
                hasArticulationPoint = true
            }
        }

        for (r in 0 until rows) {
            for (c in 0 until cols) {
                if (grid[r][c] == 1 && disc[r][c] == -1) {
                    islands++
                    dfs(r, c, -1, -1)
                }
            }
        }

        if (islands != 1) {
            return 0
        }
        if (totalLand == 1 || hasArticulationPoint) {
            return 1
        }
        return 2
    }
}
```

```swift
class Solution {
    func minDays(_ grid: [[Int]]) -> Int {
        let rows = grid.count
        let cols = grid[0].count
        var disc = Array(repeating: Array(repeating: -1, count: cols), count: rows)
        var low = Array(repeating: Array(repeating: -1, count: cols), count: rows)
        let dirs = [(1, 0), (-1, 0), (0, 1), (0, -1)]

        var timer = 0
        var islands = 0
        var totalLand = 0
        var hasArticulationPoint = false

        func dfs(_ r: Int, _ c: Int, _ pr: Int, _ pc: Int) {
            disc[r][c] = timer
            low[r][c] = timer
            timer += 1
            totalLand += 1
            var children = 0

            for (dr, dc) in dirs {
                let nr = r + dr
                let nc = c + dc
                if nr < 0 || nr >= rows || nc < 0 || nc >= cols || grid[nr][nc] == 0 {
                    continue
                }
                if nr == pr && nc == pc {
                    continue
                }
                if disc[nr][nc] == -1 {
                    children += 1
                    dfs(nr, nc, r, c)
                    low[r][c] = min(low[r][c], low[nr][nc])
                    if pr != -1 && low[nr][nc] >= disc[r][c] {
                        hasArticulationPoint = true
                    }
                } else {
                    low[r][c] = min(low[r][c], disc[nr][nc])
                }
            }

            if pr == -1 && children > 1 {
                hasArticulationPoint = true
            }
        }

        for r in 0..<rows {
            for c in 0..<cols {
                if grid[r][c] == 1 && disc[r][c] == -1 {
                    islands += 1
                    dfs(r, c, -1, -1)
                }
            }
        }

        if islands != 1 {
            return 0
        }
        if totalLand == 1 || hasArticulationPoint {
            return 1
        }
        return 2
    }
}
```

```rust
impl Solution {
    pub fn min_days(grid: Vec<Vec<i32>>) -> i32 {
        let rows = grid.len();
        let cols = grid[0].len();
        let mut disc = vec![vec![-1i32; cols]; rows];
        let mut low = vec![vec![-1i32; cols]; rows];
        let mut timer = 0i32;
        let mut islands = 0i32;
        let mut total_land = 0i32;
        let mut has_articulation_point = false;

        fn dfs(
            grid: &[Vec<i32>],
            r: usize,
            c: usize,
            pr: isize,
            pc: isize,
            disc: &mut [Vec<i32>],
            low: &mut [Vec<i32>],
            timer: &mut i32,
            total_land: &mut i32,
            has_ap: &mut bool,
        ) {
            let rows = grid.len() as isize;
            let cols = grid[0].len() as isize;
            let dirs: [(isize, isize); 4] = [(1, 0), (-1, 0), (0, 1), (0, -1)];

            disc[r][c] = *timer;
            low[r][c] = *timer;
            *timer += 1;
            *total_land += 1;
            let mut children = 0;

            for &(dr, dc) in &dirs {
                let nr = r as isize + dr;
                let nc = c as isize + dc;
                if nr < 0 || nr >= rows || nc < 0 || nc >= cols {
                    continue;
                }
                let (ur, uc) = (nr as usize, nc as usize);
                if grid[ur][uc] == 0 || (nr == pr && nc == pc) {
                    continue;
                }
                if disc[ur][uc] == -1 {
                    children += 1;
                    dfs(
                        grid,
                        ur,
                        uc,
                        r as isize,
                        c as isize,
                        disc,
                        low,
                        timer,
                        total_land,
                        has_ap,
                    );
                    low[r][c] = low[r][c].min(low[ur][uc]);
                    if pr != -1 && low[ur][uc] >= disc[r][c] {
                        *has_ap = true;
                    }
                } else {
                    low[r][c] = low[r][c].min(disc[ur][uc]);
                }
            }

            if pr == -1 && children > 1 {
                *has_ap = true;
            }
        }

        for r in 0..rows {
            for c in 0..cols {
                if grid[r][c] == 1 && disc[r][c] == -1 {
                    islands += 1;
                    dfs(
                        &grid,
                        r,
                        c,
                        -1,
                        -1,
                        &mut disc,
                        &mut low,
                        &mut timer,
                        &mut total_land,
                        &mut has_articulation_point,
                    );
                }
            }
        }

        if islands != 1 {
            return 0;
        }
        if total_land == 1 || has_articulation_point {
            return 1;
        }
        2
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} grid
     * @return {number}
     */
    minDays(grid: number[][]): number {
        const rows = grid.length;
        const cols = grid[0].length;
        const disc: number[][] = Array.from({ length: rows }, () =>
            Array(cols).fill(-1),
        );
        const low: number[][] = Array.from({ length: rows }, () =>
            Array(cols).fill(-1),
        );
        const dirs = [
            [1, 0],
            [-1, 0],
            [0, 1],
            [0, -1],
        ];

        let timer = 0;
        let islands = 0;
        let totalLand = 0;
        let hasArticulationPoint = false;

        const dfs = (r: number, c: number, pr: number, pc: number): void => {
            disc[r][c] = low[r][c] = timer++;
            totalLand++;
            let children = 0;

            for (const [dr, dc] of dirs) {
                const nr = r + dr;
                const nc = c + dc;
                if (
                    nr < 0 ||
                    nr >= rows ||
                    nc < 0 ||
                    nc >= cols ||
                    grid[nr][nc] === 0
                ) {
                    continue;
                }
                if (nr === pr && nc === pc) {
                    continue;
                }
                if (disc[nr][nc] === -1) {
                    children++;
                    dfs(nr, nc, r, c);
                    low[r][c] = Math.min(low[r][c], low[nr][nc]);
                    if (pr !== -1 && low[nr][nc] >= disc[r][c]) {
                        hasArticulationPoint = true;
                    }
                } else {
                    low[r][c] = Math.min(low[r][c], disc[nr][nc]);
                }
            }

            if (pr === -1 && children > 1) {
                hasArticulationPoint = true;
            }
        };

        for (let r = 0; r < rows; r++) {
            for (let c = 0; c < cols; c++) {
                if (grid[r][c] === 1 && disc[r][c] === -1) {
                    islands++;
                    dfs(r, c, -1, -1);
                }
            }
        }

        if (islands !== 1) {
            return 0;
        }
        if (totalLand === 1 || hasArticulationPoint) {
            return 1;
        }
        return 2;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \cdot n)$
- Space complexity: $O(m \cdot n)$

> Where $m$ is the number of rows and $n$ is the number of columns in `grid`. Every cell is visited at most once during Tarjan's DFS.

---

## Common Pitfalls

### Forgetting the Zero-Island and Single-Cell Edge Cases

A grid with `0` land cells is already disconnected and must return `0`, whereas a grid with a single land cell (`[[1]]`) has `1` island and requires `1` day to turn into `0` islands. In Tarjan's algorithm, a single-cell island has no articulation point, so checking `totalLand == 1` explicitly is essential.

### Mishandling the DFS Root in Tarjan's Algorithm

For a non-root vertex $u$, the articulation point condition is `low[v] >= disc[u]` for some DFS child $v$. Applying that condition to the DFS root produces false positives (such as on `[[1, 1]]`), because the root always has `disc[root] == 0`. Instead, the root is an articulation point only when it has more than `1` DFS tree child.

### Confusing Two-Cell Islands with Articulation Points

An island with `2` adjacent land cells (`[[1, 1]]`) cannot be disconnected in `1` day because removing either cell leaves `1` island of size `1`. It takes `2` days to reduce the island count to `0`, so do not shortcut `totalLand <= 2` to `1`.
