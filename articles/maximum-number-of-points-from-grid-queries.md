## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Priority Queue (Min-Heap)** - Expanding a graph frontier in order of smallest cell value
- **Offline Query Processing** - Sorting queries so incremental graph work is shared across all queries
- **Disjoint Set Union (Union-Find)** - Dynamically merging connected components and querying component sizes
- **Binary Search** - Finding the threshold index in a sorted array of reachable cell bottlenecks

---

## 1. Sorting Queries + Min-Heap (Offline BFS)

### Intuition

Running a fresh BFS or DFS for every query would take $O(q \cdot m \cdot n)$ time and time out on large grids. Notice a key monotonicity property: if $q_1 < q_2$, then every cell reachable for query $q_1$ is also reachable for query $q_2$.

By sorting the queries in ascending order (while keeping track of their original indices), we can grow a single reachable region from `(0, 0)` across all queries. A min-heap stores boundary cells ordered by `grid[r][c]`. For each query `qVal`, we repeatedly pop and collect every boundary cell with value strictly less than `qVal` and push its unvisited neighbors into the heap. Each grid cell is pushed and popped at most once across the entire run.

### Algorithm

1. Pair each query with its original index and sort the pairs in ascending order of query value.
2. Initialize a min-heap with `(grid[0][0], 0, 0)`, mark `(0, 0)` as visited, and set `points = 0`.
3. For each `(qVal, qIdx)` in sorted order:
   - While the min-heap is non-empty and its minimum cell value is strictly less than `qVal`:
     - Pop `(val, r, c)` from the heap and increment `points`.
     - For each of its four orthogonal neighbors `(nr, nc)` within bounds and not yet visited, mark `(nr, nc)` visited and push `(grid[nr][nc], nr, nc)` onto the heap.
   - Set `answer[qIdx] = points`.
4. Return `answer`.

::tabs-start

```python
class Solution:
    def maxPoints(self, grid: List[List[int]], queries: List[int]) -> List[int]:
        rows, cols = len(grid), len(grid[0])
        sorted_queries = sorted((q, i) for i, q in enumerate(queries))
        visited = [[False] * cols for _ in range(rows)]
        visited[0][0] = True

        min_heap = [(grid[0][0], 0, 0)]
        directions = ((-1, 0), (1, 0), (0, -1), (0, 1))
        answer = [0] * len(queries)
        points = 0

        for q_val, q_idx in sorted_queries:
            while min_heap and min_heap[0][0] < q_val:
                _, r, c = heapq.heappop(min_heap)
                points += 1
                for dr, dc in directions:
                    nr, nc = r + dr, c + dc
                    if 0 <= nr < rows and 0 <= nc < cols and not visited[nr][nc]:
                        visited[nr][nc] = True
                        heapq.heappush(min_heap, (grid[nr][nc], nr, nc))
            answer[q_idx] = points

        return answer
```

```java
class Solution {
    public int[] maxPoints(int[][] grid, int[] queries) {
        int rows = grid.length, cols = grid[0].length;
        int qLen = queries.length;
        int[][] sortedQueries = new int[qLen][2];
        for (int i = 0; i < qLen; i++) {
            sortedQueries[i][0] = queries[i];
            sortedQueries[i][1] = i;
        }
        Arrays.sort(sortedQueries, (a, b) -> Integer.compare(a[0], b[0]));

        boolean[][] visited = new boolean[rows][cols];
        visited[0][0] = true;
        PriorityQueue<int[]> minHeap = new PriorityQueue<>((a, b) -> Integer.compare(a[0], b[0]));
        minHeap.offer(new int[] {grid[0][0], 0, 0});

        int[][] directions = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
        int[] answer = new int[qLen];
        int points = 0;

        for (int[] query : sortedQueries) {
            int qVal = query[0], qIdx = query[1];
            while (!minHeap.isEmpty() && minHeap.peek()[0] < qVal) {
                int[] curr = minHeap.poll();
                int r = curr[1], c = curr[2];
                points++;
                for (int[] dir : directions) {
                    int nr = r + dir[0], nc = c + dir[1];
                    if (nr >= 0 && nr < rows && nc >= 0 && nc < cols && !visited[nr][nc]) {
                        visited[nr][nc] = true;
                        minHeap.offer(new int[] {grid[nr][nc], nr, nc});
                    }
                }
            }
            answer[qIdx] = points;
        }

        return answer;
    }
}
```

```cpp
class Solution {
public:
    vector<int> maxPoints(vector<vector<int>>& grid, vector<int>& queries) {
        int rows = grid.size(), cols = grid[0].size();
        int qLen = queries.size();
        vector<pair<int, int>> sortedQueries(qLen);
        for (int i = 0; i < qLen; i++) {
            sortedQueries[i] = {queries[i], i};
        }
        sort(sortedQueries.begin(), sortedQueries.end());

        vector<vector<bool>> visited(rows, vector<bool>(cols, false));
        visited[0][0] = true;
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> minHeap;
        minHeap.push({grid[0][0], 0});

        int dirs[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
        vector<int> answer(qLen, 0);
        int points = 0;

        for (auto& [qVal, qIdx] : sortedQueries) {
            while (!minHeap.empty() && minHeap.top().first < qVal) {
                int pos = minHeap.top().second;
                minHeap.pop();
                int r = pos / cols, c = pos % cols;
                points++;
                for (auto& d : dirs) {
                    int nr = r + d[0], nc = c + d[1];
                    if (nr >= 0 && nr < rows && nc >= 0 && nc < cols && !visited[nr][nc]) {
                        visited[nr][nc] = true;
                        minHeap.push({grid[nr][nc], nr * cols + nc});
                    }
                }
            }
            answer[qIdx] = points;
        }

        return answer;
    }
};
```

```javascript
/**
 * const { MinPriorityQueue } = require('@datastructures-js/priority-queue');
 */

class Solution {
    /**
     * @param {number[][]} grid
     * @param {number[]} queries
     * @return {number[]}
     */
    maxPoints(grid, queries) {
        const rows = grid.length;
        const cols = grid[0].length;
        const sortedQueries = queries
            .map((val, idx) => [val, idx])
            .sort((a, b) => a[0] - b[0]);

        const visited = Array.from({ length: rows }, () =>
            Array(cols).fill(false),
        );
        visited[0][0] = true;

        const minHeap = new MinPriorityQueue((entry) => entry[0]);
        minHeap.push([grid[0][0], 0, 0]);

        const directions = [
            [-1, 0],
            [1, 0],
            [0, -1],
            [0, 1],
        ];
        const answer = Array(queries.length).fill(0);
        let points = 0;

        for (const [qVal, qIdx] of sortedQueries) {
            while (!minHeap.isEmpty() && minHeap.front()[0] < qVal) {
                const [, r, c] = minHeap.pop();
                points++;
                for (const [dr, dc] of directions) {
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
                        minHeap.push([grid[nr][nc], nr, nc]);
                    }
                }
            }
            answer[qIdx] = points;
        }

        return answer;
    }
}
```

```csharp
public class Solution {
    public int[] MaxPoints(int[][] grid, int[] queries) {
        int rows = grid.Length, cols = grid[0].Length;
        int qLen = queries.Length;
        var sortedQueries = new (int val, int idx)[qLen];
        for (int i = 0; i < qLen; i++) {
            sortedQueries[i] = (queries[i], i);
        }
        Array.Sort(sortedQueries, (a, b) => a.val.CompareTo(b.val));

        bool[][] visited = new bool[rows][];
        for (int r = 0; r < rows; r++) {
            visited[r] = new bool[cols];
        }
        visited[0][0] = true;

        var minHeap = new PriorityQueue<(int val, int r, int c), int>();
        minHeap.Enqueue((grid[0][0], 0, 0), grid[0][0]);

        int[][] directions = {
            new int[] { -1, 0 }, new int[] { 1, 0 },
            new int[] { 0, -1 }, new int[] { 0, 1 }
        };
        int[] answer = new int[qLen];
        int points = 0;

        foreach (var (qVal, qIdx) in sortedQueries) {
            while (minHeap.Count > 0 && minHeap.Peek().val < qVal) {
                var (_, r, c) = minHeap.Dequeue();
                points++;
                foreach (var dir in directions) {
                    int nr = r + dir[0], nc = c + dir[1];
                    if (nr >= 0 && nr < rows && nc >= 0 && nc < cols && !visited[nr][nc]) {
                        visited[nr][nc] = true;
                        minHeap.Enqueue((grid[nr][nc], nr, nc), grid[nr][nc]);
                    }
                }
            }
            answer[qIdx] = points;
        }

        return answer;
    }
}
```

```go
type gridCell struct {
    val, r, c int
}

type cellMinHeap []gridCell

func (h cellMinHeap) Len() int            { return len(h) }
func (h cellMinHeap) Less(i, j int) bool  { return h[i].val < h[j].val }
func (h cellMinHeap) Swap(i, j int)       { h[i], h[j] = h[j], h[i] }
func (h *cellMinHeap) Push(x interface{}) { *h = append(*h, x.(gridCell)) }
func (h *cellMinHeap) Pop() interface{} {
    old := *h
    n := len(old)
    x := old[n-1]
    *h = old[:n-1]
    return x
}

func maxPoints(grid [][]int, queries []int) []int {
    rows, cols := len(grid), len(grid[0])
    qLen := len(queries)
    order := make([]int, qLen)
    for i := range order {
        order[i] = i
    }
    sort.Slice(order, func(i, j int) bool {
        return queries[order[i]] < queries[order[j]]
    })

    visited := make([][]bool, rows)
    for r := range visited {
        visited[r] = make([]bool, cols)
    }
    visited[0][0] = true

    pq := &cellMinHeap{{grid[0][0], 0, 0}}
    heap.Init(pq)

    dirs := [4][2]int{{-1, 0}, {1, 0}, {0, -1}, {0, 1}}
    answer := make([]int, qLen)
    points := 0

    for _, qIdx := range order {
        qVal := queries[qIdx]
        for pq.Len() > 0 && (*pq)[0].val < qVal {
            curr := heap.Pop(pq).(gridCell)
            points++
            for _, d := range dirs {
                nr, nc := curr.r+d[0], curr.c+d[1]
                if nr >= 0 && nr < rows && nc >= 0 && nc < cols && !visited[nr][nc] {
                    visited[nr][nc] = true
                    heap.Push(pq, gridCell{grid[nr][nc], nr, nc})
                }
            }
        }
        answer[qIdx] = points
    }

    return answer
}
```

```kotlin
class Solution {
    fun maxPoints(grid: Array<IntArray>, queries: IntArray): IntArray {
        val rows = grid.size
        val cols = grid[0].size
        val order = queries.indices.sortedBy { queries[it] }

        val visited = Array(rows) { BooleanArray(cols) }
        visited[0][0] = true

        val minHeap = PriorityQueue<IntArray>(compareBy { it[0] })
        minHeap.offer(intArrayOf(grid[0][0], 0, 0))

        val dirs = arrayOf(-1 to 0, 1 to 0, 0 to -1, 0 to 1)
        val answer = IntArray(queries.size)
        var points = 0

        for (qIdx in order) {
            val qVal = queries[qIdx]
            while (minHeap.isNotEmpty() && minHeap.peek()[0] < qVal) {
                val curr = minHeap.poll()
                val r = curr[1]
                val c = curr[2]
                points++
                for ((dr, dc) in dirs) {
                    val nr = r + dr
                    val nc = c + dc
                    if (nr in 0 until rows && nc in 0 until cols && !visited[nr][nc]) {
                        visited[nr][nc] = true
                        minHeap.offer(intArrayOf(grid[nr][nc], nr, nc))
                    }
                }
            }
            answer[qIdx] = points
        }

        return answer
    }
}
```

```swift
struct GridCell: Comparable {
    let val: Int
    let r: Int
    let c: Int

    static func < (lhs: GridCell, rhs: GridCell) -> Bool {
        return lhs.val < rhs.val
    }
}

class Solution {
    func maxPoints(_ grid: [[Int]], _ queries: [Int]) -> [Int] {
        let rows = grid.count
        let cols = grid[0].count
        let order = queries.indices.sorted { queries[$0] < queries[$1] }

        var visited = Array(repeating: Array(repeating: false, count: cols), count: rows)
        visited[0][0] = true

        var minHeap = Heap<GridCell>()
        minHeap.insert(GridCell(val: grid[0][0], r: 0, c: 0))

        let dirs = [(-1, 0), (1, 0), (0, -1), (0, 1)]
        var answer = Array(repeating: 0, count: queries.count)
        var points = 0

        for qIdx in order {
            let qVal = queries[qIdx]
            while let top = minHeap.min, top.val < qVal {
                let curr = minHeap.removeMin()
                points += 1
                for (dr, dc) in dirs {
                    let nr = curr.r + dr
                    let nc = curr.c + dc
                    if nr >= 0 && nr < rows && nc >= 0 && nc < cols && !visited[nr][nc] {
                        visited[nr][nc] = true
                        minHeap.insert(GridCell(val: grid[nr][nc], r: nr, c: nc))
                    }
                }
            }
            answer[qIdx] = points
        }

        return answer
    }
}
```

```rust
impl Solution {
    pub fn max_points(grid: Vec<Vec<i32>>, queries: Vec<i32>) -> Vec<i32> {
        let rows = grid.len();
        let cols = grid[0].len();
        let mut order: Vec<usize> = (0..queries.len()).collect();
        order.sort_unstable_by_key(|&i| queries[i]);

        let mut visited = vec![vec![false; cols]; rows];
        visited[0][0] = true;

        let mut min_heap = BinaryHeap::new();
        min_heap.push(Reverse((grid[0][0], 0usize, 0usize)));

        let dirs = [(-1, 0), (1, 0), (0, -1), (0, 1)];
        let mut answer = vec![0; queries.len()];
        let mut points = 0;

        for q_idx in order {
            let q_val = queries[q_idx];
            while let Some(&Reverse((val, _, _))) = min_heap.peek() {
                if val >= q_val {
                    break;
                }
                let Reverse((_, r, c)) = min_heap.pop().unwrap();
                points += 1;
                for (dr, dc) in dirs {
                    let nr = r as i32 + dr;
                    let nc = c as i32 + dc;
                    if nr >= 0 && nr < rows as i32 && nc >= 0 && nc < cols as i32 {
                        let (nr, nc) = (nr as usize, nc as usize);
                        if !visited[nr][nc] {
                            visited[nr][nc] = true;
                            min_heap.push(Reverse((grid[nr][nc], nr, nc)));
                        }
                    }
                }
            }
            answer[q_idx] = points;
        }

        answer
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} grid
     * @param {number[]} queries
     * @return {number[]}
     */
    maxPoints(grid: number[][], queries: number[]): number[] {
        const rows = grid.length;
        const cols = grid[0].length;
        const sortedQueries: [number, number][] = queries
            .map((val, idx): [number, number] => [val, idx])
            .sort((a, b) => a[0] - b[0]);

        const visited: boolean[][] = Array.from({ length: rows }, () =>
            Array(cols).fill(false),
        );
        visited[0][0] = true;

        const minHeap = new MinPriorityQueue((entry: number[]) => entry[0]);
        minHeap.push([grid[0][0], 0, 0]);

        const directions: [number, number][] = [
            [-1, 0],
            [1, 0],
            [0, -1],
            [0, 1],
        ];
        const answer: number[] = Array(queries.length).fill(0);
        let points = 0;

        for (const [qVal, qIdx] of sortedQueries) {
            while (!minHeap.isEmpty() && minHeap.front()[0] < qVal) {
                const [, r, c]: number[] = minHeap.pop();
                points++;
                for (const [dr, dc] of directions) {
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
                        minHeap.push([grid[nr][nc], nr, nc]);
                    }
                }
            }
            answer[qIdx] = points;
        }

        return answer;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \cdot n \log(m \cdot n) + q \log q)$
- Space complexity: $O(m \cdot n + q)$

> Where $m$ is the number of rows, $n$ is the number of columns in `grid`, and $q$ is the length of `queries`.

---

## 2. Sorting + Disjoint Set Union (Union-Find)

### Intuition

Instead of growing a frontier out from `(0, 0)` with a heap, we can view the problem through dynamic connectivity. For any query value `qVal`, the passable cells are precisely those with `grid[r][c] < qVal`, and the answer is the size of the connected component containing `(0, 0)` (or `0` if `(0, 0)` is not passable).

By sorting all grid cells in ascending order of value and sorting queries in ascending order, we activate cells one by one as `qVal` increases. Whenever a cell is activated, we union it with each of its already-active four-directional neighbors using a Disjoint Set Union (Union-Find) structure that tracks component sizes.

### Algorithm

1. Flatten every cell `(r, c)` into an index `r * cols + c` and sort all `rows * cols` cell indices by `grid[r][c]`.
2. Sort all query indices in ascending order of `queries[i]`.
3. Initialize a Disjoint Set Union with `parent[i] = i`, `size[i] = 1`, and `active[i] = false` for all cells.
4. Maintain a pointer `cellIdx = 0`. For each query index `qIdx` in sorted order:
   - While `cellIdx < total` and the next cell's value is strictly less than `queries[qIdx]`:
     - Mark that cell `x` as active and union `x` with every already-active orthogonal neighbor.
     - Increment `cellIdx`.
   - If `active[0]` is true, set `answer[qIdx] = size[find(0)]`; otherwise leave it `0`.
5. Return `answer`.

::tabs-start

```python
class Solution:
    def maxPoints(self, grid: List[List[int]], queries: List[int]) -> List[int]:
        rows, cols = len(grid), len(grid[0])
        total = rows * cols
        cells = sorted(range(total), key=lambda x: grid[x // cols][x % cols])
        order = sorted(range(len(queries)), key=lambda i: queries[i])

        parent = list(range(total))
        size = [1] * total
        active = [False] * total

        def find(x: int) -> int:
            while parent[x] != x:
                parent[x] = parent[parent[x]]
                x = parent[x]
            return x

        def union(a: int, b: int) -> None:
            ra, rb = find(a), find(b)
            if ra != rb:
                if size[ra] < size[rb]:
                    ra, rb = rb, ra
                parent[rb] = ra
                size[ra] += size[rb]

        directions = ((-1, 0), (1, 0), (0, -1), (0, 1))
        answer = [0] * len(queries)
        cell_idx = 0

        for q_idx in order:
            q_val = queries[q_idx]
            while cell_idx < total and grid[cells[cell_idx] // cols][cells[cell_idx] % cols] < q_val:
                x = cells[cell_idx]
                cell_idx += 1
                active[x] = True
                r, c = divmod(x, cols)
                for dr, dc in directions:
                    nr, nc = r + dr, c + dc
                    if 0 <= nr < rows and 0 <= nc < cols and active[nr * cols + nc]:
                        union(x, nr * cols + nc)
            if active[0]:
                answer[q_idx] = size[find(0)]

        return answer
```

```java
class Solution {
    private int find(int[] parent, int x) {
        while (parent[x] != x) {
            parent[x] = parent[parent[x]];
            x = parent[x];
        }
        return x;
    }

    public int[] maxPoints(int[][] grid, int[] queries) {
        int rows = grid.length, cols = grid[0].length, total = rows * cols;
        Integer[] cells = new Integer[total];
        int[] parent = new int[total];
        int[] size = new int[total];
        boolean[] active = new boolean[total];

        for (int i = 0; i < total; i++) {
            cells[i] = i;
            parent[i] = i;
            size[i] = 1;
        }
        Arrays.sort(cells, (a, b) -> Integer.compare(grid[a / cols][a % cols], grid[b / cols][b % cols]));

        Integer[] order = new Integer[queries.length];
        for (int i = 0; i < queries.length; i++) {
            order[i] = i;
        }
        Arrays.sort(order, (a, b) -> Integer.compare(queries[a], queries[b]));

        int[][] directions = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
        int[] answer = new int[queries.length];
        int cellIdx = 0;

        for (int qIdx : order) {
            int qVal = queries[qIdx];
            while (cellIdx < total && grid[cells[cellIdx] / cols][cells[cellIdx] % cols] < qVal) {
                int x = cells[cellIdx++];
                active[x] = true;
                int r = x / cols, c = x % cols;
                for (int[] dir : directions) {
                    int nr = r + dir[0], nc = c + dir[1];
                    if (nr >= 0 && nr < rows && nc >= 0 && nc < cols && active[nr * cols + nc]) {
                        int ra = find(parent, x);
                        int rb = find(parent, nr * cols + nc);
                        if (ra != rb) {
                            if (size[ra] < size[rb]) {
                                int tmp = ra;
                                ra = rb;
                                rb = tmp;
                            }
                            parent[rb] = ra;
                            size[ra] += size[rb];
                        }
                    }
                }
            }
            if (active[0]) {
                answer[qIdx] = size[find(parent, 0)];
            }
        }

        return answer;
    }
}
```

```cpp
class Solution {
public:
    vector<int> maxPoints(vector<vector<int>>& grid, vector<int>& queries) {
        int rows = grid.size(), cols = grid[0].size(), total = rows * cols;
        vector<int> cells(total), order(queries.size());
        vector<int> parent(total), size(total, 1), answer(queries.size(), 0);
        vector<bool> active(total, false);

        iota(cells.begin(), cells.end(), 0);
        iota(order.begin(), order.end(), 0);
        iota(parent.begin(), parent.end(), 0);

        sort(cells.begin(), cells.end(), [&](int a, int b) {
            return grid[a / cols][a % cols] < grid[b / cols][b % cols];
        });
        sort(order.begin(), order.end(), [&](int a, int b) {
            return queries[a] < queries[b];
        });

        auto find = [&](int x) {
            while (parent[x] != x) {
                parent[x] = parent[parent[x]];
                x = parent[x];
            }
            return x;
        };

        int dirs[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
        int cellIdx = 0;

        for (int qIdx : order) {
            int qVal = queries[qIdx];
            while (cellIdx < total && grid[cells[cellIdx] / cols][cells[cellIdx] % cols] < qVal) {
                int x = cells[cellIdx++];
                active[x] = true;
                int r = x / cols, c = x % cols;
                for (auto& d : dirs) {
                    int nr = r + d[0], nc = c + d[1];
                    if (nr >= 0 && nr < rows && nc >= 0 && nc < cols && active[nr * cols + nc]) {
                        int ra = find(x), rb = find(nr * cols + nc);
                        if (ra != rb) {
                            if (size[ra] < size[rb]) swap(ra, rb);
                            parent[rb] = ra;
                            size[ra] += size[rb];
                        }
                    }
                }
            }
            if (active[0]) {
                answer[qIdx] = size[find(0)];
            }
        }

        return answer;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} grid
     * @param {number[]} queries
     * @return {number[]}
     */
    maxPoints(grid, queries) {
        const rows = grid.length;
        const cols = grid[0].length;
        const total = rows * cols;

        const cells = Array.from({ length: total }, (_, i) => i).sort(
            (a, b) =>
                grid[Math.floor(a / cols)][a % cols] -
                grid[Math.floor(b / cols)][b % cols],
        );
        const order = queries
            .map((_, i) => i)
            .sort((a, b) => queries[a] - queries[b]);

        const parent = Array.from({ length: total }, (_, i) => i);
        const size = Array(total).fill(1);
        const active = Array(total).fill(false);

        const find = (x) => {
            while (parent[x] !== x) {
                parent[x] = parent[parent[x]];
                x = parent[x];
            }
            return x;
        };

        const directions = [
            [-1, 0],
            [1, 0],
            [0, -1],
            [0, 1],
        ];
        const answer = Array(queries.length).fill(0);
        let cellIdx = 0;

        for (const qIdx of order) {
            const qVal = queries[qIdx];
            while (
                cellIdx < total &&
                grid[Math.floor(cells[cellIdx] / cols)][cells[cellIdx] % cols] <
                    qVal
            ) {
                const x = cells[cellIdx++];
                active[x] = true;
                const r = Math.floor(x / cols);
                const c = x % cols;
                for (const [dr, dc] of directions) {
                    const nr = r + dr;
                    const nc = c + dc;
                    if (
                        nr >= 0 &&
                        nr < rows &&
                        nc >= 0 &&
                        nc < cols &&
                        active[nr * cols + nc]
                    ) {
                        let ra = find(x);
                        let rb = find(nr * cols + nc);
                        if (ra !== rb) {
                            if (size[ra] < size[rb]) [ra, rb] = [rb, ra];
                            parent[rb] = ra;
                            size[ra] += size[rb];
                        }
                    }
                }
            }
            if (active[0]) {
                answer[qIdx] = size[find(0)];
            }
        }

        return answer;
    }
}
```

```csharp
public class Solution {
    public int[] MaxPoints(int[][] grid, int[] queries) {
        int rows = grid.Length, cols = grid[0].Length, total = rows * cols;
        int[] cells = Enumerable.Range(0, total)
            .OrderBy(i => grid[i / cols][i % cols])
            .ToArray();
        int[] order = Enumerable.Range(0, queries.Length)
            .OrderBy(i => queries[i])
            .ToArray();

        int[] parent = Enumerable.Range(0, total).ToArray();
        int[] size = Enumerable.Repeat(1, total).ToArray();
        bool[] active = new bool[total];

        int Find(int x) {
            while (parent[x] != x) {
                parent[x] = parent[parent[x]];
                x = parent[x];
            }
            return x;
        }

        int[][] directions = {
            new int[] { -1, 0 }, new int[] { 1, 0 },
            new int[] { 0, -1 }, new int[] { 0, 1 }
        };
        int[] answer = new int[queries.Length];
        int cellIdx = 0;

        foreach (int qIdx in order) {
            int qVal = queries[qIdx];
            while (cellIdx < total && grid[cells[cellIdx] / cols][cells[cellIdx] % cols] < qVal) {
                int x = cells[cellIdx++];
                active[x] = true;
                int r = x / cols, c = x % cols;
                foreach (var dir in directions) {
                    int nr = r + dir[0], nc = c + dir[1];
                    if (nr >= 0 && nr < rows && nc >= 0 && nc < cols && active[nr * cols + nc]) {
                        int ra = Find(x), rb = Find(nr * cols + nc);
                        if (ra != rb) {
                            if (size[ra] < size[rb]) {
                                int tmp = ra;
                                ra = rb;
                                rb = tmp;
                            }
                            parent[rb] = ra;
                            size[ra] += size[rb];
                        }
                    }
                }
            }
            if (active[0]) {
                answer[qIdx] = size[Find(0)];
            }
        }

        return answer;
    }
}
```

```go
func maxPoints(grid [][]int, queries []int) []int {
    rows, cols := len(grid), len(grid[0])
    total := rows * cols
    cells := make([]int, total)
    parent := make([]int, total)
    size := make([]int, total)
    active := make([]bool, total)

    for i := 0; i < total; i++ {
        cells[i] = i
        parent[i] = i
        size[i] = 1
    }
    sort.Slice(cells, func(i, j int) bool {
        a, b := cells[i], cells[j]
        return grid[a/cols][a%cols] < grid[b/cols][b%cols]
    })

    order := make([]int, len(queries))
    for i := range order {
        order[i] = i
    }
    sort.Slice(order, func(i, j int) bool {
        return queries[order[i]] < queries[order[j]]
    })

    find := func(x int) int {
        for parent[x] != x {
            parent[x] = parent[parent[x]]
            x = parent[x]
        }
        return x
    }

    dirs := [4][2]int{{-1, 0}, {1, 0}, {0, -1}, {0, 1}}
    answer := make([]int, len(queries))
    cellIdx := 0

    for _, qIdx := range order {
        qVal := queries[qIdx]
        for cellIdx < total && grid[cells[cellIdx]/cols][cells[cellIdx]%cols] < qVal {
            x := cells[cellIdx]
            cellIdx++
            active[x] = true
            r, c := x/cols, x%cols
            for _, d := range dirs {
                nr, nc := r+d[0], c+d[1]
                if nr >= 0 && nr < rows && nc >= 0 && nc < cols && active[nr*cols+nc] {
                    ra, rb := find(x), find(nr*cols+nc)
                    if ra != rb {
                        if size[ra] < size[rb] {
                            ra, rb = rb, ra
                        }
                        parent[rb] = ra
                        size[ra] += size[rb]
                    }
                }
            }
        }
        if active[0] {
            answer[qIdx] = size[find(0)]
        }
    }

    return answer
}
```

```kotlin
class Solution {
    fun maxPoints(grid: Array<IntArray>, queries: IntArray): IntArray {
        val rows = grid.size
        val cols = grid[0].size
        val total = rows * cols
        val cells = (0 until total).sortedBy { grid[it / cols][it % cols] }
        val order = queries.indices.sortedBy { queries[it] }

        val parent = IntArray(total) { it }
        val size = IntArray(total) { 1 }
        val active = BooleanArray(total)

        fun find(value: Int): Int {
            var x = value
            while (parent[x] != x) {
                parent[x] = parent[parent[x]]
                x = parent[x]
            }
            return x
        }

        val dirs = arrayOf(-1 to 0, 1 to 0, 0 to -1, 0 to 1)
        val answer = IntArray(queries.size)
        var cellIdx = 0

        for (qIdx in order) {
            val qVal = queries[qIdx]
            while (cellIdx < total && grid[cells[cellIdx] / cols][cells[cellIdx] % cols] < qVal) {
                val x = cells[cellIdx++]
                active[x] = true
                val r = x / cols
                val c = x % cols
                for ((dr, dc) in dirs) {
                    val nr = r + dr
                    val nc = c + dc
                    if (nr in 0 until rows && nc in 0 until cols && active[nr * cols + nc]) {
                        var ra = find(x)
                        var rb = find(nr * cols + nc)
                        if (ra != rb) {
                            if (size[ra] < size[rb]) {
                                val tmp = ra
                                ra = rb
                                rb = tmp
                            }
                            parent[rb] = ra
                            size[ra] += size[rb]
                        }
                    }
                }
            }
            if (active[0]) {
                answer[qIdx] = size[find(0)]
            }
        }

        return answer
    }
}
```

```swift
class Solution {
    func maxPoints(_ grid: [[Int]], _ queries: [Int]) -> [Int] {
        let rows = grid.count
        let cols = grid[0].count
        let total = rows * cols
        let cells = (0..<total).sorted { grid[$0 / cols][$0 % cols] < grid[$1 / cols][$1 % cols] }
        let order = queries.indices.sorted { queries[$0] < queries[$1] }

        var parent = Array(0..<total)
        var size = Array(repeating: 1, count: total)
        var active = Array(repeating: false, count: total)

        func find(_ value: Int) -> Int {
            var x = value
            while parent[x] != x {
                parent[x] = parent[parent[x]]
                x = parent[x]
            }
            return x
        }

        let dirs = [(-1, 0), (1, 0), (0, -1), (0, 1)]
        var answer = Array(repeating: 0, count: queries.count)
        var cellIdx = 0

        for qIdx in order {
            let qVal = queries[qIdx]
            while cellIdx < total && grid[cells[cellIdx] / cols][cells[cellIdx] % cols] < qVal {
                let x = cells[cellIdx]
                cellIdx += 1
                active[x] = true
                let r = x / cols
                let c = x % cols
                for (dr, dc) in dirs {
                    let nr = r + dr
                    let nc = c + dc
                    if nr >= 0 && nr < rows && nc >= 0 && nc < cols && active[nr * cols + nc] {
                        var ra = find(x)
                        var rb = find(nr * cols + nc)
                        if ra != rb {
                            if size[ra] < size[rb] { swap(&ra, &rb) }
                            parent[rb] = ra
                            size[ra] += size[rb]
                        }
                    }
                }
            }
            if active[0] {
                answer[qIdx] = size[find(0)]
            }
        }

        return answer
    }
}
```

```rust
impl Solution {
    pub fn max_points(grid: Vec<Vec<i32>>, queries: Vec<i32>) -> Vec<i32> {
        let rows = grid.len();
        let cols = grid[0].len();
        let total = rows * cols;
        let mut cells: Vec<usize> = (0..total).collect();
        cells.sort_unstable_by_key(|&i| grid[i / cols][i % cols]);

        let mut order: Vec<usize> = (0..queries.len()).collect();
        order.sort_unstable_by_key(|&i| queries[i]);

        let mut parent: Vec<usize> = (0..total).collect();
        let mut size = vec![1i32; total];
        let mut active = vec![false; total];

        fn find(parent: &mut Vec<usize>, mut x: usize) -> usize {
            while parent[x] != x {
                parent[x] = parent[parent[x]];
                x = parent[x];
            }
            x
        }

        let dirs = [(-1, 0), (1, 0), (0, -1), (0, 1)];
        let mut answer = vec![0; queries.len()];
        let mut cell_idx = 0;

        for q_idx in order {
            let q_val = queries[q_idx];
            while cell_idx < total && grid[cells[cell_idx] / cols][cells[cell_idx] % cols] < q_val {
                let x = cells[cell_idx];
                cell_idx += 1;
                active[x] = true;
                let r = x / cols;
                let c = x % cols;
                for (dr, dc) in dirs {
                    let nr = r as i32 + dr;
                    let nc = c as i32 + dc;
                    if nr >= 0 && nr < rows as i32 && nc >= 0 && nc < cols as i32 {
                        let next = nr as usize * cols + nc as usize;
                        if active[next] {
                            let mut ra = find(&mut parent, x);
                            let mut rb = find(&mut parent, next);
                            if ra != rb {
                                if size[ra] < size[rb] {
                                    std::mem::swap(&mut ra, &mut rb);
                                }
                                parent[rb] = ra;
                                size[ra] += size[rb];
                            }
                        }
                    }
                }
            }
            if active[0] {
                let root = find(&mut parent, 0);
                answer[q_idx] = size[root];
            }
        }

        answer
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} grid
     * @param {number[]} queries
     * @return {number[]}
     */
    maxPoints(grid: number[][], queries: number[]): number[] {
        const rows = grid.length;
        const cols = grid[0].length;
        const total = rows * cols;

        const cells: number[] = Array.from({ length: total }, (_, i) => i).sort(
            (a, b) =>
                grid[Math.floor(a / cols)][a % cols] -
                grid[Math.floor(b / cols)][b % cols],
        );
        const order: number[] = queries
            .map((_, i) => i)
            .sort((a, b) => queries[a] - queries[b]);

        const parent: number[] = Array.from({ length: total }, (_, i) => i);
        const size: number[] = Array(total).fill(1);
        const active: boolean[] = Array(total).fill(false);

        const find = (x: number): number => {
            while (parent[x] !== x) {
                parent[x] = parent[parent[x]];
                x = parent[x];
            }
            return x;
        };

        const directions: [number, number][] = [
            [-1, 0],
            [1, 0],
            [0, -1],
            [0, 1],
        ];
        const answer: number[] = Array(queries.length).fill(0);
        let cellIdx = 0;

        for (const qIdx of order) {
            const qVal = queries[qIdx];
            while (
                cellIdx < total &&
                grid[Math.floor(cells[cellIdx] / cols)][cells[cellIdx] % cols] <
                    qVal
            ) {
                const x = cells[cellIdx++];
                active[x] = true;
                const r = Math.floor(x / cols);
                const c = x % cols;
                for (const [dr, dc] of directions) {
                    const nr = r + dr;
                    const nc = c + dc;
                    if (
                        nr >= 0 &&
                        nr < rows &&
                        nc >= 0 &&
                        nc < cols &&
                        active[nr * cols + nc]
                    ) {
                        let ra = find(x);
                        let rb = find(nr * cols + nc);
                        if (ra !== rb) {
                            if (size[ra] < size[rb]) [ra, rb] = [rb, ra];
                            parent[rb] = ra;
                            size[ra] += size[rb];
                        }
                    }
                }
            }
            if (active[0]) {
                answer[qIdx] = size[find(0)];
            }
        }

        return answer;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \cdot n \log(m \cdot n) + q \log q)$
- Space complexity: $O(m \cdot n + q)$

> Where $m$ is the number of rows, $n$ is the number of columns in `grid`, and $q$ is the length of `queries`. Union-Find operations take amortized $O(\alpha(m \cdot n))$ time each, which is dominated by sorting the cells.

---

## 3. Min-Heap + Binary Search (Online Queries)

### Intuition

What if queries cannot be sorted upfront (for instance, in an online setting)? We can run a single Dijkstra-like min-heap expansion from `(0, 0)` across all $m \cdot n$ cells to precompute a sorted array `thresholds` of length $m \cdot n$. As we pop cells in order of smallest cell value, we track `maxVal`, the highest cell value encountered so far. The $k$-th cell popped (0-indexed) requires a query strictly greater than `maxVal` to be reached, so `thresholds[k] = maxVal`.

Because `maxVal` never decreases, `thresholds` is automatically sorted in non-decreasing order. For any query `q`, the number of reachable cells is simply the number of elements in `thresholds` strictly smaller than `q`, which we find via binary search in $O(\log(m \cdot n))$ time.

### Algorithm

1. Initialize a min-heap with `(grid[0][0], 0, 0)`, mark `(0, 0)` visited, and allocate `thresholds` of length $m \cdot n$.
2. Maintain `maxVal = 0` and `count = 0`. While the heap is non-empty:
   - Pop `(val, r, c)`, set `maxVal = max(maxVal, val)`, and record `thresholds[count++] = maxVal`.
   - Push each unvisited orthogonal neighbor `(nr, nc)` onto the heap and mark it visited.
3. For each query `q` in `queries`, binary search `thresholds` for the first index `l` where `thresholds[l] >= q`. That index `l` equals the count of cells with threshold `< q`.
4. Return the list of answers.

::tabs-start

```python
class Solution:
    def maxPoints(self, grid: List[List[int]], queries: List[int]) -> List[int]:
        rows, cols = len(grid), len(grid[0])
        total = rows * cols
        visited = [[False] * cols for _ in range(rows)]
        visited[0][0] = True

        min_heap = [(grid[0][0], 0, 0)]
        directions = ((-1, 0), (1, 0), (0, -1), (0, 1))
        thresholds = [0] * total
        max_val = 0
        count = 0

        while min_heap:
            val, r, c = heapq.heappop(min_heap)
            if val > max_val:
                max_val = val
            thresholds[count] = max_val
            count += 1
            for dr, dc in directions:
                nr, nc = r + dr, c + dc
                if 0 <= nr < rows and 0 <= nc < cols and not visited[nr][nc]:
                    visited[nr][nc] = True
                    heapq.heappush(min_heap, (grid[nr][nc], nr, nc))

        answer = []
        for q in queries:
            left, right = 0, total
            while left < right:
                mid = (left + right) // 2
                if thresholds[mid] < q:
                    left = mid + 1
                else:
                    right = mid
            answer.append(left)

        return answer
```

```java
class Solution {
    public int[] maxPoints(int[][] grid, int[] queries) {
        int rows = grid.length, cols = grid[0].length, total = rows * cols;
        boolean[][] visited = new boolean[rows][cols];
        visited[0][0] = true;

        PriorityQueue<int[]> minHeap = new PriorityQueue<>((a, b) -> Integer.compare(a[0], b[0]));
        minHeap.offer(new int[] {grid[0][0], 0, 0});

        int[][] directions = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
        int[] thresholds = new int[total];
        int maxVal = 0, count = 0;

        while (!minHeap.isEmpty()) {
            int[] curr = minHeap.poll();
            int val = curr[0], r = curr[1], c = curr[2];
            maxVal = Math.max(maxVal, val);
            thresholds[count++] = maxVal;
            for (int[] dir : directions) {
                int nr = r + dir[0], nc = c + dir[1];
                if (nr >= 0 && nr < rows && nc >= 0 && nc < cols && !visited[nr][nc]) {
                    visited[nr][nc] = true;
                    minHeap.offer(new int[] {grid[nr][nc], nr, nc});
                }
            }
        }

        int[] answer = new int[queries.length];
        for (int i = 0; i < queries.length; i++) {
            int q = queries[i];
            int left = 0, right = total;
            while (left < right) {
                int mid = left + (right - left) / 2;
                if (thresholds[mid] < q) {
                    left = mid + 1;
                } else {
                    right = mid;
                }
            }
            answer[i] = left;
        }

        return answer;
    }
}
```

```cpp
class Solution {
public:
    vector<int> maxPoints(vector<vector<int>>& grid, vector<int>& queries) {
        int rows = grid.size(), cols = grid[0].size(), total = rows * cols;
        vector<vector<bool>> visited(rows, vector<bool>(cols, false));
        visited[0][0] = true;

        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> minHeap;
        minHeap.push({grid[0][0], 0});

        int dirs[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
        vector<int> thresholds(total);
        int maxVal = 0, count = 0;

        while (!minHeap.empty()) {
            auto [val, pos] = minHeap.top();
            minHeap.pop();
            maxVal = max(maxVal, val);
            thresholds[count++] = maxVal;
            int r = pos / cols, c = pos % cols;
            for (auto& d : dirs) {
                int nr = r + d[0], nc = c + d[1];
                if (nr >= 0 && nr < rows && nc >= 0 && nc < cols && !visited[nr][nc]) {
                    visited[nr][nc] = true;
                    minHeap.push({grid[nr][nc], nr * cols + nc});
                }
            }
        }

        vector<int> answer;
        answer.reserve(queries.size());
        for (int q : queries) {
            int idx = lower_bound(thresholds.begin(), thresholds.end(), q) - thresholds.begin();
            answer.push_back(idx);
        }

        return answer;
    }
};
```

```javascript
/**
 * const { MinPriorityQueue } = require('@datastructures-js/priority-queue');
 */

class Solution {
    /**
     * @param {number[][]} grid
     * @param {number[]} queries
     * @return {number[]}
     */
    maxPoints(grid, queries) {
        const rows = grid.length;
        const cols = grid[0].length;
        const total = rows * cols;
        const visited = Array.from({ length: rows }, () =>
            Array(cols).fill(false),
        );
        visited[0][0] = true;

        const minHeap = new MinPriorityQueue((entry) => entry[0]);
        minHeap.push([grid[0][0], 0, 0]);

        const directions = [
            [-1, 0],
            [1, 0],
            [0, -1],
            [0, 1],
        ];
        const thresholds = Array(total).fill(0);
        let maxVal = 0;
        let count = 0;

        while (!minHeap.isEmpty()) {
            const [val, r, c] = minHeap.pop();
            if (val > maxVal) maxVal = val;
            thresholds[count++] = maxVal;
            for (const [dr, dc] of directions) {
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
                    minHeap.push([grid[nr][nc], nr, nc]);
                }
            }
        }

        return queries.map((q) => {
            let left = 0;
            let right = total;
            while (left < right) {
                const mid = (left + right) >> 1;
                if (thresholds[mid] < q) {
                    left = mid + 1;
                } else {
                    right = mid;
                }
            }
            return left;
        });
    }
}
```

```csharp
public class Solution {
    public int[] MaxPoints(int[][] grid, int[] queries) {
        int rows = grid.Length, cols = grid[0].Length, total = rows * cols;
        bool[][] visited = new bool[rows][];
        for (int r = 0; r < rows; r++) {
            visited[r] = new bool[cols];
        }
        visited[0][0] = true;

        var minHeap = new PriorityQueue<(int val, int r, int c), int>();
        minHeap.Enqueue((grid[0][0], 0, 0), grid[0][0]);

        int[][] directions = {
            new int[] { -1, 0 }, new int[] { 1, 0 },
            new int[] { 0, -1 }, new int[] { 0, 1 }
        };
        int[] thresholds = new int[total];
        int maxVal = 0, count = 0;

        while (minHeap.Count > 0) {
            var (val, r, c) = minHeap.Dequeue();
            if (val > maxVal) maxVal = val;
            thresholds[count++] = maxVal;
            foreach (var dir in directions) {
                int nr = r + dir[0], nc = c + dir[1];
                if (nr >= 0 && nr < rows && nc >= 0 && nc < cols && !visited[nr][nc]) {
                    visited[nr][nc] = true;
                    minHeap.Enqueue((grid[nr][nc], nr, nc), grid[nr][nc]);
                }
            }
        }

        int[] answer = new int[queries.Length];
        for (int i = 0; i < queries.Length; i++) {
            int q = queries[i];
            int left = 0, right = total;
            while (left < right) {
                int mid = left + (right - left) / 2;
                if (thresholds[mid] < q) {
                    left = mid + 1;
                } else {
                    right = mid;
                }
            }
            answer[i] = left;
        }

        return answer;
    }
}
```

```go
type gridCell struct {
    val, r, c int
}

type cellMinHeap []gridCell

func (h cellMinHeap) Len() int            { return len(h) }
func (h cellMinHeap) Less(i, j int) bool  { return h[i].val < h[j].val }
func (h cellMinHeap) Swap(i, j int)       { h[i], h[j] = h[j], h[i] }
func (h *cellMinHeap) Push(x interface{}) { *h = append(*h, x.(gridCell)) }
func (h *cellMinHeap) Pop() interface{} {
    old := *h
    n := len(old)
    x := old[n-1]
    *h = old[:n-1]
    return x
}

func maxPoints(grid [][]int, queries []int) []int {
    rows, cols := len(grid), len(grid[0])
    total := rows * cols
    visited := make([][]bool, rows)
    for r := range visited {
        visited[r] = make([]bool, cols)
    }
    visited[0][0] = true

    pq := &cellMinHeap{{grid[0][0], 0, 0}}
    heap.Init(pq)

    dirs := [4][2]int{{-1, 0}, {1, 0}, {0, -1}, {0, 1}}
    thresholds := make([]int, total)
    maxVal, count := 0, 0

    for pq.Len() > 0 {
        curr := heap.Pop(pq).(gridCell)
        if curr.val > maxVal {
            maxVal = curr.val
        }
        thresholds[count] = maxVal
        count++
        for _, d := range dirs {
            nr, nc := curr.r+d[0], curr.c+d[1]
            if nr >= 0 && nr < rows && nc >= 0 && nc < cols && !visited[nr][nc] {
                visited[nr][nc] = true
                heap.Push(pq, gridCell{grid[nr][nc], nr, nc})
            }
        }
    }

    answer := make([]int, len(queries))
    for i, q := range queries {
        answer[i] = sort.SearchInts(thresholds, q)
    }
    return answer
}
```

```kotlin
class Solution {
    fun maxPoints(grid: Array<IntArray>, queries: IntArray): IntArray {
        val rows = grid.size
        val cols = grid[0].size
        val total = rows * cols
        val visited = Array(rows) { BooleanArray(cols) }
        visited[0][0] = true

        val minHeap = PriorityQueue<IntArray>(compareBy { it[0] })
        minHeap.offer(intArrayOf(grid[0][0], 0, 0))

        val dirs = arrayOf(-1 to 0, 1 to 0, 0 to -1, 0 to 1)
        val thresholds = IntArray(total)
        var maxVal = 0
        var count = 0

        while (minHeap.isNotEmpty()) {
            val curr = minHeap.poll()
            val valCell = curr[0]
            val r = curr[1]
            val c = curr[2]
            if (valCell > maxVal) maxVal = valCell
            thresholds[count++] = maxVal
            for ((dr, dc) in dirs) {
                val nr = r + dr
                val nc = c + dc
                if (nr in 0 until rows && nc in 0 until cols && !visited[nr][nc]) {
                    visited[nr][nc] = true
                    minHeap.offer(intArrayOf(grid[nr][nc], nr, nc))
                }
            }
        }

        return IntArray(queries.size) { i ->
            val q = queries[i]
            var left = 0
            var right = total
            while (left < right) {
                val mid = left + (right - left) / 2
                if (thresholds[mid] < q) {
                    left = mid + 1
                } else {
                    right = mid
                }
            }
            left
        }
    }
}
```

```swift
struct GridCell: Comparable {
    let val: Int
    let r: Int
    let c: Int

    static func < (lhs: GridCell, rhs: GridCell) -> Bool {
        return lhs.val < rhs.val
    }
}

class Solution {
    func maxPoints(_ grid: [[Int]], _ queries: [Int]) -> [Int] {
        let rows = grid.count
        let cols = grid[0].count
        let total = rows * cols
        var visited = Array(repeating: Array(repeating: false, count: cols), count: rows)
        visited[0][0] = true

        var minHeap = Heap<GridCell>()
        minHeap.insert(GridCell(val: grid[0][0], r: 0, c: 0))

        let dirs = [(-1, 0), (1, 0), (0, -1), (0, 1)]
        var thresholds = Array(repeating: 0, count: total)
        var maxVal = 0
        var count = 0

        while !minHeap.isEmpty {
            let curr = minHeap.removeMin()
            if curr.val > maxVal { maxVal = curr.val }
            thresholds[count] = maxVal
            count += 1
            for (dr, dc) in dirs {
                let nr = curr.r + dr
                let nc = curr.c + dc
                if nr >= 0 && nr < rows && nc >= 0 && nc < cols && !visited[nr][nc] {
                    visited[nr][nc] = true
                    minHeap.insert(GridCell(val: grid[nr][nc], r: nr, c: nc))
                }
            }
        }

        return queries.map { q in
            var left = 0
            var right = total
            while left < right {
                let mid = left + (right - left) / 2
                if thresholds[mid] < q {
                    left = mid + 1
                } else {
                    right = mid
                }
            }
            return left
        }
    }
}
```

```rust
impl Solution {
    pub fn max_points(grid: Vec<Vec<i32>>, queries: Vec<i32>) -> Vec<i32> {
        let rows = grid.len();
        let cols = grid[0].len();
        let total = rows * cols;
        let mut visited = vec![vec![false; cols]; rows];
        visited[0][0] = true;

        let mut min_heap = BinaryHeap::new();
        min_heap.push(Reverse((grid[0][0], 0usize, 0usize)));

        let dirs = [(-1, 0), (1, 0), (0, -1), (0, 1)];
        let mut thresholds = Vec::with_capacity(total);
        let mut max_val = 0;

        while let Some(Reverse((val, r, c))) = min_heap.pop() {
            if val > max_val {
                max_val = val;
            }
            thresholds.push(max_val);
            for (dr, dc) in dirs {
                let nr = r as i32 + dr;
                let nc = c as i32 + dc;
                if nr >= 0 && nr < rows as i32 && nc >= 0 && nc < cols as i32 {
                    let (nr, nc) = (nr as usize, nc as usize);
                    if !visited[nr][nc] {
                        visited[nr][nc] = true;
                        min_heap.push(Reverse((grid[nr][nc], nr, nc)));
                    }
                }
            }
        }

        queries
            .iter()
            .map(|&q| thresholds.partition_point(|&t| t < q) as i32)
            .collect()
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} grid
     * @param {number[]} queries
     * @return {number[]}
     */
    maxPoints(grid: number[][], queries: number[]): number[] {
        const rows = grid.length;
        const cols = grid[0].length;
        const total = rows * cols;
        const visited: boolean[][] = Array.from({ length: rows }, () =>
            Array(cols).fill(false),
        );
        visited[0][0] = true;

        const minHeap = new MinPriorityQueue((entry: number[]) => entry[0]);
        minHeap.push([grid[0][0], 0, 0]);

        const directions: [number, number][] = [
            [-1, 0],
            [1, 0],
            [0, -1],
            [0, 1],
        ];
        const thresholds: number[] = Array(total).fill(0);
        let maxVal = 0;
        let count = 0;

        while (!minHeap.isEmpty()) {
            const [val, r, c]: number[] = minHeap.pop();
            if (val > maxVal) maxVal = val;
            thresholds[count++] = maxVal;
            for (const [dr, dc] of directions) {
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
                    minHeap.push([grid[nr][nc], nr, nc]);
                }
            }
        }

        return queries.map((q) => {
            let left = 0;
            let right = total;
            while (left < right) {
                const mid = (left + right) >> 1;
                if (thresholds[mid] < q) {
                    left = mid + 1;
                } else {
                    right = mid;
                }
            }
            return left;
        });
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \cdot n \log(m \cdot n) + q \log(m \cdot n))$
- Space complexity: $O(m \cdot n)$ extra space, $O(q)$ for the output array

> Where $m$ is the number of rows, $n$ is the number of columns in `grid`, and $q$ is the length of `queries`.

---

## Common Pitfalls

### Allowing Equal Cell Values (`<=` Instead of `<`)

A query only allows entering cells whose value is **strictly less** than `queries[i]`. If `grid[0][0] >= queries[i]`, you cannot even step onto the starting cell and must earn `0` points. In the Union-Find approach, always check `active[0]` before reading `size[find(0)]`, because `size[0]` starts at `1` even when `(0, 0)` is blocked.

### Overwriting Answers When Queries Are Sorted or Duplicated

Sorting `queries` directly loses the original output order, and mapping query values to answers with a hash map works only if you remember to rebuild the array in original order. Pairing each query with its index (or sorting an index array) guarantees duplicate queries and original ordering are preserved cleanly.

### Running an Independent BFS Per Query

With up to $10^5$ cells and $10^4$ queries, restarting BFS from `(0, 0)` for each query does up to $10^9$ operations and hits Time Limit Exceeded. Sharing exploration across sorted queries or precomputing cell thresholds reduces the work to a single pass over the grid.
