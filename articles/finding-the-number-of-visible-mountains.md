## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Interval Geometry** - Transforming 2D triangles with fixed slopes into 1D base intervals
- **Sorting with Custom Comparators** - Breaking ties strategically to detect interval containment in one pass
- **Monotonic Stacks** - Maintaining candidate elements in strictly increasing order while discarding dominated entries

---

## 1. Sorting + Monotonic Stack

### Intuition

A triangular mountain with peak $(x, y)$ and side slopes $1$ and $-1$ intersects the $x$-axis at $l = x - y$ and $r = x + y$. Mountain $A$ with peak $(x_1, y_1)$ is hidden by (inside or on the boundary of) mountain $B$ with peak $(x_2, y_2)$ if and only if $y_1 \le y_2 - |x_1 - x_2|$, which simplifies to $x_2 - y_2 \le x_1 - y_1$ and $x_1 + y_1 \le x_2 + y_2$—in other words, base interval $[l_1, r_1]$ is completely contained inside $[l_2, r_2]$.

If we sort the peaks in ascending order of $(x, y)$, duplicate peaks are placed next to each other, and we can maintain a monotonic stack of surviving intervals `[l, r, isDup]` where both $l$ and $r$ are strictly increasing. When a new mountain $(l, r)$ arrives:
- If it exactly equals the top of the stack, both mountains hide each other, so we mark the top as a duplicate (`isDup = true`) and keep it on the stack so it can still hide smaller mountains to its right.
- Otherwise, any mountain on the stack with `top.l >= l` is strictly covered by the new mountain (since $x \ge x_{\text{top}}$ and $x - y \le x_{\text{top}} - y_{\text{top}}$ automatically implies $x + y > x_{\text{top}} + y_{\text{top}}$), so we pop it.
- Finally, if the stack is empty or `r > stack.top().r`, the new mountain is not covered by the previous survivor and is pushed onto the stack.

### Algorithm

1. Copy and sort `peaks` in ascending order of `x`, breaking ties by `y` ascending.
2. Initialize an empty stack storing `(left, right, isDup)` entries.
3. For each `[x, y]` in the sorted peaks:
    - Compute `l = x - y` and `r = x + y`.
    - If the stack is non-empty and the top has `top.l == l` and `top.r == r`, mark `top.isDup = true` and continue.
    - While the stack is non-empty and `l <= stack.top().l`, pop the stack.
    - If the stack is empty or `r > stack.top().r`, push `(l, r, false)` onto the stack.
4. Count and return the number of entries remaining on the stack with `isDup == false`.

::tabs-start

```python
class Solution:
    def visibleMountains(self, peaks: List[List[int]]) -> int:
        sorted_peaks = sorted(peaks)
        stack = []  # [left, right, is_dup]

        for x, y in sorted_peaks:
            l, r = x - y, x + y
            if stack and stack[-1][0] == l and stack[-1][1] == r:
                stack[-1][2] = True
                continue
            while stack and l <= stack[-1][0]:
                stack.pop()
            if not stack or r > stack[-1][1]:
                stack.append([l, r, False])

        return sum(1 for _, _, is_dup in stack if not is_dup)
```

```java
public class Solution {
    public int visibleMountains(int[][] peaks) {
        int[][] sorted = peaks.clone();
        Arrays.sort(sorted, (a, b) -> a[0] != b[0]
            ? Integer.compare(a[0], b[0])
            : Integer.compare(a[1], b[1]));

        Deque<int[]> stack = new ArrayDeque<>();
        for (int[] p : sorted) {
            int l = p[0] - p[1];
            int r = p[0] + p[1];
            if (!stack.isEmpty() && stack.peek()[0] == l && stack.peek()[1] == r) {
                stack.peek()[2] = 1;
                continue;
            }
            while (!stack.isEmpty() && l <= stack.peek()[0]) {
                stack.pop();
            }
            if (stack.isEmpty() || r > stack.peek()[1]) {
                stack.push(new int[] {l, r, 0});
            }
        }

        int ans = 0;
        for (int[] entry : stack) {
            if (entry[2] == 0) {
                ans++;
            }
        }
        return ans;
    }
}
```

```cpp
class Solution {
public:
    int visibleMountains(vector<vector<int>>& peaks) {
        vector<pair<int, int>> sortedPeaks;
        sortedPeaks.reserve(peaks.size());
        for (const auto& p : peaks) {
            sortedPeaks.push_back({p[0], p[1]});
        }
        sort(sortedPeaks.begin(), sortedPeaks.end());

        vector<array<int, 3>> stack; // {left, right, isDup}
        for (const auto& [x, y] : sortedPeaks) {
            int l = x - y;
            int r = x + y;
            if (!stack.empty() && stack.back()[0] == l && stack.back()[1] == r) {
                stack.back()[2] = 1;
                continue;
            }
            while (!stack.empty() && l <= stack.back()[0]) {
                stack.pop_back();
            }
            if (stack.empty() || r > stack.back()[1]) {
                stack.push_back({l, r, 0});
            }
        }

        int ans = 0;
        for (const auto& entry : stack) {
            if (entry[2] == 0) {
                ans++;
            }
        }
        return ans;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} peaks
     * @return {number}
     */
    visibleMountains(peaks) {
        const sorted = [...peaks].sort((a, b) => a[0] - b[0] || a[1] - b[1]);
        const stack = []; // [left, right, isDup]

        for (const [x, y] of sorted) {
            const l = x - y;
            const r = x + y;
            if (
                stack.length > 0 &&
                stack[stack.length - 1][0] === l &&
                stack[stack.length - 1][1] === r
            ) {
                stack[stack.length - 1][2] = true;
                continue;
            }
            while (stack.length > 0 && l <= stack[stack.length - 1][0]) {
                stack.pop();
            }
            if (stack.length === 0 || r > stack[stack.length - 1][1]) {
                stack.push([l, r, false]);
            }
        }

        let ans = 0;
        for (const entry of stack) {
            if (!entry[2]) {
                ans++;
            }
        }
        return ans;
    }
}
```

```csharp
public class Solution {
    public int VisibleMountains(int[][] peaks) {
        int[][] sorted = (int[][])peaks.Clone();
        Array.Sort(sorted, (a, b) => a[0] != b[0] ? a[0].CompareTo(b[0]) : a[1].CompareTo(b[1]));

        var stack = new List<int[]>(); // [left, right, isDup]
        foreach (var p in sorted) {
            int l = p[0] - p[1];
            int r = p[0] + p[1];
            if (stack.Count > 0 && stack[stack.Count - 1][0] == l && stack[stack.Count - 1][1] == r) {
                stack[stack.Count - 1][2] = 1;
                continue;
            }
            while (stack.Count > 0 && l <= stack[stack.Count - 1][0]) {
                stack.RemoveAt(stack.Count - 1);
            }
            if (stack.Count == 0 || r > stack[stack.Count - 1][1]) {
                stack.Add(new int[] { l, r, 0 });
            }
        }

        int ans = 0;
        foreach (var entry in stack) {
            if (entry[2] == 0) {
                ans++;
            }
        }
        return ans;
    }
}
```

```go
func visibleMountains(peaks [][]int) int {
    sorted := make([][2]int, len(peaks))
    for i, p := range peaks {
        sorted[i] = [2]int{p[0], p[1]}
    }
    sort.Slice(sorted, func(i, j int) bool {
        if sorted[i][0] != sorted[j][0] {
            return sorted[i][0] < sorted[j][0]
        }
        return sorted[i][1] < sorted[j][1]
    })

    stack := make([][3]int, 0) // {left, right, isDup}
    for _, p := range sorted {
        l, r := p[0]-p[1], p[0]+p[1]
        if len(stack) > 0 && stack[len(stack)-1][0] == l && stack[len(stack)-1][1] == r {
            stack[len(stack)-1][2] = 1
            continue
        }
        for len(stack) > 0 && l <= stack[len(stack)-1][0] {
            stack = stack[:len(stack)-1]
        }
        if len(stack) == 0 || r > stack[len(stack)-1][1] {
            stack = append(stack, [3]int{l, r, 0})
        }
    }

    ans := 0
    for _, entry := range stack {
        if entry[2] == 0 {
            ans++
        }
    }
    return ans
}
```

```kotlin
class Solution {
    fun visibleMountains(peaks: Array<IntArray>): Int {
        val sorted = peaks.sortedWith(compareBy<IntArray> { it[0] }.thenBy { it[1] })
        val stack = mutableListOf<IntArray>() // [left, right, isDup]

        for (p in sorted) {
            val l = p[0] - p[1]
            val r = p[0] + p[1]
            if (stack.isNotEmpty() && stack.last()[0] == l && stack.last()[1] == r) {
                stack.last()[2] = 1
                continue
            }
            while (stack.isNotEmpty() && l <= stack.last()[0]) {
                stack.removeAt(stack.size - 1)
            }
            if (stack.isEmpty() || r > stack.last()[1]) {
                stack.add(intArrayOf(l, r, 0))
            }
        }

        var ans = 0
        for (entry in stack) {
            if (entry[2] == 0) {
                ans++
            }
        }
        return ans
    }
}
```

```swift
class Solution {
    func visibleMountains(_ peaks: [[Int]]) -> Int {
        let sorted = peaks.sorted { a, b in
            if a[0] != b[0] { return a[0] < b[0] }
            return a[1] < b[1]
        }

        var stack = [(Int, Int, Bool)]()
        for p in sorted {
            let l = p[0] - p[1]
            let r = p[0] + p[1]
            if let last = stack.last, last.0 == l && last.1 == r {
                stack[stack.count - 1].2 = true
                continue
            }
            while let last = stack.last, l <= last.0 {
                stack.removeLast()
            }
            if stack.isEmpty || r > stack.last!.1 {
                stack.append((l, r, false))
            }
        }

        var ans = 0
        for entry in stack {
            if !entry.2 {
                ans += 1
            }
        }
        return ans
    }
}
```

```rust
impl Solution {
    pub fn visible_mountains(peaks: Vec<Vec<i32>>) -> i32 {
        let mut sorted: Vec<(i32, i32)> = peaks.iter().map(|p| (p[0], p[1])).collect();
        sorted.sort_unstable();

        let mut stack: Vec<(i32, i32, bool)> = Vec::new();
        for (x, y) in sorted {
            let l = x - y;
            let r = x + y;
            if let Some(last) = stack.last_mut() {
                if last.0 == l && last.1 == r {
                    last.2 = true;
                    continue;
                }
            }
            while let Some(&last) = stack.last() {
                if l <= last.0 {
                    stack.pop();
                } else {
                    break;
                }
            }
            if stack.is_empty() || r > stack.last().unwrap().1 {
                stack.push((l, r, false));
            }
        }

        stack.iter().filter(|e| !e.2).count() as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} peaks
     * @return {number}
     */
    visibleMountains(peaks: number[][]): number {
        const sorted = [...peaks].sort((a, b) => a[0] - b[0] || a[1] - b[1]);
        const stack: [number, number, boolean][] = [];

        for (const [x, y] of sorted) {
            const l = x - y;
            const r = x + y;
            if (
                stack.length > 0 &&
                stack[stack.length - 1][0] === l &&
                stack[stack.length - 1][1] === r
            ) {
                stack[stack.length - 1][2] = true;
                continue;
            }
            while (stack.length > 0 && l <= stack[stack.length - 1][0]) {
                stack.pop();
            }
            if (stack.length === 0 || r > stack[stack.length - 1][1]) {
                stack.push([l, r, false]);
            }
        }

        let ans = 0;
        for (const entry of stack) {
            if (!entry[2]) {
                ans++;
            }
        }
        return ans;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n)$
- Space complexity: $O(n)$

> Where $n$ is the number of mountains in `peaks`.

---

## 2. Interval Conversion + Sorting (Greedy Sweep)

### Intuition

Instead of maintaining a stack, we can convert every peak `[x, y]` directly into its base interval `[x - y, x + y]` and sort all intervals by `left` **ascending**, breaking ties by `right` **descending**.

Because intervals with a smaller `left` (or the same `left` and a larger `right`) always appear first, an interval `[l, r]` can never be covered by any distinct interval appearing **after** it—it can only be covered by an earlier interval or by an identical duplicate. Sweeping left to right while tracking `maxRight` (the largest right endpoint seen so far), a group of identical intervals `[l, r]` is visible if and only if:
1. It extends strictly beyond all earlier intervals (`r > maxRight`), and
2. It has no duplicate (group size equals `1`).

### Algorithm

1. Map each peak `[x, y]` to its base interval `[x - y, x + y]`.
2. Sort the intervals by `left` ascending, and by `right` descending when `left` values are equal.
3. Initialize `ans = 0`, `maxRight = -1` (every valid `x + y >= 2`), and index `i = 0`.
4. While `i < n`:
    - Advance `j = i + 1` while `j < n` and `intervals[j]` equals `intervals[i]`.
    - Let `right = intervals[i][1]`.
    - If `right > maxRight` and `j == i + 1`, increment `ans`.
    - Update `maxRight = max(maxRight, right)` and set `i = j`.
5. Return `ans`.

::tabs-start

```python
class Solution:
    def visibleMountains(self, peaks: List[List[int]]) -> int:
        intervals = [(x - y, x + y) for x, y in peaks]
        intervals.sort(key=lambda p: (p[0], -p[1]))

        ans = 0
        max_right = -1
        i = 0
        n = len(intervals)

        while i < n:
            j = i + 1
            while j < n and intervals[j] == intervals[i]:
                j += 1
            right = intervals[i][1]
            if right > max_right and j == i + 1:
                ans += 1
            max_right = max(max_right, right)
            i = j

        return ans
```

```java
public class Solution {
    public int visibleMountains(int[][] peaks) {
        int n = peaks.length;
        int[][] intervals = new int[n][2];
        for (int i = 0; i < n; i++) {
            intervals[i][0] = peaks[i][0] - peaks[i][1];
            intervals[i][1] = peaks[i][0] + peaks[i][1];
        }
        Arrays.sort(intervals, (a, b) -> a[0] != b[0]
            ? Integer.compare(a[0], b[0])
            : Integer.compare(b[1], a[1]));

        int ans = 0;
        int maxRight = -1;
        int i = 0;

        while (i < n) {
            int j = i + 1;
            while (j < n && intervals[j][0] == intervals[i][0] && intervals[j][1] == intervals[i][1]) {
                j++;
            }
            int right = intervals[i][1];
            if (right > maxRight && j == i + 1) {
                ans++;
            }
            maxRight = Math.max(maxRight, right);
            i = j;
        }

        return ans;
    }
}
```

```cpp
class Solution {
public:
    int visibleMountains(vector<vector<int>>& peaks) {
        vector<pair<int, int>> intervals;
        intervals.reserve(peaks.size());
        for (const auto& p : peaks) {
            intervals.push_back({p[0] - p[1], p[0] + p[1]});
        }
        sort(intervals.begin(), intervals.end(), [](const auto& a, const auto& b) {
            return a.first != b.first ? a.first < b.first : a.second > b.second;
        });

        int ans = 0;
        int maxRight = -1;
        int i = 0;
        int n = intervals.size();

        while (i < n) {
            int j = i + 1;
            while (j < n && intervals[j] == intervals[i]) {
                j++;
            }
            int right = intervals[i].second;
            if (right > maxRight && j == i + 1) {
                ans++;
            }
            maxRight = max(maxRight, right);
            i = j;
        }

        return ans;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} peaks
     * @return {number}
     */
    visibleMountains(peaks) {
        const intervals = peaks
            .map(([x, y]) => [x - y, x + y])
            .sort((a, b) => a[0] - b[0] || b[1] - a[1]);

        let ans = 0;
        let maxRight = -1;
        let i = 0;

        while (i < intervals.length) {
            let j = i + 1;
            while (
                j < intervals.length &&
                intervals[j][0] === intervals[i][0] &&
                intervals[j][1] === intervals[i][1]
            ) {
                j++;
            }
            const right = intervals[i][1];
            if (right > maxRight && j === i + 1) {
                ans++;
            }
            maxRight = Math.max(maxRight, right);
            i = j;
        }

        return ans;
    }
}
```

```csharp
public class Solution {
    public int VisibleMountains(int[][] peaks) {
        int n = peaks.Length;
        int[][] intervals = new int[n][];
        for (int idx = 0; idx < n; idx++) {
            intervals[idx] = new int[] { peaks[idx][0] - peaks[idx][1], peaks[idx][0] + peaks[idx][1] };
        }
        Array.Sort(intervals, (a, b) => a[0] != b[0] ? a[0].CompareTo(b[0]) : b[1].CompareTo(a[1]));

        int ans = 0;
        int maxRight = -1;
        int i = 0;

        while (i < n) {
            int j = i + 1;
            while (j < n && intervals[j][0] == intervals[i][0] && intervals[j][1] == intervals[i][1]) {
                j++;
            }
            int right = intervals[i][1];
            if (right > maxRight && j == i + 1) {
                ans++;
            }
            maxRight = Math.Max(maxRight, right);
            i = j;
        }

        return ans;
    }
}
```

```go
func visibleMountains(peaks [][]int) int {
    intervals := make([][2]int, len(peaks))
    for i, p := range peaks {
        intervals[i] = [2]int{p[0] - p[1], p[0] + p[1]}
    }
    sort.Slice(intervals, func(i, j int) bool {
        if intervals[i][0] != intervals[j][0] {
            return intervals[i][0] < intervals[j][0]
        }
        return intervals[i][1] > intervals[j][1]
    })

    ans, maxRight, i := 0, -1, 0
    for i < len(intervals) {
        j := i + 1
        for j < len(intervals) && intervals[j] == intervals[i] {
            j++
        }
        right := intervals[i][1]
        if right > maxRight && j == i+1 {
            ans++
        }
        if right > maxRight {
            maxRight = right
        }
        i = j
    }

    return ans
}
```

```kotlin
class Solution {
    fun visibleMountains(peaks: Array<IntArray>): Int {
        val intervals = peaks
            .map { intArrayOf(it[0] - it[1], it[0] + it[1]) }
            .sortedWith(compareBy<IntArray> { it[0] }.thenByDescending { it[1] })

        var ans = 0
        var maxRight = -1
        var i = 0

        while (i < intervals.size) {
            var j = i + 1
            while (j < intervals.size && intervals[j][0] == intervals[i][0] && intervals[j][1] == intervals[i][1]) {
                j++
            }
            val right = intervals[i][1]
            if (right > maxRight && j == i + 1) {
                ans++
            }
            maxRight = maxOf(maxRight, right)
            i = j
        }

        return ans
    }
}
```

```swift
class Solution {
    func visibleMountains(_ peaks: [[Int]]) -> Int {
        var intervals = peaks.map { [$0[0] - $0[1], $0[0] + $0[1]] }
        intervals.sort { a, b in
            if a[0] != b[0] { return a[0] < b[0] }
            return a[1] > b[1]
        }

        var ans = 0
        var maxRight = -1
        var i = 0

        while i < intervals.count {
            var j = i + 1
            while j < intervals.count && intervals[j] == intervals[i] {
                j += 1
            }
            let right = intervals[i][1]
            if right > maxRight && j == i + 1 {
                ans += 1
            }
            maxRight = max(maxRight, right)
            i = j
        }

        return ans
    }
}
```

```rust
impl Solution {
    pub fn visible_mountains(peaks: Vec<Vec<i32>>) -> i32 {
        let mut intervals: Vec<(i32, i32)> = peaks
            .iter()
            .map(|p| (p[0] - p[1], p[0] + p[1]))
            .collect();
        intervals.sort_unstable_by(|a, b| a.0.cmp(&b.0).then(b.1.cmp(&a.1)));

        let (mut ans, mut max_right, mut i) = (0, -1, 0);
        while i < intervals.len() {
            let mut j = i + 1;
            while j < intervals.len() && intervals[j] == intervals[i] {
                j += 1;
            }
            let right = intervals[i].1;
            if right > max_right && j == i + 1 {
                ans += 1;
            }
            max_right = max_right.max(right);
            i = j;
        }

        ans
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} peaks
     * @return {number}
     */
    visibleMountains(peaks: number[][]): number {
        const intervals: [number, number][] = peaks
            .map(([x, y]): [number, number] => [x - y, x + y])
            .sort((a, b) => a[0] - b[0] || b[1] - a[1]);

        let ans = 0;
        let maxRight = -1;
        let i = 0;

        while (i < intervals.length) {
            let j = i + 1;
            while (
                j < intervals.length &&
                intervals[j][0] === intervals[i][0] &&
                intervals[j][1] === intervals[i][1]
            ) {
                j++;
            }
            const right = intervals[i][1];
            if (right > maxRight && j === i + 1) {
                ans++;
            }
            maxRight = Math.max(maxRight, right);
            i = j;
        }

        return ans;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n)$
- Space complexity: $O(n)$

> Where $n$ is the number of mountains in `peaks`.

---

## Common Pitfalls

### Forgetting That Duplicate Mountains Still Hide Smaller Mountains

If you simply filter out all duplicate peaks before checking visibility, a mountain that was hidden inside a duplicated mountain (for example, `[4, 1]` inside two copies of `[4, 4]`) would falsely be counted as visible. Duplicate mountains are not visible themselves, **but they still update `maxRight`** (or remain on the stack) to hide any mountains contained inside them.

### Sorting Ties on `left` in Ascending Order of `right`

In the greedy sweep approach, sorting by `(left, right)` both ascending places a narrower interval `[l, r1]` before a wider interval `[l, r2]` (`r1 < r2`) that shares the same left endpoint. That would falsely count `[l, r1]` as visible before discovering `[l, r2]` covers it. Always break ties on `left` by sorting `right` in **descending** order.

### Assuming Base Left Endpoints Are Non-Negative

Even though $1 \le x, y \le 10^5$, the left endpoint $x - y$ can be negative (down to $-99999$). Avoid initializing `left`-based sentinels to `0` or using `x - y` as an array index without an offset.
