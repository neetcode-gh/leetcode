## Prerequisites

- **Breadth-First Search** - Visit cells in order of shortest distance from a starting cell.
- **Queues** - Process discovered cells in first-in, first-out order.

---

## 1. Breadth-First Search From the Entrance

### Intuition

Every move costs exactly one step. We can first search the cells one step from the entrance, then those two steps away, and so on. A queue gives us this order automatically. The first exit we take out of the queue must have the smallest distance because every shorter route has already been explored.

Consider the following maze with the entrance at `[1,1]`.

```
+++++
+...+
+.+..
+++++
```

From the entrance, we can move down to `[2,1]` or right to `[1,2]`. The lower branch ends immediately. The other branch leads through `[1,3]` and `[2,3]` to the open border cell `[2,4]`. We reach that exit in four steps.

We can mark a visited cell by turning it into a wall as soon as it joins the queue. Its first arrival already used the fewest steps, so reaching it again cannot improve our answer.

### Algorithm

1. Enqueue the entrance with distance zero and mark the cell visited.
2. Remove the front cell with its distance. If the distance is positive and the cell lies on any border, return the distance.
3. Check its four neighbors. For each open neighbor inside the grid, mark it visited and enqueue it with distance increased by one.
4. Repeat until an exit is found. If the queue becomes empty, return `-1`.

::tabs-start

```python
class Solution:
    def nearestExit(self, maze: List[List[str]], entrance: List[int]) -> int:
        m, n = len(maze), len(maze[0])
        row, col = entrance
        queue = deque([(row, col, 0)])
        maze[row][col] = '+'

        while queue:
            row, col, steps = queue.popleft()
            if steps and (row in (0, m - 1) or col in (0, n - 1)):
                return steps

            for r, c in ((row - 1, col), (row + 1, col), (row, col - 1), (row, col + 1)):
                if 0 <= r < m and 0 <= c < n and maze[r][c] == '.':
                    maze[r][c] = '+'
                    queue.append((r, c, steps + 1))
        return -1
```

```java
class Solution {
    public int nearestExit(char[][] maze, int[] entrance) {
        int m = maze.length, n = maze[0].length;
        int[][] directions = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
        Queue<int[]> queue = new ArrayDeque<>();
        queue.offer(new int[]{entrance[0], entrance[1], 0});
        maze[entrance[0]][entrance[1]] = '+';

        while (!queue.isEmpty()) {
            int[] cell = queue.poll();
            int row = cell[0], col = cell[1], steps = cell[2];
            if (steps > 0 && (row == 0 || row == m - 1 || col == 0 || col == n - 1)) {
                return steps;
            }

            for (int[] dir : directions) {
                int r = row + dir[0], c = col + dir[1];
                if (r >= 0 && r < m && c >= 0 && c < n && maze[r][c] == '.') {
                    maze[r][c] = '+';
                    queue.offer(new int[]{r, c, steps + 1});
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
    int nearestExit(vector<vector<char>>& maze, vector<int>& entrance) {
        int m = maze.size(), n = maze[0].size();
        int directions[][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
        queue<array<int, 3>> q;
        q.push({entrance[0], entrance[1], 0});
        maze[entrance[0]][entrance[1]] = '+';

        while (!q.empty()) {
            auto [row, col, steps] = q.front();
            q.pop();
            if (steps > 0 && (row == 0 || row == m - 1 || col == 0 || col == n - 1)) {
                return steps;
            }

            for (auto [dr, dc] : directions) {
                int r = row + dr, c = col + dc;
                if (r >= 0 && r < m && c >= 0 && c < n && maze[r][c] == '.') {
                    maze[r][c] = '+';
                    q.push({r, c, steps + 1});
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
     * @param {string[][]} maze
     * @param {number[]} entrance
     * @return {number}
     */
    nearestExit(maze, entrance) {
        const m = maze.length,
            n = maze[0].length;
        const directions = [
            [-1, 0],
            [1, 0],
            [0, -1],
            [0, 1],
        ];
        const queue = [[entrance[0], entrance[1], 0]];
        maze[entrance[0]][entrance[1]] = '+';

        for (let head = 0; head < queue.length; head++) {
            const [row, col, steps] = queue[head];
            if (
                steps > 0 &&
                (row === 0 || row === m - 1 || col === 0 || col === n - 1)
            ) {
                return steps;
            }

            for (const [dr, dc] of directions) {
                const r = row + dr,
                    c = col + dc;
                if (r >= 0 && r < m && c >= 0 && c < n && maze[r][c] === '.') {
                    maze[r][c] = '+';
                    queue.push([r, c, steps + 1]);
                }
            }
        }
        return -1;
    }
}
```

```csharp
public class Solution {
    public int NearestExit(char[][] maze, int[] entrance) {
        int m = maze.Length, n = maze[0].Length;
        var directions = new[] { (-1, 0), (1, 0), (0, -1), (0, 1) };
        var queue = new Queue<(int, int, int)>();
        queue.Enqueue((entrance[0], entrance[1], 0));
        maze[entrance[0]][entrance[1]] = '+';

        while (queue.Count > 0) {
            var (row, col, steps) = queue.Dequeue();
            if (steps > 0 && (row == 0 || row == m - 1 || col == 0 || col == n - 1)) {
                return steps;
            }

            foreach (var (dr, dc) in directions) {
                int r = row + dr, c = col + dc;
                if (r >= 0 && r < m && c >= 0 && c < n && maze[r][c] == '.') {
                    maze[r][c] = '+';
                    queue.Enqueue((r, c, steps + 1));
                }
            }
        }
        return -1;
    }
}
```

```go
func nearestExit(maze [][]byte, entrance []int) int {
    m, n := len(maze), len(maze[0])
    directions := [][2]int{{-1, 0}, {1, 0}, {0, -1}, {0, 1}}
    queue := [][3]int{{entrance[0], entrance[1], 0}}
    maze[entrance[0]][entrance[1]] = '+'

    for len(queue) > 0 {
        row, col, steps := queue[0][0], queue[0][1], queue[0][2]
        queue = queue[1:]
        if steps > 0 && (row == 0 || row == m-1 || col == 0 || col == n-1) {
            return steps
        }

        for _, dir := range directions {
            r, c := row+dir[0], col+dir[1]
            if r >= 0 && r < m && c >= 0 && c < n && maze[r][c] == '.' {
                maze[r][c] = '+'
                queue = append(queue, [3]int{r, c, steps+1})
            }
        }
    }
    return -1
}
```

```kotlin
class Solution {
    fun nearestExit(maze: Array<CharArray>, entrance: IntArray): Int {
        val m = maze.size
        val n = maze[0].size
        val directions = listOf(-1 to 0, 1 to 0, 0 to -1, 0 to 1)
        val queue = ArrayDeque<Triple<Int, Int, Int>>()
        queue.add(Triple(entrance[0], entrance[1], 0))
        maze[entrance[0]][entrance[1]] = '+'

        while (queue.isNotEmpty()) {
            val (row, col, steps) = queue.removeFirst()
            if (steps > 0 && (row == 0 || row == m - 1 || col == 0 || col == n - 1)) {
                return steps
            }

            for ((dr, dc) in directions) {
                val r = row + dr
                val c = col + dc
                if (r in 0 until m && c in 0 until n && maze[r][c] == '.') {
                    maze[r][c] = '+'
                    queue.add(Triple(r, c, steps + 1))
                }
            }
        }
        return -1
    }
}
```

```swift
class Solution {
    func nearestExit(_ maze: [[Character]], _ entrance: [Int]) -> Int {
        var maze = maze
        let m = maze.count, n = maze[0].count
        let directions = [(-1, 0), (1, 0), (0, -1), (0, 1)]
        var queue = [(entrance[0], entrance[1], 0)]
        var head = 0
        maze[entrance[0]][entrance[1]] = "+"

        while head < queue.count {
            let (row, col, steps) = queue[head]
            head += 1
            if steps > 0 && (row == 0 || row == m - 1 || col == 0 || col == n - 1) {
                return steps
            }

            for (dr, dc) in directions {
                let r = row + dr, c = col + dc
                if r >= 0 && r < m && c >= 0 && c < n && maze[r][c] == "." {
                    maze[r][c] = "+"
                    queue.append((r, c, steps + 1))
                }
            }
        }
        return -1
    }
}
```

```rust
impl Solution {
    pub fn nearest_exit(maze: Vec<Vec<char>>, entrance: Vec<i32>) -> i32 {
        let mut maze = maze;
        let (m, n) = (maze.len(), maze[0].len());
        let (row, col) = (entrance[0] as usize, entrance[1] as usize);
        let mut queue = VecDeque::from([(row, col, 0)]);
        maze[row][col] = '+';

        while let Some((row, col, steps)) = queue.pop_front() {
            if steps > 0 && (row == 0 || row == m - 1 || col == 0 || col == n - 1) {
                return steps;
            }

            for (dr, dc) in [(-1, 0), (1, 0), (0, -1), (0, 1)] {
                let r = (row as i32 + dr) as usize;
                let c = (col as i32 + dc) as usize;
                if r < m && c < n && maze[r][c] == '.' {
                    maze[r][c] = '+';
                    queue.push_back((r, c, steps + 1));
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
     * @param {string[][]} maze
     * @param {number[]} entrance
     * @return {number}
     */
    nearestExit(maze: string[][], entrance: number[]): number {
        const m = maze.length,
            n = maze[0].length;
        const directions = [
            [-1, 0],
            [1, 0],
            [0, -1],
            [0, 1],
        ];
        const queue = [[entrance[0], entrance[1], 0]];
        maze[entrance[0]][entrance[1]] = '+';

        for (let head = 0; head < queue.length; head++) {
            const [row, col, steps] = queue[head];
            if (
                steps > 0 &&
                (row === 0 || row === m - 1 || col === 0 || col === n - 1)
            ) {
                return steps;
            }

            for (const [dr, dc] of directions) {
                const r = row + dr,
                    c = col + dc;
                if (r >= 0 && r < m && c >= 0 && c < n && maze[r][c] === '.') {
                    maze[r][c] = '+';
                    queue.push([r, c, steps + 1]);
                }
            }
        }
        return -1;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity is $O(mn)$ because each cell enters the queue at most once and we check four directions per cell.
- Space complexity is $O(mn)$ in the worst case for the queue.

> Here $m$ is the number of rows and $n$ is the number of columns.

---

## Common Pitfalls

### Treating the Entrance as an Exit

Even if the entrance is on the border, it cannot be the exit. Requiring a positive distance handles this case, including a maze with just one cell.

### Counting a Step Outside the Grid

The route ends when we arrive at an open border cell. Adding another step to leave the grid makes every reachable answer one too large.
