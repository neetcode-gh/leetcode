## Prerequisites

Before attempting this problem, you should be comfortable with:

- **2D Grid Graph Modeling** - Representing grid cells as graph vertices with 4-directional weighted edges
- **Dijkstra's Algorithm** - Finding shortest paths in graphs with non-negative edge weights using a min-heap
- **0-1 BFS (Deque)** - Solving shortest-path problems in linear time when every edge weight is either `0` or `1`

---

## 1. Dijkstra's Algorithm (Min-Heap)

### Intuition

Removing obstacles along a path is equivalent to paying a traversal cost of `1` whenever we step into an obstacle cell (`grid[nr][nc] == 1`) and `0` whenever we step into an empty cell (`grid[nr][nc] == 0`). That turns the problem into finding the minimum-cost path from `(0, 0)` to `(m - 1, n - 1)` in a grid graph with non-negative edge weights.

Using Dijkstra's algorithm with a min-heap, we always expand the reachable cell requiring the fewest obstacle removals so far. Flattening each coordinate `(r, c)` into a single integer `r * n + c` keeps memory contiguous even on skinny grids like `100000 x 1`. The first time we pop the bottom-right corner from the heap, we have found the minimum number of obstacles to remove.

### Algorithm

1. Let `m = grid.length`, `n = grid[0].length`, and `size = m * n`.
2. Initialize a 1D distance array `dist` of size `size` filled with `size` (acts as infinity), and set `dist[0] = 0`.
3. Push `(0, 0)` (cost `0`, cell index `0`) into a min-heap.
4. While the min-heap is non-empty:
   - Pop the entry `(cost, idx)` with the smallest `cost`.
   - If `cost > dist[idx]`, skip this outdated entry.
   - If `idx == size - 1`, return `cost`.
   - Decode `r = idx / n` and `c = idx % n`. For each 4-directional neighbor `(nr, nc)` in bounds:
     - Let `nidx = nr * n + nc` and `ncost = cost + grid[nr][nc]`.
     - If `ncost < dist[nidx]`, update `dist[nidx] = ncost` and push `(ncost, nidx)` into the min-heap.
5. Return `dist[size - 1]`.

::tabs-start

```python
import heapq


class Solution:
    def minimumObstacles(self, grid: List[List[int]]) -> int:
        m, n = len(grid), len(grid[0])
        size = m * n
        dist = [size] * size
        dist[0] = 0
        min_heap = [(0, 0)]
        directions = ((-1, 0), (1, 0), (0, -1), (0, 1))

        while min_heap:
            cost, idx = heapq.heappop(min_heap)
            if cost > dist[idx]:
                continue
            if idx == size - 1:
                return cost
            r, c = divmod(idx, n)
            for dr, dc in directions:
                nr, nc = r + dr, c + dc
                if 0 <= nr < m and 0 <= nc < n:
                    nidx = nr * n + nc
                    ncost = cost + grid[nr][nc]
                    if ncost < dist[nidx]:
                        dist[nidx] = ncost
                        heapq.heappush(min_heap, (ncost, nidx))

        return dist[size - 1]
```

```java
class Solution {
    public int minimumObstacles(int[][] grid) {
        int m = grid.length, n = grid[0].length, size = m * n;
        int[] dist = new int[size];
        Arrays.fill(dist, size);
        dist[0] = 0;

        PriorityQueue<int[]> minHeap = new PriorityQueue<>((a, b) -> Integer.compare(a[0], b[0]));
        minHeap.offer(new int[] { 0, 0 });
        int[] dr = { -1, 1, 0, 0 };
        int[] dc = { 0, 0, -1, 1 };

        while (!minHeap.isEmpty()) {
            int[] curr = minHeap.poll();
            int cost = curr[0], idx = curr[1];
            if (cost > dist[idx]) continue;
            if (idx == size - 1) return cost;

            int r = idx / n, c = idx % n;
            for (int d = 0; d < 4; d++) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr >= 0 && nr < m && nc >= 0 && nc < n) {
                    int nidx = nr * n + nc;
                    int ncost = cost + grid[nr][nc];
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
    int minimumObstacles(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size(), size = m * n;
        vector<int> dist(size, size);
        dist[0] = 0;

        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> minHeap;
        minHeap.push({0, 0});
        int dr[4] = {-1, 1, 0, 0};
        int dc[4] = {0, 0, -1, 1};

        while (!minHeap.empty()) {
            auto [cost, idx] = minHeap.top();
            minHeap.pop();
            if (cost > dist[idx]) continue;
            if (idx == size - 1) return cost;

            int r = idx / n, c = idx % n;
            for (int d = 0; d < 4; d++) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr >= 0 && nr < m && nc >= 0 && nc < n) {
                    int nidx = nr * n + nc;
                    int ncost = cost + grid[nr][nc];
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
    minimumObstacles(grid) {
        const m = grid.length;
        const n = grid[0].length;
        const size = m * n;
        const dist = new Int32Array(size).fill(size);
        dist[0] = 0;

        const minHeap = new MinHeap();
        minHeap.push([0, 0]);
        const dr = [-1, 1, 0, 0];
        const dc = [0, 0, -1, 1];

        while (minHeap.size > 0) {
            const [cost, idx] = minHeap.pop();
            if (cost > dist[idx]) continue;
            if (idx === size - 1) return cost;

            const r = Math.floor(idx / n);
            const c = idx % n;
            for (let d = 0; d < 4; d++) {
                const nr = r + dr[d];
                const nc = c + dc[d];
                if (nr >= 0 && nr < m && nc >= 0 && nc < n) {
                    const nidx = nr * n + nc;
                    const ncost = cost + grid[nr][nc];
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
    public int MinimumObstacles(int[][] grid) {
        int m = grid.Length, n = grid[0].Length, size = m * n;
        int[] dist = new int[size];
        Array.Fill(dist, size);
        dist[0] = 0;

        var minHeap = new PriorityQueue<int, int>();
        minHeap.Enqueue(0, 0);
        int[] dr = { -1, 1, 0, 0 };
        int[] dc = { 0, 0, -1, 1 };

        while (minHeap.TryDequeue(out int idx, out int cost)) {
            if (cost > dist[idx]) continue;
            if (idx == size - 1) return cost;

            int r = idx / n, c = idx % n;
            for (int d = 0; d < 4; d++) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr >= 0 && nr < m && nc >= 0 && nc < n) {
                    int nidx = nr * n + nc;
                    int ncost = cost + grid[nr][nc];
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
type obstacleHeap [][2]int

func (h *obstacleHeap) push(item [2]int) {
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

func (h *obstacleHeap) pop() [2]int {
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

func minimumObstacles(grid [][]int) int {
    m, n := len(grid), len(grid[0])
    size := m * n
    dist := make([]int, size)
    for i := range dist {
        dist[i] = size
    }
    dist[0] = 0

    minHeap := &obstacleHeap{}
    minHeap.push([2]int{0, 0})
    dr := [4]int{-1, 1, 0, 0}
    dc := [4]int{0, 0, -1, 1}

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
        for d := 0; d < 4; d++ {
            nr, nc := r+dr[d], c+dc[d]
            if nr >= 0 && nr < m && nc >= 0 && nc < n {
                nidx := nr*n + nc
                ncost := cost + grid[nr][nc]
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
    fun minimumObstacles(grid: Array<IntArray>): Int {
        val m = grid.size
        val n = grid[0].size
        val size = m * n
        val dist = IntArray(size) { size }
        dist[0] = 0

        val minHeap = java.util.PriorityQueue<IntArray>(compareBy { it[0] })
        minHeap.offer(intArrayOf(0, 0))
        val dr = intArrayOf(-1, 1, 0, 0)
        val dc = intArrayOf(0, 0, -1, 1)

        while (minHeap.isNotEmpty()) {
            val curr = minHeap.poll()
            val cost = curr[0]
            val idx = curr[1]
            if (cost > dist[idx]) continue
            if (idx == size - 1) return cost

            val r = idx / n
            val c = idx % n
            for (d in 0..3) {
                val nr = r + dr[d]
                val nc = c + dc[d]
                if (nr in 0 until m && nc in 0 until n) {
                    val nidx = nr * n + nc
                    val ncost = cost + grid[nr][nc]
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

    func minimumObstacles(_ grid: [[Int]]) -> Int {
        let m = grid.count
        let n = grid[0].count
        let size = m * n
        var dist = Array(repeating: size, count: size)
        dist[0] = 0

        var minHeap = MinHeap()
        minHeap.push((0, 0))
        let dr = [-1, 1, 0, 0]
        let dc = [0, 0, -1, 1]

        while !minHeap.isEmpty {
            let (cost, idx) = minHeap.pop()
            if cost > dist[idx] { continue }
            if idx == size - 1 { return cost }

            let r = idx / n
            let c = idx % n
            for d in 0..<4 {
                let nr = r + dr[d]
                let nc = c + dc[d]
                if nr >= 0 && nr < m && nc >= 0 && nc < n {
                    let nidx = nr * n + nc
                    let ncost = cost + grid[nr][nc]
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
    pub fn minimum_obstacles(grid: Vec<Vec<i32>>) -> i32 {
        let m = grid.len();
        let n = grid[0].len();
        let size = m * n;
        let mut dist = vec![i32::MAX; size];
        dist[0] = 0;

        let mut min_heap = BinaryHeap::new();
        min_heap.push(std::cmp::Reverse((0, 0usize)));
        let dirs = [(-1i32, 0i32), (1, 0), (0, -1), (0, 1)];

        while let Some(std::cmp::Reverse((cost, idx))) = min_heap.pop() {
            if cost > dist[idx] {
                continue;
            }
            if idx == size - 1 {
                return cost;
            }

            let r = idx / n;
            let c = idx % n;
            for (dr, dc) in dirs {
                let nr = r as i32 + dr;
                let nc = c as i32 + dc;
                if nr >= 0 && nr < m as i32 && nc >= 0 && nc < n as i32 {
                    let (nr, nc) = (nr as usize, nc as usize);
                    let nidx = nr * n + nc;
                    let ncost = cost + grid[nr][nc];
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
    minimumObstacles(grid: number[][]): number {
        const m = grid.length;
        const n = grid[0].length;
        const size = m * n;
        const dist = new Int32Array(size).fill(size);
        dist[0] = 0;

        const minHeap = new MinHeap();
        minHeap.push([0, 0]);
        const dr = [-1, 1, 0, 0];
        const dc = [0, 0, -1, 1];

        while (minHeap.size > 0) {
            const [cost, idx] = minHeap.pop();
            if (cost > dist[idx]) continue;
            if (idx === size - 1) return cost;

            const r = Math.floor(idx / n);
            const c = idx % n;
            for (let d = 0; d < 4; d++) {
                const nr = r + dr[d];
                const nc = c + dc[d];
                if (nr >= 0 && nr < m && nc >= 0 && nc < n) {
                    const nidx = nr * n + nc;
                    const ncost = cost + grid[nr][nc];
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

## 2. 0-1 BFS (Deque)

### Intuition

Every edge in our grid graph has weight either `0` (moving into an empty cell) or `1` (removing an obstacle). Whenever edge weights are restricted to `{0, 1}`, a double-ended queue (deque) can maintain the exact same non-decreasing distance order as a priority queue without the $O(\log(m \cdot n))$ heap overhead.

When we relax a neighbor along a `0`-weight edge, its distance equals the current cell's distance, so we push it to the **front** of the deque. When we relax along a `1`-weight edge, its distance is one greater, so we push it to the **back** of the deque. Every cell is expanded at most once in optimal order, giving linear time complexity.

### Algorithm

1. Let `m = grid.length`, `n = grid[0].length`, and `size = m * n`.
2. Initialize `dist` of length `size` filled with `size` (`dist[0] = 0`), a `visited` array of length `size`, and a deque containing cell index `0`.
3. While the deque is non-empty:
   - Pop `idx` from the front of the deque.
   - If `visited[idx]` is already true, continue; otherwise mark `visited[idx] = true`.
   - If `idx == size - 1`, return `dist[idx]`.
   - Decode `r = idx / n`, `c = idx % n`. For each 4-directional neighbor `(nr, nc)` in bounds:
     - Let `nidx = nr * n + nc`, `w = grid[nr][nc]`, and `ncost = dist[idx] + w`.
     - If `ncost < dist[nidx]`:
       - Set `dist[nidx] = ncost`.
       - If `w == 0`, push `nidx` to the **front** of the deque; otherwise push `nidx` to the **back**.
4. Return `dist[size - 1]`.

::tabs-start

```python
from collections import deque


class Solution:
    def minimumObstacles(self, grid: List[List[int]]) -> int:
        m, n = len(grid), len(grid[0])
        size = m * n
        dist = [size] * size
        visited = [False] * size
        dist[0] = 0

        dq = deque([0])
        directions = ((-1, 0), (1, 0), (0, -1), (0, 1))

        while dq:
            idx = dq.popleft()
            if visited[idx]:
                continue
            visited[idx] = True
            if idx == size - 1:
                return dist[idx]

            r, c = divmod(idx, n)
            cur_cost = dist[idx]
            for dr, dc in directions:
                nr, nc = r + dr, c + dc
                if 0 <= nr < m and 0 <= nc < n:
                    nidx = nr * n + nc
                    w = grid[nr][nc]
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
    public int minimumObstacles(int[][] grid) {
        int m = grid.length, n = grid[0].length, size = m * n;
        int[] dist = new int[size];
        Arrays.fill(dist, size);
        boolean[] visited = new boolean[size];
        dist[0] = 0;

        Deque<Integer> dq = new ArrayDeque<>();
        dq.offerFirst(0);
        int[] dr = { -1, 1, 0, 0 };
        int[] dc = { 0, 0, -1, 1 };

        while (!dq.isEmpty()) {
            int idx = dq.pollFirst();
            if (visited[idx]) continue;
            visited[idx] = true;
            if (idx == size - 1) return dist[idx];

            int r = idx / n, c = idx % n;
            int curCost = dist[idx];
            for (int d = 0; d < 4; d++) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr >= 0 && nr < m && nc >= 0 && nc < n) {
                    int nidx = nr * n + nc;
                    int w = grid[nr][nc];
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
    int minimumObstacles(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size(), size = m * n;
        vector<int> dist(size, size);
        vector<bool> visited(size, false);
        dist[0] = 0;

        deque<int> dq;
        dq.push_front(0);
        int dr[4] = {-1, 1, 0, 0};
        int dc[4] = {0, 0, -1, 1};

        while (!dq.empty()) {
            int idx = dq.front();
            dq.pop_front();
            if (visited[idx]) continue;
            visited[idx] = true;
            if (idx == size - 1) return dist[idx];

            int r = idx / n, c = idx % n;
            int curCost = dist[idx];
            for (int d = 0; d < 4; d++) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr >= 0 && nr < m && nc >= 0 && nc < n) {
                    int nidx = nr * n + nc;
                    int w = grid[nr][nc];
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
    minimumObstacles(grid) {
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

        const dr = [-1, 1, 0, 0];
        const dc = [0, 0, -1, 1];

        while (head !== tail) {
            const idx = dq[head];
            head = (head + 1) % cap;
            if (visited[idx]) continue;
            visited[idx] = 1;
            if (idx === size - 1) return dist[idx];

            const r = Math.floor(idx / n);
            const c = idx % n;
            const curCost = dist[idx];
            for (let d = 0; d < 4; d++) {
                const nr = r + dr[d];
                const nc = c + dc[d];
                if (nr >= 0 && nr < m && nc >= 0 && nc < n) {
                    const nidx = nr * n + nc;
                    const w = grid[nr][nc];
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
    public int MinimumObstacles(int[][] grid) {
        int m = grid.Length, n = grid[0].Length, size = m * n;
        int[] dist = new int[size];
        Array.Fill(dist, size);
        bool[] visited = new bool[size];
        dist[0] = 0;

        var dq = new LinkedList<int>();
        dq.AddFirst(0);
        int[] dr = { -1, 1, 0, 0 };
        int[] dc = { 0, 0, -1, 1 };

        while (dq.Count > 0) {
            int idx = dq.First.Value;
            dq.RemoveFirst();
            if (visited[idx]) continue;
            visited[idx] = true;
            if (idx == size - 1) return dist[idx];

            int r = idx / n, c = idx % n;
            int curCost = dist[idx];
            for (int d = 0; d < 4; d++) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr >= 0 && nr < m && nc >= 0 && nc < n) {
                    int nidx = nr * n + nc;
                    int w = grid[nr][nc];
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
func minimumObstacles(grid [][]int) int {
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

    dr := [4]int{-1, 1, 0, 0}
    dc := [4]int{0, 0, -1, 1}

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
        curCost := dist[idx]
        for d := 0; d < 4; d++ {
            nr, nc := r+dr[d], c+dc[d]
            if nr >= 0 && nr < m && nc >= 0 && nc < n {
                nidx := nr*n + nc
                w := grid[nr][nc]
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
    fun minimumObstacles(grid: Array<IntArray>): Int {
        val m = grid.size
        val n = grid[0].size
        val size = m * n
        val dist = IntArray(size) { size }
        val visited = BooleanArray(size)
        dist[0] = 0

        val dq = ArrayDeque<Int>()
        dq.addFirst(0)
        val dr = intArrayOf(-1, 1, 0, 0)
        val dc = intArrayOf(0, 0, -1, 1)

        while (dq.isNotEmpty()) {
            val idx = dq.removeFirst()
            if (visited[idx]) continue
            visited[idx] = true
            if (idx == size - 1) return dist[idx]

            val r = idx / n
            val c = idx % n
            val curCost = dist[idx]
            for (d in 0..3) {
                val nr = r + dr[d]
                val nc = c + dc[d]
                if (nr in 0 until m && nc in 0 until n) {
                    val nidx = nr * n + nc
                    val w = grid[nr][nc]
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
    func minimumObstacles(_ grid: [[Int]]) -> Int {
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

        let dr = [-1, 1, 0, 0]
        let dc = [0, 0, -1, 1]

        while head != tail {
            let idx = dq[head]
            head = (head + 1) % cap
            if visited[idx] { continue }
            visited[idx] = true
            if idx == size - 1 { return dist[idx] }

            let r = idx / n
            let c = idx % n
            let curCost = dist[idx]
            for d in 0..<4 {
                let nr = r + dr[d]
                let nc = c + dc[d]
                if nr >= 0 && nr < m && nc >= 0 && nc < n {
                    let nidx = nr * n + nc
                    let w = grid[nr][nc]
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
    pub fn minimum_obstacles(grid: Vec<Vec<i32>>) -> i32 {
        let m = grid.len();
        let n = grid[0].len();
        let size = m * n;
        let mut dist = vec![i32::MAX; size];
        let mut visited = vec![false; size];
        dist[0] = 0;

        let mut dq = VecDeque::new();
        dq.push_front(0usize);
        let dirs = [(-1i32, 0i32), (1, 0), (0, -1), (0, 1)];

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
            let cur_cost = dist[idx];
            for (dr, dc) in dirs {
                let nr = r as i32 + dr;
                let nc = c as i32 + dc;
                if nr >= 0 && nr < m as i32 && nc >= 0 && nc < n as i32 {
                    let (nr, nc) = (nr as usize, nc as usize);
                    let nidx = nr * n + nc;
                    let w = grid[nr][nc];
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
    minimumObstacles(grid: number[][]): number {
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

        const dr = [-1, 1, 0, 0];
        const dc = [0, 0, -1, 1];

        while (head !== tail) {
            const idx = dq[head];
            head = (head + 1) % cap;
            if (visited[idx]) continue;
            visited[idx] = 1;
            if (idx === size - 1) return dist[idx];

            const r = Math.floor(idx / n);
            const c = idx % n;
            const curCost = dist[idx];
            for (let d = 0; d < 4; d++) {
                const nr = r + dr[d];
                const nc = c + dc[d];
                if (nr >= 0 && nr < m && nc >= 0 && nc < n) {
                    const nidx = nr * n + nc;
                    const w = grid[nr][nc];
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

### Marking Cells Visited Upon Pushing in 0-1 BFS

Unlike unweighted BFS, a cell discovered via a `1`-weight edge (pushed to the back) might later be reached with a strictly lower cost via a `0`-weight edge (pushed to the front). Marking a cell as `visited` when pushing blocks that shorter path from updating `dist`; instead, update `dist` on push and only mark `visited` when popping from the front.

### Using `Array.shift()` or `Array.unshift()` as a Deque

In JavaScript, TypeScript, Go, and Swift, removing from or inserting at the front of a dynamic array shifts every remaining element in $O(k)$ time, turning $O(m \cdot n)$ 0-1 BFS into $O((m \cdot n)^2)$ and causing TLE on `100000`-cell grids. Always use an $O(1)$ deque or circular ring buffer.

### Using Standard Unweighted BFS

A regular FIFO queue explores cells by number of steps rather than number of removed obstacles, so a path with fewer steps through obstacles can reach the destination before a longer zero-obstacle detour.
