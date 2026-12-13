## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Binary Search** - Finding the insertion point of a target value in a sorted list in $O(\log n)$ time
- **Hash Maps / Bucket Grouping** - Grouping indices by value into separate sorted lists
- **Prefix and Suffix Sweeps** - Making forward and backward linear passes to precompute nearest occurrences on both sides

---

## 1. Binary Search

### Intuition

There are only three possible colors (`1`, `2`, and `3`). If we scan `colors` from left to right and collect the indices of each color into its own list, each list is automatically sorted in increasing order.

For a query `[idx, c]`, the nearest occurrence of color `c` must be either the first index $\ge \text{idx}$ or the last index $< \text{idx}$ in `positions[c]`. Using binary search (lower bound) to locate the insertion point `pos` of `idx` lets us check at most two neighboring entries—`positions[c][pos]` and `positions[c][pos - 1]`—to find the minimum distance in $O(\log n)$ time.

### Algorithm

1. Create three lists (indexed `1..3`) in `positions`, and append each index `i` to `positions[colors[i]]`.
2. For each query `[idx, c]`:
    - Let `list = positions[c]`. If `list` is empty, append `-1`.
    - Otherwise, binary search `list` for the smallest index `pos` with `list[pos] >= idx`.
    - Compute the minimum of `list[pos] - idx` (if `pos < len(list)`) and `idx - list[pos - 1]` (if `pos > 0`), and store it in the result.
3. Return the result array.

::tabs-start

```python
from bisect import bisect_left

class Solution:
    def shortestDistanceColor(self, colors: List[int], queries: List[List[int]]) -> List[int]:
        positions = [[] for _ in range(4)]
        for i, c in enumerate(colors):
            positions[c].append(i)

        res = []
        for idx, c in queries:
            arr = positions[c]
            if not arr:
                res.append(-1)
                continue
            pos = bisect_left(arr, idx)
            best = float("inf")
            if pos < len(arr):
                best = min(best, arr[pos] - idx)
            if pos > 0:
                best = min(best, idx - arr[pos - 1])
            res.append(best)

        return res
```

```java
public class Solution {
    public int[] shortestDistanceColor(int[] colors, int[][] queries) {
        List<Integer>[] positions = new ArrayList[4];
        for (int c = 1; c <= 3; c++) {
            positions[c] = new ArrayList<>();
        }
        for (int i = 0; i < colors.length; i++) {
            positions[colors[i]].add(i);
        }

        int[] res = new int[queries.length];
        for (int j = 0; j < queries.length; j++) {
            int idx = queries[j][0];
            int c = queries[j][1];
            List<Integer> arr = positions[c];
            if (arr.isEmpty()) {
                res[j] = -1;
                continue;
            }
            int l = 0, r = arr.size();
            while (l < r) {
                int m = l + (r - l) / 2;
                if (arr.get(m) < idx) {
                    l = m + 1;
                } else {
                    r = m;
                }
            }
            int best = Integer.MAX_VALUE;
            if (l < arr.size()) {
                best = Math.min(best, arr.get(l) - idx);
            }
            if (l > 0) {
                best = Math.min(best, idx - arr.get(l - 1));
            }
            res[j] = best;
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<int> shortestDistanceColor(vector<int>& colors, vector<vector<int>>& queries) {
        vector<vector<int>> positions(4);
        for (int i = 0; i < (int)colors.size(); i++) {
            positions[colors[i]].push_back(i);
        }

        vector<int> res;
        res.reserve(queries.size());
        for (const auto& q : queries) {
            int idx = q[0], c = q[1];
            const auto& arr = positions[c];
            if (arr.empty()) {
                res.push_back(-1);
                continue;
            }
            int pos = lower_bound(arr.begin(), arr.end(), idx) - arr.begin();
            int best = INT_MAX;
            if (pos < (int)arr.size()) {
                best = min(best, arr[pos] - idx);
            }
            if (pos > 0) {
                best = min(best, idx - arr[pos - 1]);
            }
            res.push_back(best);
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} colors
     * @param {number[][]} queries
     * @return {number[]}
     */
    shortestDistanceColor(colors, queries) {
        const positions = [[], [], [], []];
        for (let i = 0; i < colors.length; i++) {
            positions[colors[i]].push(i);
        }

        const res = new Array(queries.length);
        for (let j = 0; j < queries.length; j++) {
            const [idx, c] = queries[j];
            const arr = positions[c];
            if (arr.length === 0) {
                res[j] = -1;
                continue;
            }
            let l = 0;
            let r = arr.length;
            while (l < r) {
                const m = l + Math.floor((r - l) / 2);
                if (arr[m] < idx) {
                    l = m + 1;
                } else {
                    r = m;
                }
            }
            let best = Infinity;
            if (l < arr.length) {
                best = Math.min(best, arr[l] - idx);
            }
            if (l > 0) {
                best = Math.min(best, idx - arr[l - 1]);
            }
            res[j] = best;
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int[] ShortestDistanceColor(int[] colors, int[][] queries) {
        List<int>[] positions = new List<int>[4];
        for (int c = 1; c <= 3; c++) {
            positions[c] = new List<int>();
        }
        for (int i = 0; i < colors.Length; i++) {
            positions[colors[i]].Add(i);
        }

        int[] res = new int[queries.Length];
        for (int j = 0; j < queries.Length; j++) {
            int idx = queries[j][0];
            int c = queries[j][1];
            List<int> arr = positions[c];
            if (arr.Count == 0) {
                res[j] = -1;
                continue;
            }
            int l = 0, r = arr.Count;
            while (l < r) {
                int m = l + (r - l) / 2;
                if (arr[m] < idx) {
                    l = m + 1;
                } else {
                    r = m;
                }
            }
            int best = int.MaxValue;
            if (l < arr.Count) {
                best = Math.Min(best, arr[l] - idx);
            }
            if (l > 0) {
                best = Math.Min(best, idx - arr[l - 1]);
            }
            res[j] = best;
        }

        return res;
    }
}
```

```go
func shortestDistanceColor(colors []int, queries [][]int) []int {
    var positions [4][]int
    for i, c := range colors {
        positions[c] = append(positions[c], i)
    }

    res := make([]int, len(queries))
    for j, q := range queries {
        idx, c := q[0], q[1]
        arr := positions[c]
        if len(arr) == 0 {
            res[j] = -1
            continue
        }
        pos := sort.SearchInts(arr, idx)
        best := len(colors)
        if pos < len(arr) && arr[pos]-idx < best {
            best = arr[pos] - idx
        }
        if pos > 0 && idx-arr[pos-1] < best {
            best = idx - arr[pos-1]
        }
        res[j] = best
    }

    return res
}
```

```kotlin
class Solution {
    fun shortestDistanceColor(colors: IntArray, queries: Array<IntArray>): IntArray {
        val positions = Array(4) { ArrayList<Int>() }
        for (i in colors.indices) {
            positions[colors[i]].add(i)
        }

        val res = IntArray(queries.size)
        for (j in queries.indices) {
            val idx = queries[j][0]
            val c = queries[j][1]
            val arr = positions[c]
            if (arr.isEmpty()) {
                res[j] = -1
                continue
            }
            var l = 0
            var r = arr.size
            while (l < r) {
                val m = l + (r - l) / 2
                if (arr[m] < idx) {
                    l = m + 1
                } else {
                    r = m
                }
            }
            var best = Int.MAX_VALUE
            if (l < arr.size) {
                best = minOf(best, arr[l] - idx)
            }
            if (l > 0) {
                best = minOf(best, idx - arr[l - 1])
            }
            res[j] = best
        }

        return res
    }
}
```

```swift
class Solution {
    func shortestDistanceColor(_ colors: [Int], _ queries: [[Int]]) -> [Int] {
        var positions = Array(repeating: [Int](), count: 4)
        for i in colors.indices {
            positions[colors[i]].append(i)
        }

        var res = Array(repeating: -1, count: queries.count)
        for j in queries.indices {
            let idx = queries[j][0]
            let c = queries[j][1]
            let arr = positions[c]
            if arr.isEmpty {
                continue
            }
            var l = 0
            var r = arr.count
            while l < r {
                let m = l + (r - l) / 2
                if arr[m] < idx {
                    l = m + 1
                } else {
                    r = m
                }
            }
            var best = Int.max
            if l < arr.count {
                best = min(best, arr[l] - idx)
            }
            if l > 0 {
                best = min(best, idx - arr[l - 1])
            }
            res[j] = best
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn shortest_distance_color(colors: Vec<i32>, queries: Vec<Vec<i32>>) -> Vec<i32> {
        let mut positions: [Vec<usize>; 4] = [Vec::new(), Vec::new(), Vec::new(), Vec::new()];
        for (i, &c) in colors.iter().enumerate() {
            positions[c as usize].push(i);
        }

        let mut res = Vec::with_capacity(queries.len());
        for q in queries {
            let idx = q[0] as usize;
            let arr = &positions[q[1] as usize];
            if arr.is_empty() {
                res.push(-1);
                continue;
            }
            let pos = arr.partition_point(|&x| x < idx);
            let mut best = usize::MAX;
            if pos < arr.len() {
                best = best.min(arr[pos] - idx);
            }
            if pos > 0 {
                best = best.min(idx - arr[pos - 1]);
            }
            res.push(best as i32);
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} colors
     * @param {number[][]} queries
     * @return {number[]}
     */
    shortestDistanceColor(colors: number[], queries: number[][]): number[] {
        const positions: number[][] = [[], [], [], []];
        for (let i = 0; i < colors.length; i++) {
            positions[colors[i]].push(i);
        }

        const res: number[] = new Array(queries.length);
        for (let j = 0; j < queries.length; j++) {
            const [idx, c] = queries[j];
            const arr = positions[c];
            if (arr.length === 0) {
                res[j] = -1;
                continue;
            }
            let l = 0;
            let r = arr.length;
            while (l < r) {
                const m = l + Math.floor((r - l) / 2);
                if (arr[m] < idx) {
                    l = m + 1;
                } else {
                    r = m;
                }
            }
            let best = Infinity;
            if (l < arr.length) {
                best = Math.min(best, arr[l] - idx);
            }
            if (l > 0) {
                best = Math.min(best, idx - arr[l - 1]);
            }
            res[j] = best;
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n + q \log n)$
- Space complexity:
    - $O(n)$ auxiliary space, excluding the returned output.
    - $O(n + q)$ total space if the output array is counted.

> Where $n$ is the length of `colors` and $q$ is the number of queries.

---

## 2. Precomputation (Two-Pass Sweep)

### Intuition

Because there are only 3 distinct colors, we can precompute the exact shortest distance from every index `i` to each color `c` in linear time. The nearest occurrence of color `c` to index `i` is either on the left (including `i`) or on the right (including `i`).

A left-to-right pass tracks the most recently seen index of color `c` to compute the distance to the left, and a right-to-left pass tracks the closest seen index to the right and keeps the smaller of the two distances. Using sentinel positions `-n` (on the left) and `2 * n` (on the right) ensures any absent color ends up with a distance $\ge n$, which we map to `-1` when answering each query in $O(1)$ time.

### Algorithm

1. Allocate a table `dist` of size `n x 4` to store the shortest distance from each index `i` to colors `1`, `2`, and `3`.
2. For each color `c` in `1..3`:
    - Set `last = -n` and scan `i` from `0` to `n - 1`: if `colors[i] == c`, update `last = i`; set `dist[i][c] = i - last`.
    - Set `last = 2 * n` and scan `i` from `n - 1` down to `0`: if `colors[i] == c`, update `last = i`; set `dist[i][c] = min(dist[i][c], last - i)`.
3. For each query `[idx, c]`, output `dist[idx][c]` if it is `< n`, otherwise `-1`.

::tabs-start

```python
class Solution:
    def shortestDistanceColor(self, colors: List[int], queries: List[List[int]]) -> List[int]:
        n = len(colors)
        dist = [[n] * 4 for _ in range(n)]

        for c in range(1, 4):
            last = -n
            for i in range(n):
                if colors[i] == c:
                    last = i
                dist[i][c] = i - last

            last = 2 * n
            for i in range(n - 1, -1, -1):
                if colors[i] == c:
                    last = i
                dist[i][c] = min(dist[i][c], last - i)

        return [dist[i][c] if dist[i][c] < n else -1 for i, c in queries]
```

```java
public class Solution {
    public int[] shortestDistanceColor(int[] colors, int[][] queries) {
        int n = colors.length;
        int[][] dist = new int[n][4];

        for (int c = 1; c <= 3; c++) {
            int last = -n;
            for (int i = 0; i < n; i++) {
                if (colors[i] == c) {
                    last = i;
                }
                dist[i][c] = i - last;
            }
            last = 2 * n;
            for (int i = n - 1; i >= 0; i--) {
                if (colors[i] == c) {
                    last = i;
                }
                dist[i][c] = Math.min(dist[i][c], last - i);
            }
        }

        int[] res = new int[queries.length];
        for (int j = 0; j < queries.length; j++) {
            int d = dist[queries[j][0]][queries[j][1]];
            res[j] = d < n ? d : -1;
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<int> shortestDistanceColor(vector<int>& colors, vector<vector<int>>& queries) {
        int n = colors.size();
        vector<array<int, 4>> dist(n);

        for (int c = 1; c <= 3; c++) {
            int last = -n;
            for (int i = 0; i < n; i++) {
                if (colors[i] == c) {
                    last = i;
                }
                dist[i][c] = i - last;
            }
            last = 2 * n;
            for (int i = n - 1; i >= 0; i--) {
                if (colors[i] == c) {
                    last = i;
                }
                dist[i][c] = min(dist[i][c], last - i);
            }
        }

        vector<int> res;
        res.reserve(queries.size());
        for (const auto& q : queries) {
            int d = dist[q[0]][q[1]];
            res.push_back(d < n ? d : -1);
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} colors
     * @param {number[][]} queries
     * @return {number[]}
     */
    shortestDistanceColor(colors, queries) {
        const n = colors.length;
        const dist = Array.from({ length: n }, () => new Array(4).fill(n));

        for (let c = 1; c <= 3; c++) {
            let last = -n;
            for (let i = 0; i < n; i++) {
                if (colors[i] === c) {
                    last = i;
                }
                dist[i][c] = i - last;
            }
            last = 2 * n;
            for (let i = n - 1; i >= 0; i--) {
                if (colors[i] === c) {
                    last = i;
                }
                dist[i][c] = Math.min(dist[i][c], last - i);
            }
        }

        const res = new Array(queries.length);
        for (let j = 0; j < queries.length; j++) {
            const d = dist[queries[j][0]][queries[j][1]];
            res[j] = d < n ? d : -1;
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int[] ShortestDistanceColor(int[] colors, int[][] queries) {
        int n = colors.Length;
        int[,] dist = new int[n, 4];

        for (int c = 1; c <= 3; c++) {
            int last = -n;
            for (int i = 0; i < n; i++) {
                if (colors[i] == c) {
                    last = i;
                }
                dist[i, c] = i - last;
            }
            last = 2 * n;
            for (int i = n - 1; i >= 0; i--) {
                if (colors[i] == c) {
                    last = i;
                }
                dist[i, c] = Math.Min(dist[i, c], last - i);
            }
        }

        int[] res = new int[queries.Length];
        for (int j = 0; j < queries.Length; j++) {
            int d = dist[queries[j][0], queries[j][1]];
            res[j] = d < n ? d : -1;
        }

        return res;
    }
}
```

```go
func shortestDistanceColor(colors []int, queries [][]int) []int {
    n := len(colors)
    dist := make([][4]int, n)

    for c := 1; c <= 3; c++ {
        last := -n
        for i := 0; i < n; i++ {
            if colors[i] == c {
                last = i
            }
            dist[i][c] = i - last
        }
        last = 2 * n
        for i := n - 1; i >= 0; i-- {
            if colors[i] == c {
                last = i
            }
            if last-i < dist[i][c] {
                dist[i][c] = last - i
            }
        }
    }

    res := make([]int, len(queries))
    for j, q := range queries {
        d := dist[q[0]][q[1]]
        if d < n {
            res[j] = d
        } else {
            res[j] = -1
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun shortestDistanceColor(colors: IntArray, queries: Array<IntArray>): IntArray {
        val n = colors.size
        val dist = Array(n) { IntArray(4) }

        for (c in 1..3) {
            var last = -n
            for (i in 0 until n) {
                if (colors[i] == c) {
                    last = i
                }
                dist[i][c] = i - last
            }
            last = 2 * n
            for (i in n - 1 downTo 0) {
                if (colors[i] == c) {
                    last = i
                }
                dist[i][c] = minOf(dist[i][c], last - i)
            }
        }

        val res = IntArray(queries.size)
        for (j in queries.indices) {
            val d = dist[queries[j][0]][queries[j][1]]
            res[j] = if (d < n) d else -1
        }

        return res
    }
}
```

```swift
class Solution {
    func shortestDistanceColor(_ colors: [Int], _ queries: [[Int]]) -> [Int] {
        let n = colors.count
        var dist = Array(repeating: Array(repeating: 0, count: 4), count: n)

        for c in 1...3 {
            var last = -n
            for i in 0..<n {
                if colors[i] == c {
                    last = i
                }
                dist[i][c] = i - last
            }
            last = 2 * n
            for i in stride(from: n - 1, through: 0, by: -1) {
                if colors[i] == c {
                    last = i
                }
                dist[i][c] = min(dist[i][c], last - i)
            }
        }

        var res = Array(repeating: -1, count: queries.count)
        for j in queries.indices {
            let d = dist[queries[j][0]][queries[j][1]]
            res[j] = d < n ? d : -1
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn shortest_distance_color(colors: Vec<i32>, queries: Vec<Vec<i32>>) -> Vec<i32> {
        let n = colors.len();
        let mut dist = vec![[0i32; 4]; n];

        for c in 1..=3 {
            let mut last = -(n as i32);
            for i in 0..n {
                if colors[i] == c as i32 {
                    last = i as i32;
                }
                dist[i][c] = i as i32 - last;
            }
            last = 2 * n as i32;
            for i in (0..n).rev() {
                if colors[i] == c as i32 {
                    last = i as i32;
                }
                dist[i][c] = dist[i][c].min(last - i as i32);
            }
        }

        queries
            .iter()
            .map(|q| {
                let d = dist[q[0] as usize][q[1] as usize];
                if d < n as i32 {
                    d
                } else {
                    -1
                }
            })
            .collect()
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} colors
     * @param {number[][]} queries
     * @return {number[]}
     */
    shortestDistanceColor(colors: number[], queries: number[][]): number[] {
        const n = colors.length;
        const dist: number[][] = Array.from({ length: n }, () => new Array(4).fill(n));

        for (let c = 1; c <= 3; c++) {
            let last = -n;
            for (let i = 0; i < n; i++) {
                if (colors[i] === c) {
                    last = i;
                }
                dist[i][c] = i - last;
            }
            last = 2 * n;
            for (let i = n - 1; i >= 0; i--) {
                if (colors[i] === c) {
                    last = i;
                }
                dist[i][c] = Math.min(dist[i][c], last - i);
            }
        }

        const res: number[] = new Array(queries.length);
        for (let j = 0; j < queries.length; j++) {
            const d = dist[queries[j][0]][queries[j][1]];
            res[j] = d < n ? d : -1;
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n + q)$
- Space complexity:
    - $O(n)$ auxiliary space, excluding the returned output.
    - $O(n + q)$ total space if the output array is counted.

> Where $n$ is the length of `colors` and $q$ is the number of queries.

---

## Common Pitfalls

### Checking Only One Neighbor After Binary Search

In the binary search approach, `lower_bound` / `bisect_left` returns the first occurrence at or to the right of `idx`, which can equal the list length when all occurrences are to the left of `idx`. Always check both `pos` (when `pos < len`) and `pos - 1` (when `pos > 0`) before taking the minimum distance.

### Using Too Small a Sentinel Value in the Two-Pass Sweep

If you initialize `last` to `-1` in the left-to-right pass, an absent color at index `0` gets distance `0 - (-1) = 1`, which looks like a valid distance. Use sentinel values outside `[0, n - 1]` that guarantee distance at least `n`—such as `-n` for the left sweep and `2 * n` for the right sweep—so absent colors are cleanly detected via `dist[i][c] >= n`.

### Scanning `colors` Directly Per Query

Expanding outward from `idx` for each query takes $O(n)$ time in the worst case (for example, when the target color is absent or at the opposite end of the array), leading to $O(q \cdot n)$ total time and Time Limit Exceeded when $n = q = 5 \cdot 10^4$. Always preprocess the array using either sorted color index lists or a two-pass distance table.
