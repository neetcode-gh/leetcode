## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Grid Graph Traversal (BFS)** - Exploring 4-directional grid neighbors using a queue while tracking visited cells
- **Dijkstra's Algorithm** - Finding shortest paths in graphs with non-negative transitions using a min-heap
- **Binary Search on Answer** - Searching over a monotonic range of arrival times and validating each candidate
- **Parity Invariants on Grids** - Understanding how every orthogonal step flips the parity of `(r + c)` and the current time

---

## 1. Binary Search + Breadth First Search

### Intuition

First, notice that if both neighbors of the starting cell (`grid[0][1]` and `grid[1][0]`) are greater than `1`, we cannot make even the first move at time `1`, so the destination is unreachable and we immediately return `-1`. Otherwise, we can always bounce back and forth between `(0, 0)` and an accessible neighbor to burn time in increments of `2` seconds.

Every move flips the parity of `r + c`, so any valid arrival time `T` at `(m - 1, n - 1)` must have the same parity as `m - 1 + n - 1`. If we can reach the destination at time `T`, we can also reach it at `T + 2` by oscillating once at the start. To check whether a candidate time `T` is feasible, run a reverse BFS from `(m - 1, n - 1)` starting at time `T` and stepping backwards (`t - 1`) to any neighbor with `grid[nr][nc] <= t - 1`; reaching `(0, 0)` with non-negative time means we can burn any leftover even time at the start and follow the path forward.

### Algorithm

1. If `grid[0][1] > 1` and `grid[1][0] > 1`, return `-1`.
2. Let `parity = (m + n - 2) % 2`. Compute the search bounds over valid arrival times `T = 2 * k + parity`:
   - `loT = max(m + n - 2, grid[m - 1][n - 1])` (increment by `1` if its parity differs from `parity`).
   - `hiT = maxGrid + m * n` (increment by `1` if its parity differs from `parity`).
3. Binary search on `k` between `(loT - parity) / 2` and `(hiT - parity) / 2`:
   - For `target = 2 * mid + parity`, run a reverse BFS from `(m - 1, n - 1)` with remaining time `target`.
   - When expanding `(r, c)` at time `t`, if `(r, c) == (0, 0)` return `true`. If `t == 0`, do not expand further.
   - Push each unvisited neighbor `(nr, nc)` where `t - 1 >= grid[nr][nc]`.
4. Return the smallest feasible `target`.

::tabs-start

```python
class Solution:
    def minimumTime(self, grid: List[List[int]]) -> int:
        from collections import deque

        if grid[0][1] > 1 and grid[1][0] > 1:
            return -1

        rows, cols = len(grid), len(grid[0])
        parity = (rows + cols - 2) % 2
        max_val = max(max(row) for row in grid)

        lo_t = max(rows + cols - 2, grid[rows - 1][cols - 1])
        if lo_t % 2 != parity:
            lo_t += 1
        hi_t = max_val + rows * cols
        if hi_t % 2 != parity:
            hi_t += 1

        dirs = ((-1, 0), (1, 0), (0, -1), (0, 1))

        def can_reach(target: int) -> bool:
            visited = [[False] * cols for _ in range(rows)]
            visited[rows - 1][cols - 1] = True
            q = deque([(rows - 1, cols - 1, target)])
            while q:
                r, c, t = q.popleft()
                if r == 0 and c == 0:
                    return True
                if t == 0:
                    continue
                nt = t - 1
                for dr, dc in dirs:
                    nr, nc = r + dr, c + dc
                    if 0 <= nr < rows and 0 <= nc < cols and not visited[nr][nc] and nt >= grid[nr][nc]:
                        visited[nr][nc] = True
                        q.append((nr, nc, nt))
            return False

        lo, hi = (lo_t - parity) // 2, (hi_t - parity) // 2
        while lo < hi:
            mid = (lo + hi) // 2
            if can_reach(2 * mid + parity):
                hi = mid
            else:
                lo = mid + 1

        return 2 * lo + parity
```

```java
class Solution {
    public int minimumTime(int[][] grid) {
        if (grid[0][1] > 1 && grid[1][0] > 1) {
            return -1;
        }

        int rows = grid.length, cols = grid[0].length;
        int parity = (rows + cols - 2) % 2;
        int maxVal = 0;
        for (int[] row : grid) {
            for (int v : row) {
                maxVal = Math.max(maxVal, v);
            }
        }

        int loT = Math.max(rows + cols - 2, grid[rows - 1][cols - 1]);
        if (loT % 2 != parity) loT++;
        int hiT = maxVal + rows * cols;
        if (hiT % 2 != parity) hiT++;

        int lo = (loT - parity) / 2, hi = (hiT - parity) / 2;
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (canReach(grid, 2 * mid + parity)) {
                hi = mid;
            } else {
                lo = mid + 1;
            }
        }

        return 2 * lo + parity;
    }

    private boolean canReach(int[][] grid, int target) {
        int rows = grid.length, cols = grid[0].length;
        boolean[][] visited = new boolean[rows][cols];
        ArrayDeque<int[]> q = new ArrayDeque<>();
        visited[rows - 1][cols - 1] = true;
        q.offer(new int[]{rows - 1, cols - 1, target});
        int[] dr = {-1, 1, 0, 0}, dc = {0, 0, -1, 1};

        while (!q.isEmpty()) {
            int[] cur = q.poll();
            int r = cur[0], c = cur[1], t = cur[2];
            if (r == 0 && c == 0) return true;
            if (t == 0) continue;
            int nt = t - 1;
            for (int d = 0; d < 4; d++) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr >= 0 && nr < rows && nc >= 0 && nc < cols && !visited[nr][nc] && nt >= grid[nr][nc]) {
                    visited[nr][nc] = true;
                    q.offer(new int[]{nr, nc, nt});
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
    int minimumTime(vector<vector<int>>& grid) {
        if (grid[0][1] > 1 && grid[1][0] > 1) {
            return -1;
        }

        int rows = grid.size(), cols = grid[0].size();
        int parity = (rows + cols - 2) % 2;
        int maxVal = 0;
        for (const auto& row : grid) {
            for (int v : row) {
                maxVal = max(maxVal, v);
            }
        }

        int loT = max(rows + cols - 2, grid[rows - 1][cols - 1]);
        if (loT % 2 != parity) loT++;
        int hiT = maxVal + rows * cols;
        if (hiT % 2 != parity) hiT++;

        int dr[] = {-1, 1, 0, 0}, dc[] = {0, 0, -1, 1};
        auto canReach = [&](int target) -> bool {
            vector<uint8_t> visited(rows * cols, 0);
            queue<pair<int, int>> q;
            int start = (rows - 1) * cols + (cols - 1);
            visited[start] = 1;
            q.push({start, target});
            while (!q.empty()) {
                auto [pos, t] = q.front();
                q.pop();
                if (pos == 0) return true;
                if (t == 0) continue;
                int r = pos / cols, c = pos % cols, nt = t - 1;
                for (int d = 0; d < 4; d++) {
                    int nr = r + dr[d], nc = c + dc[d];
                    if (nr >= 0 && nr < rows && nc >= 0 && nc < cols) {
                        int npos = nr * cols + nc;
                        if (!visited[npos] && nt >= grid[nr][nc]) {
                            visited[npos] = 1;
                            q.push({npos, nt});
                        }
                    }
                }
            }
            return false;
        };

        int lo = (loT - parity) / 2, hi = (hiT - parity) / 2;
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (canReach(2 * mid + parity)) {
                hi = mid;
            } else {
                lo = mid + 1;
            }
        }

        return 2 * lo + parity;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} grid
     * @return {number}
     */
    minimumTime(grid) {
        if (grid[0][1] > 1 && grid[1][0] > 1) {
            return -1;
        }

        const rows = grid.length;
        const cols = grid[0].length;
        const size = rows * cols;
        const parity = (rows + cols - 2) % 2;

        let maxVal = 0;
        for (let r = 0; r < rows; r++) {
            for (let c = 0; c < cols; c++) {
                if (grid[r][c] > maxVal) maxVal = grid[r][c];
            }
        }

        let loT = Math.max(rows + cols - 2, grid[rows - 1][cols - 1]);
        if (loT % 2 !== parity) loT++;
        let hiT = maxVal + size;
        if (hiT % 2 !== parity) hiT++;

        const dr = [-1, 1, 0, 0];
        const dc = [0, 0, -1, 1];
        const qPos = new Int32Array(size);
        const qTime = new Int32Array(size);

        const canReach = (target) => {
            const visited = new Uint8Array(size);
            let head = 0, tail = 0;
            visited[size - 1] = 1;
            qPos[tail] = size - 1;
            qTime[tail++] = target;

            while (head < tail) {
                const pos = qPos[head];
                const t = qTime[head++];
                if (pos === 0) return true;
                if (t === 0) continue;
                const r = (pos / cols) | 0;
                const c = pos % cols;
                const nt = t - 1;
                for (let d = 0; d < 4; d++) {
                    const nr = r + dr[d];
                    const nc = c + dc[d];
                    if (nr >= 0 && nr < rows && nc >= 0 && nc < cols) {
                        const npos = nr * cols + nc;
                        if (!visited[npos] && nt >= grid[nr][nc]) {
                            visited[npos] = 1;
                            qPos[tail] = npos;
                            qTime[tail++] = nt;
                        }
                    }
                }
            }
            return false;
        };

        let lo = (loT - parity) >> 1;
        let hi = (hiT - parity) >> 1;
        while (lo < hi) {
            const mid = (lo + hi) >> 1;
            if (canReach(2 * mid + parity)) {
                hi = mid;
            } else {
                lo = mid + 1;
            }
        }

        return 2 * lo + parity;
    }
}
```

```csharp
public class Solution {
    public int MinimumTime(int[][] grid) {
        if (grid[0][1] > 1 && grid[1][0] > 1) {
            return -1;
        }

        int rows = grid.Length, cols = grid[0].Length;
        int parity = (rows + cols - 2) % 2;
        int maxVal = 0;
        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                if (grid[r][c] > maxVal) maxVal = grid[r][c];
            }
        }

        int loT = Math.Max(rows + cols - 2, grid[rows - 1][cols - 1]);
        if (loT % 2 != parity) loT++;
        int hiT = maxVal + rows * cols;
        if (hiT % 2 != parity) hiT++;

        int lo = (loT - parity) / 2, hi = (hiT - parity) / 2;
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (CanReach(grid, 2 * mid + parity)) {
                hi = mid;
            } else {
                lo = mid + 1;
            }
        }

        return 2 * lo + parity;
    }

    private bool CanReach(int[][] grid, int target) {
        int rows = grid.Length, cols = grid[0].Length;
        bool[,] visited = new bool[rows, cols];
        var q = new Queue<(int r, int c, int t)>();
        visited[rows - 1, cols - 1] = true;
        q.Enqueue((rows - 1, cols - 1, target));
        int[] dr = { -1, 1, 0, 0 }, dc = { 0, 0, -1, 1 };

        while (q.Count > 0) {
            var (r, c, t) = q.Dequeue();
            if (r == 0 && c == 0) return true;
            if (t == 0) continue;
            int nt = t - 1;
            for (int d = 0; d < 4; d++) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr >= 0 && nr < rows && nc >= 0 && nc < cols && !visited[nr, nc] && nt >= grid[nr][nc]) {
                    visited[nr, nc] = true;
                    q.Enqueue((nr, nc, nt));
                }
            }
        }

        return false;
    }
}
```

```go
func minimumTime(grid [][]int) int {
	if grid[0][1] > 1 && grid[1][0] > 1 {
		return -1
	}

	rows, cols := len(grid), len(grid[0])
	size := rows * cols
	parity := (rows + cols - 2) % 2
	maxVal := 0
	for r := 0; r < rows; r++ {
		for c := 0; c < cols; c++ {
			if grid[r][c] > maxVal {
				maxVal = grid[r][c]
			}
		}
	}

	loT := rows + cols - 2
	if grid[rows-1][cols-1] > loT {
		loT = grid[rows-1][cols-1]
	}
	if loT%2 != parity {
		loT++
	}
	hiT := maxVal + size
	if hiT%2 != parity {
		hiT++
	}

	dr := [4]int{-1, 1, 0, 0}
	dc := [4]int{0, 0, -1, 1}
	qPos := make([]int, size)
	qTime := make([]int, size)

	canReach := func(target int) bool {
		visited := make([]bool, size)
		head, tail := 0, 0
		visited[size-1] = true
		qPos[tail] = size - 1
		qTime[tail] = target
		tail++

		for head < tail {
			pos := qPos[head]
			t := qTime[head]
			head++
			if pos == 0 {
				return true
			}
			if t == 0 {
				continue
			}
			r, c, nt := pos/cols, pos%cols, t-1
			for d := 0; d < 4; d++ {
				nr, nc := r+dr[d], c+dc[d]
				if nr >= 0 && nr < rows && nc >= 0 && nc < cols {
					npos := nr*cols + nc
					if !visited[npos] && nt >= grid[nr][nc] {
						visited[npos] = true
						qPos[tail] = npos
						qTime[tail] = nt
						tail++
					}
				}
			}
		}
		return false
	}

	lo, hi := (loT-parity)/2, (hiT-parity)/2
	for lo < hi {
		mid := lo + (hi-lo)/2
		if canReach(2*mid + parity) {
			hi = mid
		} else {
			lo = mid + 1
		}
	}

	return 2*lo + parity
}
```

```kotlin
class Solution {
    fun minimumTime(grid: Array<IntArray>): Int {
        if (grid[0][1] > 1 && grid[1][0] > 1) {
            return -1
        }

        val rows = grid.size
        val cols = grid[0].size
        val size = rows * cols
        val parity = (rows + cols - 2) % 2
        var maxVal = 0
        for (row in grid) {
            for (v in row) {
                if (v > maxVal) maxVal = v
            }
        }

        var loT = maxOf(rows + cols - 2, grid[rows - 1][cols - 1])
        if (loT % 2 != parity) loT++
        var hiT = maxVal + size
        if (hiT % 2 != parity) hiT++

        val dr = intArrayOf(-1, 1, 0, 0)
        val dc = intArrayOf(0, 0, -1, 1)
        val qPos = IntArray(size)
        val qTime = IntArray(size)

        fun canReach(target: Int): Boolean {
            val visited = BooleanArray(size)
            var head = 0
            var tail = 0
            visited[size - 1] = true
            qPos[tail] = size - 1
            qTime[tail++] = target

            while (head < tail) {
                val pos = qPos[head]
                val t = qTime[head++]
                if (pos == 0) return true
                if (t == 0) continue
                val r = pos / cols
                val c = pos % cols
                val nt = t - 1
                for (d in 0 until 4) {
                    val nr = r + dr[d]
                    val nc = c + dc[d]
                    if (nr in 0 until rows && nc in 0 until cols) {
                        val npos = nr * cols + nc
                        if (!visited[npos] && nt >= grid[nr][nc]) {
                            visited[npos] = true
                            qPos[tail] = npos
                            qTime[tail++] = nt
                        }
                    }
                }
            }
            return false
        }

        var lo = (loT - parity) / 2
        var hi = (hiT - parity) / 2
        while (lo < hi) {
            val mid = lo + (hi - lo) / 2
            if (canReach(2 * mid + parity)) {
                hi = mid
            } else {
                lo = mid + 1
            }
        }

        return 2 * lo + parity
    }
}
```

```swift
class Solution {
    func minimumTime(_ grid: [[Int]]) -> Int {
        if grid[0][1] > 1 && grid[1][0] > 1 {
            return -1
        }

        let rows = grid.count
        let cols = grid[0].count
        let size = rows * cols
        let parity = (rows + cols - 2) % 2
        var maxVal = 0
        for row in grid {
            for v in row {
                if v > maxVal { maxVal = v }
            }
        }

        var loT = max(rows + cols - 2, grid[rows - 1][cols - 1])
        if loT % 2 != parity { loT += 1 }
        var hiT = maxVal + size
        if hiT % 2 != parity { hiT += 1 }

        let dr = [-1, 1, 0, 0]
        let dc = [0, 0, -1, 1]

        func canReach(_ target: Int) -> Bool {
            var visited = Array(repeating: false, count: size)
            var qPos = [Int](repeating: 0, count: size)
            var qTime = [Int](repeating: 0, count: size)
            var head = 0
            var tail = 0
            visited[size - 1] = true
            qPos[tail] = size - 1
            qTime[tail] = target
            tail += 1

            while head < tail {
                let pos = qPos[head]
                let t = qTime[head]
                head += 1
                if pos == 0 { return true }
                if t == 0 { continue }
                let r = pos / cols
                let c = pos % cols
                let nt = t - 1
                for d in 0..<4 {
                    let nr = r + dr[d]
                    let nc = c + dc[d]
                    if nr >= 0 && nr < rows && nc >= 0 && nc < cols {
                        let npos = nr * cols + nc
                        if !visited[npos] && nt >= grid[nr][nc] {
                            visited[npos] = true
                            qPos[tail] = npos
                            qTime[tail] = nt
                            tail += 1
                        }
                    }
                }
            }
            return false
        }

        var lo = (loT - parity) / 2
        var hi = (hiT - parity) / 2
        while lo < hi {
            let mid = lo + (hi - lo) / 2
            if canReach(2 * mid + parity) {
                hi = mid
            } else {
                lo = mid + 1
            }
        }

        return 2 * lo + parity
    }
}
```

```rust
impl Solution {
    pub fn minimum_time(grid: Vec<Vec<i32>>) -> i32 {
        if grid[0][1] > 1 && grid[1][0] > 1 {
            return -1;
        }

        let rows = grid.len();
        let cols = grid[0].len();
        let size = rows * cols;
        let parity = ((rows + cols - 2) % 2) as i32;

        let mut max_val = 0;
        for row in &grid {
            for &v in row {
                max_val = max_val.max(v);
            }
        }

        let mut lo_t = ((rows + cols - 2) as i32).max(grid[rows - 1][cols - 1]);
        if lo_t % 2 != parity {
            lo_t += 1;
        }
        let mut hi_t = max_val + size as i32;
        if hi_t % 2 != parity {
            hi_t += 1;
        }

        let can_reach = |target: i32| -> bool {
            let mut visited = vec![false; size];
            let mut q = VecDeque::new();
            visited[size - 1] = true;
            q.push_back((rows - 1, cols - 1, target));
            let dirs = [(-1i32, 0i32), (1, 0), (0, -1), (0, 1)];

            while let Some((r, c, t)) = q.pop_front() {
                if r == 0 && c == 0 {
                    return true;
                }
                if t == 0 {
                    continue;
                }
                let nt = t - 1;
                for (dr, dc) in dirs {
                    let nr = r as i32 + dr;
                    let nc = c as i32 + dc;
                    if nr >= 0 && nr < rows as i32 && nc >= 0 && nc < cols as i32 {
                        let (nr, nc) = (nr as usize, nc as usize);
                        let idx = nr * cols + nc;
                        if !visited[idx] && nt >= grid[nr][nc] {
                            visited[idx] = true;
                            q.push_back((nr, nc, nt));
                        }
                    }
                }
            }
            false
        };

        let mut lo = (lo_t - parity) / 2;
        let mut hi = (hi_t - parity) / 2;
        while lo < hi {
            let mid = lo + (hi - lo) / 2;
            if can_reach(2 * mid + parity) {
                hi = mid;
            } else {
                lo = mid + 1;
            }
        }

        2 * lo + parity
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} grid
     * @return {number}
     */
    minimumTime(grid: number[][]): number {
        if (grid[0][1] > 1 && grid[1][0] > 1) {
            return -1;
        }

        const rows = grid.length;
        const cols = grid[0].length;
        const size = rows * cols;
        const parity = (rows + cols - 2) % 2;

        let maxVal = 0;
        for (let r = 0; r < rows; r++) {
            for (let c = 0; c < cols; c++) {
                if (grid[r][c] > maxVal) maxVal = grid[r][c];
            }
        }

        let loT = Math.max(rows + cols - 2, grid[rows - 1][cols - 1]);
        if (loT % 2 !== parity) loT++;
        let hiT = maxVal + size;
        if (hiT % 2 !== parity) hiT++;

        const dr = [-1, 1, 0, 0];
        const dc = [0, 0, -1, 1];
        const qPos = new Int32Array(size);
        const qTime = new Int32Array(size);

        const canReach = (target: number): boolean => {
            const visited = new Uint8Array(size);
            let head = 0, tail = 0;
            visited[size - 1] = 1;
            qPos[tail] = size - 1;
            qTime[tail++] = target;

            while (head < tail) {
                const pos = qPos[head];
                const t = qTime[head++];
                if (pos === 0) return true;
                if (t === 0) continue;
                const r = (pos / cols) | 0;
                const c = pos % cols;
                const nt = t - 1;
                for (let d = 0; d < 4; d++) {
                    const nr = r + dr[d];
                    const nc = c + dc[d];
                    if (nr >= 0 && nr < rows && nc >= 0 && nc < cols) {
                        const npos = nr * cols + nc;
                        if (!visited[npos] && nt >= grid[nr][nc]) {
                            visited[npos] = 1;
                            qPos[tail] = npos;
                            qTime[tail++] = nt;
                        }
                    }
                }
            }
            return false;
        };

        let lo = (loT - parity) >> 1;
        let hi = (hiT - parity) >> 1;
        while (lo < hi) {
            const mid = (lo + hi) >> 1;
            if (canReach(2 * mid + parity)) {
                hi = mid;
            } else {
                lo = mid + 1;
            }
        }

        return 2 * lo + parity;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \cdot n \log(M + m \cdot n))$
- Space complexity: $O(m \cdot n)$

> Where $m$ and $n$ are the dimensions of the grid and $M$ is the maximum value in `grid`.

---

## 2. Dijkstra's Algorithm

### Intuition

As long as at least one neighbor of `(0, 0)` opens by second `1`, we can always wait before entering a locked neighbor by bouncing back and forth between our current cell and the cell we came from. Each round-trip takes `2` seconds, so from a cell at time `t`, the earliest we can step into an adjacent cell `(nr, nc)` is `nextTime = max(t + 1, grid[nr][nc])`, adjusted upward by `1` if `nextTime` does not match the parity of `t + 1`.

Because arrival times never decrease along any move, the first time Dijkstra's algorithm pops a cell from a min-heap gives the guaranteed earliest arrival time at that cell. We can return immediately as soon as `(m - 1, n - 1)` is popped.

### Algorithm

1. If `grid[0][1] > 1` and `grid[1][0] > 1`, return `-1`.
2. Initialize a distance array `dist` with infinity, set `dist[0][0] = 0`, and push `(0, 0, 0)` into a min-heap ordered by arrival time.
3. While the min-heap is not empty:
   - Pop `(t, r, c)`. If `t > dist[r][c]`, skip it.
   - If `(r, c) == (m - 1, n - 1)`, return `t`.
   - For each 4-directional neighbor `(nr, nc)`:
     - Compute `nextTime = max(t + 1, grid[nr][nc])`.
     - If `(nextTime - (t + 1)) % 2 != 0`, increment `nextTime` by `1`.
     - If `nextTime < dist[nr][nc]`, update `dist[nr][nc] = nextTime` and push `(nextTime, nr, nc)`.
4. Return `-1` if the destination is never reached.

::tabs-start

```python
class Solution:
    def minimumTime(self, grid: List[List[int]]) -> int:
        import heapq

        if grid[0][1] > 1 and grid[1][0] > 1:
            return -1

        rows, cols = len(grid), len(grid[0])
        dist = [[float("inf")] * cols for _ in range(rows)]
        dist[0][0] = 0
        heap = [(0, 0, 0)]
        dirs = ((-1, 0), (1, 0), (0, -1), (0, 1))

        while heap:
            t, r, c = heapq.heappop(heap)
            if t > dist[r][c]:
                continue
            if r == rows - 1 and c == cols - 1:
                return t
            for dr, dc in dirs:
                nr, nc = r + dr, c + dc
                if 0 <= nr < rows and 0 <= nc < cols:
                    nt = max(t + 1, grid[nr][nc])
                    if (nt - t - 1) % 2 != 0:
                        nt += 1
                    if nt < dist[nr][nc]:
                        dist[nr][nc] = nt
                        heapq.heappush(heap, (nt, nr, nc))

        return -1
```

```java
class Solution {
    public int minimumTime(int[][] grid) {
        if (grid[0][1] > 1 && grid[1][0] > 1) {
            return -1;
        }

        int rows = grid.length, cols = grid[0].length;
        int[][] dist = new int[rows][cols];
        for (int[] row : dist) {
            Arrays.fill(row, Integer.MAX_VALUE);
        }
        dist[0][0] = 0;

        PriorityQueue<int[]> minHeap = new PriorityQueue<>(Comparator.comparingInt(a -> a[0]));
        minHeap.offer(new int[]{0, 0, 0});
        int[] dr = {-1, 1, 0, 0}, dc = {0, 0, -1, 1};

        while (!minHeap.isEmpty()) {
            int[] cur = minHeap.poll();
            int t = cur[0], r = cur[1], c = cur[2];
            if (t > dist[r][c]) continue;
            if (r == rows - 1 && c == cols - 1) return t;

            for (int d = 0; d < 4; d++) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr >= 0 && nr < rows && nc >= 0 && nc < cols) {
                    int nt = Math.max(t + 1, grid[nr][nc]);
                    if ((nt - t - 1) % 2 != 0) nt++;
                    if (nt < dist[nr][nc]) {
                        dist[nr][nc] = nt;
                        minHeap.offer(new int[]{nt, nr, nc});
                    }
                }
            }
        }

        return -1;
    }
}
```

```cpp
class Solution {
public:
    int minimumTime(vector<vector<int>>& grid) {
        if (grid[0][1] > 1 && grid[1][0] > 1) {
            return -1;
        }

        int rows = grid.size(), cols = grid[0].size();
        vector<vector<int>> dist(rows, vector<int>(cols, INT_MAX));
        dist[0][0] = 0;

        priority_queue<tuple<int, int, int>, vector<tuple<int, int, int>>, greater<>> minHeap;
        minHeap.emplace(0, 0, 0);
        int dr[] = {-1, 1, 0, 0}, dc[] = {0, 0, -1, 1};

        while (!minHeap.empty()) {
            auto [t, r, c] = minHeap.top();
            minHeap.pop();
            if (t > dist[r][c]) continue;
            if (r == rows - 1 && c == cols - 1) return t;

            for (int d = 0; d < 4; d++) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr >= 0 && nr < rows && nc >= 0 && nc < cols) {
                    int nt = max(t + 1, grid[nr][nc]);
                    if ((nt - t - 1) % 2 != 0) nt++;
                    if (nt < dist[nr][nc]) {
                        dist[nr][nc] = nt;
                        minHeap.emplace(nt, nr, nc);
                    }
                }
            }
        }

        return -1;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} grid
     * @return {number}
     */
    minimumTime(grid) {
        if (grid[0][1] > 1 && grid[1][0] > 1) {
            return -1;
        }

        const rows = grid.length;
        const cols = grid[0].length;
        const size = rows * cols;
        const dist = new Int32Array(size).fill(1e9);
        dist[0] = 0;

        const heapTime = [];
        const heapPos = [];

        const push = (t, pos) => {
            heapTime.push(t);
            heapPos.push(pos);
            let i = heapTime.length - 1;
            while (i > 0) {
                const p = (i - 1) >> 1;
                if (heapTime[p] <= heapTime[i]) break;
                [heapTime[p], heapTime[i]] = [heapTime[i], heapTime[p]];
                [heapPos[p], heapPos[i]] = [heapPos[i], heapPos[p]];
                i = p;
            }
        };

        const pop = () => {
            const t = heapTime[0];
            const pos = heapPos[0];
            const lastT = heapTime.pop();
            const lastPos = heapPos.pop();
            if (heapTime.length > 0) {
                heapTime[0] = lastT;
                heapPos[0] = lastPos;
                let i = 0;
                const n = heapTime.length;
                while (true) {
                    let s = i;
                    const l = 2 * i + 1;
                    const r = 2 * i + 2;
                    if (l < n && heapTime[l] < heapTime[s]) s = l;
                    if (r < n && heapTime[r] < heapTime[s]) s = r;
                    if (s === i) break;
                    [heapTime[i], heapTime[s]] = [heapTime[s], heapTime[i]];
                    [heapPos[i], heapPos[s]] = [heapPos[s], heapPos[i]];
                    i = s;
                }
            }
            return [t, pos];
        };

        push(0, 0);
        const dr = [-1, 1, 0, 0];
        const dc = [0, 0, -1, 1];

        while (heapTime.length > 0) {
            const [t, pos] = pop();
            if (t > dist[pos]) continue;
            if (pos === size - 1) return t;
            const r = (pos / cols) | 0;
            const c = pos % cols;
            for (let d = 0; d < 4; d++) {
                const nr = r + dr[d];
                const nc = c + dc[d];
                if (nr >= 0 && nr < rows && nc >= 0 && nc < cols) {
                    const npos = nr * cols + nc;
                    let nt = Math.max(t + 1, grid[nr][nc]);
                    if ((nt - t - 1) % 2 !== 0) nt++;
                    if (nt < dist[npos]) {
                        dist[npos] = nt;
                        push(nt, npos);
                    }
                }
            }
        }

        return -1;
    }
}
```

```csharp
public class Solution {
    public int MinimumTime(int[][] grid) {
        if (grid[0][1] > 1 && grid[1][0] > 1) {
            return -1;
        }

        int rows = grid.Length, cols = grid[0].Length;
        int[,] dist = new int[rows, cols];
        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                dist[r, c] = int.MaxValue;
            }
        }
        dist[0, 0] = 0;

        var pq = new PriorityQueue<(int r, int c), int>();
        pq.Enqueue((0, 0), 0);
        int[] dr = { -1, 1, 0, 0 }, dc = { 0, 0, -1, 1 };

        while (pq.TryDequeue(out var cell, out int t)) {
            int r = cell.r, c = cell.c;
            if (t > dist[r, c]) continue;
            if (r == rows - 1 && c == cols - 1) return t;

            for (int d = 0; d < 4; d++) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr >= 0 && nr < rows && nc >= 0 && nc < cols) {
                    int nt = Math.Max(t + 1, grid[nr][nc]);
                    if ((nt - t - 1) % 2 != 0) nt++;
                    if (nt < dist[nr, nc]) {
                        dist[nr, nc] = nt;
                        pq.Enqueue((nr, nc), nt);
                    }
                }
            }
        }

        return -1;
    }
}
```

```go
type cellState struct {
	t, pos int
}

func minimumTime(grid [][]int) int {
	if grid[0][1] > 1 && grid[1][0] > 1 {
		return -1
	}

	rows, cols := len(grid), len(grid[0])
	size := rows * cols
	dist := make([]int, size)
	for i := range dist {
		dist[i] = 1 << 30
	}
	dist[0] = 0

	heap := make([]cellState, 0, size)
	push := func(s cellState) {
		heap = append(heap, s)
		i := len(heap) - 1
		for i > 0 {
			p := (i - 1) / 2
			if heap[p].t <= heap[i].t {
				break
			}
			heap[p], heap[i] = heap[i], heap[p]
			i = p
		}
	}
	pop := func() cellState {
		top := heap[0]
		last := heap[len(heap)-1]
		heap = heap[:len(heap)-1]
		if len(heap) > 0 {
			heap[0] = last
			i, n := 0, len(heap)
			for {
				s, l, r := i, 2*i+1, 2*i+2
				if l < n && heap[l].t < heap[s].t {
					s = l
				}
				if r < n && heap[r].t < heap[s].t {
					s = r
				}
				if s == i {
					break
				}
				heap[i], heap[s] = heap[s], heap[i]
				i = s
			}
		}
		return top
	}

	push(cellState{0, 0})
	dr := [4]int{-1, 1, 0, 0}
	dc := [4]int{0, 0, -1, 1}

	for len(heap) > 0 {
		cur := pop()
		if cur.t > dist[cur.pos] {
			continue
		}
		if cur.pos == size-1 {
			return cur.t
		}
		r, c := cur.pos/cols, cur.pos%cols
		for d := 0; d < 4; d++ {
			nr, nc := r+dr[d], c+dc[d]
			if nr >= 0 && nr < rows && nc >= 0 && nc < cols {
				npos := nr*cols + nc
				nt := cur.t + 1
				if grid[nr][nc] > nt {
					nt = grid[nr][nc]
				}
				if (nt-cur.t-1)%2 != 0 {
					nt++
				}
				if nt < dist[npos] {
					dist[npos] = nt
					push(cellState{nt, npos})
				}
			}
		}
	}

	return -1
}
```

```kotlin
class Solution {
    fun minimumTime(grid: Array<IntArray>): Int {
        if (grid[0][1] > 1 && grid[1][0] > 1) {
            return -1
        }

        val rows = grid.size
        val cols = grid[0].size
        val dist = Array(rows) { IntArray(cols) { Int.MAX_VALUE } }
        dist[0][0] = 0

        val minHeap = java.util.PriorityQueue<IntArray>(compareBy { it[0] })
        minHeap.offer(intArrayOf(0, 0, 0))
        val dr = intArrayOf(-1, 1, 0, 0)
        val dc = intArrayOf(0, 0, -1, 1)

        while (minHeap.isNotEmpty()) {
            val cur = minHeap.poll()
            val t = cur[0]
            val r = cur[1]
            val c = cur[2]
            if (t > dist[r][c]) continue
            if (r == rows - 1 && c == cols - 1) return t

            for (d in 0 until 4) {
                val nr = r + dr[d]
                val nc = c + dc[d]
                if (nr in 0 until rows && nc in 0 until cols) {
                    var nt = maxOf(t + 1, grid[nr][nc])
                    if ((nt - t - 1) % 2 != 0) nt++
                    if (nt < dist[nr][nc]) {
                        dist[nr][nc] = nt
                        minHeap.offer(intArrayOf(nt, nr, nc))
                    }
                }
            }
        }

        return -1
    }
}
```

```swift
class Solution {
    struct MinHeap {
        private var data: [(Int, Int)] = []

        var isEmpty: Bool { data.isEmpty }

        mutating func push(_ item: (Int, Int)) {
            data.append(item)
            var i = data.count - 1
            while i > 0 {
                let p = (i - 1) / 2
                if data[p].0 <= data[i].0 { break }
                data.swapAt(p, i)
                i = p
            }
        }

        mutating func pop() -> (Int, Int) {
            let top = data[0]
            let last = data.removeLast()
            if !data.isEmpty {
                data[0] = last
                var i = 0
                let n = data.count
                while true {
                    var s = i
                    let l = 2 * i + 1
                    let r = 2 * i + 2
                    if l < n && data[l].0 < data[s].0 { s = l }
                    if r < n && data[r].0 < data[s].0 { s = r }
                    if s == i { break }
                    data.swapAt(i, s)
                    i = s
                }
            }
            return top
        }
    }

    func minimumTime(_ grid: [[Int]]) -> Int {
        if grid[0][1] > 1 && grid[1][0] > 1 {
            return -1
        }

        let rows = grid.count
        let cols = grid[0].count
        let size = rows * cols
        var dist = Array(repeating: Int.max, count: size)
        dist[0] = 0

        var heap = MinHeap()
        heap.push((0, 0))
        let dr = [-1, 1, 0, 0]
        let dc = [0, 0, -1, 1]

        while !heap.isEmpty {
            let (t, pos) = heap.pop()
            if t > dist[pos] { continue }
            if pos == size - 1 { return t }
            let r = pos / cols
            let c = pos % cols
            for d in 0..<4 {
                let nr = r + dr[d]
                let nc = c + dc[d]
                if nr >= 0 && nr < rows && nc >= 0 && nc < cols {
                    let npos = nr * cols + nc
                    var nt = max(t + 1, grid[nr][nc])
                    if (nt - t - 1) % 2 != 0 { nt += 1 }
                    if nt < dist[npos] {
                        dist[npos] = nt
                        heap.push((nt, npos))
                    }
                }
            }
        }

        return -1
    }
}
```

```rust
impl Solution {
    pub fn minimum_time(grid: Vec<Vec<i32>>) -> i32 {
        if grid[0][1] > 1 && grid[1][0] > 1 {
            return -1;
        }

        let rows = grid.len();
        let cols = grid[0].len();
        let mut dist = vec![vec![i32::MAX; cols]; rows];
        dist[0][0] = 0;

        let mut heap = BinaryHeap::new();
        heap.push(std::cmp::Reverse((0, 0usize, 0usize)));
        let dirs = [(-1i32, 0i32), (1, 0), (0, -1), (0, 1)];

        while let Some(std::cmp::Reverse((t, r, c))) = heap.pop() {
            if t > dist[r][c] {
                continue;
            }
            if r == rows - 1 && c == cols - 1 {
                return t;
            }
            for (dr, dc) in dirs {
                let nr = r as i32 + dr;
                let nc = c as i32 + dc;
                if nr >= 0 && nr < rows as i32 && nc >= 0 && nc < cols as i32 {
                    let (nr, nc) = (nr as usize, nc as usize);
                    let mut nt = (t + 1).max(grid[nr][nc]);
                    if (nt - t - 1) % 2 != 0 {
                        nt += 1;
                    }
                    if nt < dist[nr][nc] {
                        dist[nr][nc] = nt;
                        heap.push(std::cmp::Reverse((nt, nr, nc)));
                    }
                }
            }
        }

        -1
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} grid
     * @return {number}
     */
    minimumTime(grid: number[][]): number {
        if (grid[0][1] > 1 && grid[1][0] > 1) {
            return -1;
        }

        const rows = grid.length;
        const cols = grid[0].length;
        const size = rows * cols;
        const dist = new Int32Array(size).fill(1e9);
        dist[0] = 0;

        const heapTime: number[] = [];
        const heapPos: number[] = [];

        const push = (t: number, pos: number): void => {
            heapTime.push(t);
            heapPos.push(pos);
            let i = heapTime.length - 1;
            while (i > 0) {
                const p = (i - 1) >> 1;
                if (heapTime[p] <= heapTime[i]) break;
                [heapTime[p], heapTime[i]] = [heapTime[i], heapTime[p]];
                [heapPos[p], heapPos[i]] = [heapPos[i], heapPos[p]];
                i = p;
            }
        };

        const pop = (): [number, number] => {
            const t = heapTime[0];
            const pos = heapPos[0];
            const lastT = heapTime.pop()!;
            const lastPos = heapPos.pop()!;
            if (heapTime.length > 0) {
                heapTime[0] = lastT;
                heapPos[0] = lastPos;
                let i = 0;
                const n = heapTime.length;
                while (true) {
                    let s = i;
                    const l = 2 * i + 1;
                    const r = 2 * i + 2;
                    if (l < n && heapTime[l] < heapTime[s]) s = l;
                    if (r < n && heapTime[r] < heapTime[s]) s = r;
                    if (s === i) break;
                    [heapTime[i], heapTime[s]] = [heapTime[s], heapTime[i]];
                    [heapPos[i], heapPos[s]] = [heapPos[s], heapPos[i]];
                    i = s;
                }
            }
            return [t, pos];
        };

        push(0, 0);
        const dr = [-1, 1, 0, 0];
        const dc = [0, 0, -1, 1];

        while (heapTime.length > 0) {
            const [t, pos] = pop();
            if (t > dist[pos]) continue;
            if (pos === size - 1) return t;
            const r = (pos / cols) | 0;
            const c = pos % cols;
            for (let d = 0; d < 4; d++) {
                const nr = r + dr[d];
                const nc = c + dc[d];
                if (nr >= 0 && nr < rows && nc >= 0 && nc < cols) {
                    const npos = nr * cols + nc;
                    let nt = Math.max(t + 1, grid[nr][nc]);
                    if ((nt - t - 1) % 2 !== 0) nt++;
                    if (nt < dist[npos]) {
                        dist[npos] = nt;
                        push(nt, npos);
                    }
                }
            }
        }

        return -1;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \cdot n \log(m \cdot n))$
- Space complexity: $O(m \cdot n)$

> Where $m$ and $n$ are the dimensions of the grid.

---

## 3. Bucket Queue Dijkstra (Dial's Algorithm)

### Intuition

Every cell value satisfies `grid[r][c] <= M` (at most `100,000`), and any simple shortest path visits at most `m * n` distinct cells. After the last time we wait for a cell threshold (at most `M + 1`), each remaining step adds `1` second, so the earliest arrival time at `(m - 1, n - 1)` is bounded above by `limit = M + m * n`.

Because all relevant arrival times are small non-negative integers in `[0, limit]`, we can replace the binary heap in Dijkstra's algorithm with an array of buckets indexed by arrival time. Scanning buckets in increasing order of time gives $O(1)$ amortized push and pop operations without any logarithmic heap factor.

### Algorithm

1. If `grid[0][1] > 1` and `grid[1][0] > 1`, return `-1`.
2. Compute `maxVal = max(grid)` and `limit = maxVal + m * n`.
3. Create `dist` of size `m * n` filled with `limit + 1` and `buckets` of size `limit + 1`. Set `dist[0] = 0` and push cell `0` into `buckets[0]`.
4. Iterate `t` from `0` to `limit`:
   - While `buckets[t]` is not empty, pop cell `pos`.
   - If `dist[pos] != t`, skip it.
   - If `pos == m * n - 1`, return `t`.
   - For each 4-directional neighbor `npos`:
     - Compute `nt = max(t + 1, grid[nr][nc])`, and add `1` if `(nt - t - 1) % 2 != 0`.
     - If `nt <= limit` and `nt < dist[npos]`, set `dist[npos] = nt` and push `npos` into `buckets[nt]`.
5. Return `-1`.

::tabs-start

```python
class Solution:
    def minimumTime(self, grid: List[List[int]]) -> int:
        if grid[0][1] > 1 and grid[1][0] > 1:
            return -1

        rows, cols = len(grid), len(grid[0])
        size = rows * cols
        max_val = max(max(row) for row in grid)
        limit = max_val + size

        dist = [limit + 1] * size
        dist[0] = 0
        buckets = [[] for _ in range(limit + 1)]
        buckets[0].append(0)
        dirs = ((-1, 0), (1, 0), (0, -1), (0, 1))

        for t in range(limit + 1):
            bucket = buckets[t]
            while bucket:
                pos = bucket.pop()
                if dist[pos] != t:
                    continue
                if pos == size - 1:
                    return t
                r, c = divmod(pos, cols)
                for dr, dc in dirs:
                    nr, nc = r + dr, c + dc
                    if 0 <= nr < rows and 0 <= nc < cols:
                        npos = nr * cols + nc
                        nt = max(t + 1, grid[nr][nc])
                        if (nt - t - 1) % 2 != 0:
                            nt += 1
                        if nt <= limit and nt < dist[npos]:
                            dist[npos] = nt
                            buckets[nt].append(npos)

        return -1
```

```java
class Solution {
    public int minimumTime(int[][] grid) {
        if (grid[0][1] > 1 && grid[1][0] > 1) {
            return -1;
        }

        int rows = grid.length, cols = grid[0].length, size = rows * cols;
        int maxVal = 0;
        for (int[] row : grid) {
            for (int v : row) {
                maxVal = Math.max(maxVal, v);
            }
        }
        int limit = maxVal + size;

        int[] dist = new int[size];
        Arrays.fill(dist, limit + 1);
        dist[0] = 0;

        List<List<Integer>> buckets = new ArrayList<>(limit + 1);
        for (int i = 0; i <= limit; i++) {
            buckets.add(new ArrayList<>());
        }
        buckets.get(0).add(0);

        int[] dr = {-1, 1, 0, 0}, dc = {0, 0, -1, 1};
        for (int t = 0; t <= limit; t++) {
            List<Integer> bucket = buckets.get(t);
            while (!bucket.isEmpty()) {
                int pos = bucket.remove(bucket.size() - 1);
                if (dist[pos] != t) continue;
                if (pos == size - 1) return t;
                int r = pos / cols, c = pos % cols;
                for (int d = 0; d < 4; d++) {
                    int nr = r + dr[d], nc = c + dc[d];
                    if (nr >= 0 && nr < rows && nc >= 0 && nc < cols) {
                        int npos = nr * cols + nc;
                        int nt = Math.max(t + 1, grid[nr][nc]);
                        if ((nt - t - 1) % 2 != 0) nt++;
                        if (nt <= limit && nt < dist[npos]) {
                            dist[npos] = nt;
                            buckets.get(nt).add(npos);
                        }
                    }
                }
            }
        }

        return -1;
    }
}
```

```cpp
class Solution {
public:
    int minimumTime(vector<vector<int>>& grid) {
        if (grid[0][1] > 1 && grid[1][0] > 1) {
            return -1;
        }

        int rows = grid.size(), cols = grid[0].size(), size = rows * cols;
        int maxVal = 0;
        for (const auto& row : grid) {
            for (int v : row) {
                maxVal = max(maxVal, v);
            }
        }
        int limit = maxVal + size;

        vector<int> dist(size, limit + 1);
        dist[0] = 0;
        vector<vector<int>> buckets(limit + 1);
        buckets[0].push_back(0);
        int dr[] = {-1, 1, 0, 0}, dc[] = {0, 0, -1, 1};

        for (int t = 0; t <= limit; t++) {
            while (!buckets[t].empty()) {
                int pos = buckets[t].back();
                buckets[t].pop_back();
                if (dist[pos] != t) continue;
                if (pos == size - 1) return t;
                int r = pos / cols, c = pos % cols;
                for (int d = 0; d < 4; d++) {
                    int nr = r + dr[d], nc = c + dc[d];
                    if (nr >= 0 && nr < rows && nc >= 0 && nc < cols) {
                        int npos = nr * cols + nc;
                        int nt = max(t + 1, grid[nr][nc]);
                        if ((nt - t - 1) % 2 != 0) nt++;
                        if (nt <= limit && nt < dist[npos]) {
                            dist[npos] = nt;
                            buckets[nt].push_back(npos);
                        }
                    }
                }
            }
        }

        return -1;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} grid
     * @return {number}
     */
    minimumTime(grid) {
        if (grid[0][1] > 1 && grid[1][0] > 1) {
            return -1;
        }

        const rows = grid.length;
        const cols = grid[0].length;
        const size = rows * cols;
        let maxVal = 0;
        for (let r = 0; r < rows; r++) {
            for (let c = 0; c < cols; c++) {
                if (grid[r][c] > maxVal) maxVal = grid[r][c];
            }
        }
        const limit = maxVal + size;

        const dist = new Int32Array(size).fill(limit + 1);
        dist[0] = 0;
        const buckets = Array.from({ length: limit + 1 }, () => []);
        buckets[0].push(0);

        const dr = [-1, 1, 0, 0];
        const dc = [0, 0, -1, 1];

        for (let t = 0; t <= limit; t++) {
            const bucket = buckets[t];
            while (bucket.length > 0) {
                const pos = bucket.pop();
                if (dist[pos] !== t) continue;
                if (pos === size - 1) return t;
                const r = (pos / cols) | 0;
                const c = pos % cols;
                for (let d = 0; d < 4; d++) {
                    const nr = r + dr[d];
                    const nc = c + dc[d];
                    if (nr >= 0 && nr < rows && nc >= 0 && nc < cols) {
                        const npos = nr * cols + nc;
                        let nt = Math.max(t + 1, grid[nr][nc]);
                        if ((nt - t - 1) % 2 !== 0) nt++;
                        if (nt <= limit && nt < dist[npos]) {
                            dist[npos] = nt;
                            buckets[nt].push(npos);
                        }
                    }
                }
            }
        }

        return -1;
    }
}
```

```csharp
public class Solution {
    public int MinimumTime(int[][] grid) {
        if (grid[0][1] > 1 && grid[1][0] > 1) {
            return -1;
        }

        int rows = grid.Length, cols = grid[0].Length, size = rows * cols;
        int maxVal = 0;
        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                if (grid[r][c] > maxVal) maxVal = grid[r][c];
            }
        }
        int limit = maxVal + size;

        int[] dist = new int[size];
        Array.Fill(dist, limit + 1);
        dist[0] = 0;

        var buckets = new List<int>[limit + 1];
        for (int i = 0; i <= limit; i++) {
            buckets[i] = new List<int>();
        }
        buckets[0].Add(0);

        int[] dr = { -1, 1, 0, 0 }, dc = { 0, 0, -1, 1 };
        for (int t = 0; t <= limit; t++) {
            var bucket = buckets[t];
            while (bucket.Count > 0) {
                int pos = bucket[bucket.Count - 1];
                bucket.RemoveAt(bucket.Count - 1);
                if (dist[pos] != t) continue;
                if (pos == size - 1) return t;
                int r = pos / cols, c = pos % cols;
                for (int d = 0; d < 4; d++) {
                    int nr = r + dr[d], nc = c + dc[d];
                    if (nr >= 0 && nr < rows && nc >= 0 && nc < cols) {
                        int npos = nr * cols + nc;
                        int nt = Math.Max(t + 1, grid[nr][nc]);
                        if ((nt - t - 1) % 2 != 0) nt++;
                        if (nt <= limit && nt < dist[npos]) {
                            dist[npos] = nt;
                            buckets[nt].Add(npos);
                        }
                    }
                }
            }
        }

        return -1;
    }
}
```

```go
func minimumTime(grid [][]int) int {
	if grid[0][1] > 1 && grid[1][0] > 1 {
		return -1
	}

	rows, cols := len(grid), len(grid[0])
	size := rows * cols
	maxVal := 0
	for r := 0; r < rows; r++ {
		for c := 0; c < cols; c++ {
			if grid[r][c] > maxVal {
				maxVal = grid[r][c]
			}
		}
	}
	limit := maxVal + size

	dist := make([]int, size)
	for i := range dist {
		dist[i] = limit + 1
	}
	dist[0] = 0

	buckets := make([][]int, limit+1)
	buckets[0] = append(buckets[0], 0)
	dr := [4]int{-1, 1, 0, 0}
	dc := [4]int{0, 0, -1, 1}

	for t := 0; t <= limit; t++ {
		for len(buckets[t]) > 0 {
			n := len(buckets[t]) - 1
			pos := buckets[t][n]
			buckets[t] = buckets[t][:n]
			if dist[pos] != t {
				continue
			}
			if pos == size-1 {
				return t
			}
			r, c := pos/cols, pos%cols
			for d := 0; d < 4; d++ {
				nr, nc := r+dr[d], c+dc[d]
				if nr >= 0 && nr < rows && nc >= 0 && nc < cols {
					npos := nr*cols + nc
					nt := t + 1
					if grid[nr][nc] > nt {
						nt = grid[nr][nc]
					}
					if (nt-t-1)%2 != 0 {
						nt++
					}
					if nt <= limit && nt < dist[npos] {
						dist[npos] = nt
						buckets[nt] = append(buckets[nt], npos)
					}
				}
			}
		}
	}

	return -1
}
```

```kotlin
class Solution {
    fun minimumTime(grid: Array<IntArray>): Int {
        if (grid[0][1] > 1 && grid[1][0] > 1) {
            return -1
        }

        val rows = grid.size
        val cols = grid[0].size
        val size = rows * cols
        var maxVal = 0
        for (row in grid) {
            for (v in row) {
                if (v > maxVal) maxVal = v
            }
        }
        val limit = maxVal + size

        val dist = IntArray(size) { limit + 1 }
        dist[0] = 0
        val buckets = Array(limit + 1) { ArrayList<Int>() }
        buckets[0].add(0)

        val dr = intArrayOf(-1, 1, 0, 0)
        val dc = intArrayOf(0, 0, -1, 1)

        for (t in 0..limit) {
            val bucket = buckets[t]
            while (bucket.isNotEmpty()) {
                val pos = bucket.removeAt(bucket.size - 1)
                if (dist[pos] != t) continue
                if (pos == size - 1) return t
                val r = pos / cols
                val c = pos % cols
                for (d in 0 until 4) {
                    val nr = r + dr[d]
                    val nc = c + dc[d]
                    if (nr in 0 until rows && nc in 0 until cols) {
                        val npos = nr * cols + nc
                        var nt = maxOf(t + 1, grid[nr][nc])
                        if ((nt - t - 1) % 2 != 0) nt++
                        if (nt <= limit && nt < dist[npos]) {
                            dist[npos] = nt
                            buckets[nt].add(npos)
                        }
                    }
                }
            }
        }

        return -1
    }
}
```

```swift
class Solution {
    func minimumTime(_ grid: [[Int]]) -> Int {
        if grid[0][1] > 1 && grid[1][0] > 1 {
            return -1
        }

        let rows = grid.count
        let cols = grid[0].count
        let size = rows * cols
        var maxVal = 0
        for row in grid {
            for v in row {
                if v > maxVal { maxVal = v }
            }
        }
        let limit = maxVal + size

        var dist = Array(repeating: limit + 1, count: size)
        dist[0] = 0
        var buckets = Array(repeating: [Int](), count: limit + 1)
        buckets[0].append(0)

        let dr = [-1, 1, 0, 0]
        let dc = [0, 0, -1, 1]

        for t in 0...limit {
            while let pos = buckets[t].popLast() {
                if dist[pos] != t { continue }
                if pos == size - 1 { return t }
                let r = pos / cols
                let c = pos % cols
                for d in 0..<4 {
                    let nr = r + dr[d]
                    let nc = c + dc[d]
                    if nr >= 0 && nr < rows && nc >= 0 && nc < cols {
                        let npos = nr * cols + nc
                        var nt = max(t + 1, grid[nr][nc])
                        if (nt - t - 1) % 2 != 0 { nt += 1 }
                        if nt <= limit && nt < dist[npos] {
                            dist[npos] = nt
                            buckets[nt].append(npos)
                        }
                    }
                }
            }
        }

        return -1
    }
}
```

```rust
impl Solution {
    pub fn minimum_time(grid: Vec<Vec<i32>>) -> i32 {
        if grid[0][1] > 1 && grid[1][0] > 1 {
            return -1;
        }

        let rows = grid.len();
        let cols = grid[0].len();
        let size = rows * cols;
        let mut max_val = 0usize;
        for row in &grid {
            for &v in row {
                max_val = max_val.max(v as usize);
            }
        }
        let limit = max_val + size;

        let mut dist = vec![limit + 1; size];
        dist[0] = 0;
        let mut buckets = vec![Vec::new(); limit + 1];
        buckets[0].push(0usize);
        let dirs = [(-1i32, 0i32), (1, 0), (0, -1), (0, 1)];

        for t in 0..=limit {
            while let Some(pos) = buckets[t].pop() {
                if dist[pos] != t {
                    continue;
                }
                if pos == size - 1 {
                    return t as i32;
                }
                let r = pos / cols;
                let c = pos % cols;
                for (dr, dc) in dirs {
                    let nr = r as i32 + dr;
                    let nc = c as i32 + dc;
                    if nr >= 0 && nr < rows as i32 && nc >= 0 && nc < cols as i32 {
                        let (nr, nc) = (nr as usize, nc as usize);
                        let npos = nr * cols + nc;
                        let mut nt = (t + 1).max(grid[nr][nc] as usize);
                        if (nt - t - 1) % 2 != 0 {
                            nt += 1;
                        }
                        if nt <= limit && nt < dist[npos] {
                            dist[npos] = nt;
                            buckets[nt].push(npos);
                        }
                    }
                }
            }
        }

        -1
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} grid
     * @return {number}
     */
    minimumTime(grid: number[][]): number {
        if (grid[0][1] > 1 && grid[1][0] > 1) {
            return -1;
        }

        const rows = grid.length;
        const cols = grid[0].length;
        const size = rows * cols;
        let maxVal = 0;
        for (let r = 0; r < rows; r++) {
            for (let c = 0; c < cols; c++) {
                if (grid[r][c] > maxVal) maxVal = grid[r][c];
            }
        }
        const limit = maxVal + size;

        const dist = new Int32Array(size).fill(limit + 1);
        dist[0] = 0;
        const buckets: number[][] = Array.from({ length: limit + 1 }, () => []);
        buckets[0].push(0);

        const dr = [-1, 1, 0, 0];
        const dc = [0, 0, -1, 1];

        for (let t = 0; t <= limit; t++) {
            const bucket = buckets[t];
            while (bucket.length > 0) {
                const pos = bucket.pop()!;
                if (dist[pos] !== t) continue;
                if (pos === size - 1) return t;
                const r = (pos / cols) | 0;
                const c = pos % cols;
                for (let d = 0; d < 4; d++) {
                    const nr = r + dr[d];
                    const nc = c + dc[d];
                    if (nr >= 0 && nr < rows && nc >= 0 && nc < cols) {
                        const npos = nr * cols + nc;
                        let nt = Math.max(t + 1, grid[nr][nc]);
                        if ((nt - t - 1) % 2 !== 0) nt++;
                        if (nt <= limit && nt < dist[npos]) {
                            dist[npos] = nt;
                            buckets[nt].push(npos);
                        }
                    }
                }
            }
        }

        return -1;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(M + m \cdot n)$
- Space complexity: $O(M + m \cdot n)$

> Where $m$ and $n$ are the dimensions of the grid and $M$ is the maximum value in `grid`.

---

## Common Pitfalls

### Forgetting the Blocked Start Check

If both `grid[0][1] > 1` and `grid[1][0] > 1`, you cannot make a legal move at time `1` and cannot stay in place at `(0, 0)`. Without checking this upfront, Dijkstra's wait formula wrongly assumes you can oscillate back and forth to stall time before making your first move.

### Ignoring Move Parity When Waiting

You can only stall time in increments of `2` seconds by stepping to an adjacent cell and returning. Entering a neighbor at `max(t + 1, grid[nr][nc])` without checking parity fails whenever `grid[nr][nc]` has a different parity from `t + 1`; you must add `1` extra second in that case.

### Treating Visited Cells as Forbidden to Revisit

Although the problem allows revisiting cells so you can stall time, you still only need to finalize each cell once in Dijkstra's algorithm. Modeling the wait time directly in the edge transition captures all necessary oscillations without letting the search loop infinitely.
