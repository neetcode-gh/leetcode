## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Backtracking** - Exploring all valid sequences of operations recursively to find the minimum cost
- **Bit Manipulation** - Representing sets of rows, columns, or grid cells compactly as integer bitmasks
- **Breadth-First Search (BFS)** - Finding the shortest number of state transitions in an unweighted state graph
- **Bitmask Dynamic Programming** - Caching or tabulating optimal results over subset states encoded as integers

---

## 1. Backtracking (Row & Column Bitmasks)

### Intuition

Every operation selects a cell `(r, c)` that currently holds `1` and sets all cells in row `r` and column `c` to `0`. Because no operation ever turns a `0` back into `1`, a cell `(r, c)` is still `1` if and only if `grid[r][c] == 1` and neither row `r` nor column `c` has been cleared yet.

Instead of mutating or copying the matrix during backtracking, we can track which rows and columns have already been cleared using two integer bitmasks, `rowMask` and `colMask`. Since $m \cdot n \le 15$, at most $\min(m, n) \le 3$ operations are ever needed, so the search tree has at most a few hundred states.

### Algorithm

1. Define a recursive helper `dfs(rowMask, colMask)` that returns the minimum operations required to clear all remaining `1`s.
2. Scan every cell `(r, c)` in `grid`:
    - If `grid[r][c] == 1` and neither bit `r` in `rowMask` nor bit `c` in `colMask` is set, this cell is a valid move.
    - Recurse with `rowMask | (1 << r)` and `colMask | (1 << c)`, adding `1` to the returned count, and keep the minimum.
3. If no remaining `1` is found, return `0`.
4. Return `dfs(0, 0)`.

::tabs-start

```python
class Solution:
    def removeOnes(self, grid: List[List[int]]) -> int:
        m, n = len(grid), len(grid[0])

        def dfs(rowMask: int, colMask: int) -> int:
            res = float("inf")
            for r in range(m):
                if rowMask & (1 << r):
                    continue
                for c in range(n):
                    if grid[r][c] == 1 and not (colMask & (1 << c)):
                        res = min(res, 1 + dfs(rowMask | (1 << r), colMask | (1 << c)))
            return 0 if res == float("inf") else res

        return dfs(0, 0)
```

```java
public class Solution {
    public int removeOnes(int[][] grid) {
        return dfs(grid, 0, 0);
    }

    private int dfs(int[][] grid, int rowMask, int colMask) {
        int m = grid.length, n = grid[0].length;
        int res = Integer.MAX_VALUE;
        for (int r = 0; r < m; r++) {
            if ((rowMask & (1 << r)) != 0) {
                continue;
            }
            for (int c = 0; c < n; c++) {
                if (grid[r][c] == 1 && (colMask & (1 << c)) == 0) {
                    res = Math.min(res, 1 + dfs(grid, rowMask | (1 << r), colMask | (1 << c)));
                }
            }
        }
        return res == Integer.MAX_VALUE ? 0 : res;
    }
}
```

```cpp
class Solution {
public:
    int removeOnes(vector<vector<int>>& grid) {
        return dfs(grid, 0, 0);
    }

private:
    int dfs(vector<vector<int>>& grid, int rowMask, int colMask) {
        int m = grid.size(), n = grid[0].size();
        int res = INT_MAX;
        for (int r = 0; r < m; r++) {
            if (rowMask & (1 << r)) {
                continue;
            }
            for (int c = 0; c < n; c++) {
                if (grid[r][c] == 1 && !(colMask & (1 << c))) {
                    res = min(res, 1 + dfs(grid, rowMask | (1 << r), colMask | (1 << c)));
                }
            }
        }
        return res == INT_MAX ? 0 : res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} grid
     * @return {number}
     */
    removeOnes(grid) {
        const m = grid.length;
        const n = grid[0].length;

        const dfs = (rowMask, colMask) => {
            let res = Infinity;
            for (let r = 0; r < m; r++) {
                if (rowMask & (1 << r)) continue;
                for (let c = 0; c < n; c++) {
                    if (grid[r][c] === 1 && !(colMask & (1 << c))) {
                        res = Math.min(
                            res,
                            1 + dfs(rowMask | (1 << r), colMask | (1 << c)),
                        );
                    }
                }
            }
            return res === Infinity ? 0 : res;
        };

        return dfs(0, 0);
    }
}
```

```csharp
public class Solution {
    public int RemoveOnes(int[][] grid) {
        return Dfs(grid, 0, 0);
    }

    private int Dfs(int[][] grid, int rowMask, int colMask) {
        int m = grid.Length, n = grid[0].Length;
        int res = int.MaxValue;
        for (int r = 0; r < m; r++) {
            if ((rowMask & (1 << r)) != 0) {
                continue;
            }
            for (int c = 0; c < n; c++) {
                if (grid[r][c] == 1 && (colMask & (1 << c)) == 0) {
                    res = Math.Min(res, 1 + Dfs(grid, rowMask | (1 << r), colMask | (1 << c)));
                }
            }
        }
        return res == int.MaxValue ? 0 : res;
    }
}
```

```go
func removeOnes(grid [][]int) int {
    m, n := len(grid), len(grid[0])
    inf := m*n + 1

    var dfs func(rowMask, colMask int) int
    dfs = func(rowMask, colMask int) int {
        res := inf
        for r := 0; r < m; r++ {
            if rowMask&(1<<r) != 0 {
                continue
            }
            for c := 0; c < n; c++ {
                if grid[r][c] == 1 && colMask&(1<<c) == 0 {
                    cand := 1 + dfs(rowMask|(1<<r), colMask|(1<<c))
                    if cand < res {
                        res = cand
                    }
                }
            }
        }
        if res == inf {
            return 0
        }
        return res
    }

    return dfs(0, 0)
}
```

```kotlin
class Solution {
    fun removeOnes(grid: Array<IntArray>): Int {
        val m = grid.size
        val n = grid[0].size

        fun dfs(rowMask: Int, colMask: Int): Int {
            var res = Int.MAX_VALUE
            for (r in 0 until m) {
                if (rowMask and (1 shl r) != 0) continue
                for (c in 0 until n) {
                    if (grid[r][c] == 1 && colMask and (1 shl c) == 0) {
                        res = minOf(res, 1 + dfs(rowMask or (1 shl r), colMask or (1 shl c)))
                    }
                }
            }
            return if (res == Int.MAX_VALUE) 0 else res
        }

        return dfs(0, 0)
    }
}
```

```swift
class Solution {
    func removeOnes(_ grid: [[Int]]) -> Int {
        let m = grid.count
        let n = grid[0].count

        func dfs(_ rowMask: Int, _ colMask: Int) -> Int {
            var res = Int.max
            for r in 0..<m {
                if (rowMask & (1 << r)) != 0 { continue }
                for c in 0..<n {
                    if grid[r][c] == 1 && (colMask & (1 << c)) == 0 {
                        res = min(res, 1 + dfs(rowMask | (1 << r), colMask | (1 << c)))
                    }
                }
            }
            return res == Int.max ? 0 : res
        }

        return dfs(0, 0)
    }
}
```

```rust
impl Solution {
    pub fn remove_ones(grid: Vec<Vec<i32>>) -> i32 {
        fn dfs(grid: &[Vec<i32>], row_mask: i32, col_mask: i32) -> i32 {
            let m = grid.len();
            let n = grid[0].len();
            let mut res = i32::MAX;
            for r in 0..m {
                if row_mask & (1 << r) != 0 {
                    continue;
                }
                for c in 0..n {
                    if grid[r][c] == 1 && col_mask & (1 << c) == 0 {
                        res = res.min(1 + dfs(grid, row_mask | (1 << r), col_mask | (1 << c)));
                    }
                }
            }
            if res == i32::MAX { 0 } else { res }
        }

        dfs(&grid, 0, 0)
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} grid
     * @return {number}
     */
    removeOnes(grid: number[][]): number {
        const m = grid.length;
        const n = grid[0].length;

        const dfs = (rowMask: number, colMask: number): number => {
            let res = Infinity;
            for (let r = 0; r < m; r++) {
                if (rowMask & (1 << r)) continue;
                for (let c = 0; c < n; c++) {
                    if (grid[r][c] === 1 && !(colMask & (1 << c))) {
                        res = Math.min(
                            res,
                            1 + dfs(rowMask | (1 << r), colMask | (1 << c)),
                        );
                    }
                }
            }
            return res === Infinity ? 0 : res;
        };

        return dfs(0, 0);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O\left(m \cdot n \cdot \prod_{k=0}^{d-1} (m - k)(n - k)\right)$
- Space complexity: $O(d)$ for the recursion stack.

> Where $m$ is the number of rows, $n$ is the number of columns, and $d = \min(m, n)$. Because $m \cdot n \le 15$, $d \le 3$ and the product is at most $15 \times 8 \times 3 = 360$.

---

## 2. Breadth-First Search (Bitmask)

### Intuition

Since $m \cdot n \le 15$, the entire binary matrix fits inside a single integer bitmask where bit `r * n + c` stores the value of cell `(r, c)`. Each operation picks a set bit `i` and clears every bit in the same row and column using a precomputed mask `clear[i]`.

Finding the minimum number of operations to reach state `0` from the initial grid state is a shortest-path problem on an unweighted directed graph. Running BFS layer by layer guarantees that the first time we reach `0`, we have used the minimum number of operations.

### Algorithm

1. Encode `grid` into `initial` by setting bit `r * n + c` wherever `grid[r][c] == 1`. If `initial == 0`, return `0`.
2. Precompute `rowBits[r]` (all bits in row `r`) and `colBits[c]` (all bits in column `c`), then build `clear[r * n + c] = rowBits[r] | colBits[c]`.
3. Initialize a BFS queue with `initial`, a `visited` array marking `initial` as seen, and `steps = 0`.
4. While the queue is not empty, increment `steps` and process the current level:
    - For each `mask` in the level and each bit `i` set in `mask`, compute `nextMask = mask & ~clear[i]`.
    - If `nextMask == 0`, return `steps`.
    - If `nextMask` has not been visited, mark it visited and enqueue it.

::tabs-start

```python
class Solution:
    def removeOnes(self, grid: List[List[int]]) -> int:
        m, n = len(grid), len(grid[0])
        total = m * n
        initial = 0
        row_bits = [0] * m
        col_bits = [0] * n

        for r in range(m):
            for c in range(n):
                bit = 1 << (r * n + c)
                row_bits[r] |= bit
                col_bits[c] |= bit
                if grid[r][c] == 1:
                    initial |= bit

        if initial == 0:
            return 0

        clear = [row_bits[i // n] | col_bits[i % n] for i in range(total)]
        visited = [False] * (initial + 1)
        visited[initial] = True
        queue = [initial]
        steps = 0

        while queue:
            steps += 1
            next_queue = []
            for mask in queue:
                for i in range(total):
                    if mask & (1 << i):
                        nxt = mask & ~clear[i]
                        if nxt == 0:
                            return steps
                        if not visited[nxt]:
                            visited[nxt] = True
                            next_queue.append(nxt)
            queue = next_queue

        return steps
```

```java
public class Solution {
    public int removeOnes(int[][] grid) {
        int m = grid.length, n = grid[0].length, total = m * n;
        int initial = 0;
        int[] rowBits = new int[m];
        int[] colBits = new int[n];

        for (int r = 0; r < m; r++) {
            for (int c = 0; c < n; c++) {
                int bit = 1 << (r * n + c);
                rowBits[r] |= bit;
                colBits[c] |= bit;
                if (grid[r][c] == 1) {
                    initial |= bit;
                }
            }
        }
        if (initial == 0) {
            return 0;
        }

        int[] clear = new int[total];
        for (int i = 0; i < total; i++) {
            clear[i] = rowBits[i / n] | colBits[i % n];
        }

        boolean[] visited = new boolean[initial + 1];
        visited[initial] = true;
        Queue<Integer> queue = new ArrayDeque<>();
        queue.offer(initial);
        int steps = 0;

        while (!queue.isEmpty()) {
            steps++;
            int size = queue.size();
            for (int s = 0; s < size; s++) {
                int mask = queue.poll();
                for (int i = 0; i < total; i++) {
                    if ((mask & (1 << i)) != 0) {
                        int nxt = mask & ~clear[i];
                        if (nxt == 0) {
                            return steps;
                        }
                        if (!visited[nxt]) {
                            visited[nxt] = true;
                            queue.offer(nxt);
                        }
                    }
                }
            }
        }
        return steps;
    }
}
```

```cpp
class Solution {
public:
    int removeOnes(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size(), total = m * n;
        int initial = 0;
        vector<int> rowBits(m, 0), colBits(n, 0);

        for (int r = 0; r < m; r++) {
            for (int c = 0; c < n; c++) {
                int bit = 1 << (r * n + c);
                rowBits[r] |= bit;
                colBits[c] |= bit;
                if (grid[r][c] == 1) {
                    initial |= bit;
                }
            }
        }
        if (initial == 0) {
            return 0;
        }

        vector<int> clear(total);
        for (int i = 0; i < total; i++) {
            clear[i] = rowBits[i / n] | colBits[i % n];
        }

        vector<bool> visited(initial + 1, false);
        visited[initial] = true;
        queue<int> q;
        q.push(initial);
        int steps = 0;

        while (!q.empty()) {
            steps++;
            int size = q.size();
            for (int s = 0; s < size; s++) {
                int mask = q.front();
                q.pop();
                for (int i = 0; i < total; i++) {
                    if (mask & (1 << i)) {
                        int nxt = mask & ~clear[i];
                        if (nxt == 0) {
                            return steps;
                        }
                        if (!visited[nxt]) {
                            visited[nxt] = true;
                            q.push(nxt);
                        }
                    }
                }
            }
        }
        return steps;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} grid
     * @return {number}
     */
    removeOnes(grid) {
        const m = grid.length;
        const n = grid[0].length;
        const total = m * n;
        let initial = 0;
        const rowBits = new Array(m).fill(0);
        const colBits = new Array(n).fill(0);

        for (let r = 0; r < m; r++) {
            for (let c = 0; c < n; c++) {
                const bit = 1 << (r * n + c);
                rowBits[r] |= bit;
                colBits[c] |= bit;
                if (grid[r][c] === 1) {
                    initial |= bit;
                }
            }
        }
        if (initial === 0) return 0;

        const clear = new Array(total);
        for (let i = 0; i < total; i++) {
            clear[i] = rowBits[Math.floor(i / n)] | colBits[i % n];
        }

        const visited = new Uint8Array(initial + 1);
        visited[initial] = 1;
        let queue = [initial];
        let steps = 0;

        while (queue.length > 0) {
            steps++;
            const nextQueue = [];
            for (const mask of queue) {
                for (let i = 0; i < total; i++) {
                    if (mask & (1 << i)) {
                        const nxt = mask & ~clear[i];
                        if (nxt === 0) return steps;
                        if (!visited[nxt]) {
                            visited[nxt] = 1;
                            nextQueue.push(nxt);
                        }
                    }
                }
            }
            queue = nextQueue;
        }
        return steps;
    }
}
```

```csharp
public class Solution {
    public int RemoveOnes(int[][] grid) {
        int m = grid.Length, n = grid[0].Length, total = m * n;
        int initial = 0;
        int[] rowBits = new int[m];
        int[] colBits = new int[n];

        for (int r = 0; r < m; r++) {
            for (int c = 0; c < n; c++) {
                int bit = 1 << (r * n + c);
                rowBits[r] |= bit;
                colBits[c] |= bit;
                if (grid[r][c] == 1) {
                    initial |= bit;
                }
            }
        }
        if (initial == 0) {
            return 0;
        }

        int[] clear = new int[total];
        for (int i = 0; i < total; i++) {
            clear[i] = rowBits[i / n] | colBits[i % n];
        }

        bool[] visited = new bool[initial + 1];
        visited[initial] = true;
        var queue = new Queue<int>();
        queue.Enqueue(initial);
        int steps = 0;

        while (queue.Count > 0) {
            steps++;
            int size = queue.Count;
            for (int s = 0; s < size; s++) {
                int mask = queue.Dequeue();
                for (int i = 0; i < total; i++) {
                    if ((mask & (1 << i)) != 0) {
                        int nxt = mask & ~clear[i];
                        if (nxt == 0) {
                            return steps;
                        }
                        if (!visited[nxt]) {
                            visited[nxt] = true;
                            queue.Enqueue(nxt);
                        }
                    }
                }
            }
        }
        return steps;
    }
}
```

```go
func removeOnes(grid [][]int) int {
    m, n := len(grid), len(grid[0])
    total := m * n
    initial := 0
    rowBits := make([]int, m)
    colBits := make([]int, n)

    for r := 0; r < m; r++ {
        for c := 0; c < n; c++ {
            bit := 1 << (r*n + c)
            rowBits[r] |= bit
            colBits[c] |= bit
            if grid[r][c] == 1 {
                initial |= bit
            }
        }
    }
    if initial == 0 {
        return 0
    }

    clear := make([]int, total)
    for i := 0; i < total; i++ {
        clear[i] = rowBits[i/n] | colBits[i%n]
    }

    visited := make([]bool, initial+1)
    visited[initial] = true
    queue := []int{initial}
    steps := 0

    for len(queue) > 0 {
        steps++
        var nextQueue []int
        for _, mask := range queue {
            for i := 0; i < total; i++ {
                if mask&(1<<i) != 0 {
                    nxt := mask &^ clear[i]
                    if nxt == 0 {
                        return steps
                    }
                    if !visited[nxt] {
                        visited[nxt] = true
                        nextQueue = append(nextQueue, nxt)
                    }
                }
            }
        }
        queue = nextQueue
    }
    return steps
}
```

```kotlin
class Solution {
    fun removeOnes(grid: Array<IntArray>): Int {
        val m = grid.size
        val n = grid[0].size
        val total = m * n
        var initial = 0
        val rowBits = IntArray(m)
        val colBits = IntArray(n)

        for (r in 0 until m) {
            for (c in 0 until n) {
                val bit = 1 shl (r * n + c)
                rowBits[r] = rowBits[r] or bit
                colBits[c] = colBits[c] or bit
                if (grid[r][c] == 1) {
                    initial = initial or bit
                }
            }
        }
        if (initial == 0) return 0

        val clear = IntArray(total) { i -> rowBits[i / n] or colBits[i % n] }
        val visited = BooleanArray(initial + 1)
        visited[initial] = true
        val queue = ArrayDeque<Int>()
        queue.addLast(initial)
        var steps = 0

        while (queue.isNotEmpty()) {
            steps++
            repeat(queue.size) {
                val mask = queue.removeFirst()
                for (i in 0 until total) {
                    if (mask and (1 shl i) != 0) {
                        val nxt = mask and clear[i].inv()
                        if (nxt == 0) return steps
                        if (!visited[nxt]) {
                            visited[nxt] = true
                            queue.addLast(nxt)
                        }
                    }
                }
            }
        }
        return steps
    }
}
```

```swift
class Solution {
    func removeOnes(_ grid: [[Int]]) -> Int {
        let m = grid.count
        let n = grid[0].count
        let total = m * n
        var initial = 0
        var rowBits = Array(repeating: 0, count: m)
        var colBits = Array(repeating: 0, count: n)

        for r in 0..<m {
            for c in 0..<n {
                let bit = 1 << (r * n + c)
                rowBits[r] |= bit
                colBits[c] |= bit
                if grid[r][c] == 1 {
                    initial |= bit
                }
            }
        }
        if initial == 0 { return 0 }

        var clear = Array(repeating: 0, count: total)
        for i in 0..<total {
            clear[i] = rowBits[i / n] | colBits[i % n]
        }

        var visited = Array(repeating: false, count: initial + 1)
        visited[initial] = true
        var queue = [initial]
        var steps = 0

        while !queue.isEmpty {
            steps += 1
            var nextQueue: [Int] = []
            for mask in queue {
                for i in 0..<total {
                    if (mask & (1 << i)) != 0 {
                        let nxt = mask & ~clear[i]
                        if nxt == 0 { return steps }
                        if !visited[nxt] {
                            visited[nxt] = true
                            nextQueue.append(nxt)
                        }
                    }
                }
            }
            queue = nextQueue
        }
        return steps
    }
}
```

```rust
impl Solution {
    pub fn remove_ones(grid: Vec<Vec<i32>>) -> i32 {
        let m = grid.len();
        let n = grid[0].len();
        let total = m * n;
        let mut initial = 0usize;
        let mut row_bits = vec![0usize; m];
        let mut col_bits = vec![0usize; n];

        for r in 0..m {
            for c in 0..n {
                let bit = 1usize << (r * n + c);
                row_bits[r] |= bit;
                col_bits[c] |= bit;
                if grid[r][c] == 1 {
                    initial |= bit;
                }
            }
        }
        if initial == 0 {
            return 0;
        }

        let clear: Vec<usize> = (0..total)
            .map(|i| row_bits[i / n] | col_bits[i % n])
            .collect();

        let mut visited = vec![false; initial + 1];
        visited[initial] = true;
        let mut queue = std::collections::VecDeque::new();
        queue.push_back(initial);
        let mut steps = 0;

        while !queue.is_empty() {
            steps += 1;
            for _ in 0..queue.len() {
                let mask = queue.pop_front().unwrap();
                for i in 0..total {
                    if mask & (1 << i) != 0 {
                        let nxt = mask & !clear[i];
                        if nxt == 0 {
                            return steps;
                        }
                        if !visited[nxt] {
                            visited[nxt] = true;
                            queue.push_back(nxt);
                        }
                    }
                }
            }
        }
        steps
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} grid
     * @return {number}
     */
    removeOnes(grid: number[][]): number {
        const m = grid.length;
        const n = grid[0].length;
        const total = m * n;
        let initial = 0;
        const rowBits: number[] = new Array(m).fill(0);
        const colBits: number[] = new Array(n).fill(0);

        for (let r = 0; r < m; r++) {
            for (let c = 0; c < n; c++) {
                const bit = 1 << (r * n + c);
                rowBits[r] |= bit;
                colBits[c] |= bit;
                if (grid[r][c] === 1) {
                    initial |= bit;
                }
            }
        }
        if (initial === 0) return 0;

        const clear: number[] = new Array(total);
        for (let i = 0; i < total; i++) {
            clear[i] = rowBits[Math.floor(i / n)] | colBits[i % n];
        }

        const visited = new Uint8Array(initial + 1);
        visited[initial] = 1;
        let queue: number[] = [initial];
        let steps = 0;

        while (queue.length > 0) {
            steps++;
            const nextQueue: number[] = [];
            for (const mask of queue) {
                for (let i = 0; i < total; i++) {
                    if (mask & (1 << i)) {
                        const nxt = mask & ~clear[i];
                        if (nxt === 0) return steps;
                        if (!visited[nxt]) {
                            visited[nxt] = 1;
                            nextQueue.push(nxt);
                        }
                    }
                }
            }
            queue = nextQueue;
        }
        return steps;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \cdot n \cdot 2^{m \cdot n})$
- Space complexity: $O(2^{m \cdot n})$

> Where $m$ is the number of rows and $n$ is the number of columns.

---

## 3. Dynamic Programming (Bitmask)

### Intuition

Every valid operation strictly reduces the bitmask representing the remaining `1`s because the chosen bit `i` is always cleared (`mask & ~clear[i] < mask`). This gives a natural topological order from `0` up to `initial`, allowing bottom-up dynamic programming.

Let `dp[mask]` be the minimum number of operations needed to clear all set bits in `mask`. Only submasks of `initial` can ever be reached, so we skip any `mask` with `(mask & initial) != mask` and transition from every set bit `i` via `dp[mask] = min(dp[mask], 1 + dp[mask & ~clear[i]])`.

### Algorithm

1. Encode `grid` into `initial` and precompute `clear[i] = rowBits[i / n] | colBits[i % n]` for every cell `i`.
2. Create an array `dp` of length `initial + 1` with `dp[0] = 0`.
3. For each `mask` from `1` to `initial`:
    - Skip `mask` if `(mask & initial) != mask`.
    - Initialize `dp[mask] = total` and try every cell `i` where bit `i` is set in `mask`, updating `dp[mask] = min(dp[mask], 1 + dp[mask & ~clear[i]])`.
4. Return `dp[initial]`.

::tabs-start

```python
class Solution:
    def removeOnes(self, grid: List[List[int]]) -> int:
        m, n = len(grid), len(grid[0])
        total = m * n
        initial = 0
        row_bits = [0] * m
        col_bits = [0] * n

        for r in range(m):
            for c in range(n):
                bit = 1 << (r * n + c)
                row_bits[r] |= bit
                col_bits[c] |= bit
                if grid[r][c] == 1:
                    initial |= bit

        clear = [row_bits[i // n] | col_bits[i % n] for i in range(total)]
        dp = [0] * (initial + 1)

        for mask in range(1, initial + 1):
            if (mask & initial) != mask:
                continue
            best = total
            for i in range(total):
                if mask & (1 << i):
                    cand = 1 + dp[mask & ~clear[i]]
                    if cand < best:
                        best = cand
            dp[mask] = best

        return dp[initial]
```

```java
public class Solution {
    public int removeOnes(int[][] grid) {
        int m = grid.length, n = grid[0].length, total = m * n;
        int initial = 0;
        int[] rowBits = new int[m];
        int[] colBits = new int[n];

        for (int r = 0; r < m; r++) {
            for (int c = 0; c < n; c++) {
                int bit = 1 << (r * n + c);
                rowBits[r] |= bit;
                colBits[c] |= bit;
                if (grid[r][c] == 1) {
                    initial |= bit;
                }
            }
        }

        int[] clear = new int[total];
        for (int i = 0; i < total; i++) {
            clear[i] = rowBits[i / n] | colBits[i % n];
        }

        int[] dp = new int[initial + 1];
        for (int mask = 1; mask <= initial; mask++) {
            if ((mask & initial) != mask) {
                continue;
            }
            int best = total;
            for (int i = 0; i < total; i++) {
                if ((mask & (1 << i)) != 0) {
                    best = Math.min(best, 1 + dp[mask & ~clear[i]]);
                }
            }
            dp[mask] = best;
        }
        return dp[initial];
    }
}
```

```cpp
class Solution {
public:
    int removeOnes(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size(), total = m * n;
        int initial = 0;
        vector<int> rowBits(m, 0), colBits(n, 0);

        for (int r = 0; r < m; r++) {
            for (int c = 0; c < n; c++) {
                int bit = 1 << (r * n + c);
                rowBits[r] |= bit;
                colBits[c] |= bit;
                if (grid[r][c] == 1) {
                    initial |= bit;
                }
            }
        }

        vector<int> clear(total);
        for (int i = 0; i < total; i++) {
            clear[i] = rowBits[i / n] | colBits[i % n];
        }

        vector<int> dp(initial + 1, 0);
        for (int mask = 1; mask <= initial; mask++) {
            if ((mask & initial) != mask) {
                continue;
            }
            int best = total;
            for (int i = 0; i < total; i++) {
                if (mask & (1 << i)) {
                    best = min(best, 1 + dp[mask & ~clear[i]]);
                }
            }
            dp[mask] = best;
        }
        return dp[initial];
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} grid
     * @return {number}
     */
    removeOnes(grid) {
        const m = grid.length;
        const n = grid[0].length;
        const total = m * n;
        let initial = 0;
        const rowBits = new Array(m).fill(0);
        const colBits = new Array(n).fill(0);

        for (let r = 0; r < m; r++) {
            for (let c = 0; c < n; c++) {
                const bit = 1 << (r * n + c);
                rowBits[r] |= bit;
                colBits[c] |= bit;
                if (grid[r][c] === 1) {
                    initial |= bit;
                }
            }
        }

        const clear = new Array(total);
        for (let i = 0; i < total; i++) {
            clear[i] = rowBits[Math.floor(i / n)] | colBits[i % n];
        }

        const dp = new Int32Array(initial + 1);
        for (let mask = 1; mask <= initial; mask++) {
            if ((mask & initial) !== mask) continue;
            let best = total;
            for (let i = 0; i < total; i++) {
                if (mask & (1 << i)) {
                    best = Math.min(best, 1 + dp[mask & ~clear[i]]);
                }
            }
            dp[mask] = best;
        }
        return dp[initial];
    }
}
```

```csharp
public class Solution {
    public int RemoveOnes(int[][] grid) {
        int m = grid.Length, n = grid[0].Length, total = m * n;
        int initial = 0;
        int[] rowBits = new int[m];
        int[] colBits = new int[n];

        for (int r = 0; r < m; r++) {
            for (int c = 0; c < n; c++) {
                int bit = 1 << (r * n + c);
                rowBits[r] |= bit;
                colBits[c] |= bit;
                if (grid[r][c] == 1) {
                    initial |= bit;
                }
            }
        }

        int[] clear = new int[total];
        for (int i = 0; i < total; i++) {
            clear[i] = rowBits[i / n] | colBits[i % n];
        }

        int[] dp = new int[initial + 1];
        for (int mask = 1; mask <= initial; mask++) {
            if ((mask & initial) != mask) {
                continue;
            }
            int best = total;
            for (int i = 0; i < total; i++) {
                if ((mask & (1 << i)) != 0) {
                    best = Math.Min(best, 1 + dp[mask & ~clear[i]]);
                }
            }
            dp[mask] = best;
        }
        return dp[initial];
    }
}
```

```go
func removeOnes(grid [][]int) int {
    m, n := len(grid), len(grid[0])
    total := m * n
    initial := 0
    rowBits := make([]int, m)
    colBits := make([]int, n)

    for r := 0; r < m; r++ {
        for c := 0; c < n; c++ {
            bit := 1 << (r*n + c)
            rowBits[r] |= bit
            colBits[c] |= bit
            if grid[r][c] == 1 {
                initial |= bit
            }
        }
    }

    clear := make([]int, total)
    for i := 0; i < total; i++ {
        clear[i] = rowBits[i/n] | colBits[i%n]
    }

    dp := make([]int, initial+1)
    for mask := 1; mask <= initial; mask++ {
        if mask&initial != mask {
            continue
        }
        best := total
        for i := 0; i < total; i++ {
            if mask&(1<<i) != 0 {
                cand := 1 + dp[mask&^clear[i]]
                if cand < best {
                    best = cand
                }
            }
        }
        dp[mask] = best
    }
    return dp[initial]
}
```

```kotlin
class Solution {
    fun removeOnes(grid: Array<IntArray>): Int {
        val m = grid.size
        val n = grid[0].size
        val total = m * n
        var initial = 0
        val rowBits = IntArray(m)
        val colBits = IntArray(n)

        for (r in 0 until m) {
            for (c in 0 until n) {
                val bit = 1 shl (r * n + c)
                rowBits[r] = rowBits[r] or bit
                colBits[c] = colBits[c] or bit
                if (grid[r][c] == 1) {
                    initial = initial or bit
                }
            }
        }

        val clear = IntArray(total) { i -> rowBits[i / n] or colBits[i % n] }
        val dp = IntArray(initial + 1)

        for (mask in 1..initial) {
            if (mask and initial != mask) continue
            var best = total
            for (i in 0 until total) {
                if (mask and (1 shl i) != 0) {
                    best = minOf(best, 1 + dp[mask and clear[i].inv()])
                }
            }
            dp[mask] = best
        }
        return dp[initial]
    }
}
```

```swift
class Solution {
    func removeOnes(_ grid: [[Int]]) -> Int {
        let m = grid.count
        let n = grid[0].count
        let total = m * n
        var initial = 0
        var rowBits = Array(repeating: 0, count: m)
        var colBits = Array(repeating: 0, count: n)

        for r in 0..<m {
            for c in 0..<n {
                let bit = 1 << (r * n + c)
                rowBits[r] |= bit
                colBits[c] |= bit
                if grid[r][c] == 1 {
                    initial |= bit
                }
            }
        }

        var clear = Array(repeating: 0, count: total)
        for i in 0..<total {
            clear[i] = rowBits[i / n] | colBits[i % n]
        }

        var dp = Array(repeating: 0, count: initial + 1)
        if initial == 0 { return 0 }

        for mask in 1...initial {
            if (mask & initial) != mask { continue }
            var best = total
            for i in 0..<total {
                if (mask & (1 << i)) != 0 {
                    best = min(best, 1 + dp[mask & ~clear[i]])
                }
            }
            dp[mask] = best
        }
        return dp[initial]
    }
}
```

```rust
impl Solution {
    pub fn remove_ones(grid: Vec<Vec<i32>>) -> i32 {
        let m = grid.len();
        let n = grid[0].len();
        let total = m * n;
        let mut initial = 0usize;
        let mut row_bits = vec![0usize; m];
        let mut col_bits = vec![0usize; n];

        for r in 0..m {
            for c in 0..n {
                let bit = 1usize << (r * n + c);
                row_bits[r] |= bit;
                col_bits[c] |= bit;
                if grid[r][c] == 1 {
                    initial |= bit;
                }
            }
        }

        let clear: Vec<usize> = (0..total)
            .map(|i| row_bits[i / n] | col_bits[i % n])
            .collect();

        let mut dp = vec![0i32; initial + 1];
        for mask in 1..=initial {
            if mask & initial != mask {
                continue;
            }
            let mut best = total as i32;
            for i in 0..total {
                if mask & (1 << i) != 0 {
                    best = best.min(1 + dp[mask & !clear[i]]);
                }
            }
            dp[mask] = best;
        }
        dp[initial]
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} grid
     * @return {number}
     */
    removeOnes(grid: number[][]): number {
        const m = grid.length;
        const n = grid[0].length;
        const total = m * n;
        let initial = 0;
        const rowBits: number[] = new Array(m).fill(0);
        const colBits: number[] = new Array(n).fill(0);

        for (let r = 0; r < m; r++) {
            for (let c = 0; c < n; c++) {
                const bit = 1 << (r * n + c);
                rowBits[r] |= bit;
                colBits[c] |= bit;
                if (grid[r][c] === 1) {
                    initial |= bit;
                }
            }
        }

        const clear: number[] = new Array(total);
        for (let i = 0; i < total; i++) {
            clear[i] = rowBits[Math.floor(i / n)] | colBits[i % n];
        }

        const dp = new Int32Array(initial + 1);
        for (let mask = 1; mask <= initial; mask++) {
            if ((mask & initial) !== mask) continue;
            let best = total;
            for (let i = 0; i < total; i++) {
                if (mask & (1 << i)) {
                    best = Math.min(best, 1 + dp[mask & ~clear[i]]);
                }
            }
            dp[mask] = best;
        }
        return dp[initial];
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \cdot n \cdot 2^{m \cdot n})$
- Space complexity: $O(2^{m \cdot n})$

> Where $m$ is the number of rows and $n$ is the number of columns.

---

## Common Pitfalls

### Choosing a Cell That Has Already Become Zero

You may only pick a cell `(r, c)` that currently contains `1`, not one that started as `1` and was already zeroed out by an earlier operation. For example, in `[[1, 0], [0, 1]]`, you cannot pick `(0, 1)` to clear both ones in one move because `(0, 1)` is `0`. Always check that neither row `r` nor column `c` has been cleared (or that bit `r * n + c` is still set in the current bitmask).

### Corrupting the Grid During In-Place Backtracking

If you modify `grid` in place to clear a row and column, setting all cells in that row and column back to `1` during backtracking will corrupt cells that were originally `0`. Either record the exact coordinates changed before recursing, or avoid mutating `grid` altogether by tracking cleared rows and columns with bitmasks.

### Greedy Selection Fails to Find the Minimum

Greedily choosing the `1` cell whose row and column contain the most remaining `1`s does not always produce the minimum number of operations. Two operations on cells with fewer ones can sometimes cover the entire grid where a greedy first move leaves isolated ones behind, so exploring all valid choices is necessary.
