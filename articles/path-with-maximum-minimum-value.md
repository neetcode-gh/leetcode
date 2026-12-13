## Prerequisites

Before attempting this problem, you should be comfortable with:

- **2D Grid Traversal (BFS / DFS)** - Exploring four cardinal neighbors within grid boundaries
- **Binary Search on Answer** - Searching a monotonic range of feasible threshold values
- **Heaps / Priority Queues (Dijkstra's Algorithm)** - Expanding the highest-value frontier cell first
- **Union-Find (Disjoint Set Union)** - Merging connected components incrementally in sorted order

---

## 1. Binary Search + BFS

### Intuition

Any valid path from `(0, 0)` to `(m - 1, n - 1)` must pass through both endpoints, so its score cannot exceed `min(grid[0][0], grid[m - 1][n - 1])`. Furthermore, reachability is monotonic: if a path exists where every cell has value at least `x`, then a path also exists for every threshold smaller than `x`.

This monotonic property lets us binary search for the largest feasible score in `[0, min(grid[0][0], grid[m - 1][n - 1])]`. For each candidate `mid`, a standard BFS checks whether `(m - 1, n - 1)` is reachable from `(0, 0)` using only cells with value at least `mid`.

### Algorithm

1. Set search bounds `lo = 0` and `hi = min(grid[0][0], grid[m - 1][n - 1])`.
2. Define helper `canReach(threshold)`:
   - Start a BFS queue at `(0, 0)` and mark it visited.
   - Repeatedly dequeue `(r, c)`. If `(r, c) == (m - 1, n - 1)`, return `true`.
   - Enqueue every unvisited 4-directional neighbor `(nr, nc)` within bounds whose `grid[nr][nc] >= threshold`, marking it visited immediately.
   - Return `false` if the queue empties without reaching `(m - 1, n - 1)`.
3. While `lo < hi`:
   - Compute the upper midpoint `mid = lo + (hi - lo + 1) / 2`.
   - If `canReach(mid)` is `true`, set `lo = mid`; otherwise set `hi = mid - 1`.
4. Return `lo`.

::tabs-start

```python
class Solution:
    def maximumMinimumPath(self, grid: List[List[int]]) -> int:
        rows, cols = len(grid), len(grid[0])
        directions = [(1, 0), (-1, 0), (0, 1), (0, -1)]

        def can_reach(threshold: int) -> bool:
            visited = [[False] * cols for _ in range(rows)]
            visited[0][0] = True
            q = deque([(0, 0)])

            while q:
                r, c = q.popleft()
                if r == rows - 1 and c == cols - 1:
                    return True
                for dr, dc in directions:
                    nr, nc = r + dr, c + dc
                    if (
                        0 <= nr < rows
                        and 0 <= nc < cols
                        and not visited[nr][nc]
                        and grid[nr][nc] >= threshold
                    ):
                        visited[nr][nc] = True
                        q.append((nr, nc))
            return False

        lo, hi = 0, min(grid[0][0], grid[rows - 1][cols - 1])
        while lo < hi:
            mid = lo + (hi - lo + 1) // 2
            if can_reach(mid):
                lo = mid
            else:
                hi = mid - 1
        return lo
```

```java
class Solution {
    public int maximumMinimumPath(int[][] grid) {
        int rows = grid.length, cols = grid[0].length;
        int lo = 0, hi = Math.min(grid[0][0], grid[rows - 1][cols - 1]);

        while (lo < hi) {
            int mid = lo + (hi - lo + 1) / 2;
            if (canReach(grid, mid)) {
                lo = mid;
            } else {
                hi = mid - 1;
            }
        }
        return lo;
    }

    private boolean canReach(int[][] grid, int threshold) {
        int rows = grid.length, cols = grid[0].length;
        int[][] dirs = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
        boolean[][] visited = new boolean[rows][cols];
        Queue<int[]> queue = new ArrayDeque<>();

        queue.offer(new int[] {0, 0});
        visited[0][0] = true;

        while (!queue.isEmpty()) {
            int[] curr = queue.poll();
            int r = curr[0], c = curr[1];
            if (r == rows - 1 && c == cols - 1) {
                return true;
            }
            for (int[] d : dirs) {
                int nr = r + d[0], nc = c + d[1];
                if (nr >= 0 && nr < rows && nc >= 0 && nc < cols
                        && !visited[nr][nc] && grid[nr][nc] >= threshold) {
                    visited[nr][nc] = true;
                    queue.offer(new int[] {nr, nc});
                }
            }
        }
        return false;
    }
}
```

```cpp
class Solution {
public:
    int maximumMinimumPath(vector<vector<int>>& grid) {
        int rows = grid.size(), cols = grid[0].size();
        const int dirs[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

        auto canReach = [&](int threshold) -> bool {
            vector<vector<bool>> visited(rows, vector<bool>(cols, false));
            queue<pair<int, int>> q;
            q.push({0, 0});
            visited[0][0] = true;

            while (!q.empty()) {
                auto [r, c] = q.front();
                q.pop();
                if (r == rows - 1 && c == cols - 1) {
                    return true;
                }
                for (auto& d : dirs) {
                    int nr = r + d[0], nc = c + d[1];
                    if (nr >= 0 && nr < rows && nc >= 0 && nc < cols &&
                        !visited[nr][nc] && grid[nr][nc] >= threshold) {
                        visited[nr][nc] = true;
                        q.push({nr, nc});
                    }
                }
            }
            return false;
        };

        int lo = 0, hi = min(grid[0][0], grid[rows - 1][cols - 1]);
        while (lo < hi) {
            int mid = lo + (hi - lo + 1) / 2;
            if (canReach(mid)) {
                lo = mid;
            } else {
                hi = mid - 1;
            }
        }
        return lo;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} grid
     * @return {number}
     */
    maximumMinimumPath(grid) {
        const rows = grid.length;
        const cols = grid[0].length;
        const dirs = [
            [1, 0],
            [-1, 0],
            [0, 1],
            [0, -1],
        ];

        const canReach = (threshold) => {
            const visited = Array.from({ length: rows }, () =>
                Array(cols).fill(false),
            );
            const queue = [[0, 0]];
            visited[0][0] = true;
            let head = 0;

            while (head < queue.length) {
                const [r, c] = queue[head++];
                if (r === rows - 1 && c === cols - 1) return true;
                for (const [dr, dc] of dirs) {
                    const nr = r + dr;
                    const nc = c + dc;
                    if (
                        nr >= 0 &&
                        nr < rows &&
                        nc >= 0 &&
                        nc < cols &&
                        !visited[nr][nc] &&
                        grid[nr][nc] >= threshold
                    ) {
                        visited[nr][nc] = true;
                        queue.push([nr, nc]);
                    }
                }
            }
            return false;
        };

        let lo = 0;
        let hi = Math.min(grid[0][0], grid[rows - 1][cols - 1]);
        while (lo < hi) {
            const mid = lo + Math.floor((hi - lo + 1) / 2);
            if (canReach(mid)) {
                lo = mid;
            } else {
                hi = mid - 1;
            }
        }
        return lo;
    }
}
```

```csharp
public class Solution {
    public int MaximumMinimumPath(int[][] grid) {
        int rows = grid.Length, cols = grid[0].Length;
        int lo = 0, hi = Math.Min(grid[0][0], grid[rows - 1][cols - 1]);

        while (lo < hi) {
            int mid = lo + (hi - lo + 1) / 2;
            if (CanReach(grid, mid)) {
                lo = mid;
            } else {
                hi = mid - 1;
            }
        }
        return lo;
    }

    private bool CanReach(int[][] grid, int threshold) {
        int rows = grid.Length, cols = grid[0].Length;
        int[][] dirs = new int[][] {
            new int[] { 1, 0 }, new int[] { -1, 0 },
            new int[] { 0, 1 }, new int[] { 0, -1 }
        };
        bool[,] visited = new bool[rows, cols];
        var queue = new Queue<(int r, int c)>();
        queue.Enqueue((0, 0));
        visited[0, 0] = true;

        while (queue.Count > 0) {
            var (r, c) = queue.Dequeue();
            if (r == rows - 1 && c == cols - 1) {
                return true;
            }
            foreach (int[] d in dirs) {
                int nr = r + d[0], nc = c + d[1];
                if (nr >= 0 && nr < rows && nc >= 0 && nc < cols &&
                    !visited[nr, nc] && grid[nr][nc] >= threshold) {
                    visited[nr, nc] = true;
                    queue.Enqueue((nr, nc));
                }
            }
        }
        return false;
    }
}
```

```go
func maximumMinimumPath(grid [][]int) int {
    rows, cols := len(grid), len(grid[0])
    dirs := [4][2]int{{1, 0}, {-1, 0}, {0, 1}, {0, -1}}

    canReach := func(threshold int) bool {
        visited := make([][]bool, rows)
        for i := range visited {
            visited[i] = make([]bool, cols)
        }
        queue := [][2]int{{0, 0}}
        visited[0][0] = true

        for len(queue) > 0 {
            curr := queue[0]
            queue = queue[1:]
            r, c := curr[0], curr[1]
            if r == rows-1 && c == cols-1 {
                return true
            }
            for _, d := range dirs {
                nr, nc := r+d[0], c+d[1]
                if nr >= 0 && nr < rows && nc >= 0 && nc < cols &&
                    !visited[nr][nc] && grid[nr][nc] >= threshold {
                    visited[nr][nc] = true
                    queue = append(queue, [2]int{nr, nc})
                }
            }
        }
        return false
    }

    lo := 0
    hi := grid[0][0]
    if grid[rows-1][cols-1] < hi {
        hi = grid[rows-1][cols-1]
    }
    for lo < hi {
        mid := lo + (hi-lo+1)/2
        if canReach(mid) {
            lo = mid
        } else {
            hi = mid - 1
        }
    }
    return lo
}
```

```kotlin
class Solution {
    fun maximumMinimumPath(grid: Array<IntArray>): Int {
        val rows = grid.size
        val cols = grid[0].size
        val dirs = arrayOf(
            intArrayOf(1, 0), intArrayOf(-1, 0),
            intArrayOf(0, 1), intArrayOf(0, -1)
        )

        fun canReach(threshold: Int): Boolean {
            val visited = Array(rows) { BooleanArray(cols) }
            val queue = ArrayDeque<IntArray>()
            queue.addLast(intArrayOf(0, 0))
            visited[0][0] = true

            while (queue.isNotEmpty()) {
                val (r, c) = queue.removeFirst()
                if (r == rows - 1 && c == cols - 1) return true
                for (d in dirs) {
                    val nr = r + d[0]
                    val nc = c + d[1]
                    if (nr in 0 until rows && nc in 0 until cols &&
                        !visited[nr][nc] && grid[nr][nc] >= threshold
                    ) {
                        visited[nr][nc] = true
                        queue.addLast(intArrayOf(nr, nc))
                    }
                }
            }
            return false
        }

        var lo = 0
        var hi = minOf(grid[0][0], grid[rows - 1][cols - 1])
        while (lo < hi) {
            val mid = lo + (hi - lo + 1) / 2
            if (canReach(mid)) {
                lo = mid
            } else {
                hi = mid - 1
            }
        }
        return lo
    }
}
```

```swift
class Solution {
    func maximumMinimumPath(_ grid: [[Int]]) -> Int {
        let rows = grid.count
        let cols = grid[0].count
        let dirs = [(1, 0), (-1, 0), (0, 1), (0, -1)]

        func canReach(_ threshold: Int) -> Bool {
            var visited = Array(repeating: Array(repeating: false, count: cols), count: rows)
            var queue = [(0, 0)]
            visited[0][0] = true
            var head = 0

            while head < queue.count {
                let (r, c) = queue[head]
                head += 1
                if r == rows - 1 && c == cols - 1 {
                    return true
                }
                for (dr, dc) in dirs {
                    let nr = r + dr
                    let nc = c + dc
                    if nr >= 0 && nr < rows && nc >= 0 && nc < cols &&
                        !visited[nr][nc] && grid[nr][nc] >= threshold {
                        visited[nr][nc] = true
                        queue.append((nr, nc))
                    }
                }
            }
            return false
        }

        var lo = 0
        var hi = min(grid[0][0], grid[rows - 1][cols - 1])
        while lo < hi {
            let mid = lo + (hi - lo + 1) / 2
            if canReach(mid) {
                lo = mid
            } else {
                hi = mid - 1
            }
        }
        return lo
    }
}
```

```rust
use std::collections::VecDeque;

impl Solution {
    pub fn maximum_minimum_path(grid: Vec<Vec<i32>>) -> i32 {
        let rows = grid.len();
        let cols = grid[0].len();
        let dirs = [(1isize, 0isize), (-1, 0), (0, 1), (0, -1)];

        let can_reach = |threshold: i32| -> bool {
            let mut visited = vec![vec![false; cols]; rows];
            let mut queue = VecDeque::new();
            queue.push_back((0usize, 0usize));
            visited[0][0] = true;

            while let Some((r, c)) = queue.pop_front() {
                if r == rows - 1 && c == cols - 1 {
                    return true;
                }
                for &(dr, dc) in &dirs {
                    let nr = r as isize + dr;
                    let nc = c as isize + dc;
                    if nr >= 0 && nr < rows as isize && nc >= 0 && nc < cols as isize {
                        let (nr, nc) = (nr as usize, nc as usize);
                        if !visited[nr][nc] && grid[nr][nc] >= threshold {
                            visited[nr][nc] = true;
                            queue.push_back((nr, nc));
                        }
                    }
                }
            }
            false
        };

        let mut lo = 0;
        let mut hi = grid[0][0].min(grid[rows - 1][cols - 1]);
        while lo < hi {
            let mid = lo + (hi - lo + 1) / 2;
            if can_reach(mid) {
                lo = mid;
            } else {
                hi = mid - 1;
            }
        }
        lo
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} grid
     * @return {number}
     */
    maximumMinimumPath(grid: number[][]): number {
        const rows = grid.length;
        const cols = grid[0].length;
        const dirs = [
            [1, 0],
            [-1, 0],
            [0, 1],
            [0, -1],
        ];

        const canReach = (threshold: number): boolean => {
            const visited: boolean[][] = Array.from({ length: rows }, () =>
                Array(cols).fill(false),
            );
            const queue: [number, number][] = [[0, 0]];
            visited[0][0] = true;
            let head = 0;

            while (head < queue.length) {
                const [r, c] = queue[head++];
                if (r === rows - 1 && c === cols - 1) return true;
                for (const [dr, dc] of dirs) {
                    const nr = r + dr;
                    const nc = c + dc;
                    if (
                        nr >= 0 &&
                        nr < rows &&
                        nc >= 0 &&
                        nc < cols &&
                        !visited[nr][nc] &&
                        grid[nr][nc] >= threshold
                    ) {
                        visited[nr][nc] = true;
                        queue.push([nr, nc]);
                    }
                }
            }
            return false;
        };

        let lo = 0;
        let hi = Math.min(grid[0][0], grid[rows - 1][cols - 1]);
        while (lo < hi) {
            const mid = lo + Math.floor((hi - lo + 1) / 2);
            if (canReach(mid)) {
                lo = mid;
            } else {
                hi = mid - 1;
            }
        }
        return lo;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \cdot n \log V)$
- Space complexity: $O(m \cdot n)$

> Where $m$ and $n$ are the dimensions of `grid`, and $V = \min(\text{grid}[0][0], \text{grid}[m - 1][n - 1])$.

---

## 2. Dijkstra's Algorithm (Max-Heap)

### Intuition

Instead of guessing a threshold and running multiple traversals, we can find the optimal path in a single best-first search using a max-heap. Starting from `(0, 0)`, we always expand the unvisited frontier cell with the largest value, keeping track of the smallest cell value `ans` popped so far.

Because we always choose the highest-valued cell available on the frontier, the very first time we pop `(m - 1, n - 1)`, the minimum value seen along our expanded region is guaranteed to be the maximum possible minimum value over all paths. Marking cells visited as soon as they are pushed ensures every cell enters the heap at most once.

### Algorithm

1. Initialize a max-heap storing `(cellValue, row, col)` and a `visited` matrix of size `m x n`.
2. Push `(grid[0][0], 0, 0)` onto the max-heap, mark `visited[0][0] = true`, and set `ans = grid[0][0]`.
3. While the max-heap is non-empty:
   - Pop `(val, r, c)` with the largest `val` and update `ans = min(ans, val)`.
   - If `(r, c) == (m - 1, n - 1)`, return `ans`.
   - For each unvisited 4-directional neighbor `(nr, nc)` within bounds, mark `visited[nr][nc] = true` and push `(grid[nr][nc], nr, nc)` onto the max-heap.
4. Return `ans`.

::tabs-start

```python
class Solution:
    def maximumMinimumPath(self, grid: List[List[int]]) -> int:
        rows, cols = len(grid), len(grid[0])
        directions = [(1, 0), (-1, 0), (0, 1), (0, -1)]
        visited = [[False] * cols for _ in range(rows)]

        max_heap = [(-grid[0][0], 0, 0)]
        visited[0][0] = True
        ans = grid[0][0]

        while max_heap:
            neg_val, r, c = heapq.heappop(max_heap)
            ans = min(ans, -neg_val)
            if r == rows - 1 and c == cols - 1:
                return ans

            for dr, dc in directions:
                nr, nc = r + dr, c + dc
                if 0 <= nr < rows and 0 <= nc < cols and not visited[nr][nc]:
                    visited[nr][nc] = True
                    heapq.heappush(max_heap, (-grid[nr][nc], nr, nc))

        return ans
```

```java
class Solution {
    public int maximumMinimumPath(int[][] grid) {
        int rows = grid.length, cols = grid[0].length;
        int[][] dirs = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
        boolean[][] visited = new boolean[rows][cols];

        PriorityQueue<int[]> maxHeap = new PriorityQueue<>(
            (a, b) -> Integer.compare(b[0], a[0])
        );
        maxHeap.offer(new int[] {grid[0][0], 0, 0});
        visited[0][0] = true;
        int ans = grid[0][0];

        while (!maxHeap.isEmpty()) {
            int[] curr = maxHeap.poll();
            int val = curr[0], r = curr[1], c = curr[2];
            ans = Math.min(ans, val);
            if (r == rows - 1 && c == cols - 1) {
                return ans;
            }

            for (int[] d : dirs) {
                int nr = r + d[0], nc = c + d[1];
                if (nr >= 0 && nr < rows && nc >= 0 && nc < cols && !visited[nr][nc]) {
                    visited[nr][nc] = true;
                    maxHeap.offer(new int[] {grid[nr][nc], nr, nc});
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
    int maximumMinimumPath(vector<vector<int>>& grid) {
        int rows = grid.size(), cols = grid[0].size();
        const int dirs[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
        vector<vector<bool>> visited(rows, vector<bool>(cols, false));

        priority_queue<tuple<int, int, int>> maxHeap;
        maxHeap.push({grid[0][0], 0, 0});
        visited[0][0] = true;
        int ans = grid[0][0];

        while (!maxHeap.empty()) {
            auto [val, r, c] = maxHeap.top();
            maxHeap.pop();
            ans = min(ans, val);
            if (r == rows - 1 && c == cols - 1) {
                return ans;
            }

            for (auto& d : dirs) {
                int nr = r + d[0], nc = c + d[1];
                if (nr >= 0 && nr < rows && nc >= 0 && nc < cols && !visited[nr][nc]) {
                    visited[nr][nc] = true;
                    maxHeap.push({grid[nr][nc], nr, nc});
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
     * @param {number[][]} grid
     * @return {number}
     */
    maximumMinimumPath(grid) {
        const rows = grid.length;
        const cols = grid[0].length;
        const dirs = [
            [1, 0],
            [-1, 0],
            [0, 1],
            [0, -1],
        ];
        const visited = Array.from({ length: rows }, () =>
            Array(cols).fill(false),
        );

        const maxHeap = new MaxPriorityQueue((entry) => entry[0]);
        maxHeap.enqueue([grid[0][0], 0, 0]);
        visited[0][0] = true;
        let ans = grid[0][0];

        while (!maxHeap.isEmpty()) {
            const [val, r, c] = maxHeap.dequeue();
            ans = Math.min(ans, val);
            if (r === rows - 1 && c === cols - 1) {
                return ans;
            }

            for (const [dr, dc] of dirs) {
                const nr = r + dr;
                const nc = c + dc;
                if (
                    nr >= 0 &&
                    nr < rows &&
                    nc >= 0 &&
                    nc < cols &&
                    !visited[nr][nc]
                ) {
                    visited[nr][nc] = true;
                    maxHeap.enqueue([grid[nr][nc], nr, nc]);
                }
            }
        }
        return ans;
    }
}
```

```csharp
public class Solution {
    public int MaximumMinimumPath(int[][] grid) {
        int rows = grid.Length, cols = grid[0].Length;
        int[][] dirs = new int[][] {
            new int[] { 1, 0 }, new int[] { -1, 0 },
            new int[] { 0, 1 }, new int[] { 0, -1 }
        };
        bool[,] visited = new bool[rows, cols];

        var maxHeap = new PriorityQueue<(int val, int r, int c), int>();
        maxHeap.Enqueue((grid[0][0], 0, 0), -grid[0][0]);
        visited[0, 0] = true;
        int ans = grid[0][0];

        while (maxHeap.Count > 0) {
            var (val, r, c) = maxHeap.Dequeue();
            ans = Math.Min(ans, val);
            if (r == rows - 1 && c == cols - 1) {
                return ans;
            }

            foreach (int[] d in dirs) {
                int nr = r + d[0], nc = c + d[1];
                if (nr >= 0 && nr < rows && nc >= 0 && nc < cols && !visited[nr, nc]) {
                    visited[nr, nc] = true;
                    maxHeap.Enqueue((grid[nr][nc], nr, nc), -grid[nr][nc]);
                }
            }
        }
        return ans;
    }
}
```

```go
type CellEntry struct {
    val, r, c int
}

type CellMaxHeap []CellEntry

func (h CellMaxHeap) Len() int           { return len(h) }
func (h CellMaxHeap) Less(i, j int) bool { return h[i].val > h[j].val }
func (h CellMaxHeap) Swap(i, j int)      { h[i], h[j] = h[j], h[i] }
func (h *CellMaxHeap) Push(x interface{}) {
    *h = append(*h, x.(CellEntry))
}
func (h *CellMaxHeap) Pop() interface{} {
    old := *h
    n := len(old)
    item := old[n-1]
    *h = old[:n-1]
    return item
}

func maximumMinimumPath(grid [][]int) int {
    rows, cols := len(grid), len(grid[0])
    dirs := [4][2]int{{1, 0}, {-1, 0}, {0, 1}, {0, -1}}
    visited := make([][]bool, rows)
    for i := range visited {
        visited[i] = make([]bool, cols)
    }

    maxHeap := &CellMaxHeap{{grid[0][0], 0, 0}}
    heap.Init(maxHeap)
    visited[0][0] = true
    ans := grid[0][0]

    for maxHeap.Len() > 0 {
        curr := heap.Pop(maxHeap).(CellEntry)
        if curr.val < ans {
            ans = curr.val
        }
        if curr.r == rows-1 && curr.c == cols-1 {
            return ans
        }

        for _, d := range dirs {
            nr, nc := curr.r+d[0], curr.c+d[1]
            if nr >= 0 && nr < rows && nc >= 0 && nc < cols && !visited[nr][nc] {
                visited[nr][nc] = true
                heap.Push(maxHeap, CellEntry{grid[nr][nc], nr, nc})
            }
        }
    }
    return ans
}
```

```kotlin
class Solution {
    fun maximumMinimumPath(grid: Array<IntArray>): Int {
        val rows = grid.size
        val cols = grid[0].size
        val dirs = arrayOf(
            intArrayOf(1, 0), intArrayOf(-1, 0),
            intArrayOf(0, 1), intArrayOf(0, -1)
        )
        val visited = Array(rows) { BooleanArray(cols) }

        val maxHeap = PriorityQueue<IntArray>(compareByDescending { it[0] })
        maxHeap.offer(intArrayOf(grid[0][0], 0, 0))
        visited[0][0] = true
        var ans = grid[0][0]

        while (maxHeap.isNotEmpty()) {
            val (valCur, r, c) = maxHeap.poll()
            ans = minOf(ans, valCur)
            if (r == rows - 1 && c == cols - 1) return ans

            for (d in dirs) {
                val nr = r + d[0]
                val nc = c + d[1]
                if (nr in 0 until rows && nc in 0 until cols && !visited[nr][nc]) {
                    visited[nr][nc] = true
                    maxHeap.offer(intArrayOf(grid[nr][nc], nr, nc))
                }
            }
        }
        return ans
    }
}
```

```swift
class Solution {
    func maximumMinimumPath(_ grid: [[Int]]) -> Int {
        let rows = grid.count
        let cols = grid[0].count
        let dirs = [(1, 0), (-1, 0), (0, 1), (0, -1)]
        var visited = Array(repeating: Array(repeating: false, count: cols), count: rows)
        var heap = [(Int, Int, Int)]()

        func push(_ item: (Int, Int, Int)) {
            heap.append(item)
            var i = heap.count - 1
            while i > 0 {
                let p = (i - 1) / 2
                if heap[p].0 >= heap[i].0 { break }
                heap.swapAt(p, i)
                i = p
            }
        }

        func pop() -> (Int, Int, Int) {
            let top = heap[0]
            let last = heap.removeLast()
            if !heap.isEmpty {
                heap[0] = last
                var i = 0
                while 2 * i + 1 < heap.count {
                    var j = 2 * i + 1
                    if j + 1 < heap.count && heap[j + 1].0 > heap[j].0 {
                        j += 1
                    }
                    if heap[i].0 >= heap[j].0 { break }
                    heap.swapAt(i, j)
                    i = j
                }
            }
            return top
        }

        push((grid[0][0], 0, 0))
        visited[0][0] = true
        var ans = grid[0][0]

        while !heap.isEmpty {
            let (valCur, r, c) = pop()
            ans = min(ans, valCur)
            if r == rows - 1 && c == cols - 1 {
                return ans
            }

            for (dr, dc) in dirs {
                let nr = r + dr
                let nc = c + dc
                if nr >= 0 && nr < rows && nc >= 0 && nc < cols && !visited[nr][nc] {
                    visited[nr][nc] = true
                    push((grid[nr][nc], nr, nc))
                }
            }
        }
        return ans
    }
}
```

```rust
use std::collections::BinaryHeap;

impl Solution {
    pub fn maximum_minimum_path(grid: Vec<Vec<i32>>) -> i32 {
        let rows = grid.len();
        let cols = grid[0].len();
        let dirs = [(1isize, 0isize), (-1, 0), (0, 1), (0, -1)];
        let mut visited = vec![vec![false; cols]; rows];

        let mut max_heap = BinaryHeap::new();
        max_heap.push((grid[0][0], 0usize, 0usize));
        visited[0][0] = true;
        let mut ans = grid[0][0];

        while let Some((val, r, c)) = max_heap.pop() {
            ans = ans.min(val);
            if r == rows - 1 && c == cols - 1 {
                return ans;
            }

            for &(dr, dc) in &dirs {
                let nr = r as isize + dr;
                let nc = c as isize + dc;
                if nr >= 0 && nr < rows as isize && nc >= 0 && nc < cols as isize {
                    let (nr, nc) = (nr as usize, nc as usize);
                    if !visited[nr][nc] {
                        visited[nr][nc] = true;
                        max_heap.push((grid[nr][nc], nr, nc));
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
     * @param {number[][]} grid
     * @return {number}
     */
    maximumMinimumPath(grid: number[][]): number {
        const rows = grid.length;
        const cols = grid[0].length;
        const dirs = [
            [1, 0],
            [-1, 0],
            [0, 1],
            [0, -1],
        ];
        const visited: boolean[][] = Array.from({ length: rows }, () =>
            Array(cols).fill(false),
        );

        const maxHeap = new MaxPriorityQueue((entry: number[]) => entry[0]);
        maxHeap.enqueue([grid[0][0], 0, 0]);
        visited[0][0] = true;
        let ans = grid[0][0];

        while (!maxHeap.isEmpty()) {
            const [val, r, c]: number[] = maxHeap.dequeue();
            ans = Math.min(ans, val);
            if (r === rows - 1 && c === cols - 1) {
                return ans;
            }

            for (const [dr, dc] of dirs) {
                const nr = r + dr;
                const nc = c + dc;
                if (
                    nr >= 0 &&
                    nr < rows &&
                    nc >= 0 &&
                    nc < cols &&
                    !visited[nr][nc]
                ) {
                    visited[nr][nc] = true;
                    maxHeap.enqueue([grid[nr][nc], nr, nc]);
                }
            }
        }
        return ans;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \cdot n \log(m \cdot n))$
- Space complexity: $O(m \cdot n)$

> Where $m$ and $n$ are the dimensions of `grid`. Each cell is pushed and popped from the max-heap at most once.

---

## 3. Union-Find (Disjoint Set Union)

### Intuition

Imagine activating cells in the grid one by one from the largest value down to the smallest, merging each newly activated cell with its already-active neighbors using a Disjoint Set Union (Union-Find) structure.

At the exact moment `(0, 0)` and `(m - 1, n - 1)` become connected in the same component, every cell in that component has value at least as large as the cell we just activated. Therefore, that cell's value is the maximum possible minimum score of any path between the start and end.

### Algorithm

1. Collect all $m \cdot n$ cells `(r, c)` and sort them in descending order of `grid[r][c]`.
2. Initialize a Union-Find structure of size `m * n` (with path compression and union by rank) and an `active` boolean matrix initialized to `false`.
3. Iterate over each cell `(r, c)` in descending order:
   - Mark `active[r][c] = true`.
   - For each 4-directional neighbor `(nr, nc)` within bounds that is already active, union `r * n + c` with `nr * n + nc`.
   - If `find(0) == find(m * n - 1)`, return `grid[r][c]`.
4. Return `0` (unreachable for valid inputs).

::tabs-start

```python
class Solution:
    def maximumMinimumPath(self, grid: List[List[int]]) -> int:
        rows, cols = len(grid), len(grid[0])
        parent = list(range(rows * cols))
        rank = [0] * (rows * cols)

        def find(x: int) -> int:
            while parent[x] != x:
                parent[x] = parent[parent[x]]
                x = parent[x]
            return x

        def union(a: int, b: int) -> None:
            ra, rb = find(a), find(b)
            if ra == rb:
                return
            if rank[ra] < rank[rb]:
                ra, rb = rb, ra
            parent[rb] = ra
            if rank[ra] == rank[rb]:
                rank[ra] += 1

        cells = [(grid[r][c], r, c) for r in range(rows) for c in range(cols)]
        cells.sort(reverse=True)

        active = [[False] * cols for _ in range(rows)]
        directions = [(1, 0), (-1, 0), (0, 1), (0, -1)]
        target = rows * cols - 1

        for val, r, c in cells:
            active[r][c] = True
            idx = r * cols + c
            for dr, dc in directions:
                nr, nc = r + dr, c + dc
                if 0 <= nr < rows and 0 <= nc < cols and active[nr][nc]:
                    union(idx, nr * cols + nc)
            if find(0) == find(target):
                return val

        return 0
```

```java
class Solution {
    public int maximumMinimumPath(int[][] grid) {
        int rows = grid.length, cols = grid[0].length;
        int total = rows * cols;
        int[] parent = new int[total];
        int[] rank = new int[total];
        for (int i = 0; i < total; i++) {
            parent[i] = i;
        }

        int[][] cells = new int[total][2];
        int pos = 0;
        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                cells[pos][0] = r;
                cells[pos][1] = c;
                pos++;
            }
        }
        Arrays.sort(cells, (a, b) -> Integer.compare(grid[b[0]][b[1]], grid[a[0]][a[1]]));

        boolean[][] active = new boolean[rows][cols];
        int[][] dirs = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

        for (int[] cell : cells) {
            int r = cell[0], c = cell[1];
            active[r][c] = true;
            int idx = r * cols + c;
            for (int[] d : dirs) {
                int nr = r + d[0], nc = c + d[1];
                if (nr >= 0 && nr < rows && nc >= 0 && nc < cols && active[nr][nc]) {
                    union(parent, rank, idx, nr * cols + nc);
                }
            }
            if (find(parent, 0) == find(parent, total - 1)) {
                return grid[r][c];
            }
        }
        return 0;
    }

    private int find(int[] parent, int x) {
        while (parent[x] != x) {
            parent[x] = parent[parent[x]];
            x = parent[x];
        }
        return x;
    }

    private void union(int[] parent, int[] rank, int a, int b) {
        int ra = find(parent, a), rb = find(parent, b);
        if (ra == rb) return;
        if (rank[ra] < rank[rb]) {
            int tmp = ra;
            ra = rb;
            rb = tmp;
        }
        parent[rb] = ra;
        if (rank[ra] == rank[rb]) rank[ra]++;
    }
}
```

```cpp
class Solution {
public:
    int maximumMinimumPath(vector<vector<int>>& grid) {
        int rows = grid.size(), cols = grid[0].size();
        int total = rows * cols;
        vector<int> parent(total), rank(total, 0);
        iota(parent.begin(), parent.end(), 0);

        auto find = [&](int x) {
            while (parent[x] != x) {
                parent[x] = parent[parent[x]];
                x = parent[x];
            }
            return x;
        };

        auto unite = [&](int a, int b) {
            int ra = find(a), rb = find(b);
            if (ra == rb) return;
            if (rank[ra] < rank[rb]) swap(ra, rb);
            parent[rb] = ra;
            if (rank[ra] == rank[rb]) rank[ra]++;
        };

        vector<pair<int, int>> cells;
        cells.reserve(total);
        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                cells.push_back({r, c});
            }
        }
        sort(cells.begin(), cells.end(), [&](const auto& a, const auto& b) {
            return grid[a.first][a.second] > grid[b.first][b.second];
        });

        vector<vector<bool>> active(rows, vector<bool>(cols, false));
        const int dirs[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

        for (auto [r, c] : cells) {
            active[r][c] = true;
            int idx = r * cols + c;
            for (auto& d : dirs) {
                int nr = r + d[0], nc = c + d[1];
                if (nr >= 0 && nr < rows && nc >= 0 && nc < cols && active[nr][nc]) {
                    unite(idx, nr * cols + nc);
                }
            }
            if (find(0) == find(total - 1)) {
                return grid[r][c];
            }
        }
        return 0;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} grid
     * @return {number}
     */
    maximumMinimumPath(grid) {
        const rows = grid.length;
        const cols = grid[0].length;
        const total = rows * cols;
        const parent = Array.from({ length: total }, (_, i) => i);
        const rank = new Int32Array(total);

        const find = (x) => {
            while (parent[x] !== x) {
                parent[x] = parent[parent[x]];
                x = parent[x];
            }
            return x;
        };

        const union = (a, b) => {
            let ra = find(a);
            let rb = find(b);
            if (ra === rb) return;
            if (rank[ra] < rank[rb]) [ra, rb] = [rb, ra];
            parent[rb] = ra;
            if (rank[ra] === rank[rb]) rank[ra]++;
        };

        const cells = [];
        for (let r = 0; r < rows; r++) {
            for (let c = 0; c < cols; c++) {
                cells.push([r, c]);
            }
        }
        cells.sort((a, b) => grid[b[0]][b[1]] - grid[a[0]][a[1]]);

        const active = Array.from({ length: rows }, () =>
            Array(cols).fill(false),
        );
        const dirs = [
            [1, 0],
            [-1, 0],
            [0, 1],
            [0, -1],
        ];

        for (const [r, c] of cells) {
            active[r][c] = true;
            const idx = r * cols + c;
            for (const [dr, dc] of dirs) {
                const nr = r + dr;
                const nc = c + dc;
                if (
                    nr >= 0 &&
                    nr < rows &&
                    nc >= 0 &&
                    nc < cols &&
                    active[nr][nc]
                ) {
                    union(idx, nr * cols + nc);
                }
            }
            if (find(0) === find(total - 1)) {
                return grid[r][c];
            }
        }
        return 0;
    }
}
```

```csharp
public class Solution {
    public int MaximumMinimumPath(int[][] grid) {
        int rows = grid.Length, cols = grid[0].Length;
        int total = rows * cols;
        int[] parent = new int[total];
        int[] rank = new int[total];
        for (int i = 0; i < total; i++) {
            parent[i] = i;
        }

        int[][] cells = new int[total][];
        int pos = 0;
        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                cells[pos++] = new int[] { r, c };
            }
        }
        Array.Sort(cells, (a, b) => grid[b[0]][b[1]].CompareTo(grid[a[0]][a[1]]));

        bool[,] active = new bool[rows, cols];
        int[][] dirs = new int[][] {
            new int[] { 1, 0 }, new int[] { -1, 0 },
            new int[] { 0, 1 }, new int[] { 0, -1 }
        };

        foreach (int[] cell in cells) {
            int r = cell[0], c = cell[1];
            active[r, c] = true;
            int idx = r * cols + c;
            foreach (int[] d in dirs) {
                int nr = r + d[0], nc = c + d[1];
                if (nr >= 0 && nr < rows && nc >= 0 && nc < cols && active[nr, nc]) {
                    Union(parent, rank, idx, nr * cols + nc);
                }
            }
            if (Find(parent, 0) == Find(parent, total - 1)) {
                return grid[r][c];
            }
        }
        return 0;
    }

    private int Find(int[] parent, int x) {
        while (parent[x] != x) {
            parent[x] = parent[parent[x]];
            x = parent[x];
        }
        return x;
    }

    private void Union(int[] parent, int[] rank, int a, int b) {
        int ra = Find(parent, a), rb = Find(parent, b);
        if (ra == rb) return;
        if (rank[ra] < rank[rb]) {
            int tmp = ra;
            ra = rb;
            rb = tmp;
        }
        parent[rb] = ra;
        if (rank[ra] == rank[rb]) rank[ra]++;
    }
}
```

```go
func maximumMinimumPath(grid [][]int) int {
    rows, cols := len(grid), len(grid[0])
    total := rows * cols
    parent := make([]int, total)
    rank := make([]int, total)
    for i := 0; i < total; i++ {
        parent[i] = i
    }

    find := func(x int) int {
        for parent[x] != x {
            parent[x] = parent[parent[x]]
            x = parent[x]
        }
        return x
    }

    union := func(a, b int) {
        ra, rb := find(a), find(b)
        if ra == rb {
            return
        }
        if rank[ra] < rank[rb] {
            ra, rb = rb, ra
        }
        parent[rb] = ra
        if rank[ra] == rank[rb] {
            rank[ra]++
        }
    }

    cells := make([][2]int, 0, total)
    for r := 0; r < rows; r++ {
        for c := 0; c < cols; c++ {
            cells = append(cells, [2]int{r, c})
        }
    }
    sort.Slice(cells, func(i, j int) bool {
        return grid[cells[i][0]][cells[i][1]] > grid[cells[j][0]][cells[j][1]]
    })

    active := make([][]bool, rows)
    for i := range active {
        active[i] = make([]bool, cols)
    }
    dirs := [4][2]int{{1, 0}, {-1, 0}, {0, 1}, {0, -1}}

    for _, cell := range cells {
        r, c := cell[0], cell[1]
        active[r][c] = true
        idx := r*cols + c
        for _, d := range dirs {
            nr, nc := r+d[0], c+d[1]
            if nr >= 0 && nr < rows && nc >= 0 && nc < cols && active[nr][nc] {
                union(idx, nr*cols+nc)
            }
        }
        if find(0) == find(total-1) {
            return grid[r][c]
        }
    }
    return 0
}
```

```kotlin
class Solution {
    fun maximumMinimumPath(grid: Array<IntArray>): Int {
        val rows = grid.size
        val cols = grid[0].size
        val total = rows * cols
        val parent = IntArray(total) { it }
        val rank = IntArray(total)

        fun find(x: Int): Int {
            var cur = x
            while (parent[cur] != cur) {
                parent[cur] = parent[parent[cur]]
                cur = parent[cur]
            }
            return cur
        }

        fun union(a: Int, b: Int) {
            var ra = find(a)
            var rb = find(b)
            if (ra == rb) return
            if (rank[ra] < rank[rb]) {
                val tmp = ra
                ra = rb
                rb = tmp
            }
            parent[rb] = ra
            if (rank[ra] == rank[rb]) rank[ra]++
        }

        val cells = ArrayList<IntArray>(total)
        for (r in 0 until rows) {
            for (c in 0 until cols) {
                cells.add(intArrayOf(r, c))
            }
        }
        cells.sortByDescending { grid[it[0]][it[1]] }

        val active = Array(rows) { BooleanArray(cols) }
        val dirs = arrayOf(
            intArrayOf(1, 0), intArrayOf(-1, 0),
            intArrayOf(0, 1), intArrayOf(0, -1)
        )

        for ((r, c) in cells) {
            active[r][c] = true
            val idx = r * cols + c
            for (d in dirs) {
                val nr = r + d[0]
                val nc = c + d[1]
                if (nr in 0 until rows && nc in 0 until cols && active[nr][nc]) {
                    union(idx, nr * cols + nc)
                }
            }
            if (find(0) == find(total - 1)) {
                return grid[r][c]
            }
        }
        return 0
    }
}
```

```swift
class Solution {
    func maximumMinimumPath(_ grid: [[Int]]) -> Int {
        let rows = grid.count
        let cols = grid[0].count
        let total = rows * cols
        var parent = Array(0..<total)
        var rank = Array(repeating: 0, count: total)

        func find(_ x: Int) -> Int {
            var cur = x
            while parent[cur] != cur {
                parent[cur] = parent[parent[cur]]
                cur = parent[cur]
            }
            return cur
        }

        func union(_ a: Int, _ b: Int) {
            var ra = find(a)
            var rb = find(b)
            if ra == rb { return }
            if rank[ra] < rank[rb] { swap(&ra, &rb) }
            parent[rb] = ra
            if rank[ra] == rank[rb] { rank[ra] += 1 }
        }

        var cells = [(Int, Int)]()
        cells.reserveCapacity(total)
        for r in 0..<rows {
            for c in 0..<cols {
                cells.append((r, c))
            }
        }
        cells.sort { grid[$0.0][$0.1] > grid[$1.0][$1.1] }

        var active = Array(repeating: Array(repeating: false, count: cols), count: rows)
        let dirs = [(1, 0), (-1, 0), (0, 1), (0, -1)]

        for (r, c) in cells {
            active[r][c] = true
            let idx = r * cols + c
            for (dr, dc) in dirs {
                let nr = r + dr
                let nc = c + dc
                if nr >= 0 && nr < rows && nc >= 0 && nc < cols && active[nr][nc] {
                    union(idx, nr * cols + nc)
                }
            }
            if find(0) == find(total - 1) {
                return grid[r][c]
            }
        }
        return 0
    }
}
```

```rust
impl Solution {
    pub fn maximum_minimum_path(grid: Vec<Vec<i32>>) -> i32 {
        let rows = grid.len();
        let cols = grid[0].len();
        let total = rows * cols;
        let mut parent: Vec<usize> = (0..total).collect();
        let mut rank = vec![0usize; total];

        fn find(parent: &mut [usize], mut x: usize) -> usize {
            while parent[x] != x {
                parent[x] = parent[parent[x]];
                x = parent[x];
            }
            x
        }

        fn union(parent: &mut [usize], rank: &mut [usize], a: usize, b: usize) {
            let mut ra = find(parent, a);
            let mut rb = find(parent, b);
            if ra == rb {
                return;
            }
            if rank[ra] < rank[rb] {
                std::mem::swap(&mut ra, &mut rb);
            }
            parent[rb] = ra;
            if rank[ra] == rank[rb] {
                rank[ra] += 1;
            }
        }

        let mut cells = Vec::with_capacity(total);
        for r in 0..rows {
            for c in 0..cols {
                cells.push((grid[r][c], r, c));
            }
        }
        cells.sort_unstable_by(|a, b| b.0.cmp(&a.0));

        let mut active = vec![vec![false; cols]; rows];
        let dirs = [(1isize, 0isize), (-1, 0), (0, 1), (0, -1)];

        for (val, r, c) in cells {
            active[r][c] = true;
            let idx = r * cols + c;
            for &(dr, dc) in &dirs {
                let nr = r as isize + dr;
                let nc = c as isize + dc;
                if nr >= 0 && nr < rows as isize && nc >= 0 && nc < cols as isize {
                    let (nr, nc) = (nr as usize, nc as usize);
                    if active[nr][nc] {
                        union(&mut parent, &mut rank, idx, nr * cols + nc);
                    }
                }
            }
            if find(&mut parent, 0) == find(&mut parent, total - 1) {
                return val;
            }
        }
        0
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} grid
     * @return {number}
     */
    maximumMinimumPath(grid: number[][]): number {
        const rows = grid.length;
        const cols = grid[0].length;
        const total = rows * cols;
        const parent: number[] = Array.from({ length: total }, (_, i) => i);
        const rank = new Int32Array(total);

        const find = (x: number): number => {
            while (parent[x] !== x) {
                parent[x] = parent[parent[x]];
                x = parent[x];
            }
            return x;
        };

        const union = (a: number, b: number): void => {
            let ra = find(a);
            let rb = find(b);
            if (ra === rb) return;
            if (rank[ra] < rank[rb]) [ra, rb] = [rb, ra];
            parent[rb] = ra;
            if (rank[ra] === rank[rb]) rank[ra]++;
        };

        const cells: [number, number][] = [];
        for (let r = 0; r < rows; r++) {
            for (let c = 0; c < cols; c++) {
                cells.push([r, c]);
            }
        }
        cells.sort((a, b) => grid[b[0]][b[1]] - grid[a[0]][a[1]]);

        const active: boolean[][] = Array.from({ length: rows }, () =>
            Array(cols).fill(false),
        );
        const dirs = [
            [1, 0],
            [-1, 0],
            [0, 1],
            [0, -1],
        ];

        for (const [r, c] of cells) {
            active[r][c] = true;
            const idx = r * cols + c;
            for (const [dr, dc] of dirs) {
                const nr = r + dr;
                const nc = c + dc;
                if (
                    nr >= 0 &&
                    nr < rows &&
                    nc >= 0 &&
                    nc < cols &&
                    active[nr][nc]
                ) {
                    union(idx, nr * cols + nc);
                }
            }
            if (find(0) === find(total - 1)) {
                return grid[r][c];
            }
        }
        return 0;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \cdot n \log(m \cdot n))$
- Space complexity: $O(m \cdot n)$

> Where $m$ and $n$ are the dimensions of `grid`. Sorting all $m \cdot n$ cells dominates the nearly linear $O(m \cdot n \cdot \alpha(m \cdot n))$ Union-Find operations.

---

## Common Pitfalls

### Allowing Only Right and Down Moves

The problem allows moving in all **4 cardinal directions** (up, down, left, right), not just right and down. A dynamic programming solution that only considers top and left neighbors will fail on grids where the optimal path snakes upward or leftward around low-value barriers.

### Infinite Loop in Binary Search When Maximizing

When binary searching for the *maximum* feasible value and setting `lo = mid` on success, using the lower midpoint `(lo + hi) / 2` causes an infinite loop whenever `hi == lo + 1` and `canReach(lo)` is true. Always use the upper midpoint `lo + (hi - lo + 1) / 2` when keeping `mid` in the left bound.

### Marking Cells Visited Only When Popping in Dijkstra

If you wait until popping a cell from the heap to mark it visited, the same cell can be enqueued multiple times from different neighbors, degrading runtime and memory. Marking `visited[nr][nc] = true` as soon as a neighbor is pushed guarantees each cell is processed at most once.
