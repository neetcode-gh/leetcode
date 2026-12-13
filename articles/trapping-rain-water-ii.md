## Prerequisites

Before attempting this problem, you should be comfortable with:

- **2D Grid Traversal (BFS)** - Exploring 4-directional neighbors on a matrix while tracking visited cells
- **Priority Queue / Min-Heap** - Processing cells in non-decreasing order of their effective boundary height
- **Dijkstra's Algorithm (Minimax Paths)** - Understanding how expanding from the lowest-cost frontier guarantees optimal bottleneck values

---

## 1. Min-Heap (Priority Queue BFS)

### Intuition

Unlike 1D Trapping Rain Water where water is bounded by the left and right walls, in 2D water can leak through **any** path of adjacent cells leading to the outer boundary of the grid. The water level above an interior cell is therefore limited by the lowest maximum-height wall across all paths from that cell to the boundary.

Instead of searching outward from every interior cell, we reverse the perspective and shrink the boundary inward. All outer-border cells cannot trap water and form the initial "dam". Repeatedly picking the **lowest** cell on our current boundary guarantees that no unvisited interior neighbor can drain through a lower outlet elsewhere. If an unvisited neighbor is shorter than this boundary cell, it traps the difference in height, and its new effective wall height becomes the maximum of its own elevation and the boundary cell's water level.

### Algorithm

1. Let `m` and `n` be the grid dimensions. If `m < 3` or `n < 3`, every cell lies on the outer boundary, so return `0`.
2. Initialize a `visited` matrix and a min-heap storing `(height, row, col)`.
3. Push all outer-border cells (`r == 0`, `r == m - 1`, `c == 0`, or `c == n - 1`) into the min-heap and mark them visited.
4. Initialize `water = 0`. While the min-heap is non-empty:
   - Pop the cell `(h, r, c)` with the smallest effective height `h`.
   - For each of its 4-directional neighbors `(nr, nc)`:
     - If `(nr, nc)` is in bounds and not visited:
       - Mark `(nr, nc)` as visited.
       - If `heightMap[nr][nc] < h`, add `h - heightMap[nr][nc]` to `water`.
       - Push `(max(h, heightMap[nr][nc]), nr, nc)` into the min-heap.
5. Return `water`.

::tabs-start

```python
import heapq


class Solution:
    def trapRainWater(self, heightMap: List[List[int]]) -> int:
        m, n = len(heightMap), len(heightMap[0])
        if m < 3 or n < 3:
            return 0

        visited = [[False] * n for _ in range(m)]
        min_heap = []

        for r in range(m):
            for c in range(n):
                if r == 0 or r == m - 1 or c == 0 or c == n - 1:
                    visited[r][c] = True
                    heapq.heappush(min_heap, (heightMap[r][c], r, c))

        water = 0
        directions = ((-1, 0), (1, 0), (0, -1), (0, 1))

        while min_heap:
            h, r, c = heapq.heappop(min_heap)
            for dr, dc in directions:
                nr, nc = r + dr, c + dc
                if 0 <= nr < m and 0 <= nc < n and not visited[nr][nc]:
                    visited[nr][nc] = True
                    if heightMap[nr][nc] < h:
                        water += h - heightMap[nr][nc]
                    heapq.heappush(min_heap, (max(h, heightMap[nr][nc]), nr, nc))

        return water
```

```java
class Solution {
    public int trapRainWater(int[][] heightMap) {
        int m = heightMap.length, n = heightMap[0].length;
        if (m < 3 || n < 3) return 0;

        boolean[][] visited = new boolean[m][n];
        PriorityQueue<int[]> minHeap = new PriorityQueue<>((a, b) -> Integer.compare(a[0], b[0]));

        for (int r = 0; r < m; r++) {
            for (int c = 0; c < n; c++) {
                if (r == 0 || r == m - 1 || c == 0 || c == n - 1) {
                    visited[r][c] = true;
                    minHeap.offer(new int[] { heightMap[r][c], r, c });
                }
            }
        }

        int water = 0;
        int[][] dirs = { { -1, 0 }, { 1, 0 }, { 0, -1 }, { 0, 1 } };

        while (!minHeap.isEmpty()) {
            int[] curr = minHeap.poll();
            int h = curr[0], r = curr[1], c = curr[2];
            for (int[] d : dirs) {
                int nr = r + d[0], nc = c + d[1];
                if (nr >= 0 && nr < m && nc >= 0 && nc < n && !visited[nr][nc]) {
                    visited[nr][nc] = true;
                    if (heightMap[nr][nc] < h) {
                        water += h - heightMap[nr][nc];
                    }
                    minHeap.offer(new int[] { Math.max(h, heightMap[nr][nc]), nr, nc });
                }
            }
        }

        return water;
    }
}
```

```cpp
class Solution {
public:
    int trapRainWater(vector<vector<int>>& heightMap) {
        int m = heightMap.size(), n = heightMap[0].size();
        if (m < 3 || n < 3) return 0;

        vector<vector<bool>> visited(m, vector<bool>(n, false));
        priority_queue<array<int, 3>, vector<array<int, 3>>, greater<array<int, 3>>> minHeap;

        for (int r = 0; r < m; r++) {
            for (int c = 0; c < n; c++) {
                if (r == 0 || r == m - 1 || c == 0 || c == n - 1) {
                    visited[r][c] = true;
                    minHeap.push({heightMap[r][c], r, c});
                }
            }
        }

        int water = 0;
        int dirs[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};

        while (!minHeap.empty()) {
            auto [h, r, c] = minHeap.top();
            minHeap.pop();
            for (auto& d : dirs) {
                int nr = r + d[0], nc = c + d[1];
                if (nr >= 0 && nr < m && nc >= 0 && nc < n && !visited[nr][nc]) {
                    visited[nr][nc] = true;
                    if (heightMap[nr][nc] < h) {
                        water += h - heightMap[nr][nc];
                    }
                    minHeap.push({max(h, heightMap[nr][nc]), nr, nc});
                }
            }
        }

        return water;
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
     * @param {number[][]} heightMap
     * @return {number}
     */
    trapRainWater(heightMap) {
        const m = heightMap.length;
        const n = heightMap[0].length;
        if (m < 3 || n < 3) return 0;

        const visited = Array.from({ length: m }, () => new Uint8Array(n));
        const minHeap = new MinHeap();

        for (let r = 0; r < m; r++) {
            for (let c = 0; c < n; c++) {
                if (r === 0 || r === m - 1 || c === 0 || c === n - 1) {
                    visited[r][c] = 1;
                    minHeap.push([heightMap[r][c], r, c]);
                }
            }
        }

        let water = 0;
        const dirs = [
            [-1, 0],
            [1, 0],
            [0, -1],
            [0, 1],
        ];

        while (minHeap.size > 0) {
            const [h, r, c] = minHeap.pop();
            for (const [dr, dc] of dirs) {
                const nr = r + dr;
                const nc = c + dc;
                if (nr >= 0 && nr < m && nc >= 0 && nc < n && !visited[nr][nc]) {
                    visited[nr][nc] = 1;
                    if (heightMap[nr][nc] < h) {
                        water += h - heightMap[nr][nc];
                    }
                    minHeap.push([Math.max(h, heightMap[nr][nc]), nr, nc]);
                }
            }
        }

        return water;
    }
}
```

```csharp
public class Solution {
    public int TrapRainWater(int[][] heightMap) {
        int m = heightMap.Length, n = heightMap[0].Length;
        if (m < 3 || n < 3) return 0;

        bool[,] visited = new bool[m, n];
        var minHeap = new PriorityQueue<(int r, int c), int>();

        for (int r = 0; r < m; r++) {
            for (int c = 0; c < n; c++) {
                if (r == 0 || r == m - 1 || c == 0 || c == n - 1) {
                    visited[r, c] = true;
                    minHeap.Enqueue((r, c), heightMap[r][c]);
                }
            }
        }

        int water = 0;
        int[] dr = { -1, 1, 0, 0 };
        int[] dc = { 0, 0, -1, 1 };

        while (minHeap.TryDequeue(out var cell, out int h)) {
            int r = cell.r, c = cell.c;
            for (int d = 0; d < 4; d++) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr >= 0 && nr < m && nc >= 0 && nc < n && !visited[nr, nc]) {
                    visited[nr, nc] = true;
                    if (heightMap[nr][nc] < h) {
                        water += h - heightMap[nr][nc];
                    }
                    minHeap.Enqueue((nr, nc), Math.Max(h, heightMap[nr][nc]));
                }
            }
        }

        return water;
    }
}
```

```go
type cellHeap [][3]int

func (h *cellHeap) push(item [3]int) {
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

func (h *cellHeap) pop() [3]int {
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

func trapRainWater(heightMap [][]int) int {
    m, n := len(heightMap), len(heightMap[0])
    if m < 3 || n < 3 {
        return 0
    }

    visited := make([][]bool, m)
    for r := range visited {
        visited[r] = make([]bool, n)
    }

    minHeap := &cellHeap{}
    for r := 0; r < m; r++ {
        for c := 0; c < n; c++ {
            if r == 0 || r == m-1 || c == 0 || c == n-1 {
                visited[r][c] = true
                minHeap.push([3]int{heightMap[r][c], r, c})
            }
        }
    }

    water := 0
    dirs := [4][2]int{{-1, 0}, {1, 0}, {0, -1}, {0, 1}}

    for len(*minHeap) > 0 {
        curr := minHeap.pop()
        h, r, c := curr[0], curr[1], curr[2]
        for _, d := range dirs {
            nr, nc := r+d[0], c+d[1]
            if nr >= 0 && nr < m && nc >= 0 && nc < n && !visited[nr][nc] {
                visited[nr][nc] = true
                nh := heightMap[nr][nc]
                if nh < h {
                    water += h - nh
                    nh = h
                }
                minHeap.push([3]int{nh, nr, nc})
            }
        }
    }

    return water
}
```

```kotlin
class Solution {
    fun trapRainWater(heightMap: Array<IntArray>): Int {
        val m = heightMap.size
        val n = heightMap[0].size
        if (m < 3 || n < 3) return 0

        val visited = Array(m) { BooleanArray(n) }
        val minHeap = java.util.PriorityQueue<IntArray>(compareBy { it[0] })

        for (r in 0 until m) {
            for (c in 0 until n) {
                if (r == 0 || r == m - 1 || c == 0 || c == n - 1) {
                    visited[r][c] = true
                    minHeap.offer(intArrayOf(heightMap[r][c], r, c))
                }
            }
        }

        var water = 0
        val dr = intArrayOf(-1, 1, 0, 0)
        val dc = intArrayOf(0, 0, -1, 1)

        while (minHeap.isNotEmpty()) {
            val curr = minHeap.poll()
            val h = curr[0]
            val r = curr[1]
            val c = curr[2]
            for (d in 0..3) {
                val nr = r + dr[d]
                val nc = c + dc[d]
                if (nr in 0 until m && nc in 0 until n && !visited[nr][nc]) {
                    visited[nr][nc] = true
                    if (heightMap[nr][nc] < h) {
                        water += h - heightMap[nr][nc]
                    }
                    minHeap.offer(intArrayOf(maxOf(h, heightMap[nr][nc]), nr, nc))
                }
            }
        }

        return water
    }
}
```

```swift
class Solution {
    private struct MinHeap {
        private var heap: [(Int, Int, Int)] = []

        var isEmpty: Bool { heap.isEmpty }

        mutating func push(_ item: (Int, Int, Int)) {
            heap.append(item)
            var i = heap.count - 1
            while i > 0 {
                let p = (i - 1) / 2
                if heap[p].0 <= heap[i].0 { break }
                heap.swapAt(p, i)
                i = p
            }
        }

        mutating func pop() -> (Int, Int, Int) {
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

    func trapRainWater(_ heightMap: [[Int]]) -> Int {
        let m = heightMap.count
        let n = heightMap[0].count
        if m < 3 || n < 3 { return 0 }

        var visited = Array(repeating: Array(repeating: false, count: n), count: m)
        var minHeap = MinHeap()

        for r in 0..<m {
            for c in 0..<n {
                if r == 0 || r == m - 1 || c == 0 || c == n - 1 {
                    visited[r][c] = true
                    minHeap.push((heightMap[r][c], r, c))
                }
            }
        }

        var water = 0
        let dr = [-1, 1, 0, 0]
        let dc = [0, 0, -1, 1]

        while !minHeap.isEmpty {
            let (h, r, c) = minHeap.pop()
            for d in 0..<4 {
                let nr = r + dr[d]
                let nc = c + dc[d]
                if nr >= 0 && nr < m && nc >= 0 && nc < n && !visited[nr][nc] {
                    visited[nr][nc] = true
                    if heightMap[nr][nc] < h {
                        water += h - heightMap[nr][nc]
                    }
                    minHeap.push((max(h, heightMap[nr][nc]), nr, nc))
                }
            }
        }

        return water
    }
}
```

```rust
impl Solution {
    pub fn trap_rain_water(height_map: Vec<Vec<i32>>) -> i32 {
        let m = height_map.len();
        let n = height_map[0].len();
        if m < 3 || n < 3 {
            return 0;
        }

        let mut visited = vec![vec![false; n]; m];
        let mut min_heap = BinaryHeap::new();

        for r in 0..m {
            for c in 0..n {
                if r == 0 || r == m - 1 || c == 0 || c == n - 1 {
                    visited[r][c] = true;
                    min_heap.push(std::cmp::Reverse((height_map[r][c], r, c)));
                }
            }
        }

        let mut water = 0;
        let dirs = [(-1i32, 0i32), (1, 0), (0, -1), (0, 1)];

        while let Some(std::cmp::Reverse((h, r, c))) = min_heap.pop() {
            for (dr, dc) in dirs {
                let nr = r as i32 + dr;
                let nc = c as i32 + dc;
                if nr >= 0 && nr < m as i32 && nc >= 0 && nc < n as i32 {
                    let (nr, nc) = (nr as usize, nc as usize);
                    if !visited[nr][nc] {
                        visited[nr][nc] = true;
                        if height_map[nr][nc] < h {
                            water += h - height_map[nr][nc];
                        }
                        min_heap.push(std::cmp::Reverse((h.max(height_map[nr][nc]), nr, nc)));
                    }
                }
            }
        }

        water
    }
}
```

```typescript
class MinHeap {
    private heap: [number, number, number][] = [];

    push(item: [number, number, number]): void {
        this.heap.push(item);
        let i = this.heap.length - 1;
        while (i > 0) {
            const p = (i - 1) >> 1;
            if (this.heap[p][0] <= this.heap[i][0]) break;
            [this.heap[p], this.heap[i]] = [this.heap[i], this.heap[p]];
            i = p;
        }
    }

    pop(): [number, number, number] {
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
     * @param {number[][]} heightMap
     * @return {number}
     */
    trapRainWater(heightMap: number[][]): number {
        const m = heightMap.length;
        const n = heightMap[0].length;
        if (m < 3 || n < 3) return 0;

        const visited = Array.from({ length: m }, () => new Uint8Array(n));
        const minHeap = new MinHeap();

        for (let r = 0; r < m; r++) {
            for (let c = 0; c < n; c++) {
                if (r === 0 || r === m - 1 || c === 0 || c === n - 1) {
                    visited[r][c] = 1;
                    minHeap.push([heightMap[r][c], r, c]);
                }
            }
        }

        let water = 0;
        const dirs = [
            [-1, 0],
            [1, 0],
            [0, -1],
            [0, 1],
        ];

        while (minHeap.size > 0) {
            const [h, r, c] = minHeap.pop();
            for (const [dr, dc] of dirs) {
                const nr = r + dr;
                const nc = c + dc;
                if (nr >= 0 && nr < m && nc >= 0 && nc < n && !visited[nr][nc]) {
                    visited[nr][nc] = 1;
                    if (heightMap[nr][nc] < h) {
                        water += h - heightMap[nr][nc];
                    }
                    minHeap.push([Math.max(h, heightMap[nr][nc]), nr, nc]);
                }
            }
        }

        return water;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \cdot n \log(m \cdot n))$
- Space complexity: $O(m \cdot n)$

> Where $m$ is the number of rows and $n$ is the number of columns in `heightMap`.

---

## 2. Bucket Queue (Dial's Algorithm)

### Intuition

Notice from the constraints that cell elevations are bounded integers between `0` and `20000`. Because every cell's effective water level is also an integer in `[0, maxH]` (where `maxH` is the maximum elevation in `heightMap`), we can replace the binary min-heap with an array of buckets indexed directly by height.

Sweeping `h` upward from `0` to `maxH` processes boundary cells in the exact same non-decreasing order as the min-heap, but each push and pop takes $O(1)$ time instead of $O(\log(m \cdot n))$. Whenever an unvisited neighbor has elevation `<= h`, it is added to bucket `h` and processed immediately in the current level; otherwise it is placed into a higher bucket for later.

### Algorithm

1. If `m < 3` or `n < 3`, return `0`.
2. Scan `heightMap` to find the maximum elevation `maxH`.
3. Create `buckets` of size `maxH + 1` (each storing flattened cell indices `r * n + c`) and a `visited` array of size `m * n`.
4. Insert every outer-border cell `(r, c)` into `buckets[heightMap[r][c]]` and mark it visited.
5. Initialize `water = 0`. For each height `h` from `0` to `maxH`:
   - While `buckets[h]` is non-empty:
     - Pop a cell index `idx` and decode `r = idx / n`, `c = idx % n`.
     - For each 4-directional neighbor `(nr, nc)` in bounds and unvisited:
       - Mark `nr * n + nc` as visited.
       - If `heightMap[nr][nc] < h`, add `h - heightMap[nr][nc]` to `water`.
       - Append `nr * n + nc` to `buckets[max(h, heightMap[nr][nc])]`.
6. Return `water`.

::tabs-start

```python
class Solution:
    def trapRainWater(self, heightMap: List[List[int]]) -> int:
        m, n = len(heightMap), len(heightMap[0])
        if m < 3 or n < 3:
            return 0

        max_h = max(max(row) for row in heightMap)
        buckets = [[] for _ in range(max_h + 1)]
        visited = [False] * (m * n)

        for r in range(m):
            for c in range(n):
                if r == 0 or r == m - 1 or c == 0 or c == n - 1:
                    idx = r * n + c
                    visited[idx] = True
                    buckets[heightMap[r][c]].append(idx)

        water = 0
        directions = ((-1, 0), (1, 0), (0, -1), (0, 1))

        for h in range(max_h + 1):
            bucket = buckets[h]
            while bucket:
                idx = bucket.pop()
                r, c = divmod(idx, n)
                for dr, dc in directions:
                    nr, nc = r + dr, c + dc
                    if 0 <= nr < m and 0 <= nc < n:
                        nidx = nr * n + nc
                        if not visited[nidx]:
                            visited[nidx] = True
                            nh = heightMap[nr][nc]
                            if nh < h:
                                water += h - nh
                                bucket.append(nidx)
                            else:
                                buckets[nh].append(nidx)

        return water
```

```java
class Solution {
    public int trapRainWater(int[][] heightMap) {
        int m = heightMap.length, n = heightMap[0].length;
        if (m < 3 || n < 3) return 0;

        int maxH = 0;
        for (int[] row : heightMap) {
            for (int v : row) {
                if (v > maxH) maxH = v;
            }
        }

        List<Integer>[] buckets = new ArrayList[maxH + 1];
        for (int i = 0; i <= maxH; i++) {
            buckets[i] = new ArrayList<>();
        }
        boolean[] visited = new boolean[m * n];

        for (int r = 0; r < m; r++) {
            for (int c = 0; c < n; c++) {
                if (r == 0 || r == m - 1 || c == 0 || c == n - 1) {
                    int idx = r * n + c;
                    visited[idx] = true;
                    buckets[heightMap[r][c]].add(idx);
                }
            }
        }

        int water = 0;
        int[] dr = { -1, 1, 0, 0 };
        int[] dc = { 0, 0, -1, 1 };

        for (int h = 0; h <= maxH; h++) {
            List<Integer> bucket = buckets[h];
            while (!bucket.isEmpty()) {
                int idx = bucket.remove(bucket.size() - 1);
                int r = idx / n, c = idx % n;
                for (int d = 0; d < 4; d++) {
                    int nr = r + dr[d], nc = c + dc[d];
                    if (nr >= 0 && nr < m && nc >= 0 && nc < n) {
                        int nidx = nr * n + nc;
                        if (!visited[nidx]) {
                            visited[nidx] = true;
                            int nh = heightMap[nr][nc];
                            if (nh < h) {
                                water += h - nh;
                                bucket.add(nidx);
                            } else {
                                buckets[nh].add(nidx);
                            }
                        }
                    }
                }
            }
        }

        return water;
    }
}
```

```cpp
class Solution {
public:
    int trapRainWater(vector<vector<int>>& heightMap) {
        int m = heightMap.size(), n = heightMap[0].size();
        if (m < 3 || n < 3) return 0;

        int maxH = 0;
        for (const auto& row : heightMap) {
            for (int v : row) {
                maxH = max(maxH, v);
            }
        }

        vector<vector<int>> buckets(maxH + 1);
        vector<bool> visited(m * n, false);

        for (int r = 0; r < m; r++) {
            for (int c = 0; c < n; c++) {
                if (r == 0 || r == m - 1 || c == 0 || c == n - 1) {
                    int idx = r * n + c;
                    visited[idx] = true;
                    buckets[heightMap[r][c]].push_back(idx);
                }
            }
        }

        int water = 0;
        int dr[4] = {-1, 1, 0, 0};
        int dc[4] = {0, 0, -1, 1};

        for (int h = 0; h <= maxH; h++) {
            while (!buckets[h].empty()) {
                int idx = buckets[h].back();
                buckets[h].pop_back();
                int r = idx / n, c = idx % n;
                for (int d = 0; d < 4; d++) {
                    int nr = r + dr[d], nc = c + dc[d];
                    if (nr >= 0 && nr < m && nc >= 0 && nc < n) {
                        int nidx = nr * n + nc;
                        if (!visited[nidx]) {
                            visited[nidx] = true;
                            int nh = heightMap[nr][nc];
                            if (nh < h) {
                                water += h - nh;
                                buckets[h].push_back(nidx);
                            } else {
                                buckets[nh].push_back(nidx);
                            }
                        }
                    }
                }
            }
        }

        return water;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} heightMap
     * @return {number}
     */
    trapRainWater(heightMap) {
        const m = heightMap.length;
        const n = heightMap[0].length;
        if (m < 3 || n < 3) return 0;

        let maxH = 0;
        for (let r = 0; r < m; r++) {
            for (let c = 0; c < n; c++) {
                if (heightMap[r][c] > maxH) maxH = heightMap[r][c];
            }
        }

        const buckets = Array.from({ length: maxH + 1 }, () => []);
        const visited = new Uint8Array(m * n);

        for (let r = 0; r < m; r++) {
            for (let c = 0; c < n; c++) {
                if (r === 0 || r === m - 1 || c === 0 || c === n - 1) {
                    const idx = r * n + c;
                    visited[idx] = 1;
                    buckets[heightMap[r][c]].push(idx);
                }
            }
        }

        let water = 0;
        const dr = [-1, 1, 0, 0];
        const dc = [0, 0, -1, 1];

        for (let h = 0; h <= maxH; h++) {
            const bucket = buckets[h];
            while (bucket.length > 0) {
                const idx = bucket.pop();
                const r = Math.floor(idx / n);
                const c = idx % n;
                for (let d = 0; d < 4; d++) {
                    const nr = r + dr[d];
                    const nc = c + dc[d];
                    if (nr >= 0 && nr < m && nc >= 0 && nc < n) {
                        const nidx = nr * n + nc;
                        if (!visited[nidx]) {
                            visited[nidx] = 1;
                            const nh = heightMap[nr][nc];
                            if (nh < h) {
                                water += h - nh;
                                bucket.push(nidx);
                            } else {
                                buckets[nh].push(nidx);
                            }
                        }
                    }
                }
            }
        }

        return water;
    }
}
```

```csharp
public class Solution {
    public int TrapRainWater(int[][] heightMap) {
        int m = heightMap.Length, n = heightMap[0].Length;
        if (m < 3 || n < 3) return 0;

        int maxH = 0;
        for (int r = 0; r < m; r++) {
            for (int c = 0; c < n; c++) {
                if (heightMap[r][c] > maxH) maxH = heightMap[r][c];
            }
        }

        List<int>[] buckets = new List<int>[maxH + 1];
        for (int i = 0; i <= maxH; i++) {
            buckets[i] = new List<int>();
        }
        bool[] visited = new bool[m * n];

        for (int r = 0; r < m; r++) {
            for (int c = 0; c < n; c++) {
                if (r == 0 || r == m - 1 || c == 0 || c == n - 1) {
                    int idx = r * n + c;
                    visited[idx] = true;
                    buckets[heightMap[r][c]].Add(idx);
                }
            }
        }

        int water = 0;
        int[] dr = { -1, 1, 0, 0 };
        int[] dc = { 0, 0, -1, 1 };

        for (int h = 0; h <= maxH; h++) {
            List<int> bucket = buckets[h];
            while (bucket.Count > 0) {
                int idx = bucket[bucket.Count - 1];
                bucket.RemoveAt(bucket.Count - 1);
                int r = idx / n, c = idx % n;
                for (int d = 0; d < 4; d++) {
                    int nr = r + dr[d], nc = c + dc[d];
                    if (nr >= 0 && nr < m && nc >= 0 && nc < n) {
                        int nidx = nr * n + nc;
                        if (!visited[nidx]) {
                            visited[nidx] = true;
                            int nh = heightMap[nr][nc];
                            if (nh < h) {
                                water += h - nh;
                                bucket.Add(nidx);
                            } else {
                                buckets[nh].Add(nidx);
                            }
                        }
                    }
                }
            }
        }

        return water;
    }
}
```

```go
func trapRainWater(heightMap [][]int) int {
    m, n := len(heightMap), len(heightMap[0])
    if m < 3 || n < 3 {
        return 0
    }

    maxH := 0
    for r := 0; r < m; r++ {
        for c := 0; c < n; c++ {
            if heightMap[r][c] > maxH {
                maxH = heightMap[r][c]
            }
        }
    }

    buckets := make([][]int, maxH+1)
    visited := make([]bool, m*n)

    for r := 0; r < m; r++ {
        for c := 0; c < n; c++ {
            if r == 0 || r == m-1 || c == 0 || c == n-1 {
                idx := r*n + c
                visited[idx] = true
                buckets[heightMap[r][c]] = append(buckets[heightMap[r][c]], idx)
            }
        }
    }

    water := 0
    dr := [4]int{-1, 1, 0, 0}
    dc := [4]int{0, 0, -1, 1}

    for h := 0; h <= maxH; h++ {
        for len(buckets[h]) > 0 {
            last := len(buckets[h]) - 1
            idx := buckets[h][last]
            buckets[h] = buckets[h][:last]
            r, c := idx/n, idx%n
            for d := 0; d < 4; d++ {
                nr, nc := r+dr[d], c+dc[d]
                if nr >= 0 && nr < m && nc >= 0 && nc < n {
                    nidx := nr*n + nc
                    if !visited[nidx] {
                        visited[nidx] = true
                        nh := heightMap[nr][nc]
                        if nh < h {
                            water += h - nh
                            buckets[h] = append(buckets[h], nidx)
                        } else {
                            buckets[nh] = append(buckets[nh], nidx)
                        }
                    }
                }
            }
        }
    }

    return water
}
```

```kotlin
class Solution {
    fun trapRainWater(heightMap: Array<IntArray>): Int {
        val m = heightMap.size
        val n = heightMap[0].size
        if (m < 3 || n < 3) return 0

        var maxH = 0
        for (row in heightMap) {
            for (v in row) {
                if (v > maxH) maxH = v
            }
        }

        val buckets = Array(maxH + 1) { ArrayList<Int>() }
        val visited = BooleanArray(m * n)

        for (r in 0 until m) {
            for (c in 0 until n) {
                if (r == 0 || r == m - 1 || c == 0 || c == n - 1) {
                    val idx = r * n + c
                    visited[idx] = true
                    buckets[heightMap[r][c]].add(idx)
                }
            }
        }

        var water = 0
        val dr = intArrayOf(-1, 1, 0, 0)
        val dc = intArrayOf(0, 0, -1, 1)

        for (h in 0..maxH) {
            val bucket = buckets[h]
            while (bucket.isNotEmpty()) {
                val idx = bucket.removeAt(bucket.lastIndex)
                val r = idx / n
                val c = idx % n
                for (d in 0..3) {
                    val nr = r + dr[d]
                    val nc = c + dc[d]
                    if (nr in 0 until m && nc in 0 until n) {
                        val nidx = nr * n + nc
                        if (!visited[nidx]) {
                            visited[nidx] = true
                            val nh = heightMap[nr][nc]
                            if (nh < h) {
                                water += h - nh
                                bucket.add(nidx)
                            } else {
                                buckets[nh].add(nidx)
                            }
                        }
                    }
                }
            }
        }

        return water
    }
}
```

```swift
class Solution {
    func trapRainWater(_ heightMap: [[Int]]) -> Int {
        let m = heightMap.count
        let n = heightMap[0].count
        if m < 3 || n < 3 { return 0 }

        var maxH = 0
        for r in 0..<m {
            for c in 0..<n {
                if heightMap[r][c] > maxH { maxH = heightMap[r][c] }
            }
        }

        var buckets = Array(repeating: [Int](), count: maxH + 1)
        var visited = Array(repeating: false, count: m * n)

        for r in 0..<m {
            for c in 0..<n {
                if r == 0 || r == m - 1 || c == 0 || c == n - 1 {
                    let idx = r * n + c
                    visited[idx] = true
                    buckets[heightMap[r][c]].append(idx)
                }
            }
        }

        var water = 0
        let dr = [-1, 1, 0, 0]
        let dc = [0, 0, -1, 1]

        for h in 0...maxH {
            while let idx = buckets[h].popLast() {
                let r = idx / n
                let c = idx % n
                for d in 0..<4 {
                    let nr = r + dr[d]
                    let nc = c + dc[d]
                    if nr >= 0 && nr < m && nc >= 0 && nc < n {
                        let nidx = nr * n + nc
                        if !visited[nidx] {
                            visited[nidx] = true
                            let nh = heightMap[nr][nc]
                            if nh < h {
                                water += h - nh
                                buckets[h].append(nidx)
                            } else {
                                buckets[nh].append(nidx)
                            }
                        }
                    }
                }
            }
        }

        return water
    }
}
```

```rust
impl Solution {
    pub fn trap_rain_water(height_map: Vec<Vec<i32>>) -> i32 {
        let m = height_map.len();
        let n = height_map[0].len();
        if m < 3 || n < 3 {
            return 0;
        }

        let mut max_h = 0usize;
        for row in &height_map {
            for &v in row {
                max_h = max_h.max(v as usize);
            }
        }

        let mut buckets = vec![vec![]; max_h + 1];
        let mut visited = vec![false; m * n];

        for r in 0..m {
            for c in 0..n {
                if r == 0 || r == m - 1 || c == 0 || c == n - 1 {
                    let idx = r * n + c;
                    visited[idx] = true;
                    buckets[height_map[r][c] as usize].push(idx);
                }
            }
        }

        let mut water = 0usize;
        let dirs = [(-1i32, 0i32), (1, 0), (0, -1), (0, 1)];

        for h in 0..=max_h {
            while let Some(idx) = buckets[h].pop() {
                let r = idx / n;
                let c = idx % n;
                for (dr, dc) in dirs {
                    let nr = r as i32 + dr;
                    let nc = c as i32 + dc;
                    if nr >= 0 && nr < m as i32 && nc >= 0 && nc < n as i32 {
                        let (nr, nc) = (nr as usize, nc as usize);
                        let nidx = nr * n + nc;
                        if !visited[nidx] {
                            visited[nidx] = true;
                            let nh = height_map[nr][nc] as usize;
                            if nh < h {
                                water += h - nh;
                                buckets[h].push(nidx);
                            } else {
                                buckets[nh].push(nidx);
                            }
                        }
                    }
                }
            }
        }

        water as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} heightMap
     * @return {number}
     */
    trapRainWater(heightMap: number[][]): number {
        const m = heightMap.length;
        const n = heightMap[0].length;
        if (m < 3 || n < 3) return 0;

        let maxH = 0;
        for (let r = 0; r < m; r++) {
            for (let c = 0; c < n; c++) {
                if (heightMap[r][c] > maxH) maxH = heightMap[r][c];
            }
        }

        const buckets: number[][] = Array.from({ length: maxH + 1 }, () => []);
        const visited = new Uint8Array(m * n);

        for (let r = 0; r < m; r++) {
            for (let c = 0; c < n; c++) {
                if (r === 0 || r === m - 1 || c === 0 || c === n - 1) {
                    const idx = r * n + c;
                    visited[idx] = 1;
                    buckets[heightMap[r][c]].push(idx);
                }
            }
        }

        let water = 0;
        const dr = [-1, 1, 0, 0];
        const dc = [0, 0, -1, 1];

        for (let h = 0; h <= maxH; h++) {
            const bucket = buckets[h];
            while (bucket.length > 0) {
                const idx = bucket.pop()!;
                const r = Math.floor(idx / n);
                const c = idx % n;
                for (let d = 0; d < 4; d++) {
                    const nr = r + dr[d];
                    const nc = c + dc[d];
                    if (nr >= 0 && nr < m && nc >= 0 && nc < n) {
                        const nidx = nr * n + nc;
                        if (!visited[nidx]) {
                            visited[nidx] = 1;
                            const nh = heightMap[nr][nc];
                            if (nh < h) {
                                water += h - nh;
                                bucket.push(nidx);
                            } else {
                                buckets[nh].push(nidx);
                            }
                        }
                    }
                }
            }
        }

        return water;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \cdot n + H)$
- Space complexity: $O(m \cdot n + H)$

> Where $m$ is the number of rows, $n$ is the number of columns, and $H$ is the maximum height in `heightMap` (at most $20000$).

---

## Common Pitfalls

### Computing Independent Row and Column Maximums

A frequent mistake is adapting the 1D Trapping Rain Water formula by taking `min(rowMaxLeft, rowMaxRight, colMaxTop, colMaxBottom) - heightMap[r][c]`. That fails in 2D because water can snake around taller walls through a curved, lower-elevation path to escape off the border.

### Pushing Original Elevation Instead of Effective Water Level

When a lower neighbor `(nr, nc)` traps water up to boundary height `h`, its surface is now at height `h`, not `heightMap[nr][nc]`. Pushing `heightMap[nr][nc]` instead of `max(h, heightMap[nr][nc])` into the heap or bucket drops the water level for deeper neighbors and undercounts trapped water.

### Double-Adding Corner Cells to the Initial Boundary

When initializing the outer border with separate loops over the top/bottom rows and left/right columns, the four corner cells can be pushed twice if you forget to check `visited` or skip corners in the second loop. Looping over all cells and checking `r == 0 || r == m - 1 || c == 0 || c == n - 1` avoids duplicates cleanly.
