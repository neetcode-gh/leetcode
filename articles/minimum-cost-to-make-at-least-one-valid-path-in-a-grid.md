## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Directed Weighted Grid Graphs** - Modeling movement choices on a matrix as directed edges with costs `0` and `1`
- **Dijkstra's Algorithm** - Finding shortest paths on graphs with non-negative edge weights using a min-heap
- **0-1 BFS (Deque)** - Achieving linear-time shortest paths when every edge weight is either `0` or `1`

---

## 1. Dijkstra's Algorithm (Min-Heap)

### Intuition

From any cell `(r, c)`, we can move to all 4 adjacent cells inside the grid: following the arrow already written in `grid[r][c]` costs `0`, while moving in any of the other 3 directions requires changing that cell's arrow and costs `1`. Because all edge weights are non-negative, an optimal minimum-cost path never needs to visit the same cell twice (removing any cycle cannot increase the cost), so the "change each cell at most once" rule is automatically satisfied by any shortest path.

This turns the problem directly into single-source shortest path from `(0, 0)` to `(m - 1, n - 1)`. Running Dijkstra's algorithm with a min-heap expands cells in non-decreasing order of total modifications, so the first time we pop `(m - 1, n - 1)` gives the minimum possible cost.

### Algorithm

1. Let `m = grid.length`, `n = grid[0].length`, and `size = m * n`.
2. Order the 4 direction vectors to match `grid[r][c] - 1`: index `0` is right `(0, 1)`, `1` is left `(0, -1)`, `2` is down `(1, 0)`, and `3` is up `(-1, 0)`.
3. Initialize a 1D `dist` array of length `size` filled with `size`, with `dist[0] = 0`, and push `(0, 0)` into a min-heap.
4. While the min-heap is non-empty:
   - Pop `(cost, idx)` with the smallest `cost`.
   - If `cost > dist[idx]`, skip this outdated entry.
   - If `idx == size - 1`, return `cost`.
   - Decode `r = idx / n`, `c = idx % n`. For each direction `d` from `0` to `3`:
     - Compute neighbor `(nr, nc)`. If in bounds, let `w = 0` if `grid[r][c] == d + 1` else `1`, and `ncost = cost + w`.
     - If `ncost < dist[nr * n + nc]`, update `dist[nr * n + nc] = ncost` and push `(ncost, nr * n + nc)`.
5. Return `dist[size - 1]`.

::tabs-start

```python
import heapq


class Solution:
    def minCost(self, grid: List[List[int]]) -> int:
        m, n = len(grid), len(grid[0])
        size = m * n
        dist = [size] * size
        dist[0] = 0
        min_heap = [(0, 0)]
        dirs = ((0, 1), (0, -1), (1, 0), (-1, 0))

        while min_heap:
            cost, idx = heapq.heappop(min_heap)
            if cost > dist[idx]:
                continue
            if idx == size - 1:
                return cost
            r, c = divmod(idx, n)
            arrow = grid[r][c]
            for d, (dr, dc) in enumerate(dirs):
                nr, nc = r + dr, c + dc
                if 0 <= nr < m and 0 <= nc < n:
                    nidx = nr * n + nc
                    ncost = cost + (0 if arrow == d + 1 else 1)
                    if ncost < dist[nidx]:
                        dist[nidx] = ncost
                        heapq.heappush(min_heap, (ncost, nidx))

        return dist[size - 1]
```

```java
class Solution {
    public int minCost(int[][] grid) {
        int m = grid.length, n = grid[0].length, size = m * n;
        int[] dist = new int[size];
        Arrays.fill(dist, size);
        dist[0] = 0;

        PriorityQueue<int[]> minHeap = new PriorityQueue<>((a, b) -> Integer.compare(a[0], b[0]));
        minHeap.offer(new int[] { 0, 0 });
        int[] dr = { 0, 0, 1, -1 };
        int[] dc = { 1, -1, 0, 0 };

        while (!minHeap.isEmpty()) {
            int[] curr = minHeap.poll();
            int cost = curr[0], idx = curr[1];
            if (cost > dist[idx]) continue;
            if (idx == size - 1) return cost;

            int r = idx / n, c = idx % n;
            int arrow = grid[r][c];
            for (int d = 0; d < 4; d++) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr >= 0 && nr < m && nc >= 0 && nc < n) {
                    int nidx = nr * n + nc;
                    int ncost = cost + (arrow == d + 1 ? 0 : 1);
                    if (ncost < dist[nidx]) {
                        dist[nidx] = ncost;
                        minHeap.offer(new int[] { ncost, nidx });
                    }
                }
            }
        }

        return dist[size - 1];
    }
}
```

```cpp
class Solution {
public:
    int minCost(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size(), size = m * n;
        vector<int> dist(size, size);
        dist[0] = 0;

        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> minHeap;
        minHeap.push({0, 0});
        int dr[4] = {0, 0, 1, -1};
        int dc[4] = {1, -1, 0, 0};

        while (!minHeap.empty()) {
            auto [cost, idx] = minHeap.top();
            minHeap.pop();
            if (cost > dist[idx]) continue;
            if (idx == size - 1) return cost;

            int r = idx / n, c = idx % n;
            int arrow = grid[r][c];
            for (int d = 0; d < 4; d++) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr >= 0 && nr < m && nc >= 0 && nc < n) {
                    int nidx = nr * n + nc;
                    int ncost = cost + (arrow == d + 1 ? 0 : 1);
                    if (ncost < dist[nidx]) {
                        dist[nidx] = ncost;
                        minHeap.push({ncost, nidx});
                    }
                }
            }
        }

        return dist[size - 1];
    }
};
```

```javascript
class MinHeap {
    constructor() {
        this.heap = [];
    }

    push(item) {
        this.heap.push(item);
        let i = this.heap.length - 1;
        while (i > 0) {
            const p = (i - 1) >> 1;
            if (this.heap[p][0] <= this.heap[i][0]) break;
            [this.heap[p], this.heap[i]] = [this.heap[i], this.heap[p]];
            i = p;
        }
    }

    pop() {
        const top = this.heap[0];
        const last = this.heap.pop();
        if (this.heap.length > 0) {
            this.heap[0] = last;
            let i = 0;
            const len = this.heap.length;
            while (true) {
                let smallest = i;
                const l = 2 * i + 1;
                const r = 2 * i + 2;
                if (l < len && this.heap[l][0] < this.heap[smallest][0]) smallest = l;
                if (r < len && this.heap[r][0] < this.heap[smallest][0]) smallest = r;
                if (smallest === i) break;
                [this.heap[i], this.heap[smallest]] = [this.heap[smallest], this.heap[i]];
                i = smallest;
            }
        }
        return top;
    }

    get size() {
        return this.heap.length;
    }
}

class Solution {
    /**
     * @param {number[][]} grid
     * @return {number}
     */
    minCost(grid) {
        const m = grid.length;
        const n = grid[0].length;
        const size = m * n;
        const dist = new Int32Array(size).fill(size);
        dist[0] = 0;

        const minHeap = new MinHeap();
        minHeap.push([0, 0]);
        const dr = [0, 0, 1, -1];
        const dc = [1, -1, 0, 0];

        while (minHeap.size > 0) {
            const [cost, idx] = minHeap.pop();
            if (cost > dist[idx]) continue;
            if (idx === size - 1) return cost;

            const r = Math.floor(idx / n);
            const c = idx % n;
            const arrow = grid[r][c];
            for (let d = 0; d < 4; d++) {
                const nr = r + dr[d];
                const nc = c + dc[d];
                if (nr >= 0 && nr < m && nc >= 0 && nc < n) {
                    const nidx = nr * n + nc;
                    const ncost = cost + (arrow === d + 1 ? 0 : 1);
                    if (ncost < dist[nidx]) {
                        dist[nidx] = ncost;
                        minHeap.push([ncost, nidx]);
                    }
                }
            }
        }

        return dist[size - 1];
    }
}
```

```csharp
public class Solution {
    public int MinCost(int[][] grid) {
        int m = grid.Length, n = grid[0].Length, size = m * n;
        int[] dist = new int[size];
        Array.Fill(dist, size);
        dist[0] = 0;

        var minHeap = new PriorityQueue<int, int>();
        minHeap.Enqueue(0, 0);
        int[] dr = { 0, 0, 1, -1 };
        int[] dc = { 1, -1, 0, 0 };

        while (minHeap.TryDequeue(out int idx, out int cost)) {
            if (cost > dist[idx]) continue;
            if (idx == size - 1) return cost;

            int r = idx / n, c = idx % n;
            int arrow = grid[r][c];
            for (int d = 0; d < 4; d++) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr >= 0 && nr < m && nc >= 0 && nc < n) {
                    int nidx = nr * n + nc;
                    int ncost = cost + (arrow == d + 1 ? 0 : 1);
                    if (ncost < dist[nidx]) {
                        dist[nidx] = ncost;
                        minHeap.Enqueue(nidx, ncost);
                    }
                }
            }
        }

        return dist[size - 1];
    }
}
```

```go
type gridHeap [][2]int

func (h *gridHeap) push(item [2]int) {
    *h = append(*h, item)
    i := len(*h) - 1
    for i > 0 {
        p := (i - 1) / 2
        if (*h)[p][0] <= (*h)[i][0] {
            break
        }
        (*h)[p], (*h)[i] = (*h)[i], (*h)[p]
        i = p
    }
}

func (h *gridHeap) pop() [2]int {
    top := (*h)[0]
    last := (*h)[len(*h)-1]
    *h = (*h)[:len(*h)-1]
    if len(*h) > 0 {
        (*h)[0] = last
        i, n := 0, len(*h)
        for {
            smallest := i
            l, r := 2*i+1, 2*i+2
            if l < n && (*h)[l][0] < (*h)[smallest][0] {
                smallest = l
            }
            if r < n && (*h)[r][0] < (*h)[smallest][0] {
                smallest = r
            }
            if smallest == i {
                break
            }
            (*h)[i], (*h)[smallest] = (*h)[smallest], (*h)[i]
            i = smallest
        }
    }
    return top
}

func minCost(grid [][]int) int {
    m, n := len(grid), len(grid[0])
    size := m * n
    dist := make([]int, size)
    for i := range dist {
        dist[i] = size
    }
    dist[0] = 0

    minHeap := &gridHeap{}
    minHeap.push([2]int{0, 0})
    dr := [4]int{0, 0, 1, -1}
    dc := [4]int{1, -1, 0, 0}

    for len(*minHeap) > 0 {
        curr := minHeap.pop()
        cost, idx := curr[0], curr[1]
        if cost > dist[idx] {
            continue
        }
        if idx == size-1 {
            return cost
        }

        r, c := idx/n, idx%n
        arrow := grid[r][c]
        for d := 0; d < 4; d++ {
            nr, nc := r+dr[d], c+dc[d]
            if nr >= 0 && nr < m && nc >= 0 && nc < n {
                nidx := nr*n + nc
                w := 1
                if arrow == d+1 {
                    w = 0
                }
                ncost := cost + w
                if ncost < dist[nidx] {
                    dist[nidx] = ncost
                    minHeap.push([2]int{ncost, nidx})
                }
            }
        }
    }

    return dist[size-1]
}
```

```kotlin
class Solution {
    fun minCost(grid: Array<IntArray>): Int {
        val m = grid.size
        val n = grid[0].size
        val size = m * n
        val dist = IntArray(size) { size }
        dist[0] = 0

        val minHeap = java.util.PriorityQueue<IntArray>(compareBy { it[0] })
        minHeap.offer(intArrayOf(0, 0))
        val dr = intArrayOf(0, 0, 1, -1)
        val dc = intArrayOf(1, -1, 0, 0)

        while (minHeap.isNotEmpty()) {
            val curr = minHeap.poll()
            val cost = curr[0]
            val idx = curr[1]
            if (cost > dist[idx]) continue
            if (idx == size - 1) return cost

            val r = idx / n
            val c = idx % n
            val arrow = grid[r][c]
            for (d in 0..3) {
                val nr = r + dr[d]
                val nc = c + dc[d]
                if (nr in 0 until m && nc in 0 until n) {
                    val nidx = nr * n + nc
                    val ncost = cost + if (arrow == d + 1) 0 else 1
                    if (ncost < dist[nidx]) {
                        dist[nidx] = ncost
                        minHeap.offer(intArrayOf(ncost, nidx))
                    }
                }
            }
        }

        return dist[size - 1]
    }
}
```

```swift
class Solution {
    private struct MinHeap {
        private var heap: [(Int, Int)] = []

        var isEmpty: Bool { heap.isEmpty }

        mutating func push(_ item: (Int, Int)) {
            heap.append(item)
            var i = heap.count - 1
            while i > 0 {
                let p = (i - 1) / 2
                if heap[p].0 <= heap[i].0 { break }
                heap.swapAt(p, i)
                i = p
            }
        }

        mutating func pop() -> (Int, Int) {
            let top = heap[0]
            let last = heap.removeLast()
            if !heap.isEmpty {
                heap[0] = last
                var i = 0
                let count = heap.count
                while true {
                    var smallest = i
                    let l = 2 * i + 1
                    let r = 2 * i + 2
                    if l < count && heap[l].0 < heap[smallest].0 { smallest = l }
                    if r < count && heap[r].0 < heap[smallest].0 { smallest = r }
                    if smallest == i { break }
                    heap.swapAt(i, smallest)
                    i = smallest
                }
            }
            return top
        }
    }

    func minCost(_ grid: [[Int]]) -> Int {
        let m = grid.count
        let n = grid[0].count
        let size = m * n
        var dist = Array(repeating: size, count: size)
        dist[0] = 0

        var minHeap = MinHeap()
        minHeap.push((0, 0))
        let dr = [0, 0, 1, -1]
        let dc = [1, -1, 0, 0]

        while !minHeap.isEmpty {
            let (cost, idx) = minHeap.pop()
            if cost > dist[idx] { continue }
            if idx == size - 1 { return cost }

            let r = idx / n
            let c = idx % n
            let arrow = grid[r][c]
            for d in 0..<4 {
                let nr = r + dr[d]
                let nc = c + dc[d]
                if nr >= 0 && nr < m && nc >= 0 && nc < n {
                    let nidx = nr * n + nc
                    let ncost = cost + (arrow == d + 1 ? 0 : 1)
                    if ncost < dist[nidx] {
                        dist[nidx] = ncost
                        minHeap.push((ncost, nidx))
                    }
                }
            }
        }

        return dist[size - 1]
    }
}
```

```rust
impl Solution {
    pub fn min_cost(grid: Vec<Vec<i32>>) -> i32 {
        let m = grid.len();
        let n = grid[0].len();
        let size = m * n;
        let mut dist = vec![i32::MAX; size];
        dist[0] = 0;

        let mut min_heap = BinaryHeap::new();
        min_heap.push(std::cmp::Reverse((0, 0usize)));
        let dirs = [(0i32, 1i32), (0, -1), (1, 0), (-1, 0)];

        while let Some(std::cmp::Reverse((cost, idx))) = min_heap.pop() {
            if cost > dist[idx] {
                continue;
            }
            if idx == size - 1 {
                return cost;
            }

            let r = idx / n;
            let c = idx % n;
            let arrow = grid[r][c];
            for (d, (dr, dc)) in dirs.into_iter().enumerate() {
                let nr = r as i32 + dr;
                let nc = c as i32 + dc;
                if nr >= 0 && nr < m as i32 && nc >= 0 && nc < n as i32 {
                    let (nr, nc) = (nr as usize, nc as usize);
                    let nidx = nr * n + nc;
                    let ncost = cost + if arrow == (d as i32 + 1) { 0 } else { 1 };
                    if ncost < dist[nidx] {
                        dist[nidx] = ncost;
                        min_heap.push(std::cmp::Reverse((ncost, nidx)));
                    }
                }
            }
        }

        dist[size - 1]
    }
}
```

```typescript
class MinHeap {
    private heap: [number, number][] = [];

    push(item: [number, number]): void {
        this.heap.push(item);
        let i = this.heap.length - 1;
        while (i > 0) {
            const p = (i - 1) >> 1;
            if (this.heap[p][0] <= this.heap[i][0]) break;
            [this.heap[p], this.heap[i]] = [this.heap[i], this.heap[p]];
            i = p;
        }
    }

    pop(): [number, number] {
        const top = this.heap[0];
        const last = this.heap.pop()!;
        if (this.heap.length > 0) {
            this.heap[0] = last;
            let i = 0;
            const len = this.heap.length;
            while (true) {
                let smallest = i;
                const l = 2 * i + 1;
                const r = 2 * i + 2;
                if (l < len && this.heap[l][0] < this.heap[smallest][0]) smallest = l;
                if (r < len && this.heap[r][0] < this.heap[smallest][0]) smallest = r;
                if (smallest === i) break;
                [this.heap[i], this.heap[smallest]] = [this.heap[smallest], this.heap[i]];
                i = smallest;
            }
        }
        return top;
    }

    get size(): number {
        return this.heap.length;
    }
}

class Solution {
    /**
     * @param {number[][]} grid
     * @return {number}
     */
    minCost(grid: number[][]): number {
        const m = grid.length;
        const n = grid[0].length;
        const size = m * n;
        const dist = new Int32Array(size).fill(size);
        dist[0] = 0;

        const minHeap = new MinHeap();
        minHeap.push([0, 0]);
        const dr = [0, 0, 1, -1];
        const dc = [1, -1, 0, 0];

        while (minHeap.size > 0) {
            const [cost, idx] = minHeap.pop();
            if (cost > dist[idx]) continue;
            if (idx === size - 1) return cost;

            const r = Math.floor(idx / n);
            const c = idx % n;
            const arrow = grid[r][c];
            for (let d = 0; d < 4; d++) {
                const nr = r + dr[d];
                const nc = c + dc[d];
                if (nr >= 0 && nr < m && nc >= 0 && nc < n) {
                    const nidx = nr * n + nc;
                    const ncost = cost + (arrow === d + 1 ? 0 : 1);
                    if (ncost < dist[nidx]) {
                        dist[nidx] = ncost;
                        minHeap.push([ncost, nidx]);
                    }
                }
            }
        }

        return dist[size - 1];
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \cdot n \log(m \cdot n))$
- Space complexity: $O(m \cdot n)$

> Where $m$ is the number of rows and $n$ is the number of columns in `grid`.

---

## 2. BFS with Free-Move Expansion

### Intuition

Instead of mixing `0`-cost and `1`-cost transitions in a priority queue, we can expand the reachable region one modification cost at a time. Starting from any newly discovered cell, following its existing arrows without changing any directions is completely free and deterministic—each cell has only one outgoing arrow, so an iterative `while` loop traces the entire free chain without recursion stack risk.

Layer `0` consists of all cells reachable from `(0, 0)` by following existing arrows. To form layer `cost`, we step one cell in all 4 directions from every cell in layer `cost - 1` (spending `1` to redirect that cell) and immediately follow all free arrows from every unvisited neighbor we enter. Because each cell is visited at most once, the total runtime is strictly linear.

### Algorithm

1. Initialize a `visited` array of size `m * n` and a list `layer` for the current cost level.
2. Define an iterative helper `expand(r, c, targetLayer)`:
   - While `(r, c)` is in bounds and not visited:
     - Mark `(r, c)` visited. If `r == m - 1` and `c == n - 1`, return `true`.
     - Append `r * n + c` to `targetLayer`.
     - Advance `(r, c)` by the direction stored in `grid[r][c]`.
   - Return `false`.
3. Call `expand(0, 0, layer)`. If it returns `true`, return `0`.
4. Set `cost = 0`. While `layer` is non-empty:
   - Increment `cost` and create an empty `nextLayer`.
   - For each cell index `idx` in `layer`, try all 4 adjacent neighbors `(nr, nc)`:
     - If `(nr, nc)` is in bounds and not visited, call `expand(nr, nc, nextLayer)`. If it returns `true`, return `cost`.
   - Set `layer = nextLayer`.
5. Return `cost`.

::tabs-start

```python
class Solution:
    def minCost(self, grid: List[List[int]]) -> int:
        m, n = len(grid), len(grid[0])
        visited = [False] * (m * n)
        dirs = ((0, 1), (0, -1), (1, 0), (-1, 0))

        def expand(r: int, c: int, target: List[int]) -> bool:
            while 0 <= r < m and 0 <= c < n:
                idx = r * n + c
                if visited[idx]:
                    break
                visited[idx] = True
                if r == m - 1 and c == n - 1:
                    return True
                target.append(idx)
                dr, dc = dirs[grid[r][c] - 1]
                r += dr
                c += dc
            return False

        layer = []
        if expand(0, 0, layer):
            return 0

        cost = 0
        while layer:
            cost += 1
            next_layer = []
            for idx in layer:
                r, c = divmod(idx, n)
                for dr, dc in dirs:
                    nr, nc = r + dr, c + dc
                    if 0 <= nr < m and 0 <= nc < n and not visited[nr * n + nc]:
                        if expand(nr, nc, next_layer):
                            return cost
            layer = next_layer

        return cost
```

```java
class Solution {
    private static final int[] DR = { 0, 0, 1, -1 };
    private static final int[] DC = { 1, -1, 0, 0 };

    private boolean expand(int[][] grid, boolean[] visited, int r, int c, List<Integer> target) {
        int m = grid.length, n = grid[0].length;
        while (r >= 0 && r < m && c >= 0 && c < n) {
            int idx = r * n + c;
            if (visited[idx]) break;
            visited[idx] = true;
            if (r == m - 1 && c == n - 1) return true;
            target.add(idx);
            int d = grid[r][c] - 1;
            r += DR[d];
            c += DC[d];
        }
        return false;
    }

    public int minCost(int[][] grid) {
        int m = grid.length, n = grid[0].length;
        boolean[] visited = new boolean[m * n];
        List<Integer> layer = new ArrayList<>();

        if (expand(grid, visited, 0, 0, layer)) return 0;

        int cost = 0;
        while (!layer.isEmpty()) {
            cost++;
            List<Integer> nextLayer = new ArrayList<>();
            for (int idx : layer) {
                int r = idx / n, c = idx % n;
                for (int d = 0; d < 4; d++) {
                    int nr = r + DR[d], nc = c + DC[d];
                    if (nr >= 0 && nr < m && nc >= 0 && nc < n && !visited[nr * n + nc]) {
                        if (expand(grid, visited, nr, nc, nextLayer)) return cost;
                    }
                }
            }
            layer = nextLayer;
        }

        return cost;
    }
}
```

```cpp
class Solution {
public:
    int minCost(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size();
        vector<bool> visited(m * n, false);
        int dr[4] = {0, 0, 1, -1};
        int dc[4] = {1, -1, 0, 0};

        auto expand = [&](int r, int c, vector<int>& target) -> bool {
            while (r >= 0 && r < m && c >= 0 && c < n) {
                int idx = r * n + c;
                if (visited[idx]) break;
                visited[idx] = true;
                if (r == m - 1 && c == n - 1) return true;
                target.push_back(idx);
                int d = grid[r][c] - 1;
                r += dr[d];
                c += dc[d];
            }
            return false;
        };

        vector<int> layer;
        if (expand(0, 0, layer)) return 0;

        int cost = 0;
        while (!layer.empty()) {
            cost++;
            vector<int> nextLayer;
            for (int idx : layer) {
                int r = idx / n, c = idx % n;
                for (int d = 0; d < 4; d++) {
                    int nr = r + dr[d], nc = c + dc[d];
                    if (nr >= 0 && nr < m && nc >= 0 && nc < n && !visited[nr * n + nc]) {
                        if (expand(nr, nc, nextLayer)) return cost;
                    }
                }
            }
            layer.swap(nextLayer);
        }

        return cost;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} grid
     * @return {number}
     */
    minCost(grid) {
        const m = grid.length;
        const n = grid[0].length;
        const visited = new Uint8Array(m * n);
        const dr = [0, 0, 1, -1];
        const dc = [1, -1, 0, 0];

        const expand = (r, c, target) => {
            while (r >= 0 && r < m && c >= 0 && c < n) {
                const idx = r * n + c;
                if (visited[idx]) break;
                visited[idx] = 1;
                if (r === m - 1 && c === n - 1) return true;
                target.push(idx);
                const d = grid[r][c] - 1;
                r += dr[d];
                c += dc[d];
            }
            return false;
        };

        let layer = [];
        if (expand(0, 0, layer)) return 0;

        let cost = 0;
        while (layer.length > 0) {
            cost++;
            const nextLayer = [];
            for (const idx of layer) {
                const r = Math.floor(idx / n);
                const c = idx % n;
                for (let d = 0; d < 4; d++) {
                    const nr = r + dr[d];
                    const nc = c + dc[d];
                    if (nr >= 0 && nr < m && nc >= 0 && nc < n && !visited[nr * n + nc]) {
                        if (expand(nr, nc, nextLayer)) return cost;
                    }
                }
            }
            layer = nextLayer;
        }

        return cost;
    }
}
```

```csharp
public class Solution {
    public int MinCost(int[][] grid) {
        int m = grid.Length, n = grid[0].Length;
        bool[] visited = new bool[m * n];
        int[] dr = { 0, 0, 1, -1 };
        int[] dc = { 1, -1, 0, 0 };

        bool Expand(int r, int c, List<int> target) {
            while (r >= 0 && r < m && c >= 0 && c < n) {
                int idx = r * n + c;
                if (visited[idx]) break;
                visited[idx] = true;
                if (r == m - 1 && c == n - 1) return true;
                target.Add(idx);
                int d = grid[r][c] - 1;
                r += dr[d];
                c += dc[d];
            }
            return false;
        }

        var layer = new List<int>();
        if (Expand(0, 0, layer)) return 0;

        int cost = 0;
        while (layer.Count > 0) {
            cost++;
            var nextLayer = new List<int>();
            foreach (int idx in layer) {
                int r = idx / n, c = idx % n;
                for (int d = 0; d < 4; d++) {
                    int nr = r + dr[d], nc = c + dc[d];
                    if (nr >= 0 && nr < m && nc >= 0 && nc < n && !visited[nr * n + nc]) {
                        if (Expand(nr, nc, nextLayer)) return cost;
                    }
                }
            }
            layer = nextLayer;
        }

        return cost;
    }
}
```

```go
func minCost(grid [][]int) int {
    m, n := len(grid), len(grid[0])
    visited := make([]bool, m*n)
    dr := [4]int{0, 0, 1, -1}
    dc := [4]int{1, -1, 0, 0}

    expand := func(r, c int, target *[]int) bool {
        for r >= 0 && r < m && c >= 0 && c < n {
            idx := r*n + c
            if visited[idx] {
                break
            }
            visited[idx] = true
            if r == m-1 && c == n-1 {
                return true
            }
            *target = append(*target, idx)
            d := grid[r][c] - 1
            r += dr[d]
            c += dc[d]
        }
        return false
    }

    var layer []int
    if expand(0, 0, &layer) {
        return 0
    }

    cost := 0
    for len(layer) > 0 {
        cost++
        var nextLayer []int
        for _, idx := range layer {
            r, c := idx/n, idx%n
            for d := 0; d < 4; d++ {
                nr, nc := r+dr[d], c+dc[d]
                if nr >= 0 && nr < m && nc >= 0 && nc < n && !visited[nr*n+nc] {
                    if expand(nr, nc, &nextLayer) {
                        return cost
                    }
                }
            }
        }
        layer = nextLayer
    }

    return cost
}
```

```kotlin
class Solution {
    fun minCost(grid: Array<IntArray>): Int {
        val m = grid.size
        val n = grid[0].size
        val visited = BooleanArray(m * n)
        val dr = intArrayOf(0, 0, 1, -1)
        val dc = intArrayOf(1, -1, 0, 0)

        fun expand(startR: Int, startC: Int, target: ArrayList<Int>): Boolean {
            var r = startR
            var c = startC
            while (r in 0 until m && c in 0 until n) {
                val idx = r * n + c
                if (visited[idx]) break
                visited[idx] = true
                if (r == m - 1 && c == n - 1) return true
                target.add(idx)
                val d = grid[r][c] - 1
                r += dr[d]
                c += dc[d]
            }
            return false
        }

        var layer = ArrayList<Int>()
        if (expand(0, 0, layer)) return 0

        var cost = 0
        while (layer.isNotEmpty()) {
            cost++
            val nextLayer = ArrayList<Int>()
            for (idx in layer) {
                val r = idx / n
                val c = idx % n
                for (d in 0..3) {
                    val nr = r + dr[d]
                    val nc = c + dc[d]
                    if (nr in 0 until m && nc in 0 until n && !visited[nr * n + nc]) {
                        if (expand(nr, nc, nextLayer)) return cost
                    }
                }
            }
            layer = nextLayer
        }

        return cost
    }
}
```

```swift
class Solution {
    func minCost(_ grid: [[Int]]) -> Int {
        let m = grid.count
        let n = grid[0].count
        var visited = Array(repeating: false, count: m * n)
        let dr = [0, 0, 1, -1]
        let dc = [1, -1, 0, 0]

        func expand(_ startR: Int, _ startC: Int, _ target: inout [Int]) -> Bool {
            var r = startR
            var c = startC
            while r >= 0 && r < m && c >= 0 && c < n {
                let idx = r * n + c
                if visited[idx] { break }
                visited[idx] = true
                if r == m - 1 && c == n - 1 { return true }
                target.append(idx)
                let d = grid[r][c] - 1
                r += dr[d]
                c += dc[d]
            }
            return false
        }

        var layer: [Int] = []
        if expand(0, 0, &layer) { return 0 }

        var cost = 0
        while !layer.isEmpty {
            cost += 1
            var nextLayer: [Int] = []
            for idx in layer {
                let r = idx / n
                let c = idx % n
                for d in 0..<4 {
                    let nr = r + dr[d]
                    let nc = c + dc[d]
                    if nr >= 0 && nr < m && nc >= 0 && nc < n && !visited[nr * n + nc] {
                        if expand(nr, nc, &nextLayer) { return cost }
                    }
                }
            }
            layer = nextLayer
        }

        return cost
    }
}
```

```rust
impl Solution {
    pub fn min_cost(grid: Vec<Vec<i32>>) -> i32 {
        let m = grid.len();
        let n = grid[0].len();
        let mut visited = vec![false; m * n];
        let dirs = [(0i32, 1i32), (0, -1), (1, 0), (-1, 0)];

        let expand = |mut r: i32, mut c: i32, visited: &mut [bool], target: &mut Vec<usize>| -> bool {
            while r >= 0 && r < m as i32 && c >= 0 && c < n as i32 {
                let (ur, uc) = (r as usize, c as usize);
                let idx = ur * n + uc;
                if visited[idx] {
                    break;
                }
                visited[idx] = true;
                if ur == m - 1 && uc == n - 1 {
                    return true;
                }
                target.push(idx);
                let (dr, dc) = dirs[(grid[ur][uc] - 1) as usize];
                r += dr;
                c += dc;
            }
            false
        };

        let mut layer = Vec::new();
        if expand(0, 0, &mut visited, &mut layer) {
            return 0;
        }

        let mut cost = 0;
        while !layer.is_empty() {
            cost += 1;
            let mut next_layer = Vec::new();
            for idx in layer {
                let r = (idx / n) as i32;
                let c = (idx % n) as i32;
                for (dr, dc) in dirs {
                    let nr = r + dr;
                    let nc = c + dc;
                    if nr >= 0 && nr < m as i32 && nc >= 0 && nc < n as i32 {
                        let nidx = (nr as usize) * n + (nc as usize);
                        if !visited[nidx] && expand(nr, nc, &mut visited, &mut next_layer) {
                            return cost;
                        }
                    }
                }
            }
            layer = next_layer;
        }

        cost
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} grid
     * @return {number}
     */
    minCost(grid: number[][]): number {
        const m = grid.length;
        const n = grid[0].length;
        const visited = new Uint8Array(m * n);
        const dr = [0, 0, 1, -1];
        const dc = [1, -1, 0, 0];

        const expand = (r: number, c: number, target: number[]): boolean => {
            while (r >= 0 && r < m && c >= 0 && c < n) {
                const idx = r * n + c;
                if (visited[idx]) break;
                visited[idx] = 1;
                if (r === m - 1 && c === n - 1) return true;
                target.push(idx);
                const d = grid[r][c] - 1;
                r += dr[d];
                c += dc[d];
            }
            return false;
        };

        let layer: number[] = [];
        if (expand(0, 0, layer)) return 0;

        let cost = 0;
        while (layer.length > 0) {
            cost++;
            const nextLayer: number[] = [];
            for (const idx of layer) {
                const r = Math.floor(idx / n);
                const c = idx % n;
                for (let d = 0; d < 4; d++) {
                    const nr = r + dr[d];
                    const nc = c + dc[d];
                    if (nr >= 0 && nr < m && nc >= 0 && nc < n && !visited[nr * n + nc]) {
                        if (expand(nr, nc, nextLayer)) return cost;
                    }
                }
            }
            layer = nextLayer;
        }

        return cost;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \cdot n)$
- Space complexity: $O(m \cdot n)$

> Where $m$ is the number of rows and $n$ is the number of columns in `grid`.

---

## 3. 0-1 BFS (Deque)

### Intuition

Just like Dijkstra's algorithm, we treat the grid as a directed graph whose edge weights are exclusively `0` (following `grid[r][c]`) or `1` (changing `grid[r][c]`). Because edge weights belong strictly to `{0, 1}`, a double-ended queue (deque) keeps candidate cells sorted by non-decreasing cost in $O(1)$ per operation.

Whenever relaxing a `0`-cost edge improves a neighbor's distance, we push that neighbor to the **front** of the deque; whenever a `1`-cost edge improves a neighbor's distance, we push it to the **back**. This eliminates the logarithmic heap factor while keeping the shortest-path code concise and unified.

### Algorithm

1. Let `m = grid.length`, `n = grid[0].length`, and `size = m * n`.
2. Initialize `dist` of length `size` filled with `size` (`dist[0] = 0`), a `visited` array of length `size`, and a deque containing cell index `0`.
3. While the deque is non-empty:
   - Pop `idx` from the front. If `visited[idx]`, continue; otherwise mark `visited[idx] = true`.
   - If `idx == size - 1`, return `dist[idx]`.
   - Decode `r = idx / n`, `c = idx % n`, and check all 4 directions `d = 0..3`:
     - If `(nr, nc)` is in bounds, let `w = 0` if `grid[r][c] == d + 1` else `1`, and `ncost = dist[idx] + w`.
     - If `ncost < dist[nr * n + nc]`:
       - Update `dist[nr * n + nc] = ncost`.
       - Push `nr * n + nc` to the **front** if `w == 0`, or to the **back** if `w == 1`.
4. Return `dist[size - 1]`.

::tabs-start

```python
from collections import deque


class Solution:
    def minCost(self, grid: List[List[int]]) -> int:
        m, n = len(grid), len(grid[0])
        size = m * n
        dist = [size] * size
        visited = [False] * size
        dist[0] = 0

        dq = deque([0])
        dirs = ((0, 1), (0, -1), (1, 0), (-1, 0))

        while dq:
            idx = dq.popleft()
            if visited[idx]:
                continue
            visited[idx] = True
            if idx == size - 1:
                return dist[idx]

            r, c = divmod(idx, n)
            arrow = grid[r][c]
            cur_cost = dist[idx]
            for d, (dr, dc) in enumerate(dirs):
                nr, nc = r + dr, c + dc
                if 0 <= nr < m and 0 <= nc < n:
                    nidx = nr * n + nc
                    w = 0 if arrow == d + 1 else 1
                    ncost = cur_cost + w
                    if ncost < dist[nidx]:
                        dist[nidx] = ncost
                        if w == 0:
                            dq.appendleft(nidx)
                        else:
                            dq.append(nidx)

        return dist[size - 1]
```

```java
class Solution {
    public int minCost(int[][] grid) {
        int m = grid.length, n = grid[0].length, size = m * n;
        int[] dist = new int[size];
        Arrays.fill(dist, size);
        boolean[] visited = new boolean[size];
        dist[0] = 0;

        Deque<Integer> dq = new ArrayDeque<>();
        dq.offerFirst(0);
        int[] dr = { 0, 0, 1, -1 };
        int[] dc = { 1, -1, 0, 0 };

        while (!dq.isEmpty()) {
            int idx = dq.pollFirst();
            if (visited[idx]) continue;
            visited[idx] = true;
            if (idx == size - 1) return dist[idx];

            int r = idx / n, c = idx % n;
            int arrow = grid[r][c];
            int curCost = dist[idx];
            for (int d = 0; d < 4; d++) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr >= 0 && nr < m && nc >= 0 && nc < n) {
                    int nidx = nr * n + nc;
                    int w = arrow == d + 1 ? 0 : 1;
                    int ncost = curCost + w;
                    if (ncost < dist[nidx]) {
                        dist[nidx] = ncost;
                        if (w == 0) {
                            dq.offerFirst(nidx);
                        } else {
                            dq.offerLast(nidx);
                        }
                    }
                }
            }
        }

        return dist[size - 1];
    }
}
```

```cpp
class Solution {
public:
    int minCost(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size(), size = m * n;
        vector<int> dist(size, size);
        vector<bool> visited(size, false);
        dist[0] = 0;

        deque<int> dq;
        dq.push_front(0);
        int dr[4] = {0, 0, 1, -1};
        int dc[4] = {1, -1, 0, 0};

        while (!dq.empty()) {
            int idx = dq.front();
            dq.pop_front();
            if (visited[idx]) continue;
            visited[idx] = true;
            if (idx == size - 1) return dist[idx];

            int r = idx / n, c = idx % n;
            int arrow = grid[r][c];
            int curCost = dist[idx];
            for (int d = 0; d < 4; d++) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr >= 0 && nr < m && nc >= 0 && nc < n) {
                    int nidx = nr * n + nc;
                    int w = arrow == d + 1 ? 0 : 1;
                    int ncost = curCost + w;
                    if (ncost < dist[nidx]) {
                        dist[nidx] = ncost;
                        if (w == 0) {
                            dq.push_front(nidx);
                        } else {
                            dq.push_back(nidx);
                        }
                    }
                }
            }
        }

        return dist[size - 1];
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} grid
     * @return {number}
     */
    minCost(grid) {
        const m = grid.length;
        const n = grid[0].length;
        const size = m * n;
        const dist = new Int32Array(size).fill(size);
        const visited = new Uint8Array(size);
        dist[0] = 0;

        const cap = 2 * size + 1;
        const dq = new Int32Array(cap);
        let head = 0;
        let tail = 0;
        dq[tail++] = 0;

        const dr = [0, 0, 1, -1];
        const dc = [1, -1, 0, 0];

        while (head !== tail) {
            const idx = dq[head];
            head = (head + 1) % cap;
            if (visited[idx]) continue;
            visited[idx] = 1;
            if (idx === size - 1) return dist[idx];

            const r = Math.floor(idx / n);
            const c = idx % n;
            const arrow = grid[r][c];
            const curCost = dist[idx];
            for (let d = 0; d < 4; d++) {
                const nr = r + dr[d];
                const nc = c + dc[d];
                if (nr >= 0 && nr < m && nc >= 0 && nc < n) {
                    const nidx = nr * n + nc;
                    const w = arrow === d + 1 ? 0 : 1;
                    const ncost = curCost + w;
                    if (ncost < dist[nidx]) {
                        dist[nidx] = ncost;
                        if (w === 0) {
                            head = (head - 1 + cap) % cap;
                            dq[head] = nidx;
                        } else {
                            dq[tail] = nidx;
                            tail = (tail + 1) % cap;
                        }
                    }
                }
            }
        }

        return dist[size - 1];
    }
}
```

```csharp
public class Solution {
    public int MinCost(int[][] grid) {
        int m = grid.Length, n = grid[0].Length, size = m * n;
        int[] dist = new int[size];
        Array.Fill(dist, size);
        bool[] visited = new bool[size];
        dist[0] = 0;

        var dq = new LinkedList<int>();
        dq.AddFirst(0);
        int[] dr = { 0, 0, 1, -1 };
        int[] dc = { 1, -1, 0, 0 };

        while (dq.Count > 0) {
            int idx = dq.First.Value;
            dq.RemoveFirst();
            if (visited[idx]) continue;
            visited[idx] = true;
            if (idx == size - 1) return dist[idx];

            int r = idx / n, c = idx % n;
            int arrow = grid[r][c];
            int curCost = dist[idx];
            for (int d = 0; d < 4; d++) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr >= 0 && nr < m && nc >= 0 && nc < n) {
                    int nidx = nr * n + nc;
                    int w = arrow == d + 1 ? 0 : 1;
                    int ncost = curCost + w;
                    if (ncost < dist[nidx]) {
                        dist[nidx] = ncost;
                        if (w == 0) {
                            dq.AddFirst(nidx);
                        } else {
                            dq.AddLast(nidx);
                        }
                    }
                }
            }
        }

        return dist[size - 1];
    }
}
```

```go
func minCost(grid [][]int) int {
    m, n := len(grid), len(grid[0])
    size := m * n
    dist := make([]int, size)
    for i := range dist {
        dist[i] = size
    }
    visited := make([]bool, size)
    dist[0] = 0

    capSize := 2*size + 1
    dq := make([]int, capSize)
    head, tail := 0, 0
    dq[tail] = 0
    tail++

    dr := [4]int{0, 0, 1, -1}
    dc := [4]int{1, -1, 0, 0}

    for head != tail {
        idx := dq[head]
        head = (head + 1) % capSize
        if visited[idx] {
            continue
        }
        visited[idx] = true
        if idx == size-1 {
            return dist[idx]
        }

        r, c := idx/n, idx%n
        arrow := grid[r][c]
        curCost := dist[idx]
        for d := 0; d < 4; d++ {
            nr, nc := r+dr[d], c+dc[d]
            if nr >= 0 && nr < m && nc >= 0 && nc < n {
                nidx := nr*n + nc
                w := 1
                if arrow == d+1 {
                    w = 0
                }
                ncost := curCost + w
                if ncost < dist[nidx] {
                    dist[nidx] = ncost
                    if w == 0 {
                        head = (head - 1 + capSize) % capSize
                        dq[head] = nidx
                    } else {
                        dq[tail] = nidx
                        tail = (tail + 1) % capSize
                    }
                }
            }
        }
    }

    return dist[size-1]
}
```

```kotlin
class Solution {
    fun minCost(grid: Array<IntArray>): Int {
        val m = grid.size
        val n = grid[0].size
        val size = m * n
        val dist = IntArray(size) { size }
        val visited = BooleanArray(size)
        dist[0] = 0

        val dq = ArrayDeque<Int>()
        dq.addFirst(0)
        val dr = intArrayOf(0, 0, 1, -1)
        val dc = intArrayOf(1, -1, 0, 0)

        while (dq.isNotEmpty()) {
            val idx = dq.removeFirst()
            if (visited[idx]) continue
            visited[idx] = true
            if (idx == size - 1) return dist[idx]

            val r = idx / n
            val c = idx % n
            val arrow = grid[r][c]
            val curCost = dist[idx]
            for (d in 0..3) {
                val nr = r + dr[d]
                val nc = c + dc[d]
                if (nr in 0 until m && nc in 0 until n) {
                    val nidx = nr * n + nc
                    val w = if (arrow == d + 1) 0 else 1
                    val ncost = curCost + w
                    if (ncost < dist[nidx]) {
                        dist[nidx] = ncost
                        if (w == 0) {
                            dq.addFirst(nidx)
                        } else {
                            dq.addLast(nidx)
                        }
                    }
                }
            }
        }

        return dist[size - 1]
    }
}
```

```swift
class Solution {
    func minCost(_ grid: [[Int]]) -> Int {
        let m = grid.count
        let n = grid[0].count
        let size = m * n
        var dist = Array(repeating: size, count: size)
        var visited = Array(repeating: false, count: size)
        dist[0] = 0

        let cap = 2 * size + 1
        var dq = Array(repeating: 0, count: cap)
        var head = 0
        var tail = 0
        dq[tail] = 0
        tail += 1

        let dr = [0, 0, 1, -1]
        let dc = [1, -1, 0, 0]

        while head != tail {
            let idx = dq[head]
            head = (head + 1) % cap
            if visited[idx] { continue }
            visited[idx] = true
            if idx == size - 1 { return dist[idx] }

            let r = idx / n
            let c = idx % n
            let arrow = grid[r][c]
            let curCost = dist[idx]
            for d in 0..<4 {
                let nr = r + dr[d]
                let nc = c + dc[d]
                if nr >= 0 && nr < m && nc >= 0 && nc < n {
                    let nidx = nr * n + nc
                    let w = arrow == d + 1 ? 0 : 1
                    let ncost = curCost + w
                    if ncost < dist[nidx] {
                        dist[nidx] = ncost
                        if w == 0 {
                            head = (head - 1 + cap) % cap
                            dq[head] = nidx
                        } else {
                            dq[tail] = nidx
                            tail = (tail + 1) % cap
                        }
                    }
                }
            }
        }

        return dist[size - 1]
    }
}
```

```rust
impl Solution {
    pub fn min_cost(grid: Vec<Vec<i32>>) -> i32 {
        let m = grid.len();
        let n = grid[0].len();
        let size = m * n;
        let mut dist = vec![i32::MAX; size];
        let mut visited = vec![false; size];
        dist[0] = 0;

        let mut dq = VecDeque::new();
        dq.push_front(0usize);
        let dirs = [(0i32, 1i32), (0, -1), (1, 0), (-1, 0)];

        while let Some(idx) = dq.pop_front() {
            if visited[idx] {
                continue;
            }
            visited[idx] = true;
            if idx == size - 1 {
                return dist[idx];
            }

            let r = idx / n;
            let c = idx % n;
            let arrow = grid[r][c];
            let cur_cost = dist[idx];
            for (d, (dr, dc)) in dirs.into_iter().enumerate() {
                let nr = r as i32 + dr;
                let nc = c as i32 + dc;
                if nr >= 0 && nr < m as i32 && nc >= 0 && nc < n as i32 {
                    let (nr, nc) = (nr as usize, nc as usize);
                    let nidx = nr * n + nc;
                    let w = if arrow == (d as i32 + 1) { 0 } else { 1 };
                    let ncost = cur_cost + w;
                    if ncost < dist[nidx] {
                        dist[nidx] = ncost;
                        if w == 0 {
                            dq.push_front(nidx);
                        } else {
                            dq.push_back(nidx);
                        }
                    }
                }
            }
        }

        dist[size - 1]
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} grid
     * @return {number}
     */
    minCost(grid: number[][]): number {
        const m = grid.length;
        const n = grid[0].length;
        const size = m * n;
        const dist = new Int32Array(size).fill(size);
        const visited = new Uint8Array(size);
        dist[0] = 0;

        const cap = 2 * size + 1;
        const dq = new Int32Array(cap);
        let head = 0;
        let tail = 0;
        dq[tail++] = 0;

        const dr = [0, 0, 1, -1];
        const dc = [1, -1, 0, 0];

        while (head !== tail) {
            const idx = dq[head];
            head = (head + 1) % cap;
            if (visited[idx]) continue;
            visited[idx] = 1;
            if (idx === size - 1) return dist[idx];

            const r = Math.floor(idx / n);
            const c = idx % n;
            const arrow = grid[r][c];
            const curCost = dist[idx];
            for (let d = 0; d < 4; d++) {
                const nr = r + dr[d];
                const nc = c + dc[d];
                if (nr >= 0 && nr < m && nc >= 0 && nc < n) {
                    const nidx = nr * n + nc;
                    const w = arrow === d + 1 ? 0 : 1;
                    const ncost = curCost + w;
                    if (ncost < dist[nidx]) {
                        dist[nidx] = ncost;
                        if (w === 0) {
                            head = (head - 1 + cap) % cap;
                            dq[head] = nidx;
                        } else {
                            dq[tail] = nidx;
                            tail = (tail + 1) % cap;
                        }
                    }
                }
            }
        }

        return dist[size - 1];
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

### Mixing Up Direction Codes

The grid encodes `1 = right`, `2 = left`, `3 = down`, and `4 = up`, which differs from the common `up/down/left/right` order. Aligning your direction array to `[(0, 1), (0, -1), (1, 0), (-1, 0)]` so index `d` corresponds directly to `d + 1` prevents subtle sign-mapping bugs.

### Checking the Destination Cell's Direction

Once you arrive at `(m - 1, n - 1)`, you stop immediately—its arrow does not need to point anywhere valid (even in a `1 x 1` grid where `(0, 0)` points out of bounds, the answer is `0`). Always check for reaching the target before trying to follow the cell's outgoing arrow.

### Recursive DFS Stack Overflow on Snake Grids

In the free-move expansion approach, a `100 x 100` grid can contain a single chain of `10000` arrows snaking through every cell. Implementing the free-move walk recursively can exceed Python's default recursion limit; using a simple iterative `while` loop avoids stack overflow completely.
