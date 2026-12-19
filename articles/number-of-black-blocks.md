## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Hash Sets / Hash Maps** - Storing and looking up sparse grid cells by key in constant time
- **Grid Coordinates** - Working out which `2 x 2` blocks cover a given cell and checking bounds
- **Counting the Complement** - Getting a count for the "empty" case by subtracting from the known total

---

## 1. Hash Set (Recount Each Affected Block)

### Intuition

The grid can be huge (`m` and `n` up to `10^5`) but has at most `10^4` black cells, so we cannot visit every block. Only blocks that contain at least one black cell can have a count above `0`, and each black cell lies in at most **four** blocks: those whose top-left corner is `[x-1, y-1]`, `[x-1, y]`, `[x, y-1]` or `[x, y]`.

So we collect those candidate blocks from every black cell, and for each distinct one we look at its four cells in a hash set of black cells to learn how many are black. The total number of blocks is `(m - 1) * (n - 1)`, so the number of blocks with `0` black cells is that total minus the number of candidate blocks we found.

A block's top-left corner must satisfy `0 <= a < m - 1` and `0 <= b < n - 1`, so candidates outside that range are discarded.

### Algorithm

1. Put every black cell into a hash set `black`, using a key that combines row and column, such as `row * n + col`.
2. Create an empty set `seen` of blocks already counted, and `res = [0, 0, 0, 0, 0]`.
3. For each black cell `[x, y]` and each candidate top-left corner `[a, b]` with `a` in `{x-1, x}` and `b` in `{y-1, y}`:
    - Skip it if `a` is not in `[0, m - 2]` or `b` is not in `[0, n - 2]`.
    - Skip it if the block is already in `seen`; otherwise add it.
    - Count how many of `[a, b]`, `[a+1, b]`, `[a, b+1]`, `[a+1, b+1]` are in `black`, and increment `res` at that count.
4. Set `res[0] = (m - 1) * (n - 1) - len(seen)`.
5. Return `res`.

::tabs-start

```python
class Solution:
    def countBlackBlocks(self, m: int, n: int, coordinates: List[List[int]]) -> List[int]:
        black = set((x, y) for x, y in coordinates)
        seen = set()
        res = [0] * 5

        for x, y in coordinates:
            for a in (x - 1, x):
                for b in (y - 1, y):
                    if a < 0 or b < 0 or a >= m - 1 or b >= n - 1:
                        continue
                    if (a, b) in seen:
                        continue
                    seen.add((a, b))
                    cnt = 0
                    for da in (0, 1):
                        for db in (0, 1):
                            if (a + da, b + db) in black:
                                cnt += 1
                    res[cnt] += 1

        res[0] = (m - 1) * (n - 1) - len(seen)
        return res
```

```java
public class Solution {
    public long[] countBlackBlocks(int m, int n, int[][] coordinates) {
        Set<Long> black = new HashSet<>();
        for (int[] c : coordinates) {
            black.add((long) c[0] * n + c[1]);
        }

        Set<Long> seen = new HashSet<>();
        long[] res = new long[5];

        for (int[] c : coordinates) {
            for (int a = c[0] - 1; a <= c[0]; a++) {
                for (int b = c[1] - 1; b <= c[1]; b++) {
                    if (a < 0 || b < 0 || a >= m - 1 || b >= n - 1) continue;
                    if (!seen.add((long) a * n + b)) continue;
                    int cnt = 0;
                    for (int da = 0; da < 2; da++) {
                        for (int db = 0; db < 2; db++) {
                            if (black.contains((long) (a + da) * n + (b + db))) {
                                cnt++;
                            }
                        }
                    }
                    res[cnt]++;
                }
            }
        }

        res[0] = (long) (m - 1) * (n - 1) - seen.size();
        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<long long> countBlackBlocks(int m, int n, vector<vector<int>>& coordinates) {
        unordered_set<long long> black;
        for (auto& c : coordinates) {
            black.insert((long long)c[0] * n + c[1]);
        }

        unordered_set<long long> seen;
        vector<long long> res(5, 0);

        for (auto& c : coordinates) {
            for (int a = c[0] - 1; a <= c[0]; a++) {
                for (int b = c[1] - 1; b <= c[1]; b++) {
                    if (a < 0 || b < 0 || a >= m - 1 || b >= n - 1) continue;
                    if (!seen.insert((long long)a * n + b).second) continue;
                    int cnt = 0;
                    for (int da = 0; da < 2; da++) {
                        for (int db = 0; db < 2; db++) {
                            if (black.count((long long)(a + da) * n + (b + db))) {
                                cnt++;
                            }
                        }
                    }
                    res[cnt]++;
                }
            }
        }

        res[0] = (long long)(m - 1) * (n - 1) - (long long)seen.size();
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} m
     * @param {number} n
     * @param {number[][]} coordinates
     * @return {number[]}
     */
    countBlackBlocks(m, n, coordinates) {
        const black = new Set();
        for (const [x, y] of coordinates) {
            black.add(x * n + y);
        }

        const seen = new Set();
        const res = [0, 0, 0, 0, 0];

        for (const [x, y] of coordinates) {
            for (let a = x - 1; a <= x; a++) {
                for (let b = y - 1; b <= y; b++) {
                    if (a < 0 || b < 0 || a >= m - 1 || b >= n - 1) continue;
                    const key = a * n + b;
                    if (seen.has(key)) continue;
                    seen.add(key);
                    let cnt = 0;
                    for (let da = 0; da < 2; da++) {
                        for (let db = 0; db < 2; db++) {
                            if (black.has((a + da) * n + (b + db))) {
                                cnt++;
                            }
                        }
                    }
                    res[cnt]++;
                }
            }
        }

        res[0] = (m - 1) * (n - 1) - seen.size;
        return res;
    }
}
```

```csharp
public class Solution {
    public long[] CountBlackBlocks(int m, int n, int[][] coordinates) {
        HashSet<long> black = new HashSet<long>();
        foreach (int[] c in coordinates) {
            black.Add((long)c[0] * n + c[1]);
        }

        HashSet<long> seen = new HashSet<long>();
        long[] res = new long[5];

        foreach (int[] c in coordinates) {
            for (int a = c[0] - 1; a <= c[0]; a++) {
                for (int b = c[1] - 1; b <= c[1]; b++) {
                    if (a < 0 || b < 0 || a >= m - 1 || b >= n - 1) continue;
                    if (!seen.Add((long)a * n + b)) continue;
                    int cnt = 0;
                    for (int da = 0; da < 2; da++) {
                        for (int db = 0; db < 2; db++) {
                            if (black.Contains((long)(a + da) * n + (b + db))) {
                                cnt++;
                            }
                        }
                    }
                    res[cnt]++;
                }
            }
        }

        res[0] = (long)(m - 1) * (n - 1) - seen.Count;
        return res;
    }
}
```

```go
func countBlackBlocks(m int, n int, coordinates [][]int) []int64 {
    key := func(row, col int) int64 {
        return int64(row)*int64(n) + int64(col)
    }
    black := make(map[int64]bool)
    for _, c := range coordinates {
        black[key(c[0], c[1])] = true
    }

    seen := make(map[int64]bool)
    res := make([]int64, 5)

    for _, c := range coordinates {
        for a := c[0] - 1; a <= c[0]; a++ {
            for b := c[1] - 1; b <= c[1]; b++ {
                if a < 0 || b < 0 || a >= m-1 || b >= n-1 {
                    continue
                }
                block := key(a, b)
                if seen[block] {
                    continue
                }
                seen[block] = true
                cnt := 0
                for da := 0; da < 2; da++ {
                    for db := 0; db < 2; db++ {
                        if black[key(a+da, b+db)] {
                            cnt++
                        }
                    }
                }
                res[cnt]++
            }
        }
    }

    res[0] = int64(m-1)*int64(n-1) - int64(len(seen))
    return res
}
```

```kotlin
class Solution {
    fun countBlackBlocks(m: Int, n: Int, coordinates: Array<IntArray>): LongArray {
        val black = HashSet<Long>()
        for (c in coordinates) {
            black.add(c[0].toLong() * n + c[1])
        }

        val seen = HashSet<Long>()
        val res = LongArray(5)

        for (c in coordinates) {
            for (a in c[0] - 1..c[0]) {
                for (b in c[1] - 1..c[1]) {
                    if (a < 0 || b < 0 || a >= m - 1 || b >= n - 1) continue
                    if (!seen.add(a.toLong() * n + b)) continue
                    var cnt = 0
                    for (da in 0..1) {
                        for (db in 0..1) {
                            if (black.contains((a + da).toLong() * n + (b + db))) {
                                cnt++
                            }
                        }
                    }
                    res[cnt]++
                }
            }
        }

        res[0] = (m - 1).toLong() * (n - 1) - seen.size
        return res
    }
}
```

```swift
class Solution {
    func countBlackBlocks(_ m: Int, _ n: Int, _ coordinates: [[Int]]) -> [Int] {
        var black = Set<Int>()
        for c in coordinates {
            black.insert(c[0] * n + c[1])
        }

        var seen = Set<Int>()
        var res = [Int](repeating: 0, count: 5)

        for c in coordinates {
            for a in (c[0] - 1)...c[0] {
                for b in (c[1] - 1)...c[1] {
                    if a < 0 || b < 0 || a >= m - 1 || b >= n - 1 { continue }
                    if !seen.insert(a * n + b).inserted { continue }
                    var cnt = 0
                    for da in 0..<2 {
                        for db in 0..<2 {
                            if black.contains((a + da) * n + (b + db)) {
                                cnt += 1
                            }
                        }
                    }
                    res[cnt] += 1
                }
            }
        }

        res[0] = (m - 1) * (n - 1) - seen.count
        return res
    }
}
```

```rust
use std::collections::HashSet;

impl Solution {
    pub fn count_black_blocks(m: i32, n: i32, coordinates: Vec<Vec<i32>>) -> Vec<i64> {
        let (m, n) = (m as i64, n as i64);
        let mut black: HashSet<i64> = HashSet::new();
        for c in &coordinates {
            black.insert(c[0] as i64 * n + c[1] as i64);
        }

        let mut seen: HashSet<i64> = HashSet::new();
        let mut res = vec![0i64; 5];

        for c in &coordinates {
            let (x, y) = (c[0] as i64, c[1] as i64);
            for a in (x - 1)..=x {
                for b in (y - 1)..=y {
                    if a < 0 || b < 0 || a >= m - 1 || b >= n - 1 {
                        continue;
                    }
                    if !seen.insert(a * n + b) {
                        continue;
                    }
                    let mut cnt = 0;
                    for da in 0..2 {
                        for db in 0..2 {
                            if black.contains(&((a + da) * n + (b + db))) {
                                cnt += 1;
                            }
                        }
                    }
                    res[cnt] += 1;
                }
            }
        }

        res[0] = (m - 1) * (n - 1) - seen.len() as i64;
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} m
     * @param {number} n
     * @param {number[][]} coordinates
     * @return {number[]}
     */
    countBlackBlocks(m: number, n: number, coordinates: number[][]): number[] {
        const black = new Set<number>();
        for (const [x, y] of coordinates) {
            black.add(x * n + y);
        }

        const seen = new Set<number>();
        const res: number[] = [0, 0, 0, 0, 0];

        for (const [x, y] of coordinates) {
            for (let a = x - 1; a <= x; a++) {
                for (let b = y - 1; b <= y; b++) {
                    if (a < 0 || b < 0 || a >= m - 1 || b >= n - 1) continue;
                    const key = a * n + b;
                    if (seen.has(key)) continue;
                    seen.add(key);
                    let cnt = 0;
                    for (let da = 0; da < 2; da++) {
                        for (let db = 0; db < 2; db++) {
                            if (black.has((a + da) * n + (b + db))) {
                                cnt++;
                            }
                        }
                    }
                    res[cnt]++;
                }
            }
        }

        res[0] = (m - 1) * (n - 1) - seen.size;
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(c)$
- Space complexity: $O(c)$

> Where $c$ is the length of `coordinates`.

---

## 2. Hash Map (Count Per Block)

### Intuition

The first approach looks up four cells for every candidate block. We can flip the work around: a block's black count is simply the number of black cells that fall inside it. So instead of asking each block "which of your cells are black?", we let each black cell **tell** the blocks that contain it.

For every black cell `[x, y]`, we add `1` to the counter of each valid block with top-left corner in `{x-1, x} x {y-1, y}`. A block that is never touched stays at `0`. After processing all cells, each entry in the map is a block with at least one black cell, and its value is its exact black count. We tally those values into `res`, then fill `res[0]` with the leftover blocks.

For Example 1 (`m = 3`, `n = 3`, black cells `[0,0]` and `[1,1]`), block `[0,0]` receives a hit from both cells (count `2`), and blocks `[0,1]`, `[1,0]`, `[1,1]` each receive one hit from `[1,1]` (count `1`). That gives `res = [0,3,1,0,0]`.

### Algorithm

1. Create an empty hash map `blocks` from a block's top-left corner to its black count.
2. For each black cell `[x, y]` and each `a` in `{x-1, x}`, `b` in `{y-1, y}`:
    - If `0 <= a < m - 1` and `0 <= b < n - 1`, increment `blocks[(a, b)]`.
3. Create `res = [0, 0, 0, 0, 0]` and, for each value `cnt` in `blocks`, increment `res[cnt]`.
4. Set `res[0] = (m - 1) * (n - 1) - len(blocks)`.
5. Return `res`.

::tabs-start

```python
class Solution:
    def countBlackBlocks(self, m: int, n: int, coordinates: List[List[int]]) -> List[int]:
        blocks = Counter()
        for x, y in coordinates:
            for a in (x - 1, x):
                for b in (y - 1, y):
                    if 0 <= a < m - 1 and 0 <= b < n - 1:
                        blocks[(a, b)] += 1

        res = [0] * 5
        for cnt in blocks.values():
            res[cnt] += 1
        res[0] = (m - 1) * (n - 1) - len(blocks)
        return res
```

```java
public class Solution {
    public long[] countBlackBlocks(int m, int n, int[][] coordinates) {
        Map<Long, Integer> blocks = new HashMap<>();
        for (int[] c : coordinates) {
            for (int a = c[0] - 1; a <= c[0]; a++) {
                for (int b = c[1] - 1; b <= c[1]; b++) {
                    if (a >= 0 && b >= 0 && a < m - 1 && b < n - 1) {
                        blocks.merge((long) a * n + b, 1, Integer::sum);
                    }
                }
            }
        }

        long[] res = new long[5];
        for (int cnt : blocks.values()) {
            res[cnt]++;
        }
        res[0] = (long) (m - 1) * (n - 1) - blocks.size();
        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<long long> countBlackBlocks(int m, int n, vector<vector<int>>& coordinates) {
        unordered_map<long long, int> blocks;
        for (auto& c : coordinates) {
            for (int a = c[0] - 1; a <= c[0]; a++) {
                for (int b = c[1] - 1; b <= c[1]; b++) {
                    if (a >= 0 && b >= 0 && a < m - 1 && b < n - 1) {
                        blocks[(long long)a * n + b]++;
                    }
                }
            }
        }

        vector<long long> res(5, 0);
        for (auto& [key, cnt] : blocks) {
            res[cnt]++;
        }
        res[0] = (long long)(m - 1) * (n - 1) - (long long)blocks.size();
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} m
     * @param {number} n
     * @param {number[][]} coordinates
     * @return {number[]}
     */
    countBlackBlocks(m, n, coordinates) {
        const blocks = new Map();
        for (const [x, y] of coordinates) {
            for (let a = x - 1; a <= x; a++) {
                for (let b = y - 1; b <= y; b++) {
                    if (a >= 0 && b >= 0 && a < m - 1 && b < n - 1) {
                        const key = a * n + b;
                        blocks.set(key, (blocks.get(key) || 0) + 1);
                    }
                }
            }
        }

        const res = [0, 0, 0, 0, 0];
        for (const cnt of blocks.values()) {
            res[cnt]++;
        }
        res[0] = (m - 1) * (n - 1) - blocks.size;
        return res;
    }
}
```

```csharp
public class Solution {
    public long[] CountBlackBlocks(int m, int n, int[][] coordinates) {
        Dictionary<long, int> blocks = new Dictionary<long, int>();
        foreach (int[] c in coordinates) {
            for (int a = c[0] - 1; a <= c[0]; a++) {
                for (int b = c[1] - 1; b <= c[1]; b++) {
                    if (a >= 0 && b >= 0 && a < m - 1 && b < n - 1) {
                        long key = (long)a * n + b;
                        blocks[key] = blocks.GetValueOrDefault(key, 0) + 1;
                    }
                }
            }
        }

        long[] res = new long[5];
        foreach (int cnt in blocks.Values) {
            res[cnt]++;
        }
        res[0] = (long)(m - 1) * (n - 1) - blocks.Count;
        return res;
    }
}
```

```go
func countBlackBlocks(m int, n int, coordinates [][]int) []int64 {
    blocks := make(map[int64]int)
    for _, c := range coordinates {
        for a := c[0] - 1; a <= c[0]; a++ {
            for b := c[1] - 1; b <= c[1]; b++ {
                if a >= 0 && b >= 0 && a < m-1 && b < n-1 {
                    blocks[int64(a)*int64(n)+int64(b)]++
                }
            }
        }
    }

    res := make([]int64, 5)
    for _, cnt := range blocks {
        res[cnt]++
    }
    res[0] = int64(m-1)*int64(n-1) - int64(len(blocks))
    return res
}
```

```kotlin
class Solution {
    fun countBlackBlocks(m: Int, n: Int, coordinates: Array<IntArray>): LongArray {
        val blocks = HashMap<Long, Int>()
        for (c in coordinates) {
            for (a in c[0] - 1..c[0]) {
                for (b in c[1] - 1..c[1]) {
                    if (a >= 0 && b >= 0 && a < m - 1 && b < n - 1) {
                        val key = a.toLong() * n + b
                        blocks[key] = (blocks[key] ?: 0) + 1
                    }
                }
            }
        }

        val res = LongArray(5)
        for (cnt in blocks.values) {
            res[cnt]++
        }
        res[0] = (m - 1).toLong() * (n - 1) - blocks.size
        return res
    }
}
```

```swift
class Solution {
    func countBlackBlocks(_ m: Int, _ n: Int, _ coordinates: [[Int]]) -> [Int] {
        var blocks = [Int: Int]()
        for c in coordinates {
            for a in (c[0] - 1)...c[0] {
                for b in (c[1] - 1)...c[1] {
                    if a >= 0 && b >= 0 && a < m - 1 && b < n - 1 {
                        blocks[a * n + b, default: 0] += 1
                    }
                }
            }
        }

        var res = [Int](repeating: 0, count: 5)
        for cnt in blocks.values {
            res[cnt] += 1
        }
        res[0] = (m - 1) * (n - 1) - blocks.count
        return res
    }
}
```

```rust
use std::collections::HashMap;

impl Solution {
    pub fn count_black_blocks(m: i32, n: i32, coordinates: Vec<Vec<i32>>) -> Vec<i64> {
        let (m, n) = (m as i64, n as i64);
        let mut blocks: HashMap<i64, usize> = HashMap::new();
        for c in &coordinates {
            let (x, y) = (c[0] as i64, c[1] as i64);
            for a in (x - 1)..=x {
                for b in (y - 1)..=y {
                    if a >= 0 && b >= 0 && a < m - 1 && b < n - 1 {
                        *blocks.entry(a * n + b).or_insert(0) += 1;
                    }
                }
            }
        }

        let mut res = vec![0i64; 5];
        for &cnt in blocks.values() {
            res[cnt] += 1;
        }
        res[0] = (m - 1) * (n - 1) - blocks.len() as i64;
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} m
     * @param {number} n
     * @param {number[][]} coordinates
     * @return {number[]}
     */
    countBlackBlocks(m: number, n: number, coordinates: number[][]): number[] {
        const blocks = new Map<number, number>();
        for (const [x, y] of coordinates) {
            for (let a = x - 1; a <= x; a++) {
                for (let b = y - 1; b <= y; b++) {
                    if (a >= 0 && b >= 0 && a < m - 1 && b < n - 1) {
                        const key = a * n + b;
                        blocks.set(key, (blocks.get(key) || 0) + 1);
                    }
                }
            }
        }

        const res: number[] = [0, 0, 0, 0, 0];
        for (const cnt of blocks.values()) {
            res[cnt]++;
        }
        res[0] = (m - 1) * (n - 1) - blocks.size;
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(c)$
- Space complexity: $O(c)$

> Where $c$ is the length of `coordinates`.

---

## Common Pitfalls

### Iterating Over the Whole Grid

With `m` and `n` up to `10^5`, the grid has up to `10^10` blocks, far too many to visit. Only blocks touching a black cell need individual attention, and the count of empty blocks comes from subtracting: `(m - 1) * (n - 1)` minus the number of blocks that have at least one black cell.

### Integer Overflow in Counts and Keys

`(m - 1) * (n - 1)` can reach about `10^10`, which overflows a 32-bit `int`, and so can a key like `row * n + col`. Use 64-bit integers for both, which is also why the return type is `long` (or `int64`, `i64`) in several languages. Compute the product after widening one operand, not before.

### Counting Out-of-Range Blocks

A black cell on the border belongs to fewer than four blocks. A top-left corner needs `0 <= a <= m - 2` and `0 <= b <= n - 2`; accepting `a = -1` or `a = m - 1` records blocks that do not exist, which inflates the map size and throws off `res[0]`.
