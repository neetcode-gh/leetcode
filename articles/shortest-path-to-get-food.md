## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Graph Traversal on Grids** - Modeling a 2D matrix as an unweighted graph with four-directional neighbors
- **Breadth-First Search (BFS)** - Exploring nodes level by level to find shortest paths in unweighted graphs
- **Multi-Source BFS** - Running a single simultaneous BFS wave from multiple starting cells

---

## 1. Breadth-First Search (From Start)

### Intuition

Every valid move between adjacent open cells has the same cost of `1`, so the grid forms an unweighted graph. Breadth-First Search (BFS) explores cells in increasing order of distance from the starting cell `'*'`. The very first time we reach any food cell `'#'`, we are guaranteed to have found a shortest path.

### Algorithm

1. Scan the grid to locate the starting cell `'*'`, enqueue it, and mark it as visited.
2. Process the queue level by level, tracking the current number of moves `steps` starting from `0`.
3. For each cell `(r, c)` in the current level, explore its four orthogonal neighbors `(nr, nc)`:
   - Skip neighbors that are out of bounds, walls (`'X'`), or already visited.
   - If `grid[nr][nc] == '#'`, return `steps + 1`.
   - Otherwise, mark `(nr, nc)` as visited and push it into the queue.
4. Increment `steps` after finishing each level. If the queue becomes empty without reaching any food cell, return `-1`.

::tabs-start

```python
class Solution:
    def getFood(self, grid: List[List[str]]) -> int:
        from collections import deque

        rows, cols = len(grid), len(grid[0])
        visited = [[False] * cols for _ in range(rows)]
        queue = deque()

        for r in range(rows):
            for c in range(cols):
                if grid[r][c] == "*":
                    queue.append((r, c))
                    visited[r][c] = True
                    break
            if queue:
                break

        directions = ((-1, 0), (1, 0), (0, -1), (0, 1))
        steps = 0

        while queue:
            for _ in range(len(queue)):
                r, c = queue.popleft()
                for dr, dc in directions:
                    nr, nc = r + dr, c + dc
                    if (
                        0 <= nr < rows
                        and 0 <= nc < cols
                        and not visited[nr][nc]
                        and grid[nr][nc] != "X"
                    ):
                        if grid[nr][nc] == "#":
                            return steps + 1
                        visited[nr][nc] = True
                        queue.append((nr, nc))
            steps += 1

        return -1
```

```java
class Solution {
    public int getFood(char[][] grid) {
        int rows = grid.length, cols = grid[0].length;
        boolean[][] visited = new boolean[rows][cols];
        Deque<int[]> queue = new ArrayDeque<>();

        for (int r = 0; r < rows && queue.isEmpty(); r++) {
            for (int c = 0; c < cols; c++) {
                if (grid[r][c] == '*') {
                    queue.offer(new int[] {r, c});
                    visited[r][c] = true;
                    break;
                }
            }
        }

        int[][] directions = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
        int steps = 0;

        while (!queue.isEmpty()) {
            int size = queue.size();
            for (int i = 0; i < size; i++) {
                int[] curr = queue.poll();
                int r = curr[0], c = curr[1];
                for (int[] dir : directions) {
                    int nr = r + dir[0], nc = c + dir[1];
                    if (nr >= 0 && nr < rows && nc >= 0 && nc < cols
                        && !visited[nr][nc] && grid[nr][nc] != 'X') {
                        if (grid[nr][nc] == '#') {
                            return steps + 1;
                        }
                        visited[nr][nc] = true;
                        queue.offer(new int[] {nr, nc});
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
    int getFood(vector<vector<char>>& grid) {
        int rows = grid.size(), cols = grid[0].size();
        vector<vector<bool>> visited(rows, vector<bool>(cols, false));
        queue<pair<int, int>> q;

        for (int r = 0; r < rows && q.empty(); r++) {
            for (int c = 0; c < cols; c++) {
                if (grid[r][c] == '*') {
                    q.push({r, c});
                    visited[r][c] = true;
                    break;
                }
            }
        }

        int dirs[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
        int steps = 0;

        while (!q.empty()) {
            int size = q.size();
            for (int i = 0; i < size; i++) {
                auto [r, c] = q.front();
                q.pop();
                for (auto& d : dirs) {
                    int nr = r + d[0], nc = c + d[1];
                    if (nr >= 0 && nr < rows && nc >= 0 && nc < cols &&
                        !visited[nr][nc] && grid[nr][nc] != 'X') {
                        if (grid[nr][nc] == '#') {
                            return steps + 1;
                        }
                        visited[nr][nc] = true;
                        q.push({nr, nc});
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
     * @param {string[][]} grid
     * @return {number}
     */
    getFood(grid) {
        const rows = grid.length;
        const cols = grid[0].length;
        const visited = Array.from({ length: rows }, () =>
            Array(cols).fill(false),
        );
        const queue = [];

        for (let r = 0; r < rows && queue.length === 0; r++) {
            for (let c = 0; c < cols; c++) {
                if (grid[r][c] === '*') {
                    queue.push([r, c]);
                    visited[r][c] = true;
                    break;
                }
            }
        }

        const directions = [
            [-1, 0],
            [1, 0],
            [0, -1],
            [0, 1],
        ];
        let head = 0;
        let steps = 0;

        while (head < queue.length) {
            const levelEnd = queue.length;
            while (head < levelEnd) {
                const [r, c] = queue[head++];
                for (const [dr, dc] of directions) {
                    const nr = r + dr;
                    const nc = c + dc;
                    if (
                        nr >= 0 &&
                        nr < rows &&
                        nc >= 0 &&
                        nc < cols &&
                        !visited[nr][nc] &&
                        grid[nr][nc] !== 'X'
                    ) {
                        if (grid[nr][nc] === '#') {
                            return steps + 1;
                        }
                        visited[nr][nc] = true;
                        queue.push([nr, nc]);
                    }
                }
            }
            steps++;
        }

        return -1;
    }
}
```

```csharp
public class Solution {
    public int GetFood(char[][] grid) {
        int rows = grid.Length, cols = grid[0].Length;
        bool[][] visited = new bool[rows][];
        for (int r = 0; r < rows; r++) {
            visited[r] = new bool[cols];
        }

        var queue = new Queue<(int r, int c)>();
        for (int r = 0; r < rows && queue.Count == 0; r++) {
            for (int c = 0; c < cols; c++) {
                if (grid[r][c] == '*') {
                    queue.Enqueue((r, c));
                    visited[r][c] = true;
                    break;
                }
            }
        }

        int[][] directions = {
            new int[] { -1, 0 }, new int[] { 1, 0 },
            new int[] { 0, -1 }, new int[] { 0, 1 }
        };
        int steps = 0;

        while (queue.Count > 0) {
            int size = queue.Count;
            for (int i = 0; i < size; i++) {
                var (r, c) = queue.Dequeue();
                foreach (var dir in directions) {
                    int nr = r + dir[0], nc = c + dir[1];
                    if (nr >= 0 && nr < rows && nc >= 0 && nc < cols &&
                        !visited[nr][nc] && grid[nr][nc] != 'X') {
                        if (grid[nr][nc] == '#') {
                            return steps + 1;
                        }
                        visited[nr][nc] = true;
                        queue.Enqueue((nr, nc));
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
func getFood(grid [][]byte) int {
    rows, cols := len(grid), len(grid[0])
    visited := make([][]bool, rows)
    for r := range visited {
        visited[r] = make([]bool, cols)
    }

    queue := [][2]int{}
    for r := 0; r < rows && len(queue) == 0; r++ {
        for c := 0; c < cols; c++ {
            if grid[r][c] == '*' {
                queue = append(queue, [2]int{r, c})
                visited[r][c] = true
                break
            }
        }
    }

    dirs := [4][2]int{{-1, 0}, {1, 0}, {0, -1}, {0, 1}}
    steps := 0

    for head := 0; head < len(queue); {
        levelEnd := len(queue)
        for head < levelEnd {
            curr := queue[head]
            head++
            r, c := curr[0], curr[1]
            for _, d := range dirs {
                nr, nc := r+d[0], c+d[1]
                if nr >= 0 && nr < rows && nc >= 0 && nc < cols &&
                    !visited[nr][nc] && grid[nr][nc] != 'X' {
                    if grid[nr][nc] == '#' {
                        return steps + 1
                    }
                    visited[nr][nc] = true
                    queue = append(queue, [2]int{nr, nc})
                }
            }
        }
        steps++
    }

    return -1
}
```

```kotlin
class Solution {
    fun getFood(grid: Array<CharArray>): Int {
        val rows = grid.size
        val cols = grid[0].size
        val visited = Array(rows) { BooleanArray(cols) }
        val queue = ArrayDeque<Pair<Int, Int>>()

        for (r in 0 until rows) {
            for (c in 0 until cols) {
                if (grid[r][c] == '*') {
                    queue.addLast(r to c)
                    visited[r][c] = true
                    break
                }
            }
            if (queue.isNotEmpty()) break
        }

        val dirs = arrayOf(-1 to 0, 1 to 0, 0 to -1, 0 to 1)
        var steps = 0

        while (queue.isNotEmpty()) {
            repeat(queue.size) {
                val (r, c) = queue.removeFirst()
                for ((dr, dc) in dirs) {
                    val nr = r + dr
                    val nc = c + dc
                    if (nr in 0 until rows && nc in 0 until cols &&
                        !visited[nr][nc] && grid[nr][nc] != 'X'
                    ) {
                        if (grid[nr][nc] == '#') {
                            return steps + 1
                        }
                        visited[nr][nc] = true
                        queue.addLast(nr to nc)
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
    func getFood(_ grid: [[Character]]) -> Int {
        let rows = grid.count
        let cols = grid[0].count
        var visited = Array(repeating: Array(repeating: false, count: cols), count: rows)
        var queue: [(Int, Int)] = []

        for r in 0..<rows where queue.isEmpty {
            for c in 0..<cols {
                if grid[r][c] == "*" {
                    queue.append((r, c))
                    visited[r][c] = true
                    break
                }
            }
        }

        let dirs = [(-1, 0), (1, 0), (0, -1), (0, 1)]
        var head = 0
        var steps = 0

        while head < queue.count {
            let levelEnd = queue.count
            while head < levelEnd {
                let (r, c) = queue[head]
                head += 1
                for (dr, dc) in dirs {
                    let nr = r + dr
                    let nc = c + dc
                    if nr >= 0 && nr < rows && nc >= 0 && nc < cols &&
                        !visited[nr][nc] && grid[nr][nc] != "X"
                    {
                        if grid[nr][nc] == "#" {
                            return steps + 1
                        }
                        visited[nr][nc] = true
                        queue.append((nr, nc))
                    }
                }
            }
            steps += 1
        }

        return -1
    }
}
```

```rust
impl Solution {
    pub fn get_food(grid: Vec<Vec<char>>) -> i32 {
        let rows = grid.len();
        let cols = grid[0].len();
        let mut visited = vec![vec![false; cols]; rows];
        let mut queue = VecDeque::new();

        'outer: for r in 0..rows {
            for c in 0..cols {
                if grid[r][c] == '*' {
                    queue.push_back((r, c));
                    visited[r][c] = true;
                    break 'outer;
                }
            }
        }

        let dirs = [(-1, 0), (1, 0), (0, -1), (0, 1)];
        let mut steps = 0;

        while !queue.is_empty() {
            for _ in 0..queue.len() {
                let (r, c) = queue.pop_front().unwrap();
                for (dr, dc) in dirs {
                    let nr = r as i32 + dr;
                    let nc = c as i32 + dc;
                    if nr >= 0 && nr < rows as i32 && nc >= 0 && nc < cols as i32 {
                        let (nr, nc) = (nr as usize, nc as usize);
                        if !visited[nr][nc] && grid[nr][nc] != 'X' {
                            if grid[nr][nc] == '#' {
                                return steps + 1;
                            }
                            visited[nr][nc] = true;
                            queue.push_back((nr, nc));
                        }
                    }
                }
            }
            steps += 1;
        }

        -1
    }
}
```

```typescript
class Solution {
    /**
     * @param {string[][]} grid
     * @return {number}
     */
    getFood(grid: string[][]): number {
        const rows = grid.length;
        const cols = grid[0].length;
        const visited: boolean[][] = Array.from({ length: rows }, () =>
            Array(cols).fill(false),
        );
        const queue: [number, number][] = [];

        for (let r = 0; r < rows && queue.length === 0; r++) {
            for (let c = 0; c < cols; c++) {
                if (grid[r][c] === '*') {
                    queue.push([r, c]);
                    visited[r][c] = true;
                    break;
                }
            }
        }

        const directions: [number, number][] = [
            [-1, 0],
            [1, 0],
            [0, -1],
            [0, 1],
        ];
        let head = 0;
        let steps = 0;

        while (head < queue.length) {
            const levelEnd = queue.length;
            while (head < levelEnd) {
                const [r, c] = queue[head++];
                for (const [dr, dc] of directions) {
                    const nr = r + dr;
                    const nc = c + dc;
                    if (
                        nr >= 0 &&
                        nr < rows &&
                        nc >= 0 &&
                        nc < cols &&
                        !visited[nr][nc] &&
                        grid[nr][nc] !== 'X'
                    ) {
                        if (grid[nr][nc] === '#') {
                            return steps + 1;
                        }
                        visited[nr][nc] = true;
                        queue.push([nr, nc]);
                    }
                }
            }
            steps++;
        }

        return -1;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \cdot n)$
- Space complexity: $O(m \cdot n)$

> Where $m$ is the number of rows and $n$ is the number of columns in `grid`.

---

## 2. Multi-Source Breadth-First Search (From Food Cells)

### Intuition

Since edges in the grid are undirected, the shortest path from `'*'` to any `'#'` has the exact same length as the shortest path from any `'#'` to `'*'`. Instead of starting from `'*'`, we can push all `'#'` cells into the queue simultaneously at distance `0` and expand outward in a single multi-source BFS. If the grid contains no food cells at all, the queue starts empty and we return `-1` immediately without exploring the grid.

### Algorithm

1. Scan the grid and enqueue every cell containing `'#'`, marking each one as visited.
2. Process the queue level by level with `steps = 0`.
3. For each cell `(r, c)` in the current level, check its four orthogonal neighbors `(nr, nc)`:
   - Ignore out-of-bounds cells, walls (`'X'`), and already-visited cells.
   - If `grid[nr][nc] == '*'`, return `steps + 1`.
   - Otherwise, mark `(nr, nc)` as visited and add it to the queue.
4. Increment `steps` after each level. If the queue empties without reaching `'*'`, return `-1`.

::tabs-start

```python
class Solution:
    def getFood(self, grid: List[List[str]]) -> int:
        from collections import deque

        rows, cols = len(grid), len(grid[0])
        visited = [[False] * cols for _ in range(rows)]
        queue = deque()

        for r in range(rows):
            for c in range(cols):
                if grid[r][c] == "#":
                    queue.append((r, c))
                    visited[r][c] = True

        directions = ((-1, 0), (1, 0), (0, -1), (0, 1))
        steps = 0

        while queue:
            for _ in range(len(queue)):
                r, c = queue.popleft()
                for dr, dc in directions:
                    nr, nc = r + dr, c + dc
                    if (
                        0 <= nr < rows
                        and 0 <= nc < cols
                        and not visited[nr][nc]
                        and grid[nr][nc] != "X"
                    ):
                        if grid[nr][nc] == "*":
                            return steps + 1
                        visited[nr][nc] = True
                        queue.append((nr, nc))
            steps += 1

        return -1
```

```java
class Solution {
    public int getFood(char[][] grid) {
        int rows = grid.length, cols = grid[0].length;
        boolean[][] visited = new boolean[rows][cols];
        Deque<int[]> queue = new ArrayDeque<>();

        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                if (grid[r][c] == '#') {
                    queue.offer(new int[] {r, c});
                    visited[r][c] = true;
                }
            }
        }

        int[][] directions = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
        int steps = 0;

        while (!queue.isEmpty()) {
            int size = queue.size();
            for (int i = 0; i < size; i++) {
                int[] curr = queue.poll();
                int r = curr[0], c = curr[1];
                for (int[] dir : directions) {
                    int nr = r + dir[0], nc = c + dir[1];
                    if (nr >= 0 && nr < rows && nc >= 0 && nc < cols
                        && !visited[nr][nc] && grid[nr][nc] != 'X') {
                        if (grid[nr][nc] == '*') {
                            return steps + 1;
                        }
                        visited[nr][nc] = true;
                        queue.offer(new int[] {nr, nc});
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
    int getFood(vector<vector<char>>& grid) {
        int rows = grid.size(), cols = grid[0].size();
        vector<vector<bool>> visited(rows, vector<bool>(cols, false));
        queue<pair<int, int>> q;

        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                if (grid[r][c] == '#') {
                    q.push({r, c});
                    visited[r][c] = true;
                }
            }
        }

        int dirs[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
        int steps = 0;

        while (!q.empty()) {
            int size = q.size();
            for (int i = 0; i < size; i++) {
                auto [r, c] = q.front();
                q.pop();
                for (auto& d : dirs) {
                    int nr = r + d[0], nc = c + d[1];
                    if (nr >= 0 && nr < rows && nc >= 0 && nc < cols &&
                        !visited[nr][nc] && grid[nr][nc] != 'X') {
                        if (grid[nr][nc] == '*') {
                            return steps + 1;
                        }
                        visited[nr][nc] = true;
                        q.push({nr, nc});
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
     * @param {string[][]} grid
     * @return {number}
     */
    getFood(grid) {
        const rows = grid.length;
        const cols = grid[0].length;
        const visited = Array.from({ length: rows }, () =>
            Array(cols).fill(false),
        );
        const queue = [];

        for (let r = 0; r < rows; r++) {
            for (let c = 0; c < cols; c++) {
                if (grid[r][c] === '#') {
                    queue.push([r, c]);
                    visited[r][c] = true;
                }
            }
        }

        const directions = [
            [-1, 0],
            [1, 0],
            [0, -1],
            [0, 1],
        ];
        let head = 0;
        let steps = 0;

        while (head < queue.length) {
            const levelEnd = queue.length;
            while (head < levelEnd) {
                const [r, c] = queue[head++];
                for (const [dr, dc] of directions) {
                    const nr = r + dr;
                    const nc = c + dc;
                    if (
                        nr >= 0 &&
                        nr < rows &&
                        nc >= 0 &&
                        nc < cols &&
                        !visited[nr][nc] &&
                        grid[nr][nc] !== 'X'
                    ) {
                        if (grid[nr][nc] === '*') {
                            return steps + 1;
                        }
                        visited[nr][nc] = true;
                        queue.push([nr, nc]);
                    }
                }
            }
            steps++;
        }

        return -1;
    }
}
```

```csharp
public class Solution {
    public int GetFood(char[][] grid) {
        int rows = grid.Length, cols = grid[0].Length;
        bool[][] visited = new bool[rows][];
        for (int r = 0; r < rows; r++) {
            visited[r] = new bool[cols];
        }

        var queue = new Queue<(int r, int c)>();
        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                if (grid[r][c] == '#') {
                    queue.Enqueue((r, c));
                    visited[r][c] = true;
                }
            }
        }

        int[][] directions = {
            new int[] { -1, 0 }, new int[] { 1, 0 },
            new int[] { 0, -1 }, new int[] { 0, 1 }
        };
        int steps = 0;

        while (queue.Count > 0) {
            int size = queue.Count;
            for (int i = 0; i < size; i++) {
                var (r, c) = queue.Dequeue();
                foreach (var dir in directions) {
                    int nr = r + dir[0], nc = c + dir[1];
                    if (nr >= 0 && nr < rows && nc >= 0 && nc < cols &&
                        !visited[nr][nc] && grid[nr][nc] != 'X') {
                        if (grid[nr][nc] == '*') {
                            return steps + 1;
                        }
                        visited[nr][nc] = true;
                        queue.Enqueue((nr, nc));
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
func getFood(grid [][]byte) int {
    rows, cols := len(grid), len(grid[0])
    visited := make([][]bool, rows)
    for r := range visited {
        visited[r] = make([]bool, cols)
    }

    queue := [][2]int{}
    for r := 0; r < rows; r++ {
        for c := 0; c < cols; c++ {
            if grid[r][c] == '#' {
                queue = append(queue, [2]int{r, c})
                visited[r][c] = true
            }
        }
    }

    dirs := [4][2]int{{-1, 0}, {1, 0}, {0, -1}, {0, 1}}
    steps := 0

    for head := 0; head < len(queue); {
        levelEnd := len(queue)
        for head < levelEnd {
            curr := queue[head]
            head++
            r, c := curr[0], curr[1]
            for _, d := range dirs {
                nr, nc := r+d[0], c+d[1]
                if nr >= 0 && nr < rows && nc >= 0 && nc < cols &&
                    !visited[nr][nc] && grid[nr][nc] != 'X' {
                    if grid[nr][nc] == '*' {
                        return steps + 1
                    }
                    visited[nr][nc] = true
                    queue = append(queue, [2]int{nr, nc})
                }
            }
        }
        steps++
    }

    return -1
}
```

```kotlin
class Solution {
    fun getFood(grid: Array<CharArray>): Int {
        val rows = grid.size
        val cols = grid[0].size
        val visited = Array(rows) { BooleanArray(cols) }
        val queue = ArrayDeque<Pair<Int, Int>>()

        for (r in 0 until rows) {
            for (c in 0 until cols) {
                if (grid[r][c] == '#') {
                    queue.addLast(r to c)
                    visited[r][c] = true
                }
            }
        }

        val dirs = arrayOf(-1 to 0, 1 to 0, 0 to -1, 0 to 1)
        var steps = 0

        while (queue.isNotEmpty()) {
            repeat(queue.size) {
                val (r, c) = queue.removeFirst()
                for ((dr, dc) in dirs) {
                    val nr = r + dr
                    val nc = c + dc
                    if (nr in 0 until rows && nc in 0 until cols &&
                        !visited[nr][nc] && grid[nr][nc] != 'X'
                    ) {
                        if (grid[nr][nc] == '*') {
                            return steps + 1
                        }
                        visited[nr][nc] = true
                        queue.addLast(nr to nc)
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
    func getFood(_ grid: [[Character]]) -> Int {
        let rows = grid.count
        let cols = grid[0].count
        var visited = Array(repeating: Array(repeating: false, count: cols), count: rows)
        var queue: [(Int, Int)] = []

        for r in 0..<rows {
            for c in 0..<cols {
                if grid[r][c] == "#" {
                    queue.append((r, c))
                    visited[r][c] = true
                }
            }
        }

        let dirs = [(-1, 0), (1, 0), (0, -1), (0, 1)]
        var head = 0
        var steps = 0

        while head < queue.count {
            let levelEnd = queue.count
            while head < levelEnd {
                let (r, c) = queue[head]
                head += 1
                for (dr, dc) in dirs {
                    let nr = r + dr
                    let nc = c + dc
                    if nr >= 0 && nr < rows && nc >= 0 && nc < cols &&
                        !visited[nr][nc] && grid[nr][nc] != "X"
                    {
                        if grid[nr][nc] == "*" {
                            return steps + 1
                        }
                        visited[nr][nc] = true
                        queue.append((nr, nc))
                    }
                }
            }
            steps += 1
        }

        return -1
    }
}
```

```rust
impl Solution {
    pub fn get_food(grid: Vec<Vec<char>>) -> i32 {
        let rows = grid.len();
        let cols = grid[0].len();
        let mut visited = vec![vec![false; cols]; rows];
        let mut queue = VecDeque::new();

        for r in 0..rows {
            for c in 0..cols {
                if grid[r][c] == '#' {
                    queue.push_back((r, c));
                    visited[r][c] = true;
                }
            }
        }

        let dirs = [(-1, 0), (1, 0), (0, -1), (0, 1)];
        let mut steps = 0;

        while !queue.is_empty() {
            for _ in 0..queue.len() {
                let (r, c) = queue.pop_front().unwrap();
                for (dr, dc) in dirs {
                    let nr = r as i32 + dr;
                    let nc = c as i32 + dc;
                    if nr >= 0 && nr < rows as i32 && nc >= 0 && nc < cols as i32 {
                        let (nr, nc) = (nr as usize, nc as usize);
                        if !visited[nr][nc] && grid[nr][nc] != 'X' {
                            if grid[nr][nc] == '*' {
                                return steps + 1;
                            }
                            visited[nr][nc] = true;
                            queue.push_back((nr, nc));
                        }
                    }
                }
            }
            steps += 1;
        }

        -1
    }
}
```

```typescript
class Solution {
    /**
     * @param {string[][]} grid
     * @return {number}
     */
    getFood(grid: string[][]): number {
        const rows = grid.length;
        const cols = grid[0].length;
        const visited: boolean[][] = Array.from({ length: rows }, () =>
            Array(cols).fill(false),
        );
        const queue: [number, number][] = [];

        for (let r = 0; r < rows; r++) {
            for (let c = 0; c < cols; c++) {
                if (grid[r][c] === '#') {
                    queue.push([r, c]);
                    visited[r][c] = true;
                }
            }
        }

        const directions: [number, number][] = [
            [-1, 0],
            [1, 0],
            [0, -1],
            [0, 1],
        ];
        let head = 0;
        let steps = 0;

        while (head < queue.length) {
            const levelEnd = queue.length;
            while (head < levelEnd) {
                const [r, c] = queue[head++];
                for (const [dr, dc] of directions) {
                    const nr = r + dr;
                    const nc = c + dc;
                    if (
                        nr >= 0 &&
                        nr < rows &&
                        nc >= 0 &&
                        nc < cols &&
                        !visited[nr][nc] &&
                        grid[nr][nc] !== 'X'
                    ) {
                        if (grid[nr][nc] === '*') {
                            return steps + 1;
                        }
                        visited[nr][nc] = true;
                        queue.push([nr, nc]);
                    }
                }
            }
            steps++;
        }

        return -1;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \cdot n)$
- Space complexity: $O(m \cdot n)$

> Where $m$ is the number of rows and $n$ is the number of columns in `grid`.

---

## Common Pitfalls

### Marking Cells Visited Upon Popping Instead of Enqueuing

If you wait until a cell is popped from the queue before marking it as visited, multiple neighbors at the same BFS level can push the same cell into the queue repeatedly. On an open grid, this causes exponential queue blowup and Time Limit Exceeded; always mark a cell visited at the exact moment you enqueue it.

### Using DFS for Shortest Path

Depth-First Search does not visit cells in order of distance from the start, so the first food cell it discovers is not guaranteed to be the closest. Attempting to explore all paths with backtracking will time out on grids up to $200 \times 200$.
