## Prerequisites

- **Grid Traversal** — Checking the four neighbors of a cell and staying within the grid
- **Depth-First Search** — Using a stack to explore a connected component

---

## 1. Iterative Depth-First Search

### Intuition

The divisibility test applies to the sum of an entire island. A cell worth `2` might belong to an island worth `9`, so testing individual cells can give the wrong answer.

Start at any positive cell and follow every path through neighboring land. Each newly reached cell adds its value to the same running sum. After recording a cell's value, set it to zero. This makes the cell look like water to any path that reaches it again. When the stack empties, we have visited exactly one island and can test its sum.

Consider the grid `[[2,4,0,5], [0,3,0,0], [0,0,6,0]]` with `k = 3`. Starting at the top left gives the connected values `2`, `4` and `3`, which sum to `9`. The isolated `5` fails the divisibility test. The `6` touches `3` diagonally, so it forms its own island and passes. The total count is `2`.

### Algorithm

1. Scan every cell, skipping zeros.
2. For each positive cell, start an island sum with its value, set it to zero and push its coordinates onto a stack.
3. Pop a cell and check the neighbors above, below, to the left and to the right. For each in-bounds positive neighbor, add its value, set it to zero and push it onto the stack.
4. Repeat until the stack is empty. Increment the answer if the island sum is divisible by `k`.
5. Continue scanning and return the count.

::tabs-start

```python
class Solution:
    def countIslands(self, grid: List[List[int]], k: int) -> int:
        m, n = len(grid), len(grid[0])
        count = 0
        for i in range(m):
            for j in range(n):
                if grid[i][j] == 0:
                    continue
                total = grid[i][j]
                grid[i][j] = 0
                stack = [(i, j)]
                while stack:
                    x, y = stack.pop()
                    for u, v in ((x - 1, y), (x + 1, y), (x, y - 1), (x, y + 1)):
                        if 0 <= u < m and 0 <= v < n and grid[u][v]:
                            total += grid[u][v]
                            grid[u][v] = 0
                            stack.append((u, v))
                if total % k == 0:
                    count += 1
        return count
```

```java
class Solution {
    public int countIslands(int[][] grid, int k) {
        int m = grid.length, n = grid[0].length, count = 0;
        int[] dirs = {-1, 0, 1, 0, -1};
        Deque<Integer> stack = new ArrayDeque<>();
        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                if (grid[i][j] == 0) continue;
                long total = grid[i][j];
                grid[i][j] = 0;
                stack.push(i * n + j);
                while (!stack.isEmpty()) {
                    int pos = stack.pop();
                    for (int d = 0; d < 4; ++d) {
                        int x = pos / n + dirs[d], y = pos % n + dirs[d + 1];
                        if (x < 0 || x >= m || y < 0 || y >= n || grid[x][y] == 0) continue;
                        total += grid[x][y];
                        grid[x][y] = 0;
                        stack.push(x * n + y);
                    }
                }
                if (total % k == 0) ++count;
            }
        }
        return count;
    }
}
```

```cpp
class Solution {
public:
    int countIslands(vector<vector<int>>& grid, int k) {
        int m = grid.size(), n = grid[0].size(), count = 0;
        int dirs[] = {-1, 0, 1, 0, -1};
        stack<int> pending;
        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                if (grid[i][j] == 0) continue;
                long long total = grid[i][j];
                grid[i][j] = 0;
                pending.push(i * n + j);
                while (!pending.empty()) {
                    int pos = pending.top();
                    pending.pop();
                    for (int d = 0; d < 4; ++d) {
                        int x = pos / n + dirs[d], y = pos % n + dirs[d + 1];
                        if (x < 0 || x >= m || y < 0 || y >= n || grid[x][y] == 0) continue;
                        total += grid[x][y];
                        grid[x][y] = 0;
                        pending.push(x * n + y);
                    }
                }
                if (total % k == 0) ++count;
            }
        }
        return count;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} grid
     * @param {number} k
     * @return {number}
     */
    countIslands(grid, k) {
        const m = grid.length,
            n = grid[0].length;
        const dirs = [-1, 0, 1, 0, -1];
        let count = 0;
        for (let i = 0; i < m; ++i) {
            for (let j = 0; j < n; ++j) {
                if (grid[i][j] === 0) continue;
                let total = grid[i][j];
                grid[i][j] = 0;
                const stack = [i * n + j];
                while (stack.length) {
                    const pos = stack.pop();
                    for (let d = 0; d < 4; d++) {
                        const x = Math.floor(pos / n) + dirs[d],
                            y = (pos % n) + dirs[d + 1];
                        if (x < 0 || x >= m || y < 0 || y >= n || !grid[x][y])
                            continue;
                        total += grid[x][y];
                        grid[x][y] = 0;
                        stack.push(x * n + y);
                    }
                }
                if (total % k === 0) count++;
            }
        }
        return count;
    }
}
```

```csharp
public class Solution {
    public int CountIslands(int[][] grid, int k) {
        int m = grid.Length, n = grid[0].Length, count = 0;
        int[] dirs = {-1, 0, 1, 0, -1};
        var stack = new Stack<int>();
        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                if (grid[i][j] == 0) continue;
                long total = grid[i][j];
                grid[i][j] = 0;
                stack.Push(i * n + j);
                while (stack.Count != 0) {
                    int pos = stack.Pop();
                    for (int d = 0; d < 4; ++d) {
                        int x = pos / n + dirs[d], y = pos % n + dirs[d + 1];
                        if (x < 0 || x >= m || y < 0 || y >= n || grid[x][y] == 0) continue;
                        total += grid[x][y];
                        grid[x][y] = 0;
                        stack.Push(x * n + y);
                    }
                }
                if (total % k == 0) ++count;
            }
        }
        return count;
    }
}
```

```go
func countIslands(grid [][]int, k int) int {
    m, n := len(grid), len(grid[0])
    dirs := []int{-1, 0, 1, 0, -1}
    count := 0
    for i := range grid {
        for j := range grid[i] {
            if grid[i][j] == 0 { continue }
            total := int64(grid[i][j])
            grid[i][j] = 0
            stack := []int{i*n + j}
            for len(stack) > 0 {
                pos := stack[len(stack)-1]
                stack = stack[:len(stack)-1]
                for d := 0; d < 4; d++ {
                    x, y := pos/n + dirs[d], pos%n + dirs[d+1]
                    if x < 0 || x >= m || y < 0 || y >= n || grid[x][y] == 0 { continue }
                    total += int64(grid[x][y])
                    grid[x][y] = 0
                    stack = append(stack, x*n + y)
                }
            }
            if total % int64(k) == 0 { count++ }
        }
    }
    return count
}
```

```kotlin
class Solution {
    fun countIslands(grid: Array<IntArray>, k: Int): Int {
        val n = grid[0].size
        val dirs = intArrayOf(-1, 0, 1, 0, -1)
        val stack = java.util.ArrayDeque<Int>()
        var count = 0
        for (i in grid.indices) {
            for (j in grid[i].indices) {
                if (grid[i][j] == 0) continue
                var total = grid[i][j].toLong()
                grid[i][j] = 0
                stack.push(i * n + j)
                while (stack.isNotEmpty()) {
                    val pos = stack.pop()
                    for (d in 0..3) {
                        val x = pos / n + dirs[d]
                        val y = pos % n + dirs[d + 1]
                        if (x !in grid.indices || y !in 0 until n || grid[x][y] == 0) continue
                        total += grid[x][y]
                        grid[x][y] = 0
                        stack.push(x * n + y)
                    }
                }
                if (total % k == 0L) count++
            }
        }
        return count
    }
}
```

```swift
class Solution {
    func countIslands(_ grid: [[Int]], _ k: Int) -> Int {
        var grid = grid
        let m = grid.count, n = grid[0].count
        let dirs = [-1, 0, 1, 0, -1]
        var count = 0
        for i in 0..<m {
            for j in 0..<n {
                if grid[i][j] == 0 { continue }
                var total = grid[i][j]
                grid[i][j] = 0
                var stack = [(i, j)]
                while let (u, v) = stack.popLast() {
                    for d in 0..<4 {
                        let x = u + dirs[d], y = v + dirs[d + 1]
                        if x < 0 || x >= m || y < 0 || y >= n || grid[x][y] == 0 { continue }
                        total += grid[x][y]
                        grid[x][y] = 0
                        stack.append((x, y))
                    }
                }
                if total % k == 0 { count += 1 }
            }
        }
        return count
    }
}
```

```rust
impl Solution {
    pub fn count_islands(grid: Vec<Vec<i32>>, k: i32) -> i32 {
        let mut grid = grid;
        let (m, n) = (grid.len(), grid[0].len());
        let mut count = 0;
        for i in 0..m {
            for j in 0..n {
                if grid[i][j] == 0 { continue; }
                let mut total = i64::from(grid[i][j]);
                grid[i][j] = 0;
                let mut stack = vec![(i, j)];
                while let Some((u, v)) = stack.pop() {
                    for (x, y) in [(u.wrapping_sub(1), v), (u + 1, v),
                                   (u, v.wrapping_sub(1)), (u, v + 1)] {
                        if x >= m || y >= n || grid[x][y] == 0 { continue; }
                        total += i64::from(grid[x][y]);
                        grid[x][y] = 0;
                        stack.push((x, y));
                    }
                }
                if total % i64::from(k) == 0 { count += 1; }
            }
        }
        count
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} grid
     * @param {number} k
     * @return {number}
     */
    countIslands(grid: number[][], k: number): number {
        const m = grid.length,
            n = grid[0].length;
        const dirs = [-1, 0, 1, 0, -1];
        let count = 0;
        for (let i = 0; i < m; ++i) {
            for (let j = 0; j < n; ++j) {
                if (grid[i][j] === 0) continue;
                let total = grid[i][j];
                grid[i][j] = 0;
                const stack = [i * n + j];
                while (stack.length) {
                    const pos = stack.pop()!;
                    for (let d = 0; d < 4; d++) {
                        const x = Math.floor(pos / n) + dirs[d],
                            y = (pos % n) + dirs[d + 1];
                        if (x < 0 || x >= m || y < 0 || y >= n || !grid[x][y])
                            continue;
                        total += grid[x][y];
                        grid[x][y] = 0;
                        stack.push(x * n + y);
                    }
                }
                if (total % k === 0) count++;
            }
        }
        return count;
    }
}
```

::tabs-end

### Time & Space Complexity

- For a grid with $m$ rows and $n$ columns, the scan takes $O(mn)$ time. Each land cell enters the stack once and has at most four neighbors.
- The stack can hold $O(mn)$ cells. We reuse the grid to mark visited land.

---

## Common Pitfalls

### Marking Cells Too Late

Two paths may reach the same cell before it is popped. Mark each cell as soon as it enters the stack to avoid adding its value twice.

### Overflowing the Island Sum

One island can have a sum of $10^{11}$. Use a 64-bit total in fixed-width languages, even though every cell value fits in 32 bits.
