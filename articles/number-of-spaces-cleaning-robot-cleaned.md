## Prerequisites

Before attempting this problem, you should be comfortable with:

- **2D Grid Simulation** - Tracking position and rotating through four cardinal directions using direction vectors
- **State Space & Cycle Detection** - Recognizing that deterministic movement over a finite set of `(row, col, direction)` states must eventually repeat
- **Bit Manipulation (Bitmasks)** - Packing four directional flags into 4 bits of an integer to eliminate hash set overhead

---

## 1. Simulation with Hash Set

### Intuition

At any moment, the robot's future trajectory is completely determined by its current position `(r, c)` and its facing direction `d` (Right, Down, Left, or Up). Because the grid has $m \cdot n$ cells and only $4$ directions, there are at most $4mn$ possible states `(r, c, d)`.

By the Pigeonhole Principle, the robot must eventually revisit some `(r, c, d)` state. Once it enters a previously visited `(r, c, d)` state, its deterministic rules force it to repeat the exact same loop forever, so it will never reach any new cell. We can simulate the robot step by step using a hash set of visited `(r, c, d)` states to detect the loop and another hash set of `(r, c)` coordinates to count distinct cleaned cells.

### Algorithm

1. Define the four clockwise directions: Right `(0, 1)`, Down `(1, 0)`, Left `(0, -1)`, and Up `(-1, 0)`.
2. Initialize `r = 0`, `c = 0`, `d = 0`, an empty `visited` set for `(r, c, d)` states, and an empty `cleaned` set for `(r, c)` cells.
3. While the current state `(r, c, d)` is not in `visited`:
    - Add `(r, c, d)` to `visited` and `(r, c)` to `cleaned`.
    - Compute the candidate next cell `(nr, nc) = (r + dr[d], c + dc[d])`.
    - If `(nr, nc)` is within bounds and `room[nr][nc] == 0`, move to `(nr, nc)`.
    - Otherwise, stay at `(r, c)` and turn clockwise: `d = (d + 1) % 4`.
4. Return the size of `cleaned`.

::tabs-start

```python
class Solution:
    def numberOfCleanRooms(self, room: List[List[int]]) -> int:
        m, n = len(room), len(room[0])
        dirs = [(0, 1), (1, 0), (0, -1), (-1, 0)]
        visited = set()
        cleaned = set()
        r = c = d = 0

        while (r, c, d) not in visited:
            visited.add((r, c, d))
            cleaned.add((r, c))
            nr, nc = r + dirs[d][0], c + dirs[d][1]
            if 0 <= nr < m and 0 <= nc < n and room[nr][nc] == 0:
                r, c = nr, nc
            else:
                d = (d + 1) % 4

        return len(cleaned)
```

```java
class Solution {
    public int numberOfCleanRooms(int[][] room) {
        int m = room.length, n = room[0].length;
        int[] dr = {0, 1, 0, -1};
        int[] dc = {1, 0, -1, 0};
        Set<Integer> visited = new HashSet<>();
        Set<Integer> cleaned = new HashSet<>();
        int r = 0, c = 0, d = 0;

        while (visited.add((r * n + c) * 4 + d)) {
            cleaned.add(r * n + c);
            int nr = r + dr[d], nc = c + dc[d];
            if (nr >= 0 && nr < m && nc >= 0 && nc < n && room[nr][nc] == 0) {
                r = nr;
                c = nc;
            } else {
                d = (d + 1) % 4;
            }
        }
        return cleaned.size();
    }
}
```

```cpp
class Solution {
public:
    int numberOfCleanRooms(vector<vector<int>>& room) {
        int m = room.size(), n = room[0].size();
        int dr[] = {0, 1, 0, -1};
        int dc[] = {1, 0, -1, 0};
        unordered_set<int> visited, cleaned;
        int r = 0, c = 0, d = 0;

        while (visited.insert((r * n + c) * 4 + d).second) {
            cleaned.insert(r * n + c);
            int nr = r + dr[d], nc = c + dc[d];
            if (nr >= 0 && nr < m && nc >= 0 && nc < n && room[nr][nc] == 0) {
                r = nr;
                c = nc;
            } else {
                d = (d + 1) % 4;
            }
        }
        return cleaned.size();
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} room
     * @return {number}
     */
    numberOfCleanRooms(room) {
        const m = room.length;
        const n = room[0].length;
        const dr = [0, 1, 0, -1];
        const dc = [1, 0, -1, 0];
        const visited = new Set();
        const cleaned = new Set();
        let r = 0,
            c = 0,
            d = 0;

        while (true) {
            const state = (r * n + c) * 4 + d;
            if (visited.has(state)) {
                break;
            }
            visited.add(state);
            cleaned.add(r * n + c);
            const nr = r + dr[d];
            const nc = c + dc[d];
            if (nr >= 0 && nr < m && nc >= 0 && nc < n && room[nr][nc] === 0) {
                r = nr;
                c = nc;
            } else {
                d = (d + 1) % 4;
            }
        }
        return cleaned.size;
    }
}
```

```csharp
public class Solution {
    public int NumberOfCleanRooms(int[][] room) {
        int m = room.Length, n = room[0].Length;
        int[] dr = { 0, 1, 0, -1 };
        int[] dc = { 1, 0, -1, 0 };
        var visited = new HashSet<int>();
        var cleaned = new HashSet<int>();
        int r = 0, c = 0, d = 0;

        while (visited.Add((r * n + c) * 4 + d)) {
            cleaned.Add(r * n + c);
            int nr = r + dr[d], nc = c + dc[d];
            if (nr >= 0 && nr < m && nc >= 0 && nc < n && room[nr][nc] == 0) {
                r = nr;
                c = nc;
            } else {
                d = (d + 1) % 4;
            }
        }
        return cleaned.Count;
    }
}
```

```go
func numberOfCleanRooms(room [][]int) int {
    m, n := len(room), len(room[0])
    dr := []int{0, 1, 0, -1}
    dc := []int{1, 0, -1, 0}
    visited := make(map[int]bool)
    cleaned := make(map[int]bool)
    r, c, d := 0, 0, 0

    for {
        state := (r*n+c)*4 + d
        if visited[state] {
            break
        }
        visited[state] = true
        cleaned[r*n+c] = true
        nr, nc := r+dr[d], c+dc[d]
        if nr >= 0 && nr < m && nc >= 0 && nc < n && room[nr][nc] == 0 {
            r, c = nr, nc
        } else {
            d = (d + 1) % 4
        }
    }
    return len(cleaned)
}
```

```kotlin
class Solution {
    fun numberOfCleanRooms(room: Array<IntArray>): Int {
        val m = room.size
        val n = room[0].size
        val dr = intArrayOf(0, 1, 0, -1)
        val dc = intArrayOf(1, 0, -1, 0)
        val visited = HashSet<Int>()
        val cleaned = HashSet<Int>()
        var r = 0
        var c = 0
        var d = 0

        while (visited.add((r * n + c) * 4 + d)) {
            cleaned.add(r * n + c)
            val nr = r + dr[d]
            val nc = c + dc[d]
            if (nr in 0 until m && nc in 0 until n && room[nr][nc] == 0) {
                r = nr
                c = nc
            } else {
                d = (d + 1) % 4
            }
        }
        return cleaned.size
    }
}
```

```swift
class Solution {
    func numberOfCleanRooms(_ room: [[Int]]) -> Int {
        let m = room.count
        let n = room[0].count
        let dr = [0, 1, 0, -1]
        let dc = [1, 0, -1, 0]
        var visited = Set<Int>()
        var cleaned = Set<Int>()
        var r = 0, c = 0, d = 0

        while visited.insert((r * n + c) * 4 + d).inserted {
            cleaned.insert(r * n + c)
            let nr = r + dr[d]
            let nc = c + dc[d]
            if nr >= 0 && nr < m && nc >= 0 && nc < n && room[nr][nc] == 0 {
                r = nr
                c = nc
            } else {
                d = (d + 1) % 4
            }
        }
        return cleaned.count
    }
}
```

```rust
use std::collections::HashSet;

impl Solution {
    pub fn number_of_clean_rooms(room: Vec<Vec<i32>>) -> i32 {
        let (m, n) = (room.len(), room[0].len());
        let dr = [0i32, 1, 0, -1];
        let dc = [1i32, 0, -1, 0];
        let mut visited = HashSet::new();
        let mut cleaned = HashSet::new();
        let (mut r, mut c, mut d) = (0usize, 0usize, 0usize);

        while visited.insert((r * n + c) * 4 + d) {
            cleaned.insert(r * n + c);
            let nr = r as i32 + dr[d];
            let nc = c as i32 + dc[d];
            if nr >= 0
                && nr < m as i32
                && nc >= 0
                && nc < n as i32
                && room[nr as usize][nc as usize] == 0
            {
                r = nr as usize;
                c = nc as usize;
            } else {
                d = (d + 1) % 4;
            }
        }
        cleaned.len() as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} room
     * @return {number}
     */
    numberOfCleanRooms(room: number[][]): number {
        const m = room.length;
        const n = room[0].length;
        const dr = [0, 1, 0, -1];
        const dc = [1, 0, -1, 0];
        const visited = new Set<number>();
        const cleaned = new Set<number>();
        let r = 0,
            c = 0,
            d = 0;

        while (true) {
            const state = (r * n + c) * 4 + d;
            if (visited.has(state)) {
                break;
            }
            visited.add(state);
            cleaned.add(r * n + c);
            const nr = r + dr[d];
            const nc = c + dc[d];
            if (nr >= 0 && nr < m && nc >= 0 && nc < n && room[nr][nc] === 0) {
                r = nr;
                c = nc;
            } else {
                d = (d + 1) % 4;
            }
        }
        return cleaned.size;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \cdot n)$
- Space complexity: $O(m \cdot n)$

> Where $m$ is the number of rows and $n$ is the number of columns in `room`. Each of the $4mn$ states is visited at most once.

---

## 2. Simulation with Bitmask Matrix

### Intuition

Instead of maintaining two hash sets, we can use an $m \times n$ integer matrix `seen` where each cell holds a 4-bit mask representing which directions the robot has faced at that cell. Bit `d` (`1 << d`) is set once the robot visits `(r, c)` facing direction `d`.

This also eliminates the need for a separate `cleaned` set: if `seen[r][c] == 0`, this is the first time the robot has ever entered `(r, c)` from any direction, so we increment our answer counter before setting bit `d`.

### Algorithm

1. Allocate an $m \times n$ matrix `seen` initialized to `0`.
2. Initialize `r = 0`, `c = 0`, `d = 0`, and `cleaned = 0`.
3. While `(seen[r][c] & (1 << d)) == 0`:
    - If `seen[r][c] == 0`, increment `cleaned`.
    - Mark the state by setting `seen[r][c] |= (1 << d)`.
    - Compute `(nr, nc) = (r + dr[d], c + dc[d])`.
    - If `(nr, nc)` is inside the grid and `room[nr][nc] == 0`, move to `(nr, nc)`; otherwise turn clockwise `d = (d + 1) % 4`.
4. Return `cleaned`.

::tabs-start

```python
class Solution:
    def numberOfCleanRooms(self, room: List[List[int]]) -> int:
        m, n = len(room), len(room[0])
        seen = [[0] * n for _ in range(m)]
        dirs = [(0, 1), (1, 0), (0, -1), (-1, 0)]
        r = c = d = cleaned = 0

        while not (seen[r][c] & (1 << d)):
            if seen[r][c] == 0:
                cleaned += 1
            seen[r][c] |= 1 << d
            nr, nc = r + dirs[d][0], c + dirs[d][1]
            if 0 <= nr < m and 0 <= nc < n and room[nr][nc] == 0:
                r, c = nr, nc
            else:
                d = (d + 1) % 4

        return cleaned
```

```java
class Solution {
    public int numberOfCleanRooms(int[][] room) {
        int m = room.length, n = room[0].length;
        int[][] seen = new int[m][n];
        int[] dr = {0, 1, 0, -1};
        int[] dc = {1, 0, -1, 0};
        int r = 0, c = 0, d = 0, cleaned = 0;

        while ((seen[r][c] & (1 << d)) == 0) {
            if (seen[r][c] == 0) {
                cleaned++;
            }
            seen[r][c] |= 1 << d;
            int nr = r + dr[d], nc = c + dc[d];
            if (nr >= 0 && nr < m && nc >= 0 && nc < n && room[nr][nc] == 0) {
                r = nr;
                c = nc;
            } else {
                d = (d + 1) % 4;
            }
        }
        return cleaned;
    }
}
```

```cpp
class Solution {
public:
    int numberOfCleanRooms(vector<vector<int>>& room) {
        int m = room.size(), n = room[0].size();
        vector<vector<int>> seen(m, vector<int>(n, 0));
        int dr[] = {0, 1, 0, -1};
        int dc[] = {1, 0, -1, 0};
        int r = 0, c = 0, d = 0, cleaned = 0;

        while ((seen[r][c] & (1 << d)) == 0) {
            if (seen[r][c] == 0) {
                cleaned++;
            }
            seen[r][c] |= 1 << d;
            int nr = r + dr[d], nc = c + dc[d];
            if (nr >= 0 && nr < m && nc >= 0 && nc < n && room[nr][nc] == 0) {
                r = nr;
                c = nc;
            } else {
                d = (d + 1) % 4;
            }
        }
        return cleaned;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} room
     * @return {number}
     */
    numberOfCleanRooms(room) {
        const m = room.length;
        const n = room[0].length;
        const seen = Array.from({ length: m }, () => new Array(n).fill(0));
        const dr = [0, 1, 0, -1];
        const dc = [1, 0, -1, 0];
        let r = 0,
            c = 0,
            d = 0,
            cleaned = 0;

        while ((seen[r][c] & (1 << d)) === 0) {
            if (seen[r][c] === 0) {
                cleaned++;
            }
            seen[r][c] |= 1 << d;
            const nr = r + dr[d];
            const nc = c + dc[d];
            if (nr >= 0 && nr < m && nc >= 0 && nc < n && room[nr][nc] === 0) {
                r = nr;
                c = nc;
            } else {
                d = (d + 1) % 4;
            }
        }
        return cleaned;
    }
}
```

```csharp
public class Solution {
    public int NumberOfCleanRooms(int[][] room) {
        int m = room.Length, n = room[0].Length;
        int[][] seen = new int[m][];
        for (int i = 0; i < m; i++) {
            seen[i] = new int[n];
        }
        int[] dr = { 0, 1, 0, -1 };
        int[] dc = { 1, 0, -1, 0 };
        int r = 0, c = 0, d = 0, cleaned = 0;

        while ((seen[r][c] & (1 << d)) == 0) {
            if (seen[r][c] == 0) {
                cleaned++;
            }
            seen[r][c] |= 1 << d;
            int nr = r + dr[d], nc = c + dc[d];
            if (nr >= 0 && nr < m && nc >= 0 && nc < n && room[nr][nc] == 0) {
                r = nr;
                c = nc;
            } else {
                d = (d + 1) % 4;
            }
        }
        return cleaned;
    }
}
```

```go
func numberOfCleanRooms(room [][]int) int {
    m, n := len(room), len(room[0])
    seen := make([][]int, m)
    for i := range seen {
        seen[i] = make([]int, n)
    }
    dr := []int{0, 1, 0, -1}
    dc := []int{1, 0, -1, 0}
    r, c, d, cleaned := 0, 0, 0, 0

    for seen[r][c]&(1<<d) == 0 {
        if seen[r][c] == 0 {
            cleaned++
        }
        seen[r][c] |= 1 << d
        nr, nc := r+dr[d], c+dc[d]
        if nr >= 0 && nr < m && nc >= 0 && nc < n && room[nr][nc] == 0 {
            r, c = nr, nc
        } else {
            d = (d + 1) % 4
        }
    }
    return cleaned
}
```

```kotlin
class Solution {
    fun numberOfCleanRooms(room: Array<IntArray>): Int {
        val m = room.size
        val n = room[0].size
        val seen = Array(m) { IntArray(n) }
        val dr = intArrayOf(0, 1, 0, -1)
        val dc = intArrayOf(1, 0, -1, 0)
        var r = 0
        var c = 0
        var d = 0
        var cleaned = 0

        while ((seen[r][c] and (1 shl d)) == 0) {
            if (seen[r][c] == 0) {
                cleaned++
            }
            seen[r][c] = seen[r][c] or (1 shl d)
            val nr = r + dr[d]
            val nc = c + dc[d]
            if (nr in 0 until m && nc in 0 until n && room[nr][nc] == 0) {
                r = nr
                c = nc
            } else {
                d = (d + 1) % 4
            }
        }
        return cleaned
    }
}
```

```swift
class Solution {
    func numberOfCleanRooms(_ room: [[Int]]) -> Int {
        let m = room.count
        let n = room[0].count
        var seen = Array(repeating: Array(repeating: 0, count: n), count: m)
        let dr = [0, 1, 0, -1]
        let dc = [1, 0, -1, 0]
        var r = 0, c = 0, d = 0, cleaned = 0

        while (seen[r][c] & (1 << d)) == 0 {
            if seen[r][c] == 0 {
                cleaned += 1
            }
            seen[r][c] |= 1 << d
            let nr = r + dr[d]
            let nc = c + dc[d]
            if nr >= 0 && nr < m && nc >= 0 && nc < n && room[nr][nc] == 0 {
                r = nr
                c = nc
            } else {
                d = (d + 1) % 4
            }
        }
        return cleaned
    }
}
```

```rust
impl Solution {
    pub fn number_of_clean_rooms(room: Vec<Vec<i32>>) -> i32 {
        let (m, n) = (room.len(), room[0].len());
        let mut seen = vec![vec![0; n]; m];
        let dr = [0i32, 1, 0, -1];
        let dc = [1i32, 0, -1, 0];
        let (mut r, mut c, mut d, mut cleaned) = (0usize, 0usize, 0usize, 0);

        while (seen[r][c] & (1 << d)) == 0 {
            if seen[r][c] == 0 {
                cleaned += 1;
            }
            seen[r][c] |= 1 << d;
            let nr = r as i32 + dr[d];
            let nc = c as i32 + dc[d];
            if nr >= 0
                && nr < m as i32
                && nc >= 0
                && nc < n as i32
                && room[nr as usize][nc as usize] == 0
            {
                r = nr as usize;
                c = nc as usize;
            } else {
                d = (d + 1) % 4;
            }
        }
        cleaned
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} room
     * @return {number}
     */
    numberOfCleanRooms(room: number[][]): number {
        const m = room.length;
        const n = room[0].length;
        const seen: number[][] = Array.from({ length: m }, () =>
            new Array(n).fill(0)
        );
        const dr = [0, 1, 0, -1];
        const dc = [1, 0, -1, 0];
        let r = 0,
            c = 0,
            d = 0,
            cleaned = 0;

        while ((seen[r][c] & (1 << d)) === 0) {
            if (seen[r][c] === 0) {
                cleaned++;
            }
            seen[r][c] |= 1 << d;
            const nr = r + dr[d];
            const nc = c + dc[d];
            if (nr >= 0 && nr < m && nc >= 0 && nc < n && room[nr][nc] === 0) {
                r = nr;
                c = nc;
            } else {
                d = (d + 1) % 4;
            }
        }
        return cleaned;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \cdot n)$
- Space complexity: $O(m \cdot n)$

> Where $m$ is the number of rows and $n$ is the number of columns in `room`. Avoiding hash sets lowers the constant factor and memory overhead significantly.

---

## 3. In-Place Bitmask Encoding (Space Optimized)

### Intuition

Every cell of `room` initially stores only `0` (empty) or `1` (obstacle), which uses only bit `0`. We can store the 4-bit direction mask directly in bits `1` through `4` of `room[r][c]` using `1 << (d + 1)` (values `2`, `4`, `8`, and `16`).

Because the robot never steps onto an obstacle (`1`) and never sets bit `0` on an empty cell, an obstacle always remains equal to `1`, an unvisited empty cell equals `0`, and any visited empty cell is an even nonzero integer. Checking `room[nr][nc] != 1` tests whether the next cell is passable without allocating a separate `seen` matrix.

### Algorithm

1. Initialize `r = 0`, `c = 0`, `d = 0`, and `cleaned = 0`.
2. While `(room[r][c] & (1 << (d + 1))) == 0`:
    - If `room[r][c] == 0`, increment `cleaned`.
    - Mark the state in-place: `room[r][c] |= 1 << (d + 1)`.
    - Compute `(nr, nc) = (r + dr[d], c + dc[d])`.
    - If `(nr, nc)` is within bounds and `room[nr][nc] != 1`, move to `(nr, nc)`; otherwise turn clockwise `d = (d + 1) % 4`.
3. Return `cleaned`.

::tabs-start

```python
class Solution:
    def numberOfCleanRooms(self, room: List[List[int]]) -> int:
        m, n = len(room), len(room[0])
        dirs = [(0, 1), (1, 0), (0, -1), (-1, 0)]
        r = c = d = cleaned = 0

        while not (room[r][c] & (1 << (d + 1))):
            if room[r][c] == 0:
                cleaned += 1
            room[r][c] |= 1 << (d + 1)
            nr, nc = r + dirs[d][0], c + dirs[d][1]
            if 0 <= nr < m and 0 <= nc < n and room[nr][nc] != 1:
                r, c = nr, nc
            else:
                d = (d + 1) % 4

        return cleaned
```

```java
class Solution {
    public int numberOfCleanRooms(int[][] room) {
        int m = room.length, n = room[0].length;
        int[] dr = {0, 1, 0, -1};
        int[] dc = {1, 0, -1, 0};
        int r = 0, c = 0, d = 0, cleaned = 0;

        while ((room[r][c] & (1 << (d + 1))) == 0) {
            if (room[r][c] == 0) {
                cleaned++;
            }
            room[r][c] |= 1 << (d + 1);
            int nr = r + dr[d], nc = c + dc[d];
            if (nr >= 0 && nr < m && nc >= 0 && nc < n && room[nr][nc] != 1) {
                r = nr;
                c = nc;
            } else {
                d = (d + 1) % 4;
            }
        }
        return cleaned;
    }
}
```

```cpp
class Solution {
public:
    int numberOfCleanRooms(vector<vector<int>>& room) {
        int m = room.size(), n = room[0].size();
        int dr[] = {0, 1, 0, -1};
        int dc[] = {1, 0, -1, 0};
        int r = 0, c = 0, d = 0, cleaned = 0;

        while ((room[r][c] & (1 << (d + 1))) == 0) {
            if (room[r][c] == 0) {
                cleaned++;
            }
            room[r][c] |= 1 << (d + 1);
            int nr = r + dr[d], nc = c + dc[d];
            if (nr >= 0 && nr < m && nc >= 0 && nc < n && room[nr][nc] != 1) {
                r = nr;
                c = nc;
            } else {
                d = (d + 1) % 4;
            }
        }
        return cleaned;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} room
     * @return {number}
     */
    numberOfCleanRooms(room) {
        const m = room.length;
        const n = room[0].length;
        const dr = [0, 1, 0, -1];
        const dc = [1, 0, -1, 0];
        let r = 0,
            c = 0,
            d = 0,
            cleaned = 0;

        while ((room[r][c] & (1 << (d + 1))) === 0) {
            if (room[r][c] === 0) {
                cleaned++;
            }
            room[r][c] |= 1 << (d + 1);
            const nr = r + dr[d];
            const nc = c + dc[d];
            if (nr >= 0 && nr < m && nc >= 0 && nc < n && room[nr][nc] !== 1) {
                r = nr;
                c = nc;
            } else {
                d = (d + 1) % 4;
            }
        }
        return cleaned;
    }
}
```

```csharp
public class Solution {
    public int NumberOfCleanRooms(int[][] room) {
        int m = room.Length, n = room[0].Length;
        int[] dr = { 0, 1, 0, -1 };
        int[] dc = { 1, 0, -1, 0 };
        int r = 0, c = 0, d = 0, cleaned = 0;

        while ((room[r][c] & (1 << (d + 1))) == 0) {
            if (room[r][c] == 0) {
                cleaned++;
            }
            room[r][c] |= 1 << (d + 1);
            int nr = r + dr[d], nc = c + dc[d];
            if (nr >= 0 && nr < m && nc >= 0 && nc < n && room[nr][nc] != 1) {
                r = nr;
                c = nc;
            } else {
                d = (d + 1) % 4;
            }
        }
        return cleaned;
    }
}
```

```go
func numberOfCleanRooms(room [][]int) int {
    m, n := len(room), len(room[0])
    dr := []int{0, 1, 0, -1}
    dc := []int{1, 0, -1, 0}
    r, c, d, cleaned := 0, 0, 0, 0

    for room[r][c]&(1<<(d+1)) == 0 {
        if room[r][c] == 0 {
            cleaned++
        }
        room[r][c] |= 1 << (d + 1)
        nr, nc := r+dr[d], c+dc[d]
        if nr >= 0 && nr < m && nc >= 0 && nc < n && room[nr][nc] != 1 {
            r, c = nr, nc
        } else {
            d = (d + 1) % 4
        }
    }
    return cleaned
}
```

```kotlin
class Solution {
    fun numberOfCleanRooms(room: Array<IntArray>): Int {
        val m = room.size
        val n = room[0].size
        val dr = intArrayOf(0, 1, 0, -1)
        val dc = intArrayOf(1, 0, -1, 0)
        var r = 0
        var c = 0
        var d = 0
        var cleaned = 0

        while ((room[r][c] and (1 shl (d + 1))) == 0) {
            if (room[r][c] == 0) {
                cleaned++
            }
            room[r][c] = room[r][c] or (1 shl (d + 1))
            val nr = r + dr[d]
            val nc = c + dc[d]
            if (nr in 0 until m && nc in 0 until n && room[nr][nc] != 1) {
                r = nr
                c = nc
            } else {
                d = (d + 1) % 4
            }
        }
        return cleaned
    }
}
```

```swift
class Solution {
    func numberOfCleanRooms(_ room: [[Int]]) -> Int {
        var grid = room
        let m = grid.count
        let n = grid[0].count
        let dr = [0, 1, 0, -1]
        let dc = [1, 0, -1, 0]
        var r = 0, c = 0, d = 0, cleaned = 0

        while (grid[r][c] & (1 << (d + 1))) == 0 {
            if grid[r][c] == 0 {
                cleaned += 1
            }
            grid[r][c] |= 1 << (d + 1)
            let nr = r + dr[d]
            let nc = c + dc[d]
            if nr >= 0 && nr < m && nc >= 0 && nc < n && grid[nr][nc] != 1 {
                r = nr
                c = nc
            } else {
                d = (d + 1) % 4
            }
        }
        return cleaned
    }
}
```

```rust
impl Solution {
    pub fn number_of_clean_rooms(mut room: Vec<Vec<i32>>) -> i32 {
        let (m, n) = (room.len(), room[0].len());
        let dr = [0i32, 1, 0, -1];
        let dc = [1i32, 0, -1, 0];
        let (mut r, mut c, mut d, mut cleaned) = (0usize, 0usize, 0usize, 0);

        while (room[r][c] & (1 << (d + 1))) == 0 {
            if room[r][c] == 0 {
                cleaned += 1;
            }
            room[r][c] |= 1 << (d + 1);
            let nr = r as i32 + dr[d];
            let nc = c as i32 + dc[d];
            if nr >= 0
                && nr < m as i32
                && nc >= 0
                && nc < n as i32
                && room[nr as usize][nc as usize] != 1
            {
                r = nr as usize;
                c = nc as usize;
            } else {
                d = (d + 1) % 4;
            }
        }
        cleaned
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} room
     * @return {number}
     */
    numberOfCleanRooms(room: number[][]): number {
        const m = room.length;
        const n = room[0].length;
        const dr = [0, 1, 0, -1];
        const dc = [1, 0, -1, 0];
        let r = 0,
            c = 0,
            d = 0,
            cleaned = 0;

        while ((room[r][c] & (1 << (d + 1))) === 0) {
            if (room[r][c] === 0) {
                cleaned++;
            }
            room[r][c] |= 1 << (d + 1);
            const nr = r + dr[d];
            const nc = c + dc[d];
            if (nr >= 0 && nr < m && nc >= 0 && nc < n && room[nr][nc] !== 1) {
                r = nr;
                c = nc;
            } else {
                d = (d + 1) % 4;
            }
        }
        return cleaned;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \cdot n)$
- Space complexity: $O(1)$

> Where $m$ is the number of rows and $n$ is the number of columns in `room`. Note that this approach mutates `room` in-place (and in value-semantic languages like Swift, copying the immutable parameter takes $O(m \cdot n)$ space); use Approach 2 if the input matrix must remain unmodified.

---

## Common Pitfalls

### Stopping When Revisiting a Cell Instead of a `(cell, direction)` State

Stopping the simulation the first time the robot enters an already-cleaned cell is wrong. A robot can legitimately cross the same corridor cell twice from perpendicular or opposite directions and go on to clean brand-new rooms afterward. You must only terminate when both the cell `(r, c)` **and** the facing direction `d` repeat.

### Counting the Same Cell Twice When Turning in Place

When blocked, the robot stays in `(r, c)` and rotates clockwise, revisiting `(r, c)` on the next iteration with a new direction. Incrementing `cleaned` unconditionally on every loop step will overcount cells where the robot turns or passes through multiple times. Only increment `cleaned` when the cell has never been visited in any direction (`seen[r][c] == 0`).

### Checking `room[nr][nc] == 0` After Modifying `room` In-Place

In the in-place bitmask approach, visited empty cells hold values like `2`, `4`, or `6` instead of `0`. Testing `room[nr][nc] == 0` for movement would wrongly treat previously cleaned cells as obstacles! Always check `room[nr][nc] != 1` (or `(room[nr][nc] & 1) == 0`).
