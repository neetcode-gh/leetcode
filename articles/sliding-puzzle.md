## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Breadth-First Search (BFS)** - Finding the shortest path in an unweighted graph by exploring states level by level
- **State Space Modeling** - Encoding a 2D grid configuration as a hashable string so visited states can be tracked in a hash set
- **Bidirectional BFS** - Searching simultaneously from the start and target states to reduce the number of explored states
- **Permutation Parity (Inversions)** - Understanding how legal tile slides preserve inversion parity on odd-width boards

---

## 1. Breadth-First Search (BFS)

### Intuition

Each valid configuration of the $2 \times 3$ board is a node in an unweighted graph, and two configurations share an edge if one can be transformed into the other by swapping the empty tile `0` with one of its 4-directional neighbors. Because there are only $6! = 720$ possible permutations of the six tiles, the state space is tiny and a standard BFS is guaranteed to find the minimum number of moves.

Flattening the $2 \times 3$ board in row-major order into a 6-character string (for example, `[[1,2,3],[4,5,0]]` becomes `"123450"`) lets us store visited states directly in a hash set and precompute the valid swap indices for every position `0` through `5`.

### Algorithm

1. Flatten `board` into a 6-character string `start`, and set `target = "123450"`.
2. Precompute `adj`, mapping each position `0..5` to its adjacent positions in the $2 \times 3$ grid:
   `[[1, 3], [0, 2, 4], [1, 5], [0, 4], [1, 3, 5], [2, 4]]`.
3. Initialize a BFS queue with `start`, a `visited` set containing `start`, and `moves = 0`.
4. Process the queue level by level:
   - For each `state` in the current level, if `state == target`, return `moves`.
   - Find the index `zero` of `'0'` in `state`.
   - For each neighbor index `j` in `adj[zero]`, swap characters at `zero` and `j` to form `nxt`. If `nxt` is not in `visited`, add it to `visited` and enqueue it.
   - Increment `moves` after finishing each level.
5. If the queue empties without reaching `target`, return `-1`.

::tabs-start

```python
class Solution:
    def slidingPuzzle(self, board: List[List[int]]) -> int:
        from collections import deque

        start = "".join(str(x) for row in board for x in row)
        target = "123450"
        adj = [[1, 3], [0, 2, 4], [1, 5], [0, 4], [1, 3, 5], [2, 4]]

        queue = deque([start])
        visited = {start}
        moves = 0

        while queue:
            for _ in range(len(queue)):
                state = queue.popleft()
                if state == target:
                    return moves
                zero = state.index("0")
                for j in adj[zero]:
                    chars = list(state)
                    chars[zero], chars[j] = chars[j], chars[zero]
                    nxt = "".join(chars)
                    if nxt not in visited:
                        visited.add(nxt)
                        queue.append(nxt)
            moves += 1

        return -1
```

```java
class Solution {
    public int slidingPuzzle(int[][] board) {
        StringBuilder sb = new StringBuilder();
        for (int[] row : board) {
            for (int x : row) {
                sb.append(x);
            }
        }
        String start = sb.toString();
        String target = "123450";
        int[][] adj = {
            {1, 3}, {0, 2, 4}, {1, 5},
            {0, 4}, {1, 3, 5}, {2, 4}
        };

        Queue<String> queue = new ArrayDeque<>();
        Set<String> visited = new HashSet<>();
        queue.offer(start);
        visited.add(start);
        int moves = 0;

        while (!queue.isEmpty()) {
            int size = queue.size();
            for (int i = 0; i < size; i++) {
                String state = queue.poll();
                if (state.equals(target)) {
                    return moves;
                }
                int zero = state.indexOf('0');
                for (int j : adj[zero]) {
                    char[] chars = state.toCharArray();
                    char tmp = chars[zero];
                    chars[zero] = chars[j];
                    chars[j] = tmp;
                    String nxt = new String(chars);
                    if (visited.add(nxt)) {
                        queue.offer(nxt);
                    }
                }
            }
            moves++;
        }

        return -1;
    }
}
```

```cpp
class Solution {
public:
    int slidingPuzzle(vector<vector<int>>& board) {
        string start;
        for (const auto& row : board) {
            for (int x : row) {
                start.push_back(char('0' + x));
            }
        }
        const string target = "123450";
        const vector<vector<int>> adj = {
            {1, 3}, {0, 2, 4}, {1, 5},
            {0, 4}, {1, 3, 5}, {2, 4}
        };

        queue<string> q;
        unordered_set<string> visited;
        q.push(start);
        visited.insert(start);
        int moves = 0;

        while (!q.empty()) {
            int size = q.size();
            while (size--) {
                string state = q.front();
                q.pop();
                if (state == target) {
                    return moves;
                }
                int zero = state.find('0');
                for (int j : adj[zero]) {
                    string nxt = state;
                    swap(nxt[zero], nxt[j]);
                    if (visited.insert(nxt).second) {
                        q.push(nxt);
                    }
                }
            }
            moves++;
        }

        return -1;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} board
     * @return {number}
     */
    slidingPuzzle(board) {
        const start = board[0].join('') + board[1].join('');
        const target = '123450';
        const adj = [
            [1, 3],
            [0, 2, 4],
            [1, 5],
            [0, 4],
            [1, 3, 5],
            [2, 4],
        ];

        const queue = [start];
        const visited = new Set([start]);
        let head = 0;
        let moves = 0;

        while (head < queue.length) {
            const end = queue.length;
            while (head < end) {
                const state = queue[head++];
                if (state === target) {
                    return moves;
                }
                const zero = state.indexOf('0');
                for (const j of adj[zero]) {
                    const chars = state.split('');
                    [chars[zero], chars[j]] = [chars[j], chars[zero]];
                    const nxt = chars.join('');
                    if (!visited.has(nxt)) {
                        visited.add(nxt);
                        queue.push(nxt);
                    }
                }
            }
            moves++;
        }

        return -1;
    }
}
```

```csharp
public class Solution {
    public int SlidingPuzzle(int[][] board) {
        char[] startChars = new char[6];
        int idx = 0;
        foreach (var row in board) {
            foreach (int x in row) {
                startChars[idx++] = (char)('0' + x);
            }
        }
        string start = new string(startChars);
        string target = "123450";
        int[][] adj = new int[][] {
            new int[] { 1, 3 }, new int[] { 0, 2, 4 }, new int[] { 1, 5 },
            new int[] { 0, 4 }, new int[] { 1, 3, 5 }, new int[] { 2, 4 }
        };

        var queue = new Queue<string>();
        var visited = new HashSet<string>();
        queue.Enqueue(start);
        visited.Add(start);
        int moves = 0;

        while (queue.Count > 0) {
            int size = queue.Count;
            for (int i = 0; i < size; i++) {
                string state = queue.Dequeue();
                if (state == target) {
                    return moves;
                }
                int zero = state.IndexOf('0');
                foreach (int j in adj[zero]) {
                    char[] chars = state.ToCharArray();
                    char tmp = chars[zero];
                    chars[zero] = chars[j];
                    chars[j] = tmp;
                    string nxt = new string(chars);
                    if (visited.Add(nxt)) {
                        queue.Enqueue(nxt);
                    }
                }
            }
            moves++;
        }

        return -1;
    }
}
```

```go
func slidingPuzzle(board [][]int) int {
    buf := make([]byte, 0, 6)
    for _, row := range board {
        for _, x := range row {
            buf = append(buf, byte('0'+x))
        }
    }
    start := string(buf)
    target := "123450"
    adj := [][]int{
        {1, 3}, {0, 2, 4}, {1, 5},
        {0, 4}, {1, 3, 5}, {2, 4},
    }

    queue := []string{start}
    visited := map[string]bool{start: true}
    head := 0

    for moves := 0; head < len(queue); moves++ {
        end := len(queue)
        for head < end {
            state := queue[head]
            head++
            if state == target {
                return moves
            }
            zero := strings.IndexByte(state, '0')
            for _, j := range adj[zero] {
                bytes := []byte(state)
                bytes[zero], bytes[j] = bytes[j], bytes[zero]
                nxt := string(bytes)
                if !visited[nxt] {
                    visited[nxt] = true
                    queue = append(queue, nxt)
                }
            }
        }
    }

    return -1
}
```

```kotlin
class Solution {
    fun slidingPuzzle(board: Array<IntArray>): Int {
        val sb = StringBuilder(6)
        for (row in board) {
            for (x in row) {
                sb.append(x)
            }
        }
        val start = sb.toString()
        val target = "123450"
        val adj = arrayOf(
            intArrayOf(1, 3), intArrayOf(0, 2, 4), intArrayOf(1, 5),
            intArrayOf(0, 4), intArrayOf(1, 3, 5), intArrayOf(2, 4)
        )

        val queue = ArrayDeque<String>()
        val visited = HashSet<String>()
        queue.addLast(start)
        visited.add(start)
        var moves = 0

        while (queue.isNotEmpty()) {
            repeat(queue.size) {
                val state = queue.removeFirst()
                if (state == target) {
                    return moves
                }
                val zero = state.indexOf('0')
                for (j in adj[zero]) {
                    val chars = state.toCharArray()
                    val tmp = chars[zero]
                    chars[zero] = chars[j]
                    chars[j] = tmp
                    val nxt = String(chars)
                    if (visited.add(nxt)) {
                        queue.addLast(nxt)
                    }
                }
            }
            moves++
        }

        return -1
    }
}
```

```swift
class Solution {
    func slidingPuzzle(_ board: [[Int]]) -> Int {
        var startBytes = [UInt8]()
        for row in board {
            for x in row {
                startBytes.append(UInt8(48 + x))
            }
        }
        let start = String(decoding: startBytes, as: UTF8.self)
        let target = "123450"
        let adj = [
            [1, 3], [0, 2, 4], [1, 5],
            [0, 4], [1, 3, 5], [2, 4]
        ]

        var queue = [start]
        var visited: Set<String> = [start]
        var head = 0
        var moves = 0

        while head < queue.count {
            let end = queue.count
            while head < end {
                let state = queue[head]
                head += 1
                if state == target {
                    return moves
                }
                var bytes = Array(state.utf8)
                let zero = bytes.firstIndex(of: 48)!
                for j in adj[zero] {
                    bytes.swapAt(zero, j)
                    let nxt = String(decoding: bytes, as: UTF8.self)
                    bytes.swapAt(zero, j)
                    if visited.insert(nxt).inserted {
                        queue.append(nxt)
                    }
                }
            }
            moves += 1
        }

        return -1
    }
}
```

```rust
impl Solution {
    pub fn sliding_puzzle(board: Vec<Vec<i32>>) -> i32 {
        use std::collections::{HashSet, VecDeque};

        let start: [u8; 6] = [
            board[0][0] as u8,
            board[0][1] as u8,
            board[0][2] as u8,
            board[1][0] as u8,
            board[1][1] as u8,
            board[1][2] as u8,
        ];
        let target: [u8; 6] = [1, 2, 3, 4, 5, 0];
        let adj: [&[usize]; 6] = [
            &[1, 3],
            &[0, 2, 4],
            &[1, 5],
            &[0, 4],
            &[1, 3, 5],
            &[2, 4],
        ];

        let mut queue = VecDeque::new();
        let mut visited = HashSet::new();
        queue.push_back(start);
        visited.insert(start);
        let mut moves = 0;

        while !queue.is_empty() {
            for _ in 0..queue.len() {
                let state = queue.pop_front().unwrap();
                if state == target {
                    return moves;
                }
                let zero = state.iter().position(|&x| x == 0).unwrap();
                for &j in adj[zero] {
                    let mut nxt = state;
                    nxt.swap(zero, j);
                    if visited.insert(nxt) {
                        queue.push_back(nxt);
                    }
                }
            }
            moves += 1;
        }

        -1
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} board
     * @return {number}
     */
    slidingPuzzle(board: number[][]): number {
        const start = board[0].join('') + board[1].join('');
        const target = '123450';
        const adj: number[][] = [
            [1, 3],
            [0, 2, 4],
            [1, 5],
            [0, 4],
            [1, 3, 5],
            [2, 4],
        ];

        const queue: string[] = [start];
        const visited = new Set<string>([start]);
        let head = 0;
        let moves = 0;

        while (head < queue.length) {
            const end = queue.length;
            while (head < end) {
                const state = queue[head++];
                if (state === target) {
                    return moves;
                }
                const zero = state.indexOf('0');
                for (const j of adj[zero]) {
                    const chars = state.split('');
                    [chars[zero], chars[j]] = [chars[j], chars[zero]];
                    const nxt = chars.join('');
                    if (!visited.has(nxt)) {
                        visited.add(nxt);
                        queue.push(nxt);
                    }
                }
            }
            moves++;
        }

        return -1;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O((m \cdot n)! \cdot (m \cdot n))$
- Space complexity: $O((m \cdot n)! \cdot (m \cdot n))$

> Where $m = 2$ and $n = 3$ are the dimensions of the board. There are $(m \cdot n)! = 6! = 720$ possible states (at most $360$ reachable from any starting state), so both time and space are bounded by a small constant $O(1)$.

---

## 2. Bidirectional BFS with Solvability Check

### Intuition

Two optimizations sharply reduce the number of explored states. First, on any odd-width board (here width $3$), horizontal moves do not change the row-major ordering of the non-zero tiles, and vertical moves shift one tile across $2$ other tiles, changing the number of inversions by $0$ or $\pm 2$. Since `"123450"` has $0$ inversions (even), any starting board with an odd number of inversions among tiles `1..5` is provably unsolvable and can return `-1` immediately in $O(1)$.

Second, for every solvable board, searching simultaneously from `start` and `target` while always expanding the smaller frontier meets in the middle in roughly half the depth, exploring far fewer states than unidirectional BFS.

### Algorithm

1. Flatten `board` into `start` and collect the 5 non-zero tiles in row-major order. If `start == "123450"`, return `0`.
2. Count inversions among the 5 non-zero tiles; if the count is odd, return `-1`.
3. Initialize `front = {start}`, `back = {"123450"}`, `visited = {start, "123450"}`, and `moves = 0`.
4. While both `front` and `back` are non-empty:
   - If `front` is larger than `back`, swap them so we always expand the smaller frontier.
   - Increment `moves` and create an empty `nextFront` set.
   - For each `state` in `front`, swap `'0'` with each adjacent index in `adj[zero]` to form `nxt`:
     - If `nxt` is in `back`, the two searches have met; return `moves`.
     - Otherwise, if `nxt` is not in `visited`, add `nxt` to both `visited` and `nextFront`.
   - Set `front = nextFront`.
5. Return `-1`.

::tabs-start

```python
class Solution:
    def slidingPuzzle(self, board: List[List[int]]) -> int:
        tiles = [x for row in board for x in row]
        start = "".join(str(x) for x in tiles)
        target = "123450"
        if start == target:
            return 0

        non_zero = [x for x in tiles if x != 0]
        inversions = sum(
            non_zero[i] > non_zero[j]
            for i in range(len(non_zero))
            for j in range(i + 1, len(non_zero))
        )
        if inversions % 2 == 1:
            return -1

        adj = [[1, 3], [0, 2, 4], [1, 5], [0, 4], [1, 3, 5], [2, 4]]
        front = {start}
        back = {target}
        visited = {start, target}
        moves = 0

        while front and back:
            if len(front) > len(back):
                front, back = back, front
            moves += 1
            next_front = set()
            for state in front:
                zero = state.index("0")
                for j in adj[zero]:
                    chars = list(state)
                    chars[zero], chars[j] = chars[j], chars[zero]
                    nxt = "".join(chars)
                    if nxt in back:
                        return moves
                    if nxt not in visited:
                        visited.add(nxt)
                        next_front.add(nxt)
            front = next_front

        return -1
```

```java
class Solution {
    public int slidingPuzzle(int[][] board) {
        int[] nonZero = new int[5];
        int nzIdx = 0;
        StringBuilder sb = new StringBuilder(6);
        for (int[] row : board) {
            for (int x : row) {
                sb.append(x);
                if (x != 0) {
                    nonZero[nzIdx++] = x;
                }
            }
        }
        String start = sb.toString();
        String target = "123450";
        if (start.equals(target)) {
            return 0;
        }

        int inversions = 0;
        for (int i = 0; i < 5; i++) {
            for (int j = i + 1; j < 5; j++) {
                if (nonZero[i] > nonZero[j]) {
                    inversions++;
                }
            }
        }
        if (inversions % 2 == 1) {
            return -1;
        }

        int[][] adj = {
            {1, 3}, {0, 2, 4}, {1, 5},
            {0, 4}, {1, 3, 5}, {2, 4}
        };
        Set<String> front = new HashSet<>();
        Set<String> back = new HashSet<>();
        Set<String> visited = new HashSet<>();
        front.add(start);
        back.add(target);
        visited.add(start);
        visited.add(target);
        int moves = 0;

        while (!front.isEmpty() && !back.isEmpty()) {
            if (front.size() > back.size()) {
                Set<String> tmp = front;
                front = back;
                back = tmp;
            }
            moves++;
            Set<String> nextFront = new HashSet<>();
            for (String state : front) {
                int zero = state.indexOf('0');
                for (int j : adj[zero]) {
                    char[] chars = state.toCharArray();
                    char tmp = chars[zero];
                    chars[zero] = chars[j];
                    chars[j] = tmp;
                    String nxt = new String(chars);
                    if (back.contains(nxt)) {
                        return moves;
                    }
                    if (visited.add(nxt)) {
                        nextFront.add(nxt);
                    }
                }
            }
            front = nextFront;
        }

        return -1;
    }
}
```

```cpp
class Solution {
public:
    int slidingPuzzle(vector<vector<int>>& board) {
        string start;
        vector<int> nonZero;
        for (const auto& row : board) {
            for (int x : row) {
                start.push_back(char('0' + x));
                if (x != 0) {
                    nonZero.push_back(x);
                }
            }
        }
        const string target = "123450";
        if (start == target) {
            return 0;
        }

        int inversions = 0;
        for (int i = 0; i < 5; i++) {
            for (int j = i + 1; j < 5; j++) {
                if (nonZero[i] > nonZero[j]) {
                    inversions++;
                }
            }
        }
        if (inversions % 2 == 1) {
            return -1;
        }

        const vector<vector<int>> adj = {
            {1, 3}, {0, 2, 4}, {1, 5},
            {0, 4}, {1, 3, 5}, {2, 4}
        };
        unordered_set<string> front = {start};
        unordered_set<string> back = {target};
        unordered_set<string> visited = {start, target};
        int moves = 0;

        while (!front.empty() && !back.empty()) {
            if (front.size() > back.size()) {
                swap(front, back);
            }
            moves++;
            unordered_set<string> nextFront;
            for (const string& state : front) {
                int zero = state.find('0');
                for (int j : adj[zero]) {
                    string nxt = state;
                    swap(nxt[zero], nxt[j]);
                    if (back.count(nxt)) {
                        return moves;
                    }
                    if (visited.insert(nxt).second) {
                        nextFront.insert(nxt);
                    }
                }
            }
            front = move(nextFront);
        }

        return -1;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} board
     * @return {number}
     */
    slidingPuzzle(board) {
        const tiles = [...board[0], ...board[1]];
        const start = tiles.join('');
        const target = '123450';
        if (start === target) {
            return 0;
        }

        const nonZero = tiles.filter((x) => x !== 0);
        let inversions = 0;
        for (let i = 0; i < 5; i++) {
            for (let j = i + 1; j < 5; j++) {
                if (nonZero[i] > nonZero[j]) {
                    inversions++;
                }
            }
        }
        if (inversions % 2 === 1) {
            return -1;
        }

        const adj = [
            [1, 3],
            [0, 2, 4],
            [1, 5],
            [0, 4],
            [1, 3, 5],
            [2, 4],
        ];
        let front = new Set([start]);
        let back = new Set([target]);
        const visited = new Set([start, target]);
        let moves = 0;

        while (front.size > 0 && back.size > 0) {
            if (front.size > back.size) {
                [front, back] = [back, front];
            }
            moves++;
            const nextFront = new Set();
            for (const state of front) {
                const zero = state.indexOf('0');
                for (const j of adj[zero]) {
                    const chars = state.split('');
                    [chars[zero], chars[j]] = [chars[j], chars[zero]];
                    const nxt = chars.join('');
                    if (back.has(nxt)) {
                        return moves;
                    }
                    if (!visited.has(nxt)) {
                        visited.add(nxt);
                        nextFront.add(nxt);
                    }
                }
            }
            front = nextFront;
        }

        return -1;
    }
}
```

```csharp
public class Solution {
    public int SlidingPuzzle(int[][] board) {
        int[] nonZero = new int[5];
        char[] startChars = new char[6];
        int idx = 0, nzIdx = 0;
        foreach (var row in board) {
            foreach (int x in row) {
                startChars[idx++] = (char)('0' + x);
                if (x != 0) {
                    nonZero[nzIdx++] = x;
                }
            }
        }
        string start = new string(startChars);
        string target = "123450";
        if (start == target) {
            return 0;
        }

        int inversions = 0;
        for (int i = 0; i < 5; i++) {
            for (int j = i + 1; j < 5; j++) {
                if (nonZero[i] > nonZero[j]) {
                    inversions++;
                }
            }
        }
        if (inversions % 2 == 1) {
            return -1;
        }

        int[][] adj = new int[][] {
            new int[] { 1, 3 }, new int[] { 0, 2, 4 }, new int[] { 1, 5 },
            new int[] { 0, 4 }, new int[] { 1, 3, 5 }, new int[] { 2, 4 }
        };
        var front = new HashSet<string> { start };
        var back = new HashSet<string> { target };
        var visited = new HashSet<string> { start, target };
        int moves = 0;

        while (front.Count > 0 && back.Count > 0) {
            if (front.Count > back.Count) {
                var tmp = front;
                front = back;
                back = tmp;
            }
            moves++;
            var nextFront = new HashSet<string>();
            foreach (string state in front) {
                int zero = state.IndexOf('0');
                foreach (int j in adj[zero]) {
                    char[] chars = state.ToCharArray();
                    char tmp = chars[zero];
                    chars[zero] = chars[j];
                    chars[j] = tmp;
                    string nxt = new string(chars);
                    if (back.Contains(nxt)) {
                        return moves;
                    }
                    if (visited.Add(nxt)) {
                        nextFront.Add(nxt);
                    }
                }
            }
            front = nextFront;
        }

        return -1;
    }
}
```

```go
func slidingPuzzle(board [][]int) int {
    buf := make([]byte, 0, 6)
    nonZero := make([]int, 0, 5)
    for _, row := range board {
        for _, x := range row {
            buf = append(buf, byte('0'+x))
            if x != 0 {
                nonZero = append(nonZero, x)
            }
        }
    }
    start := string(buf)
    target := "123450"
    if start == target {
        return 0
    }

    inversions := 0
    for i := 0; i < 5; i++ {
        for j := i + 1; j < 5; j++ {
            if nonZero[i] > nonZero[j] {
                inversions++
            }
        }
    }
    if inversions%2 == 1 {
        return -1
    }

    adj := [][]int{
        {1, 3}, {0, 2, 4}, {1, 5},
        {0, 4}, {1, 3, 5}, {2, 4},
    }
    front := map[string]bool{start: true}
    back := map[string]bool{target: true}
    visited := map[string]bool{start: true, target: true}
    moves := 0

    for len(front) > 0 && len(back) > 0 {
        if len(front) > len(back) {
            front, back = back, front
        }
        moves++
        nextFront := make(map[string]bool)
        for state := range front {
            zero := strings.IndexByte(state, '0')
            for _, j := range adj[zero] {
                bytes := []byte(state)
                bytes[zero], bytes[j] = bytes[j], bytes[zero]
                nxt := string(bytes)
                if back[nxt] {
                    return moves
                }
                if !visited[nxt] {
                    visited[nxt] = true
                    nextFront[nxt] = true
                }
            }
        }
        front = nextFront
    }

    return -1
}
```

```kotlin
class Solution {
    fun slidingPuzzle(board: Array<IntArray>): Int {
        val nonZero = IntArray(5)
        var nzIdx = 0
        val sb = StringBuilder(6)
        for (row in board) {
            for (x in row) {
                sb.append(x)
                if (x != 0) {
                    nonZero[nzIdx++] = x
                }
            }
        }
        val start = sb.toString()
        val target = "123450"
        if (start == target) {
            return 0
        }

        var inversions = 0
        for (i in 0 until 5) {
            for (j in i + 1 until 5) {
                if (nonZero[i] > nonZero[j]) {
                    inversions++
                }
            }
        }
        if (inversions % 2 == 1) {
            return -1
        }

        val adj = arrayOf(
            intArrayOf(1, 3), intArrayOf(0, 2, 4), intArrayOf(1, 5),
            intArrayOf(0, 4), intArrayOf(1, 3, 5), intArrayOf(2, 4)
        )
        var front = hashSetOf(start)
        var back = hashSetOf(target)
        val visited = hashSetOf(start, target)
        var moves = 0

        while (front.isNotEmpty() && back.isNotEmpty()) {
            if (front.size > back.size) {
                val tmp = front
                front = back
                back = tmp
            }
            moves++
            val nextFront = HashSet<String>()
            for (state in front) {
                val zero = state.indexOf('0')
                for (j in adj[zero]) {
                    val chars = state.toCharArray()
                    val tmp = chars[zero]
                    chars[zero] = chars[j]
                    chars[j] = tmp
                    val nxt = String(chars)
                    if (nxt in back) {
                        return moves
                    }
                    if (visited.add(nxt)) {
                        nextFront.add(nxt)
                    }
                }
            }
            front = nextFront
        }

        return -1
    }
}
```

```swift
class Solution {
    func slidingPuzzle(_ board: [[Int]]) -> Int {
        var startBytes = [UInt8]()
        var nonZero = [Int]()
        for row in board {
            for x in row {
                startBytes.append(UInt8(48 + x))
                if x != 0 {
                    nonZero.append(x)
                }
            }
        }
        let start = String(decoding: startBytes, as: UTF8.self)
        let target = "123450"
        if start == target {
            return 0
        }

        var inversions = 0
        for i in 0..<5 {
            for j in (i + 1)..<5 {
                if nonZero[i] > nonZero[j] {
                    inversions += 1
                }
            }
        }
        if inversions % 2 == 1 {
            return -1
        }

        let adj = [
            [1, 3], [0, 2, 4], [1, 5],
            [0, 4], [1, 3, 5], [2, 4]
        ]
        var front: Set<String> = [start]
        var back: Set<String> = [target]
        var visited: Set<String> = [start, target]
        var moves = 0

        while !front.isEmpty && !back.isEmpty {
            if front.count > back.count {
                swap(&front, &back)
            }
            moves += 1
            var nextFront = Set<String>()
            for state in front {
                var bytes = Array(state.utf8)
                let zero = bytes.firstIndex(of: 48)!
                for j in adj[zero] {
                    bytes.swapAt(zero, j)
                    let nxt = String(decoding: bytes, as: UTF8.self)
                    bytes.swapAt(zero, j)
                    if back.contains(nxt) {
                        return moves
                    }
                    if visited.insert(nxt).inserted {
                        nextFront.insert(nxt)
                    }
                }
            }
            front = nextFront
        }

        return -1
    }
}
```

```rust
impl Solution {
    pub fn sliding_puzzle(board: Vec<Vec<i32>>) -> i32 {
        use std::collections::HashSet;

        let start: [u8; 6] = [
            board[0][0] as u8,
            board[0][1] as u8,
            board[0][2] as u8,
            board[1][0] as u8,
            board[1][1] as u8,
            board[1][2] as u8,
        ];
        let target: [u8; 6] = [1, 2, 3, 4, 5, 0];
        if start == target {
            return 0;
        }

        let non_zero: Vec<u8> = start.iter().copied().filter(|&x| x != 0).collect();
        let mut inversions = 0;
        for i in 0..5 {
            for j in (i + 1)..5 {
                if non_zero[i] > non_zero[j] {
                    inversions += 1;
                }
            }
        }
        if inversions % 2 == 1 {
            return -1;
        }

        let adj: [&[usize]; 6] = [
            &[1, 3],
            &[0, 2, 4],
            &[1, 5],
            &[0, 4],
            &[1, 3, 5],
            &[2, 4],
        ];
        let mut front = HashSet::from([start]);
        let mut back = HashSet::from([target]);
        let mut visited = HashSet::from([start, target]);
        let mut moves = 0;

        while !front.is_empty() && !back.is_empty() {
            if front.len() > back.len() {
                std::mem::swap(&mut front, &mut back);
            }
            moves += 1;
            let mut next_front = HashSet::new();
            for &state in &front {
                let zero = state.iter().position(|&x| x == 0).unwrap();
                for &j in adj[zero] {
                    let mut nxt = state;
                    nxt.swap(zero, j);
                    if back.contains(&nxt) {
                        return moves;
                    }
                    if visited.insert(nxt) {
                        next_front.insert(nxt);
                    }
                }
            }
            front = next_front;
        }

        -1
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} board
     * @return {number}
     */
    slidingPuzzle(board: number[][]): number {
        const tiles: number[] = [...board[0], ...board[1]];
        const start = tiles.join('');
        const target = '123450';
        if (start === target) {
            return 0;
        }

        const nonZero = tiles.filter((x) => x !== 0);
        let inversions = 0;
        for (let i = 0; i < 5; i++) {
            for (let j = i + 1; j < 5; j++) {
                if (nonZero[i] > nonZero[j]) {
                    inversions++;
                }
            }
        }
        if (inversions % 2 === 1) {
            return -1;
        }

        const adj: number[][] = [
            [1, 3],
            [0, 2, 4],
            [1, 5],
            [0, 4],
            [1, 3, 5],
            [2, 4],
        ];
        let front = new Set<string>([start]);
        let back = new Set<string>([target]);
        const visited = new Set<string>([start, target]);
        let moves = 0;

        while (front.size > 0 && back.size > 0) {
            if (front.size > back.size) {
                [front, back] = [back, front];
            }
            moves++;
            const nextFront = new Set<string>();
            for (const state of front) {
                const zero = state.indexOf('0');
                for (const j of adj[zero]) {
                    const chars = state.split('');
                    [chars[zero], chars[j]] = [chars[j], chars[zero]];
                    const nxt = chars.join('');
                    if (back.has(nxt)) {
                        return moves;
                    }
                    if (!visited.has(nxt)) {
                        visited.add(nxt);
                        nextFront.add(nxt);
                    }
                }
            }
            front = nextFront;
        }

        return -1;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O((m \cdot n)! \cdot (m \cdot n))$
- Space complexity: $O((m \cdot n)! \cdot (m \cdot n))$

> Where $m = 2$ and $n = 3$ are the dimensions of the board. Unsolvable boards terminate in $O(1)$ via the parity check, and solvable boards explore far fewer than $360$ states in practice by meeting in the middle.

---

## Common Pitfalls

### Allowing Horizontal Wrap-Around Moves on the Flattened String

When flattening the $2 \times 3$ grid into indices `0..5`, index `2` (top-right) and index `3` (bottom-left) are adjacent in the 1D string but not adjacent on the 2D board. Always use an explicit adjacency table (`adj[2] = [1, 5]`, `adj[3] = [0, 4]`) rather than checking `zero - 1` and `zero + 1` blindly.

### Checking `visited` Before Checking `back` in Bidirectional BFS

Because `visited` is initialized with both `start` and `target`, checking `if nxt not in visited` before `if nxt in back` will ignore the meeting state in `back` and fail to find the shortest path. Always check whether `nxt` belongs to `back` first.

### Including `0` When Counting Inversions for Solvability

The parity invariant applies only to the non-zero tiles `1..5` (ignoring the blank space `0`). Including `0` in the inversion count changes the parity whenever `0` slides horizontally across other tiles and produces false negatives.
