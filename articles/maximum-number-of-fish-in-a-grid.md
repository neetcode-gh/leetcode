## Prerequisites

Before attempting this problem, you should be comfortable with:

- **2D Grid Graph Traversal** - Treating matrix cells as vertices connected to their 4-directional neighbors
- **Depth First Search (DFS) / Breadth First Search (BFS)** - Exploring connected components and accumulating values
- **Union-Find (Disjoint Set Union)** - Grouping connected water cells and maintaining per-component sums

---

## 1. Depth First Search

### Intuition

Since we can freely move between orthogonally adjacent water cells and revisit cells, starting at any water cell lets us collect all fish in its entire connected component. Each cell's fish can only be collected once, so the problem reduces to finding the connected component of positive cells with the maximum sum. Running DFS from each unvisited water cell computes that component's total fish count.

### Algorithm

1. Initialize `rows`, `cols`, a `visited` boolean grid of the same dimensions, and `maxFish = 0`.
2. Define `dfs(r, c)`:
    - If `(r, c)` is out of bounds, is land (`grid[r][c] == 0`), or is already visited, return `0`.
    - Mark `(r, c)` as visited.
    - Return `grid[r][c]` plus the recursive results of `dfs` on its 4 orthogonal neighbors.
3. Iterate over every cell `(r, c)` in the grid:
    - If `grid[r][c] > 0` and `(r, c)` is not visited, update `maxFish = max(maxFish, dfs(r, c))`.
4. Return `maxFish`.

::tabs-start

```python
class Solution:
    def findMaxFish(self, grid: List[List[int]]) -> int:
        rows, cols = len(grid), len(grid[0])
        visited = [[False] * cols for _ in range(rows)]

        def dfs(r, c):
            if (
                r < 0
                or r == rows
                or c < 0
                or c == cols
                or grid[r][c] == 0
                or visited[r][c]
            ):
                return 0
            visited[r][c] = True
            return (
                grid[r][c]
                + dfs(r + 1, c)
                + dfs(r - 1, c)
                + dfs(r, c + 1)
                + dfs(r, c - 1)
            )

        maxFish = 0
        for r in range(rows):
            for c in range(cols):
                if grid[r][c] > 0 and not visited[r][c]:
                    maxFish = max(maxFish, dfs(r, c))

        return maxFish
```

```java
public class Solution {
    public int findMaxFish(int[][] grid) {
        int rows = grid.length;
        int cols = grid[0].length;
        boolean[][] visited = new boolean[rows][cols];

        int maxFish = 0;
        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                if (grid[r][c] > 0 && !visited[r][c]) {
                    maxFish = Math.max(maxFish, dfs(grid, visited, r, c));
                }
            }
        }
        return maxFish;
    }

    private int dfs(int[][] grid, boolean[][] visited, int r, int c) {
        int rows = grid.length;
        int cols = grid[0].length;
        if (r < 0 || r == rows || c < 0 || c == cols || grid[r][c] == 0 || visited[r][c]) {
            return 0;
        }
        visited[r][c] = true;
        return grid[r][c]
            + dfs(grid, visited, r + 1, c)
            + dfs(grid, visited, r - 1, c)
            + dfs(grid, visited, r, c + 1)
            + dfs(grid, visited, r, c - 1);
    }
}
```

```cpp
class Solution {
public:
    int findMaxFish(vector<vector<int>>& grid) {
        int rows = grid.size();
        int cols = grid[0].size();
        vector<vector<bool>> visited(rows, vector<bool>(cols, false));

        int maxFish = 0;
        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                if (grid[r][c] > 0 && !visited[r][c]) {
                    maxFish = max(maxFish, dfs(grid, visited, r, c));
                }
            }
        }
        return maxFish;
    }

private:
    int dfs(const vector<vector<int>>& grid, vector<vector<bool>>& visited, int r, int c) {
        int rows = grid.size();
        int cols = grid[0].size();
        if (r < 0 || r == rows || c < 0 || c == cols || grid[r][c] == 0 || visited[r][c]) {
            return 0;
        }
        visited[r][c] = true;
        return grid[r][c]
            + dfs(grid, visited, r + 1, c)
            + dfs(grid, visited, r - 1, c)
            + dfs(grid, visited, r, c + 1)
            + dfs(grid, visited, r, c - 1);
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} grid
     * @return {number}
     */
    findMaxFish(grid) {
        const rows = grid.length;
        const cols = grid[0].length;
        const visited = Array.from({ length: rows }, () =>
            new Array(cols).fill(false)
        );

        const dfs = (r, c) => {
            if (
                r < 0 ||
                r === rows ||
                c < 0 ||
                c === cols ||
                grid[r][c] === 0 ||
                visited[r][c]
            ) {
                return 0;
            }
            visited[r][c] = true;
            return (
                grid[r][c] +
                dfs(r + 1, c) +
                dfs(r - 1, c) +
                dfs(r, c + 1) +
                dfs(r, c - 1)
            );
        };

        let maxFish = 0;
        for (let r = 0; r < rows; r++) {
            for (let c = 0; c < cols; c++) {
                if (grid[r][c] > 0 && !visited[r][c]) {
                    maxFish = Math.max(maxFish, dfs(r, c));
                }
            }
        }
        return maxFish;
    }
}
```

```csharp
public class Solution {
    public int FindMaxFish(int[][] grid) {
        int rows = grid.Length;
        int cols = grid[0].Length;
        var visited = new bool[rows, cols];

        int maxFish = 0;
        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                if (grid[r][c] > 0 && !visited[r, c]) {
                    maxFish = Math.Max(maxFish, Dfs(grid, visited, r, c));
                }
            }
        }
        return maxFish;
    }

    private int Dfs(int[][] grid, bool[,] visited, int r, int c) {
        int rows = grid.Length;
        int cols = grid[0].Length;
        if (r < 0 || r == rows || c < 0 || c == cols || grid[r][c] == 0 || visited[r, c]) {
            return 0;
        }
        visited[r, c] = true;
        return grid[r][c]
            + Dfs(grid, visited, r + 1, c)
            + Dfs(grid, visited, r - 1, c)
            + Dfs(grid, visited, r, c + 1)
            + Dfs(grid, visited, r, c - 1);
    }
}
```

```go
func findMaxFish(grid [][]int) int {
    rows, cols := len(grid), len(grid[0])
    visited := make([][]bool, rows)
    for r := range visited {
        visited[r] = make([]bool, cols)
    }

    var dfs func(r, c int) int
    dfs = func(r, c int) int {
        if r < 0 || r == rows || c < 0 || c == cols || grid[r][c] == 0 || visited[r][c] {
            return 0
        }
        visited[r][c] = true
        return grid[r][c] + dfs(r+1, c) + dfs(r-1, c) + dfs(r, c+1) + dfs(r, c-1)
    }

    maxFish := 0
    for r := 0; r < rows; r++ {
        for c := 0; c < cols; c++ {
            if grid[r][c] > 0 && !visited[r][c] {
                fish := dfs(r, c)
                if fish > maxFish {
                    maxFish = fish
                }
            }
        }
    }
    return maxFish
}
```

```kotlin
class Solution {
    fun findMaxFish(grid: Array<IntArray>): Int {
        val rows = grid.size
        val cols = grid[0].size
        val visited = Array(rows) { BooleanArray(cols) }

        fun dfs(r: Int, c: Int): Int {
            if (r < 0 || r == rows || c < 0 || c == cols || grid[r][c] == 0 || visited[r][c]) {
                return 0
            }
            visited[r][c] = true
            return grid[r][c] +
                dfs(r + 1, c) +
                dfs(r - 1, c) +
                dfs(r, c + 1) +
                dfs(r, c - 1)
        }

        var maxFish = 0
        for (r in 0 until rows) {
            for (c in 0 until cols) {
                if (grid[r][c] > 0 && !visited[r][c]) {
                    maxFish = maxOf(maxFish, dfs(r, c))
                }
            }
        }
        return maxFish
    }
}
```

```swift
class Solution {
    func findMaxFish(_ grid: [[Int]]) -> Int {
        let rows = grid.count
        let cols = grid[0].count
        var visited = Array(repeating: Array(repeating: false, count: cols), count: rows)

        func dfs(_ r: Int, _ c: Int) -> Int {
            if r < 0 || r == rows || c < 0 || c == cols || grid[r][c] == 0 || visited[r][c] {
                return 0
            }
            visited[r][c] = true
            return grid[r][c]
                + dfs(r + 1, c)
                + dfs(r - 1, c)
                + dfs(r, c + 1)
                + dfs(r, c - 1)
        }

        var maxFish = 0
        for r in 0..<rows {
            for c in 0..<cols {
                if grid[r][c] > 0 && !visited[r][c] {
                    maxFish = max(maxFish, dfs(r, c))
                }
            }
        }
        return maxFish
    }
}
```

```rust
impl Solution {
    pub fn find_max_fish(grid: Vec<Vec<i32>>) -> i32 {
        let rows = grid.len();
        let cols = grid[0].len();
        let mut visited = vec![vec![false; cols]; rows];

        fn dfs(
            grid: &Vec<Vec<i32>>,
            visited: &mut Vec<Vec<bool>>,
            r: i32,
            c: i32,
            rows: i32,
            cols: i32,
        ) -> i32 {
            if r < 0 || r == rows || c < 0 || c == cols {
                return 0;
            }
            let (ru, cu) = (r as usize, c as usize);
            if grid[ru][cu] == 0 || visited[ru][cu] {
                return 0;
            }
            visited[ru][cu] = true;
            grid[ru][cu]
                + dfs(grid, visited, r + 1, c, rows, cols)
                + dfs(grid, visited, r - 1, c, rows, cols)
                + dfs(grid, visited, r, c + 1, rows, cols)
                + dfs(grid, visited, r, c - 1, rows, cols)
        }

        let mut max_fish = 0;
        for r in 0..rows {
            for c in 0..cols {
                if grid[r][c] > 0 && !visited[r][c] {
                    max_fish = max_fish.max(dfs(
                        &grid,
                        &mut visited,
                        r as i32,
                        c as i32,
                        rows as i32,
                        cols as i32,
                    ));
                }
            }
        }
        max_fish
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} grid
     * @return {number}
     */
    findMaxFish(grid: number[][]): number {
        const rows = grid.length;
        const cols = grid[0].length;
        const visited: boolean[][] = Array.from({ length: rows }, () =>
            new Array(cols).fill(false)
        );

        const dfs = (r: number, c: number): number => {
            if (
                r < 0 ||
                r === rows ||
                c < 0 ||
                c === cols ||
                grid[r][c] === 0 ||
                visited[r][c]
            ) {
                return 0;
            }
            visited[r][c] = true;
            return (
                grid[r][c] +
                dfs(r + 1, c) +
                dfs(r - 1, c) +
                dfs(r, c + 1) +
                dfs(r, c - 1)
            );
        };

        let maxFish = 0;
        for (let r = 0; r < rows; r++) {
            for (let c = 0; c < cols; c++) {
                if (grid[r][c] > 0 && !visited[r][c]) {
                    maxFish = Math.max(maxFish, dfs(r, c));
                }
            }
        }
        return maxFish;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \cdot n)$
- Space complexity: $O(m \cdot n)$

> Where $m$ is the number of rows and $n$ is the number of columns in `grid`.

---

## 2. Breadth First Search

### Intuition

We can also explore each connected water region iteratively using BFS. Whenever we encounter an unvisited water cell, we enqueue it, mark it visited immediately to prevent duplicate enqueueing, and sum the fish of every reachable water cell in the component. This avoids recursion stack overhead while visiting every cell at most once.

### Algorithm

1. Initialize `rows`, `cols`, a `visited` boolean grid, and `maxFish = 0`.
2. For each cell `(r, c)` in `grid`:
    - If `grid[r][c] == 0` or `visited[r][c]` is `true`, skip it.
    - Mark `visited[r][c] = true`, enqueue `(r, c)`, and initialize `fish = 0`.
    - While the queue is not empty:
        - Pop `(cr, cc)` and add `grid[cr][cc]` to `fish`.
        - For each of its 4 orthogonal neighbors `(nr, nc)`:
            - If `(nr, nc)` is in bounds, has `grid[nr][nc] > 0`, and is unvisited, mark it visited and enqueue it.
    - Update `maxFish = max(maxFish, fish)`.
3. Return `maxFish`.

::tabs-start

```python
from collections import deque

class Solution:
    def findMaxFish(self, grid: List[List[int]]) -> int:
        rows, cols = len(grid), len(grid[0])
        visited = [[False] * cols for _ in range(rows)]
        directions = [(1, 0), (-1, 0), (0, 1), (0, -1)]
        maxFish = 0

        for r in range(rows):
            for c in range(cols):
                if grid[r][c] == 0 or visited[r][c]:
                    continue
                visited[r][c] = True
                queue = deque([(r, c)])
                fish = 0
                while queue:
                    cr, cc = queue.popleft()
                    fish += grid[cr][cc]
                    for dr, dc in directions:
                        nr, nc = cr + dr, cc + dc
                        if (
                            0 <= nr < rows
                            and 0 <= nc < cols
                            and grid[nr][nc] > 0
                            and not visited[nr][nc]
                        ):
                            visited[nr][nc] = True
                            queue.append((nr, nc))
                maxFish = max(maxFish, fish)

        return maxFish
```

```java
public class Solution {
    public int findMaxFish(int[][] grid) {
        int rows = grid.length;
        int cols = grid[0].length;
        boolean[][] visited = new boolean[rows][cols];
        int[][] dirs = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
        int maxFish = 0;

        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                if (grid[r][c] == 0 || visited[r][c]) {
                    continue;
                }
                visited[r][c] = true;
                Queue<int[]> queue = new ArrayDeque<>();
                queue.offer(new int[]{r, c});
                int fish = 0;

                while (!queue.isEmpty()) {
                    int[] curr = queue.poll();
                    int cr = curr[0], cc = curr[1];
                    fish += grid[cr][cc];
                    for (int[] d : dirs) {
                        int nr = cr + d[0], nc = cc + d[1];
                        if (nr >= 0 && nr < rows && nc >= 0 && nc < cols
                            && grid[nr][nc] > 0 && !visited[nr][nc]) {
                            visited[nr][nc] = true;
                            queue.offer(new int[]{nr, nc});
                        }
                    }
                }
                maxFish = Math.max(maxFish, fish);
            }
        }

        return maxFish;
    }
}
```

```cpp
class Solution {
public:
    int findMaxFish(vector<vector<int>>& grid) {
        int rows = grid.size();
        int cols = grid[0].size();
        vector<vector<bool>> visited(rows, vector<bool>(cols, false));
        int dirs[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
        int maxFish = 0;

        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                if (grid[r][c] == 0 || visited[r][c]) {
                    continue;
                }
                visited[r][c] = true;
                queue<pair<int, int>> q;
                q.push({r, c});
                int fish = 0;

                while (!q.empty()) {
                    auto [cr, cc] = q.front();
                    q.pop();
                    fish += grid[cr][cc];
                    for (auto& d : dirs) {
                        int nr = cr + d[0], nc = cc + d[1];
                        if (nr >= 0 && nr < rows && nc >= 0 && nc < cols
                            && grid[nr][nc] > 0 && !visited[nr][nc]) {
                            visited[nr][nc] = true;
                            q.push({nr, nc});
                        }
                    }
                }
                maxFish = max(maxFish, fish);
            }
        }

        return maxFish;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} grid
     * @return {number}
     */
    findMaxFish(grid) {
        const rows = grid.length;
        const cols = grid[0].length;
        const visited = Array.from({ length: rows }, () =>
            new Array(cols).fill(false)
        );
        const dirs = [
            [1, 0],
            [-1, 0],
            [0, 1],
            [0, -1],
        ];
        let maxFish = 0;

        for (let r = 0; r < rows; r++) {
            for (let c = 0; c < cols; c++) {
                if (grid[r][c] === 0 || visited[r][c]) {
                    continue;
                }
                visited[r][c] = true;
                const queue = [[r, c]];
                let head = 0;
                let fish = 0;

                while (head < queue.length) {
                    const [cr, cc] = queue[head++];
                    fish += grid[cr][cc];
                    for (const [dr, dc] of dirs) {
                        const nr = cr + dr;
                        const nc = cc + dc;
                        if (
                            nr >= 0 &&
                            nr < rows &&
                            nc >= 0 &&
                            nc < cols &&
                            grid[nr][nc] > 0 &&
                            !visited[nr][nc]
                        ) {
                            visited[nr][nc] = true;
                            queue.push([nr, nc]);
                        }
                    }
                }
                maxFish = Math.max(maxFish, fish);
            }
        }

        return maxFish;
    }
}
```

```csharp
public class Solution {
    public int FindMaxFish(int[][] grid) {
        int rows = grid.Length;
        int cols = grid[0].Length;
        var visited = new bool[rows, cols];
        int[][] dirs = {
            new[] { 1, 0 }, new[] { -1, 0 }, new[] { 0, 1 }, new[] { 0, -1 }
        };
        int maxFish = 0;

        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                if (grid[r][c] == 0 || visited[r, c]) {
                    continue;
                }
                visited[r, c] = true;
                var queue = new Queue<(int, int)>();
                queue.Enqueue((r, c));
                int fish = 0;

                while (queue.Count > 0) {
                    var (cr, cc) = queue.Dequeue();
                    fish += grid[cr][cc];
                    foreach (var d in dirs) {
                        int nr = cr + d[0], nc = cc + d[1];
                        if (nr >= 0 && nr < rows && nc >= 0 && nc < cols
                            && grid[nr][nc] > 0 && !visited[nr, nc]) {
                            visited[nr, nc] = true;
                            queue.Enqueue((nr, nc));
                        }
                    }
                }
                maxFish = Math.Max(maxFish, fish);
            }
        }

        return maxFish;
    }
}
```

```go
func findMaxFish(grid [][]int) int {
    rows, cols := len(grid), len(grid[0])
    visited := make([][]bool, rows)
    for r := range visited {
        visited[r] = make([]bool, cols)
    }
    dirs := [4][2]int{{1, 0}, {-1, 0}, {0, 1}, {0, -1}}
    maxFish := 0

    for r := 0; r < rows; r++ {
        for c := 0; c < cols; c++ {
            if grid[r][c] == 0 || visited[r][c] {
                continue
            }
            visited[r][c] = true
            queue := [][2]int{{r, c}}
            fish := 0

            for head := 0; head < len(queue); head++ {
                cr, cc := queue[head][0], queue[head][1]
                fish += grid[cr][cc]
                for _, d := range dirs {
                    nr, nc := cr+d[0], cc+d[1]
                    if nr >= 0 && nr < rows && nc >= 0 && nc < cols &&
                        grid[nr][nc] > 0 && !visited[nr][nc] {
                        visited[nr][nc] = true
                        queue = append(queue, [2]int{nr, nc})
                    }
                }
            }
            if fish > maxFish {
                maxFish = fish
            }
        }
    }

    return maxFish
}
```

```kotlin
class Solution {
    fun findMaxFish(grid: Array<IntArray>): Int {
        val rows = grid.size
        val cols = grid[0].size
        val visited = Array(rows) { BooleanArray(cols) }
        val dirs = arrayOf(
            intArrayOf(1, 0), intArrayOf(-1, 0), intArrayOf(0, 1), intArrayOf(0, -1)
        )
        var maxFish = 0

        for (r in 0 until rows) {
            for (c in 0 until cols) {
                if (grid[r][c] == 0 || visited[r][c]) continue
                visited[r][c] = true
                val queue = ArrayDeque<IntArray>()
                queue.addLast(intArrayOf(r, c))
                var fish = 0

                while (queue.isNotEmpty()) {
                    val (cr, cc) = queue.removeFirst()
                    fish += grid[cr][cc]
                    for (d in dirs) {
                        val nr = cr + d[0]
                        val nc = cc + d[1]
                        if (nr in 0 until rows && nc in 0 until cols &&
                            grid[nr][nc] > 0 && !visited[nr][nc]
                        ) {
                            visited[nr][nc] = true
                            queue.addLast(intArrayOf(nr, nc))
                        }
                    }
                }
                maxFish = maxOf(maxFish, fish)
            }
        }

        return maxFish
    }
}
```

```swift
class Solution {
    func findMaxFish(_ grid: [[Int]]) -> Int {
        let rows = grid.count
        let cols = grid[0].count
        var visited = Array(repeating: Array(repeating: false, count: cols), count: rows)
        let dirs = [(1, 0), (-1, 0), (0, 1), (0, -1)]
        var maxFish = 0

        for r in 0..<rows {
            for c in 0..<cols {
                if grid[r][c] == 0 || visited[r][c] {
                    continue
                }
                visited[r][c] = true
                var queue = [(r, c)]
                var head = 0
                var fish = 0

                while head < queue.count {
                    let (cr, cc) = queue[head]
                    head += 1
                    fish += grid[cr][cc]
                    for (dr, dc) in dirs {
                        let nr = cr + dr
                        let nc = cc + dc
                        if nr >= 0 && nr < rows && nc >= 0 && nc < cols
                            && grid[nr][nc] > 0 && !visited[nr][nc] {
                            visited[nr][nc] = true
                            queue.append((nr, nc))
                        }
                    }
                }
                maxFish = max(maxFish, fish)
            }
        }

        return maxFish
    }
}
```

```rust
use std::collections::VecDeque;

impl Solution {
    pub fn find_max_fish(grid: Vec<Vec<i32>>) -> i32 {
        let rows = grid.len();
        let cols = grid[0].len();
        let mut visited = vec![vec![false; cols]; rows];
        let dirs = [(1, 0), (-1, 0), (0, 1), (0, -1)];
        let mut max_fish = 0;

        for r in 0..rows {
            for c in 0..cols {
                if grid[r][c] == 0 || visited[r][c] {
                    continue;
                }
                visited[r][c] = true;
                let mut queue = VecDeque::new();
                queue.push_back((r, c));
                let mut fish = 0;

                while let Some((cr, cc)) = queue.pop_front() {
                    fish += grid[cr][cc];
                    for (dr, dc) in dirs {
                        let nr = cr as i32 + dr;
                        let nc = cc as i32 + dc;
                        if nr >= 0 && nr < rows as i32 && nc >= 0 && nc < cols as i32 {
                            let (nru, ncu) = (nr as usize, nc as usize);
                            if grid[nru][ncu] > 0 && !visited[nru][ncu] {
                                visited[nru][ncu] = true;
                                queue.push_back((nru, ncu));
                            }
                        }
                    }
                }
                max_fish = max_fish.max(fish);
            }
        }

        max_fish
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} grid
     * @return {number}
     */
    findMaxFish(grid: number[][]): number {
        const rows = grid.length;
        const cols = grid[0].length;
        const visited: boolean[][] = Array.from({ length: rows }, () =>
            new Array(cols).fill(false)
        );
        const dirs: [number, number][] = [
            [1, 0],
            [-1, 0],
            [0, 1],
            [0, -1],
        ];
        let maxFish = 0;

        for (let r = 0; r < rows; r++) {
            for (let c = 0; c < cols; c++) {
                if (grid[r][c] === 0 || visited[r][c]) {
                    continue;
                }
                visited[r][c] = true;
                const queue: [number, number][] = [[r, c]];
                let head = 0;
                let fish = 0;

                while (head < queue.length) {
                    const [cr, cc] = queue[head++];
                    fish += grid[cr][cc];
                    for (const [dr, dc] of dirs) {
                        const nr = cr + dr;
                        const nc = cc + dc;
                        if (
                            nr >= 0 &&
                            nr < rows &&
                            nc >= 0 &&
                            nc < cols &&
                            grid[nr][nc] > 0 &&
                            !visited[nr][nc]
                        ) {
                            visited[nr][nc] = true;
                            queue.push([nr, nc]);
                        }
                    }
                }
                maxFish = Math.max(maxFish, fish);
            }
        }

        return maxFish;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \cdot n)$
- Space complexity: $O(m \cdot n)$

> Where $m$ is the number of rows and $n$ is the number of columns in `grid`.

---

## 3. Disjoint Set Union (Union-Find)

### Intuition

Instead of running a traversal, we can flatten each cell `(r, c)` into a node `r * cols + c` in a Union-Find structure where each component root tracks the sum of fish in its component. Whenever two adjacent cells are both water, we merge their sets and add their fish totals together. After merging every adjacent pair of water cells (checking only right and down neighbors to avoid redundant work), the largest fish total stored at any root is the answer.

### Algorithm

1. Initialize Union-Find arrays of size `rows * cols`: `parent[i] = i`, `size[i] = 1`, and `fish[r * cols + c] = grid[r][c]`.
2. For each cell `(r, c)` with `grid[r][c] > 0`:
    - If `r + 1 < rows` and `grid[r + 1][c] > 0`, union `(r, c)` with `(r + 1, c)`.
    - If `c + 1 < cols` and `grid[r][c + 1] > 0`, union `(r, c)` with `(r, c + 1)`.
    - During each union of two distinct roots `pu` and `pv`, attach the smaller component under the larger and add `fish[smaller]` into `fish[larger]`.
3. Scan all cells `(r, c)`: if `grid[r][c] > 0`, take the maximum of `fish[find(r * cols + c)]` (or simply the maximum across all `fish[i]`).
4. Return `maxFish`.

::tabs-start

```python
class Solution:
    def findMaxFish(self, grid: List[List[int]]) -> int:
        rows, cols = len(grid), len(grid[0])
        total = rows * cols
        parent = list(range(total))
        size = [1] * total
        fish = [0] * total

        for r in range(rows):
            for c in range(cols):
                fish[r * cols + c] = grid[r][c]

        def find(x):
            while parent[x] != x:
                parent[x] = parent[parent[x]]
                x = parent[x]
            return x

        def union(x, y):
            px, py = find(x), find(y)
            if px == py:
                return
            if size[px] < size[py]:
                px, py = py, px
            parent[py] = px
            size[px] += size[py]
            fish[px] += fish[py]

        for r in range(rows):
            for c in range(cols):
                if grid[r][c] == 0:
                    continue
                idx = r * cols + c
                if r + 1 < rows and grid[r + 1][c] > 0:
                    union(idx, (r + 1) * cols + c)
                if c + 1 < cols and grid[r][c + 1] > 0:
                    union(idx, r * cols + (c + 1))

        maxFish = 0
        for i in range(total):
            if parent[i] == i:
                maxFish = max(maxFish, fish[i])
        return maxFish
```

```java
public class Solution {
    private class DSU {
        int[] parent;
        int[] size;
        int[] fish;

        DSU(int[][] grid) {
            int rows = grid.length;
            int cols = grid[0].length;
            int total = rows * cols;
            parent = new int[total];
            size = new int[total];
            fish = new int[total];
            for (int r = 0; r < rows; r++) {
                for (int c = 0; c < cols; c++) {
                    int idx = r * cols + c;
                    parent[idx] = idx;
                    size[idx] = 1;
                    fish[idx] = grid[r][c];
                }
            }
        }

        int find(int x) {
            while (parent[x] != x) {
                parent[x] = parent[parent[x]];
                x = parent[x];
            }
            return x;
        }

        void union(int x, int y) {
            int px = find(x), py = find(y);
            if (px == py) return;
            if (size[px] < size[py]) {
                int tmp = px;
                px = py;
                py = tmp;
            }
            parent[py] = px;
            size[px] += size[py];
            fish[px] += fish[py];
        }
    }

    public int findMaxFish(int[][] grid) {
        int rows = grid.length;
        int cols = grid[0].length;
        DSU dsu = new DSU(grid);

        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                if (grid[r][c] == 0) continue;
                int idx = r * cols + c;
                if (r + 1 < rows && grid[r + 1][c] > 0) {
                    dsu.union(idx, (r + 1) * cols + c);
                }
                if (c + 1 < cols && grid[r][c + 1] > 0) {
                    dsu.union(idx, r * cols + (c + 1));
                }
            }
        }

        int maxFish = 0;
        for (int i = 0; i < rows * cols; i++) {
            if (dsu.parent[i] == i) {
                maxFish = Math.max(maxFish, dsu.fish[i]);
            }
        }
        return maxFish;
    }
}
```

```cpp
class Solution {
    struct DSU {
        vector<int> parent, size, fish;

        DSU(const vector<vector<int>>& grid) {
            int rows = grid.size(), cols = grid[0].size();
            int total = rows * cols;
            parent.resize(total);
            size.assign(total, 1);
            fish.resize(total);
            for (int r = 0; r < rows; r++) {
                for (int c = 0; c < cols; c++) {
                    int idx = r * cols + c;
                    parent[idx] = idx;
                    fish[idx] = grid[r][c];
                }
            }
        }

        int find(int x) {
            while (parent[x] != x) {
                parent[x] = parent[parent[x]];
                x = parent[x];
            }
            return x;
        }

        void unite(int x, int y) {
            int px = find(x), py = find(y);
            if (px == py) return;
            if (size[px] < size[py]) swap(px, py);
            parent[py] = px;
            size[px] += size[py];
            fish[px] += fish[py];
        }
    };

public:
    int findMaxFish(vector<vector<int>>& grid) {
        int rows = grid.size(), cols = grid[0].size();
        DSU dsu(grid);

        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                if (grid[r][c] == 0) continue;
                int idx = r * cols + c;
                if (r + 1 < rows && grid[r + 1][c] > 0) {
                    dsu.unite(idx, (r + 1) * cols + c);
                }
                if (c + 1 < cols && grid[r][c + 1] > 0) {
                    dsu.unite(idx, r * cols + (c + 1));
                }
            }
        }

        int maxFish = 0;
        for (int i = 0; i < rows * cols; i++) {
            if (dsu.parent[i] == i) {
                maxFish = max(maxFish, dsu.fish[i]);
            }
        }
        return maxFish;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} grid
     * @return {number}
     */
    findMaxFish(grid) {
        const rows = grid.length;
        const cols = grid[0].length;
        const total = rows * cols;
        const parent = Array.from({ length: total }, (_, i) => i);
        const size = new Array(total).fill(1);
        const fish = new Array(total).fill(0);

        for (let r = 0; r < rows; r++) {
            for (let c = 0; c < cols; c++) {
                fish[r * cols + c] = grid[r][c];
            }
        }

        const find = (x) => {
            while (parent[x] !== x) {
                parent[x] = parent[parent[x]];
                x = parent[x];
            }
            return x;
        };

        const union = (x, y) => {
            let px = find(x);
            let py = find(y);
            if (px === py) return;
            if (size[px] < size[py]) {
                [px, py] = [py, px];
            }
            parent[py] = px;
            size[px] += size[py];
            fish[px] += fish[py];
        };

        for (let r = 0; r < rows; r++) {
            for (let c = 0; c < cols; c++) {
                if (grid[r][c] === 0) continue;
                const idx = r * cols + c;
                if (r + 1 < rows && grid[r + 1][c] > 0) {
                    union(idx, (r + 1) * cols + c);
                }
                if (c + 1 < cols && grid[r][c + 1] > 0) {
                    union(idx, r * cols + (c + 1));
                }
            }
        }

        let maxFish = 0;
        for (let i = 0; i < total; i++) {
            if (parent[i] === i) {
                maxFish = Math.max(maxFish, fish[i]);
            }
        }
        return maxFish;
    }
}
```

```csharp
public class Solution {
    private class DSU {
        public int[] Parent;
        public int[] Size;
        public int[] Fish;

        public DSU(int[][] grid) {
            int rows = grid.Length, cols = grid[0].Length;
            int total = rows * cols;
            Parent = new int[total];
            Size = new int[total];
            Fish = new int[total];
            for (int r = 0; r < rows; r++) {
                for (int c = 0; c < cols; c++) {
                    int idx = r * cols + c;
                    Parent[idx] = idx;
                    Size[idx] = 1;
                    Fish[idx] = grid[r][c];
                }
            }
        }

        public int Find(int x) {
            while (Parent[x] != x) {
                Parent[x] = Parent[Parent[x]];
                x = Parent[x];
            }
            return x;
        }

        public void Union(int x, int y) {
            int px = Find(x), py = Find(y);
            if (px == py) return;
            if (Size[px] < Size[py]) {
                (px, py) = (py, px);
            }
            Parent[py] = px;
            Size[px] += Size[py];
            Fish[px] += Fish[py];
        }
    }

    public int FindMaxFish(int[][] grid) {
        int rows = grid.Length, cols = grid[0].Length;
        var dsu = new DSU(grid);

        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                if (grid[r][c] == 0) continue;
                int idx = r * cols + c;
                if (r + 1 < rows && grid[r + 1][c] > 0) {
                    dsu.Union(idx, (r + 1) * cols + c);
                }
                if (c + 1 < cols && grid[r][c + 1] > 0) {
                    dsu.Union(idx, r * cols + (c + 1));
                }
            }
        }

        int maxFish = 0;
        for (int i = 0; i < rows * cols; i++) {
            if (dsu.Parent[i] == i) {
                maxFish = Math.Max(maxFish, dsu.Fish[i]);
            }
        }
        return maxFish;
    }
}
```

```go
func findMaxFish(grid [][]int) int {
    rows, cols := len(grid), len(grid[0])
    total := rows * cols
    parent := make([]int, total)
    size := make([]int, total)
    fish := make([]int, total)

    for r := 0; r < rows; r++ {
        for c := 0; c < cols; c++ {
            idx := r*cols + c
            parent[idx] = idx
            size[idx] = 1
            fish[idx] = grid[r][c]
        }
    }

    find := func(x int) int {
        for parent[x] != x {
            parent[x] = parent[parent[x]]
            x = parent[x]
        }
        return x
    }

    union := func(x, y int) {
        px, py := find(x), find(y)
        if px == py {
            return
        }
        if size[px] < size[py] {
            px, py = py, px
        }
        parent[py] = px
        size[px] += size[py]
        fish[px] += fish[py]
    }

    for r := 0; r < rows; r++ {
        for c := 0; c < cols; c++ {
            if grid[r][c] == 0 {
                continue
            }
            idx := r*cols + c
            if r+1 < rows && grid[r+1][c] > 0 {
                union(idx, (r+1)*cols+c)
            }
            if c+1 < cols && grid[r][c+1] > 0 {
                union(idx, r*cols+(c+1))
            }
        }
    }

    maxFish := 0
    for i := 0; i < total; i++ {
        if parent[i] == i && fish[i] > maxFish {
            maxFish = fish[i]
        }
    }
    return maxFish
}
```

```kotlin
class Solution {
    fun findMaxFish(grid: Array<IntArray>): Int {
        val rows = grid.size
        val cols = grid[0].size
        val total = rows * cols
        val parent = IntArray(total) { it }
        val size = IntArray(total) { 1 }
        val fish = IntArray(total)

        for (r in 0 until rows) {
            for (c in 0 until cols) {
                fish[r * cols + c] = grid[r][c]
            }
        }

        fun find(x: Int): Int {
            var cur = x
            while (parent[cur] != cur) {
                parent[cur] = parent[parent[cur]]
                cur = parent[cur]
            }
            return cur
        }

        fun union(x: Int, y: Int) {
            var px = find(x)
            var py = find(y)
            if (px == py) return
            if (size[px] < size[py]) {
                val tmp = px
                px = py
                py = tmp
            }
            parent[py] = px
            size[px] += size[py]
            fish[px] += fish[py]
        }

        for (r in 0 until rows) {
            for (c in 0 until cols) {
                if (grid[r][c] == 0) continue
                val idx = r * cols + c
                if (r + 1 < rows && grid[r + 1][c] > 0) {
                    union(idx, (r + 1) * cols + c)
                }
                if (c + 1 < cols && grid[r][c + 1] > 0) {
                    union(idx, r * cols + (c + 1))
                }
            }
        }

        var maxFish = 0
        for (i in 0 until total) {
            if (parent[i] == i) {
                maxFish = maxOf(maxFish, fish[i])
            }
        }
        return maxFish
    }
}
```

```swift
class Solution {
    func findMaxFish(_ grid: [[Int]]) -> Int {
        let rows = grid.count
        let cols = grid[0].count
        let total = rows * cols
        var parent = Array(0..<total)
        var size = Array(repeating: 1, count: total)
        var fish = Array(repeating: 0, count: total)

        for r in 0..<rows {
            for c in 0..<cols {
                fish[r * cols + c] = grid[r][c]
            }
        }

        func find(_ x: Int) -> Int {
            var cur = x
            while parent[cur] != cur {
                parent[cur] = parent[parent[cur]]
                cur = parent[cur]
            }
            return cur
        }

        func union(_ x: Int, _ y: Int) {
            var px = find(x)
            var py = find(y)
            if px == py { return }
            if size[px] < size[py] {
                swap(&px, &py)
            }
            parent[py] = px
            size[px] += size[py]
            fish[px] += fish[py]
        }

        for r in 0..<rows {
            for c in 0..<cols {
                if grid[r][c] == 0 { continue }
                let idx = r * cols + c
                if r + 1 < rows && grid[r + 1][c] > 0 {
                    union(idx, (r + 1) * cols + c)
                }
                if c + 1 < cols && grid[r][c + 1] > 0 {
                    union(idx, r * cols + (c + 1))
                }
            }
        }

        var maxFish = 0
        for i in 0..<total {
            if parent[i] == i {
                maxFish = max(maxFish, fish[i])
            }
        }
        return maxFish
    }
}
```

```rust
impl Solution {
    pub fn find_max_fish(grid: Vec<Vec<i32>>) -> i32 {
        let rows = grid.len();
        let cols = grid[0].len();
        let total = rows * cols;
        let mut parent: Vec<usize> = (0..total).collect();
        let mut size = vec![1; total];
        let mut fish = vec![0; total];

        for r in 0..rows {
            for c in 0..cols {
                fish[r * cols + c] = grid[r][c];
            }
        }

        fn find(parent: &mut Vec<usize>, mut x: usize) -> usize {
            while parent[x] != x {
                parent[x] = parent[parent[x]];
                x = parent[x];
            }
            x
        }

        fn union(
            parent: &mut Vec<usize>,
            size: &mut Vec<usize>,
            fish: &mut Vec<i32>,
            x: usize,
            y: usize,
        ) {
            let mut px = find(parent, x);
            let mut py = find(parent, y);
            if px == py {
                return;
            }
            if size[px] < size[py] {
                std::mem::swap(&mut px, &mut py);
            }
            parent[py] = px;
            size[px] += size[py];
            fish[px] += fish[py];
        }

        for r in 0..rows {
            for c in 0..cols {
                if grid[r][c] == 0 {
                    continue;
                }
                let idx = r * cols + c;
                if r + 1 < rows && grid[r + 1][c] > 0 {
                    union(&mut parent, &mut size, &mut fish, idx, (r + 1) * cols + c);
                }
                if c + 1 < cols && grid[r][c + 1] > 0 {
                    union(&mut parent, &mut size, &mut fish, idx, r * cols + (c + 1));
                }
            }
        }

        let mut max_fish = 0;
        for i in 0..total {
            if parent[i] == i {
                max_fish = max_fish.max(fish[i]);
            }
        }
        max_fish
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} grid
     * @return {number}
     */
    findMaxFish(grid: number[][]): number {
        const rows = grid.length;
        const cols = grid[0].length;
        const total = rows * cols;
        const parent: number[] = Array.from({ length: total }, (_, i) => i);
        const size: number[] = new Array(total).fill(1);
        const fish: number[] = new Array(total).fill(0);

        for (let r = 0; r < rows; r++) {
            for (let c = 0; c < cols; c++) {
                fish[r * cols + c] = grid[r][c];
            }
        }

        const find = (x: number): number => {
            while (parent[x] !== x) {
                parent[x] = parent[parent[x]];
                x = parent[x];
            }
            return x;
        };

        const union = (x: number, y: number): void => {
            let px = find(x);
            let py = find(y);
            if (px === py) return;
            if (size[px] < size[py]) {
                [px, py] = [py, px];
            }
            parent[py] = px;
            size[px] += size[py];
            fish[px] += fish[py];
        };

        for (let r = 0; r < rows; r++) {
            for (let c = 0; c < cols; c++) {
                if (grid[r][c] === 0) continue;
                const idx = r * cols + c;
                if (r + 1 < rows && grid[r + 1][c] > 0) {
                    union(idx, (r + 1) * cols + c);
                }
                if (c + 1 < cols && grid[r][c + 1] > 0) {
                    union(idx, r * cols + (c + 1));
                }
            }
        }

        let maxFish = 0;
        for (let i = 0; i < total; i++) {
            if (parent[i] === i) {
                maxFish = Math.max(maxFish, fish[i]);
            }
        }
        return maxFish;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \cdot n \cdot \alpha(m \cdot n))$
- Space complexity: $O(m \cdot n)$

> Where $m$ is the number of rows, $n$ is the number of columns in `grid`, and $\alpha$ is the inverse Ackermann function.

---

## Common Pitfalls

### Marking Cells Visited Too Late in BFS

If you mark a cell visited when popping it from the queue instead of when pushing it, the same water cell can be enqueued multiple times by different neighbors. That double-counts its fish and produces an inflated answer. Always set `visited[nr][nc] = true` right before pushing `(nr, nc)`.

### Treating It as a Longest Simple Path Problem

Because the problem allows revisiting cells while collecting each cell's fish only once, you do not need backtracking to search for a single simple path. You can always collect every cell in a connected water component, so standard DFS, BFS, or Union-Find suffices without backtracking.
