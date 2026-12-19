## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Breadth-First Search (BFS)** - Finding the minimum number of moves when every move costs one
- **State Space Search** - Adding extra information (here, whether the last jump was backward) to each node so that move rules can be enforced
- **Hash Sets and Arrays** - Tracking visited states and blocked positions

---

## 1. Breadth First Search (Hash Set of States)

### Intuition

Each jump costs one, so the fewest jumps to reach `x` is a shortest-path question, and BFS is the natural tool. A position alone is not enough to describe where the bug is, though: the rule "no two backward jumps in a row" means the allowed next moves depend on whether the previous jump was backward. So the state is `(position, lastWasBack)`.

From a state we can always try a forward jump to `pos + a`. We can try a backward jump to `pos - b` only if the last jump was not backward. A landing spot is valid if it is not negative and not forbidden.

The number line is unbounded, so we need an upper limit on how far right the search must go. A shortest route never needs to land beyond `max(x, max(forbidden)) + a + b`: once the bug is past `x` and every forbidden spot, jumping further right only forces more backward jumps just to return, and the route could have turned back earlier. We therefore never move to a position larger than this `limit`, which keeps the state space finite.

### Algorithm

1. Compute `limit = max(x, max(forbidden)) + a + b` and put the forbidden positions in a set.
2. Start BFS from state `(0, false)` and mark it visited. Set `jumps = 0`.
3. Process the queue level by level. For each state `(pos, lastWasBack)`:
    - If `pos == x`, return `jumps`.
    - Forward: if `pos + a <= limit`, it is not forbidden and `(pos + a, false)` is unvisited, mark it and add it to the queue.
    - Backward: if `lastWasBack` is false, `pos - b >= 0`, it is not forbidden and `(pos - b, true)` is unvisited, mark it and add it to the queue.
4. After each level, increase `jumps`. If the queue empties, return `-1`.

::tabs-start

```python
class Solution:
    def minimumJumps(self, forbidden: List[int], a: int, b: int, x: int) -> int:
        limit = max(x, max(forbidden)) + a + b
        blocked = set(forbidden)
        visited = {(0, False)}
        q = deque([(0, False)])
        jumps = 0
        while q:
            for _ in range(len(q)):
                pos, was_back = q.popleft()
                if pos == x:
                    return jumps
                moves = [(pos + a, False)]
                if not was_back:
                    moves.append((pos - b, True))
                for nxt, is_back in moves:
                    if 0 <= nxt <= limit and nxt not in blocked and (nxt, is_back) not in visited:
                        visited.add((nxt, is_back))
                        q.append((nxt, is_back))
            jumps += 1
        return -1
```

```java
public class Solution {
    public int minimumJumps(int[] forbidden, int a, int b, int x) {
        int limit = x;
        Set<Integer> blocked = new HashSet<>();
        for (int f : forbidden) {
            blocked.add(f);
            limit = Math.max(limit, f);
        }
        limit += a + b;

        Set<Integer> visited = new HashSet<>();
        visited.add(0);
        Queue<int[]> q = new LinkedList<>();
        q.add(new int[]{0, 0});
        int jumps = 0;

        while (!q.isEmpty()) {
            for (int size = q.size(); size > 0; size--) {
                int[] cur = q.poll();
                int pos = cur[0], back = cur[1];
                if (pos == x) {
                    return jumps;
                }
                int fwd = pos + a;
                if (fwd <= limit && !blocked.contains(fwd) && visited.add(fwd * 2)) {
                    q.add(new int[]{fwd, 0});
                }
                if (back == 0) {
                    int bwd = pos - b;
                    if (bwd >= 0 && !blocked.contains(bwd) && visited.add(bwd * 2 + 1)) {
                        q.add(new int[]{bwd, 1});
                    }
                }
            }
            jumps++;
        }

        return -1;
    }
}
```

```cpp
class Solution {
public:
    int minimumJumps(vector<int>& forbidden, int a, int b, int x) {
        int limit = x;
        unordered_set<int> blocked;
        for (int f : forbidden) {
            blocked.insert(f);
            limit = max(limit, f);
        }
        limit += a + b;

        unordered_set<int> visited;
        visited.insert(0);
        queue<pair<int, int>> q;
        q.push({0, 0});
        int jumps = 0;

        while (!q.empty()) {
            for (int size = q.size(); size > 0; size--) {
                auto [pos, back] = q.front();
                q.pop();
                if (pos == x) {
                    return jumps;
                }
                int fwd = pos + a;
                if (fwd <= limit && !blocked.count(fwd) && visited.insert(fwd * 2).second) {
                    q.push({fwd, 0});
                }
                if (back == 0) {
                    int bwd = pos - b;
                    if (bwd >= 0 && !blocked.count(bwd) && visited.insert(bwd * 2 + 1).second) {
                        q.push({bwd, 1});
                    }
                }
            }
            jumps++;
        }

        return -1;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} forbidden
     * @param {number} a
     * @param {number} b
     * @param {number} x
     * @return {number}
     */
    minimumJumps(forbidden, a, b, x) {
        const limit = Math.max(x, ...forbidden) + a + b;
        const blocked = new Set(forbidden);
        const visited = new Set([0]);
        let frontier = [[0, 0]];
        let jumps = 0;

        while (frontier.length > 0) {
            const next = [];
            for (const [pos, back] of frontier) {
                if (pos === x) {
                    return jumps;
                }
                const fwd = pos + a;
                if (fwd <= limit && !blocked.has(fwd) && !visited.has(fwd * 2)) {
                    visited.add(fwd * 2);
                    next.push([fwd, 0]);
                }
                if (back === 0) {
                    const bwd = pos - b;
                    if (bwd >= 0 && !blocked.has(bwd) && !visited.has(bwd * 2 + 1)) {
                        visited.add(bwd * 2 + 1);
                        next.push([bwd, 1]);
                    }
                }
            }
            frontier = next;
            jumps++;
        }

        return -1;
    }
}
```

```csharp
public class Solution {
    public int MinimumJumps(int[] forbidden, int a, int b, int x) {
        int limit = x;
        HashSet<int> blocked = new HashSet<int>();
        foreach (int f in forbidden) {
            blocked.Add(f);
            limit = Math.Max(limit, f);
        }
        limit += a + b;

        HashSet<int> visited = new HashSet<int>();
        visited.Add(0);
        Queue<int[]> q = new Queue<int[]>();
        q.Enqueue(new int[] {0, 0});
        int jumps = 0;

        while (q.Count > 0) {
            for (int size = q.Count; size > 0; size--) {
                int[] cur = q.Dequeue();
                int pos = cur[0], back = cur[1];
                if (pos == x) {
                    return jumps;
                }
                int fwd = pos + a;
                if (fwd <= limit && !blocked.Contains(fwd) && visited.Add(fwd * 2)) {
                    q.Enqueue(new int[] {fwd, 0});
                }
                if (back == 0) {
                    int bwd = pos - b;
                    if (bwd >= 0 && !blocked.Contains(bwd) && visited.Add(bwd * 2 + 1)) {
                        q.Enqueue(new int[] {bwd, 1});
                    }
                }
            }
            jumps++;
        }

        return -1;
    }
}
```

```go
func minimumJumps(forbidden []int, a int, b int, x int) int {
    limit := x
    blocked := make(map[int]bool)
    for _, f := range forbidden {
        blocked[f] = true
        if f > limit {
            limit = f
        }
    }
    limit += a + b

    visited := map[int]bool{0: true}
    frontier := [][2]int{{0, 0}}
    jumps := 0

    for len(frontier) > 0 {
        next := [][2]int{}
        for _, cur := range frontier {
            pos, back := cur[0], cur[1]
            if pos == x {
                return jumps
            }
            fwd := pos + a
            if fwd <= limit && !blocked[fwd] && !visited[fwd*2] {
                visited[fwd*2] = true
                next = append(next, [2]int{fwd, 0})
            }
            if back == 0 {
                bwd := pos - b
                if bwd >= 0 && !blocked[bwd] && !visited[bwd*2+1] {
                    visited[bwd*2+1] = true
                    next = append(next, [2]int{bwd, 1})
                }
            }
        }
        frontier = next
        jumps++
    }

    return -1
}
```

```kotlin
class Solution {
    fun minimumJumps(forbidden: IntArray, a: Int, b: Int, x: Int): Int {
        val limit = maxOf(x, forbidden.max()) + a + b
        val blocked = forbidden.toHashSet()
        val visited = HashSet<Int>()
        visited.add(0)
        val q = ArrayDeque<IntArray>()
        q.add(intArrayOf(0, 0))
        var jumps = 0

        while (q.isNotEmpty()) {
            repeat(q.size) {
                val (pos, back) = q.removeFirst()
                if (pos == x) {
                    return jumps
                }
                val fwd = pos + a
                if (fwd <= limit && fwd !in blocked && visited.add(fwd * 2)) {
                    q.add(intArrayOf(fwd, 0))
                }
                if (back == 0) {
                    val bwd = pos - b
                    if (bwd >= 0 && bwd !in blocked && visited.add(bwd * 2 + 1)) {
                        q.add(intArrayOf(bwd, 1))
                    }
                }
            }
            jumps++
        }

        return -1
    }
}
```

```swift
class Solution {
    func minimumJumps(_ forbidden: [Int], _ a: Int, _ b: Int, _ x: Int) -> Int {
        let limit = max(x, forbidden.max()!) + a + b
        let blocked = Set(forbidden)
        var visited: Set<Int> = [0]
        var frontier = [(0, 0)]
        var jumps = 0

        while !frontier.isEmpty {
            var next = [(Int, Int)]()
            for (pos, back) in frontier {
                if pos == x {
                    return jumps
                }
                let fwd = pos + a
                if fwd <= limit && !blocked.contains(fwd) && visited.insert(fwd * 2).inserted {
                    next.append((fwd, 0))
                }
                if back == 0 {
                    let bwd = pos - b
                    if bwd >= 0 && !blocked.contains(bwd) && visited.insert(bwd * 2 + 1).inserted {
                        next.append((bwd, 1))
                    }
                }
            }
            frontier = next
            jumps += 1
        }

        return -1
    }
}
```

```rust
impl Solution {
    pub fn minimum_jumps(forbidden: Vec<i32>, a: i32, b: i32, x: i32) -> i32 {
        let limit = x.max(*forbidden.iter().max().unwrap()) + a + b;
        let blocked: HashSet<i32> = forbidden.into_iter().collect();
        let mut visited: HashSet<(i32, bool)> = HashSet::new();
        visited.insert((0, false));
        let mut frontier: Vec<(i32, bool)> = vec![(0, false)];
        let mut jumps = 0;

        while !frontier.is_empty() {
            let mut next = Vec::new();
            for &(pos, was_back) in &frontier {
                if pos == x {
                    return jumps;
                }
                let fwd = pos + a;
                if fwd <= limit && !blocked.contains(&fwd) && visited.insert((fwd, false)) {
                    next.push((fwd, false));
                }
                if !was_back {
                    let bwd = pos - b;
                    if bwd >= 0 && !blocked.contains(&bwd) && visited.insert((bwd, true)) {
                        next.push((bwd, true));
                    }
                }
            }
            frontier = next;
            jumps += 1;
        }

        -1
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} forbidden
     * @param {number} a
     * @param {number} b
     * @param {number} x
     * @return {number}
     */
    minimumJumps(
        forbidden: number[],
        a: number,
        b: number,
        x: number,
    ): number {
        const limit = Math.max(x, ...forbidden) + a + b;
        const blocked = new Set<number>(forbidden);
        const visited = new Set<number>([0]);
        let frontier: number[][] = [[0, 0]];
        let jumps = 0;

        while (frontier.length > 0) {
            const next: number[][] = [];
            for (const [pos, back] of frontier) {
                if (pos === x) {
                    return jumps;
                }
                const fwd = pos + a;
                if (fwd <= limit && !blocked.has(fwd) && !visited.has(fwd * 2)) {
                    visited.add(fwd * 2);
                    next.push([fwd, 0]);
                }
                if (back === 0) {
                    const bwd = pos - b;
                    if (bwd >= 0 && !blocked.has(bwd) && !visited.has(bwd * 2 + 1)) {
                        visited.add(bwd * 2 + 1);
                        next.push([bwd, 1]);
                    }
                }
            }
            frontier = next;
            jumps++;
        }

        return -1;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n + L)$
- Space complexity: $O(n + L)$

> Where $n$ is the length of `forbidden` and $L = \max(x, \max(\text{forbidden})) + a + b$ is the largest position the search may visit. There are at most $2(L + 1)$ states, and each is expanded with at most two moves.

---

## 2. BFS with Array-Based Visited and Blocked Tables

### Intuition

The search itself is the same, but since every reachable position lies in `[0, limit]`, we can replace the hash sets with plain arrays. `blocked[p]` says whether position `p` is forbidden, and `visited[p][d]` says whether the state at position `p` has been reached, where `d = 0` means the last jump was forward (or none yet) and `d = 1` means it was backward. Array lookups are faster than hashing, and the bounds `0 <= p <= limit` become the array bounds.

Keeping the two layers `d = 0` and `d = 1` separate matters: reaching a position by a backward jump does not make it visited for states that are free to jump backward, because those can still move in ways the first state cannot.

### Algorithm

1. Compute `limit = max(x, max(forbidden)) + a + b`. Create `blocked` of size `limit + 1` and mark every forbidden position.
2. Create `visited` of size `(limit + 1) × 2`, mark `visited[0][0]`, and start BFS with `(0, 0)` and `jumps = 0`.
3. For each state `(pos, d)` in the current level:
    - If `pos == x`, return `jumps`.
    - Forward: if `pos + a <= limit`, the spot is not blocked and `visited[pos + a][0]` is false, mark it and queue `(pos + a, 0)`.
    - Backward: if `d == 0`, `pos - b >= 0`, the spot is not blocked and `visited[pos - b][1]` is false, mark it and queue `(pos - b, 1)`.
4. After each level, increase `jumps`. If no states remain, return `-1`.

::tabs-start

```python
class Solution:
    def minimumJumps(self, forbidden: List[int], a: int, b: int, x: int) -> int:
        limit = max(x, max(forbidden)) + a + b
        blocked = [False] * (limit + 1)
        for f in forbidden:
            blocked[f] = True

        visited = [[False] * 2 for _ in range(limit + 1)]
        visited[0][0] = True
        frontier = [(0, 0)]
        jumps = 0

        while frontier:
            nxt = []
            for pos, back in frontier:
                if pos == x:
                    return jumps
                fwd = pos + a
                if fwd <= limit and not blocked[fwd] and not visited[fwd][0]:
                    visited[fwd][0] = True
                    nxt.append((fwd, 0))
                if back == 0:
                    bwd = pos - b
                    if bwd >= 0 and not blocked[bwd] and not visited[bwd][1]:
                        visited[bwd][1] = True
                        nxt.append((bwd, 1))
            frontier = nxt
            jumps += 1

        return -1
```

```java
public class Solution {
    public int minimumJumps(int[] forbidden, int a, int b, int x) {
        int limit = x;
        for (int f : forbidden) {
            limit = Math.max(limit, f);
        }
        limit += a + b;

        boolean[] blocked = new boolean[limit + 1];
        for (int f : forbidden) {
            blocked[f] = true;
        }
        boolean[][] visited = new boolean[limit + 1][2];
        visited[0][0] = true;

        Queue<int[]> q = new LinkedList<>();
        q.add(new int[]{0, 0});
        int jumps = 0;

        while (!q.isEmpty()) {
            for (int size = q.size(); size > 0; size--) {
                int[] cur = q.poll();
                int pos = cur[0], back = cur[1];
                if (pos == x) {
                    return jumps;
                }
                int fwd = pos + a;
                if (fwd <= limit && !blocked[fwd] && !visited[fwd][0]) {
                    visited[fwd][0] = true;
                    q.add(new int[]{fwd, 0});
                }
                if (back == 0) {
                    int bwd = pos - b;
                    if (bwd >= 0 && !blocked[bwd] && !visited[bwd][1]) {
                        visited[bwd][1] = true;
                        q.add(new int[]{bwd, 1});
                    }
                }
            }
            jumps++;
        }

        return -1;
    }
}
```

```cpp
class Solution {
public:
    int minimumJumps(vector<int>& forbidden, int a, int b, int x) {
        int limit = x;
        for (int f : forbidden) {
            limit = max(limit, f);
        }
        limit += a + b;

        vector<bool> blocked(limit + 1, false);
        for (int f : forbidden) {
            blocked[f] = true;
        }
        vector<vector<bool>> visited(limit + 1, vector<bool>(2, false));
        visited[0][0] = true;

        queue<pair<int, int>> q;
        q.push({0, 0});
        int jumps = 0;

        while (!q.empty()) {
            for (int size = q.size(); size > 0; size--) {
                pair<int, int> cur = q.front();
                q.pop();
                int pos = cur.first, back = cur.second;
                if (pos == x) {
                    return jumps;
                }
                int fwd = pos + a;
                if (fwd <= limit && !blocked[fwd] && !visited[fwd][0]) {
                    visited[fwd][0] = true;
                    q.push({fwd, 0});
                }
                if (back == 0) {
                    int bwd = pos - b;
                    if (bwd >= 0 && !blocked[bwd] && !visited[bwd][1]) {
                        visited[bwd][1] = true;
                        q.push({bwd, 1});
                    }
                }
            }
            jumps++;
        }

        return -1;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} forbidden
     * @param {number} a
     * @param {number} b
     * @param {number} x
     * @return {number}
     */
    minimumJumps(forbidden, a, b, x) {
        const limit = Math.max(x, ...forbidden) + a + b;
        const blocked = new Array(limit + 1).fill(false);
        for (const f of forbidden) {
            blocked[f] = true;
        }
        const visited = Array.from({ length: limit + 1 }, () => [false, false]);
        visited[0][0] = true;

        let frontier = [[0, 0]];
        let jumps = 0;

        while (frontier.length > 0) {
            const next = [];
            for (const [pos, back] of frontier) {
                if (pos === x) {
                    return jumps;
                }
                const fwd = pos + a;
                if (fwd <= limit && !blocked[fwd] && !visited[fwd][0]) {
                    visited[fwd][0] = true;
                    next.push([fwd, 0]);
                }
                if (back === 0) {
                    const bwd = pos - b;
                    if (bwd >= 0 && !blocked[bwd] && !visited[bwd][1]) {
                        visited[bwd][1] = true;
                        next.push([bwd, 1]);
                    }
                }
            }
            frontier = next;
            jumps++;
        }

        return -1;
    }
}
```

```csharp
public class Solution {
    public int MinimumJumps(int[] forbidden, int a, int b, int x) {
        int limit = x;
        foreach (int f in forbidden) {
            limit = Math.Max(limit, f);
        }
        limit += a + b;

        bool[] blocked = new bool[limit + 1];
        foreach (int f in forbidden) {
            blocked[f] = true;
        }
        bool[,] visited = new bool[limit + 1, 2];
        visited[0, 0] = true;

        Queue<int[]> q = new Queue<int[]>();
        q.Enqueue(new int[] {0, 0});
        int jumps = 0;

        while (q.Count > 0) {
            for (int size = q.Count; size > 0; size--) {
                int[] cur = q.Dequeue();
                int pos = cur[0], back = cur[1];
                if (pos == x) {
                    return jumps;
                }
                int fwd = pos + a;
                if (fwd <= limit && !blocked[fwd] && !visited[fwd, 0]) {
                    visited[fwd, 0] = true;
                    q.Enqueue(new int[] {fwd, 0});
                }
                if (back == 0) {
                    int bwd = pos - b;
                    if (bwd >= 0 && !blocked[bwd] && !visited[bwd, 1]) {
                        visited[bwd, 1] = true;
                        q.Enqueue(new int[] {bwd, 1});
                    }
                }
            }
            jumps++;
        }

        return -1;
    }
}
```

```go
func minimumJumps(forbidden []int, a int, b int, x int) int {
    limit := x
    for _, f := range forbidden {
        if f > limit {
            limit = f
        }
    }
    limit += a + b

    blocked := make([]bool, limit+1)
    for _, f := range forbidden {
        blocked[f] = true
    }
    visited := make([][2]bool, limit+1)
    visited[0][0] = true

    frontier := [][2]int{{0, 0}}
    jumps := 0

    for len(frontier) > 0 {
        next := [][2]int{}
        for _, cur := range frontier {
            pos, back := cur[0], cur[1]
            if pos == x {
                return jumps
            }
            fwd := pos + a
            if fwd <= limit && !blocked[fwd] && !visited[fwd][0] {
                visited[fwd][0] = true
                next = append(next, [2]int{fwd, 0})
            }
            if back == 0 {
                bwd := pos - b
                if bwd >= 0 && !blocked[bwd] && !visited[bwd][1] {
                    visited[bwd][1] = true
                    next = append(next, [2]int{bwd, 1})
                }
            }
        }
        frontier = next
        jumps++
    }

    return -1
}
```

```kotlin
class Solution {
    fun minimumJumps(forbidden: IntArray, a: Int, b: Int, x: Int): Int {
        val limit = maxOf(x, forbidden.max()) + a + b
        val blocked = BooleanArray(limit + 1)
        for (f in forbidden) {
            blocked[f] = true
        }
        val visited = Array(limit + 1) { BooleanArray(2) }
        visited[0][0] = true

        val q = ArrayDeque<IntArray>()
        q.add(intArrayOf(0, 0))
        var jumps = 0

        while (q.isNotEmpty()) {
            repeat(q.size) {
                val (pos, back) = q.removeFirst()
                if (pos == x) {
                    return jumps
                }
                val fwd = pos + a
                if (fwd <= limit && !blocked[fwd] && !visited[fwd][0]) {
                    visited[fwd][0] = true
                    q.add(intArrayOf(fwd, 0))
                }
                if (back == 0) {
                    val bwd = pos - b
                    if (bwd >= 0 && !blocked[bwd] && !visited[bwd][1]) {
                        visited[bwd][1] = true
                        q.add(intArrayOf(bwd, 1))
                    }
                }
            }
            jumps++
        }

        return -1
    }
}
```

```swift
class Solution {
    func minimumJumps(_ forbidden: [Int], _ a: Int, _ b: Int, _ x: Int) -> Int {
        let limit = max(x, forbidden.max()!) + a + b
        var blocked = [Bool](repeating: false, count: limit + 1)
        for f in forbidden {
            blocked[f] = true
        }
        var visited = [[Bool]](repeating: [false, false], count: limit + 1)
        visited[0][0] = true

        var frontier = [(0, 0)]
        var jumps = 0

        while !frontier.isEmpty {
            var next = [(Int, Int)]()
            for (pos, back) in frontier {
                if pos == x {
                    return jumps
                }
                let fwd = pos + a
                if fwd <= limit && !blocked[fwd] && !visited[fwd][0] {
                    visited[fwd][0] = true
                    next.append((fwd, 0))
                }
                if back == 0 {
                    let bwd = pos - b
                    if bwd >= 0 && !blocked[bwd] && !visited[bwd][1] {
                        visited[bwd][1] = true
                        next.append((bwd, 1))
                    }
                }
            }
            frontier = next
            jumps += 1
        }

        return -1
    }
}
```

```rust
impl Solution {
    pub fn minimum_jumps(forbidden: Vec<i32>, a: i32, b: i32, x: i32) -> i32 {
        let limit = (x.max(*forbidden.iter().max().unwrap()) + a + b) as usize;
        let mut blocked = vec![false; limit + 1];
        for &f in &forbidden {
            blocked[f as usize] = true;
        }
        let mut visited = vec![[false; 2]; limit + 1];
        visited[0][0] = true;

        let mut frontier: Vec<(usize, usize)> = vec![(0, 0)];
        let mut jumps = 0;

        while !frontier.is_empty() {
            let mut next = Vec::new();
            for &(pos, back) in &frontier {
                if pos == x as usize {
                    return jumps;
                }
                let fwd = pos + a as usize;
                if fwd <= limit && !blocked[fwd] && !visited[fwd][0] {
                    visited[fwd][0] = true;
                    next.push((fwd, 0));
                }
                if back == 0 && pos >= b as usize {
                    let bwd = pos - b as usize;
                    if !blocked[bwd] && !visited[bwd][1] {
                        visited[bwd][1] = true;
                        next.push((bwd, 1));
                    }
                }
            }
            frontier = next;
            jumps += 1;
        }

        -1
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} forbidden
     * @param {number} a
     * @param {number} b
     * @param {number} x
     * @return {number}
     */
    minimumJumps(
        forbidden: number[],
        a: number,
        b: number,
        x: number,
    ): number {
        const limit = Math.max(x, ...forbidden) + a + b;
        const blocked: boolean[] = new Array(limit + 1).fill(false);
        for (const f of forbidden) {
            blocked[f] = true;
        }
        const visited: boolean[][] = Array.from({ length: limit + 1 }, () => [
            false,
            false,
        ]);
        visited[0][0] = true;

        let frontier: number[][] = [[0, 0]];
        let jumps = 0;

        while (frontier.length > 0) {
            const next: number[][] = [];
            for (const [pos, back] of frontier) {
                if (pos === x) {
                    return jumps;
                }
                const fwd = pos + a;
                if (fwd <= limit && !blocked[fwd] && !visited[fwd][0]) {
                    visited[fwd][0] = true;
                    next.push([fwd, 0]);
                }
                if (back === 0) {
                    const bwd = pos - b;
                    if (bwd >= 0 && !blocked[bwd] && !visited[bwd][1]) {
                        visited[bwd][1] = true;
                        next.push([bwd, 1]);
                    }
                }
            }
            frontier = next;
            jumps++;
        }

        return -1;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n + L)$
- Space complexity: $O(L)$

> Where $n$ is the length of `forbidden` and $L = \max(x, \max(\text{forbidden})) + a + b$ is the largest position the search may visit. Each of the $2(L + 1)$ states is queued at most once.

---

## Common Pitfalls

### Ignoring the Jump Direction in the State

If visited tracks only positions, a position first reached by a backward jump blocks a later visit that arrives by a forward jump, even though the later one is allowed to jump backward next. Track `(position, lastWasBack)` so both kinds of arrival are explored.

### Searching Without an Upper Bound

The bug may jump past `x`, so the line has no natural end and a BFS with no limit never terminates when `x` is unreachable. Cap the positions at `max(x, max(forbidden)) + a + b` so the state space is finite.

### Allowing Invalid Landing Spots

Both jump types must reject forbidden positions, and a backward jump must also reject negative positions. A forward jump can never go negative, but it must still respect the upper limit. Also remember that a backward jump is only allowed right after a forward jump or at the very start.
