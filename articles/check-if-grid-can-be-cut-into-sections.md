## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Intervals** - Projecting 2D rectangles onto 1D coordinate axes as half-open intervals
- **Sorting** - Ordering intervals or sweep-line events by coordinate
- **Merge Intervals & Sweep Line** - Detecting disjoint groups of intervals where cuts can be placed between them

---

## 1. Sweep Line (Sorting Events)

### Intuition

Both cuts must run in the same direction, so we can check vertical cuts (along the x-axis) and horizontal cuts (along the y-axis) independently. Projecting every rectangle onto an axis turns it into a 1D interval `[start, end]`.

A cut at coordinate `c` splits a rectangle if and only if `start < c < end`. If we sweep across the axis tracking how many rectangles currently cover the sweep line (`active`), then whenever `active` is `0` right before a new rectangle starts, a valid cut can be placed between the previous group of rectangles and this new one. Finding at least `3` such disjoint sections means `2` valid cuts exist.

### Algorithm

1. Check each axis (`axis = 0` for x-coordinates `[r[0], r[2]]`, and `axis = 1` for y-coordinates `[r[1], r[3]]`):
    - For every rectangle, create two events: `(start, +1)` and `(end, -1)`.
    - Sort events by `(coord, delta)` ascending so `-1` (ending) is processed before `+1` (starting) at identical coordinates, allowing cuts along shared boundaries.
    - Initialize `active = 0` and `sections = 0`.
    - For each `(coord, delta)`:
        - If `delta == 1` and `active == 0`, increment `sections`. If `sections >= 3`, return `true`.
        - Update `active += delta`.
2. If neither axis yields at least `3` sections, return `false`.

::tabs-start

```python
class Solution:
    def checkValidCuts(self, n: int, rectangles: List[List[int]]) -> bool:
        for axis in (0, 1):
            events = []
            for rect in rectangles:
                events.append((rect[axis], 1))
                events.append((rect[axis + 2], -1))

            events.sort()

            active = 0
            sections = 0
            for _, delta in events:
                if delta == 1 and active == 0:
                    sections += 1
                    if sections >= 3:
                        return True
                active += delta

        return False
```

```java
public class Solution {
    public boolean checkValidCuts(int n, int[][] rectangles) {
        int m = rectangles.length;
        for (int axis = 0; axis < 2; axis++) {
            int[][] events = new int[2 * m][2];
            for (int i = 0; i < m; i++) {
                events[2 * i][0] = rectangles[i][axis];
                events[2 * i][1] = 1;
                events[2 * i + 1][0] = rectangles[i][axis + 2];
                events[2 * i + 1][1] = -1;
            }

            Arrays.sort(events, (a, b) -> a[0] != b[0]
                ? Integer.compare(a[0], b[0])
                : Integer.compare(a[1], b[1]));

            int active = 0, sections = 0;
            for (int[] ev : events) {
                if (ev[1] == 1 && active == 0) {
                    sections++;
                    if (sections >= 3) {
                        return true;
                    }
                }
                active += ev[1];
            }
        }

        return false;
    }
}
```

```cpp
class Solution {
public:
    bool checkValidCuts(int n, vector<vector<int>>& rectangles) {
        for (int axis = 0; axis < 2; axis++) {
            vector<pair<int, int>> events;
            events.reserve(rectangles.size() * 2);
            for (const auto& rect : rectangles) {
                events.push_back({rect[axis], 1});
                events.push_back({rect[axis + 2], -1});
            }

            sort(events.begin(), events.end());

            int active = 0, sections = 0;
            for (const auto& [coord, delta] : events) {
                if (delta == 1 && active == 0) {
                    sections++;
                    if (sections >= 3) {
                        return true;
                    }
                }
                active += delta;
            }
        }

        return false;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @param {number[][]} rectangles
     * @return {boolean}
     */
    checkValidCuts(n, rectangles) {
        for (let axis = 0; axis < 2; axis++) {
            const events = [];
            for (const rect of rectangles) {
                events.push([rect[axis], 1]);
                events.push([rect[axis + 2], -1]);
            }

            events.sort((a, b) => a[0] - b[0] || a[1] - b[1]);

            let active = 0;
            let sections = 0;
            for (const [, delta] of events) {
                if (delta === 1 && active === 0) {
                    sections++;
                    if (sections >= 3) {
                        return true;
                    }
                }
                active += delta;
            }
        }

        return false;
    }
}
```

```csharp
public class Solution {
    public bool CheckValidCuts(int n, int[][] rectangles) {
        int m = rectangles.Length;
        for (int axis = 0; axis < 2; axis++) {
            int[][] events = new int[2 * m][];
            for (int i = 0; i < m; i++) {
                events[2 * i] = new int[] { rectangles[i][axis], 1 };
                events[2 * i + 1] = new int[] { rectangles[i][axis + 2], -1 };
            }

            Array.Sort(events, (a, b) => a[0] != b[0]
                ? a[0].CompareTo(b[0])
                : a[1].CompareTo(b[1]));

            int active = 0, sections = 0;
            foreach (var ev in events) {
                if (ev[1] == 1 && active == 0) {
                    sections++;
                    if (sections >= 3) {
                        return true;
                    }
                }
                active += ev[1];
            }
        }

        return false;
    }
}
```

```go
func checkValidCuts(n int, rectangles [][]int) bool {
    for axis := 0; axis < 2; axis++ {
        events := make([][2]int, 0, len(rectangles)*2)
        for _, rect := range rectangles {
            events = append(events, [2]int{rect[axis], 1})
            events = append(events, [2]int{rect[axis+2], -1})
        }

        sort.Slice(events, func(i, j int) bool {
            if events[i][0] != events[j][0] {
                return events[i][0] < events[j][0]
            }
            return events[i][1] < events[j][1]
        })

        active, sections := 0, 0
        for _, ev := range events {
            if ev[1] == 1 && active == 0 {
                sections++
                if sections >= 3 {
                    return true
                }
            }
            active += ev[1]
        }
    }

    return false
}
```

```kotlin
class Solution {
    fun checkValidCuts(n: Int, rectangles: Array<IntArray>): Boolean {
        val m = rectangles.size
        for (axis in 0..1) {
            val events = Array(2 * m) { IntArray(2) }
            for (i in 0 until m) {
                events[2 * i][0] = rectangles[i][axis]
                events[2 * i][1] = 1
                events[2 * i + 1][0] = rectangles[i][axis + 2]
                events[2 * i + 1][1] = -1
            }

            events.sortWith(compareBy({ it[0] }, { it[1] }))

            var active = 0
            var sections = 0
            for (ev in events) {
                if (ev[1] == 1 && active == 0) {
                    sections++
                    if (sections >= 3) {
                        return true
                    }
                }
                active += ev[1]
            }
        }

        return false
    }
}
```

```swift
class Solution {
    func checkValidCuts(_ n: Int, _ rectangles: [[Int]]) -> Bool {
        for axis in 0...1 {
            var events = [(Int, Int)]()
            events.reserveCapacity(rectangles.count * 2)
            for rect in rectangles {
                events.append((rect[axis], 1))
                events.append((rect[axis + 2], -1))
            }

            events.sort { $0.0 != $1.0 ? $0.0 < $1.0 : $0.1 < $1.1 }

            var active = 0
            var sections = 0
            for (_, delta) in events {
                if delta == 1 && active == 0 {
                    sections += 1
                    if sections >= 3 {
                        return true
                    }
                }
                active += delta
            }
        }

        return false
    }
}
```

```rust
impl Solution {
    pub fn check_valid_cuts(n: i32, rectangles: Vec<Vec<i32>>) -> bool {
        let _ = n;
        for axis in 0..2 {
            let mut events = Vec::with_capacity(rectangles.len() * 2);
            for rect in &rectangles {
                events.push((rect[axis], 1));
                events.push((rect[axis + 2], -1));
            }

            events.sort_unstable();

            let mut active = 0;
            let mut sections = 0;
            for &(_, delta) in &events {
                if delta == 1 && active == 0 {
                    sections += 1;
                    if sections >= 3 {
                        return true;
                    }
                }
                active += delta;
            }
        }

        false
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @param {number[][]} rectangles
     * @return {boolean}
     */
    checkValidCuts(n: number, rectangles: number[][]): boolean {
        for (let axis = 0; axis < 2; axis++) {
            const events: [number, number][] = [];
            for (const rect of rectangles) {
                events.push([rect[axis], 1]);
                events.push([rect[axis + 2], -1]);
            }

            events.sort((a, b) => a[0] - b[0] || a[1] - b[1]);

            let active = 0;
            let sections = 0;
            for (const [, delta] of events) {
                if (delta === 1 && active === 0) {
                    sections++;
                    if (sections >= 3) {
                        return true;
                    }
                }
                active += delta;
            }
        }

        return false;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \log m)$
- Space complexity: $O(m)$

> Where $m$ is the number of rectangles.

---

## 2. Merge Intervals

### Intuition

Projecting all rectangles onto an axis gives $m$ 1D intervals `[start, end]`. Two intervals must belong to the same section whenever their interiors overlap (`nextStart < curEnd`). If two intervals only touch at a boundary (`nextStart == curEnd`), a cut can be placed right along that boundary, so they should **not** be merged.

After merging all strictly overlapping intervals along an axis, each remaining merged interval represents a single inseparable block of rectangles. Two valid cuts exist if and only if at least `3` merged blocks remain.

### Algorithm

1. For each axis (`axis = 0` for x, `axis = 1` for y):
    - Extract all `[rect[axis], rect[axis + 2]]` intervals and sort them by start coordinate ascending.
    - Initialize `merged` with the first interval.
    - For each remaining `[start, end]`:
        - If `start < merged[-1][1]`, extend `merged[-1][1] = max(merged[-1][1], end)`.
        - Otherwise, append `[start, end]` as a new block.
    - If `merged` has length `>= 3`, return `true`.
2. Return `false`.

::tabs-start

```python
class Solution:
    def checkValidCuts(self, n: int, rectangles: List[List[int]]) -> bool:
        for axis in (0, 1):
            intervals = sorted((rect[axis], rect[axis + 2]) for rect in rectangles)
            merged = [list(intervals[0])]

            for start, end in intervals[1:]:
                if start < merged[-1][1]:
                    merged[-1][1] = max(merged[-1][1], end)
                else:
                    merged.append([start, end])

            if len(merged) >= 3:
                return True

        return False
```

```java
public class Solution {
    public boolean checkValidCuts(int n, int[][] rectangles) {
        int m = rectangles.length;
        for (int axis = 0; axis < 2; axis++) {
            int[][] intervals = new int[m][2];
            for (int i = 0; i < m; i++) {
                intervals[i][0] = rectangles[i][axis];
                intervals[i][1] = rectangles[i][axis + 2];
            }

            Arrays.sort(intervals, (a, b) -> Integer.compare(a[0], b[0]));

            List<int[]> merged = new ArrayList<>();
            merged.add(intervals[0]);
            for (int i = 1; i < m; i++) {
                int[] last = merged.get(merged.size() - 1);
                if (intervals[i][0] < last[1]) {
                    last[1] = Math.max(last[1], intervals[i][1]);
                } else {
                    merged.add(intervals[i]);
                }
            }

            if (merged.size() >= 3) {
                return true;
            }
        }

        return false;
    }
}
```

```cpp
class Solution {
public:
    bool checkValidCuts(int n, vector<vector<int>>& rectangles) {
        for (int axis = 0; axis < 2; axis++) {
            vector<pair<int, int>> intervals;
            intervals.reserve(rectangles.size());
            for (const auto& rect : rectangles) {
                intervals.push_back({rect[axis], rect[axis + 2]});
            }

            sort(intervals.begin(), intervals.end());

            vector<pair<int, int>> merged;
            merged.push_back(intervals[0]);
            for (int i = 1; i < (int)intervals.size(); i++) {
                if (intervals[i].first < merged.back().second) {
                    merged.back().second = max(merged.back().second, intervals[i].second);
                } else {
                    merged.push_back(intervals[i]);
                }
            }

            if (merged.size() >= 3) {
                return true;
            }
        }

        return false;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @param {number[][]} rectangles
     * @return {boolean}
     */
    checkValidCuts(n, rectangles) {
        for (let axis = 0; axis < 2; axis++) {
            const intervals = rectangles
                .map((r) => [r[axis], r[axis + 2]])
                .sort((a, b) => a[0] - b[0]);

            const merged = [intervals[0]];
            for (let i = 1; i < intervals.length; i++) {
                const last = merged[merged.length - 1];
                if (intervals[i][0] < last[1]) {
                    last[1] = Math.max(last[1], intervals[i][1]);
                } else {
                    merged.push(intervals[i]);
                }
            }

            if (merged.length >= 3) {
                return true;
            }
        }

        return false;
    }
}
```

```csharp
public class Solution {
    public bool CheckValidCuts(int n, int[][] rectangles) {
        int m = rectangles.Length;
        for (int axis = 0; axis < 2; axis++) {
            int[][] intervals = new int[m][];
            for (int i = 0; i < m; i++) {
                intervals[i] = new int[] { rectangles[i][axis], rectangles[i][axis + 2] };
            }

            Array.Sort(intervals, (a, b) => a[0].CompareTo(b[0]));

            var merged = new List<int[]> { intervals[0] };
            for (int i = 1; i < m; i++) {
                var last = merged[merged.Count - 1];
                if (intervals[i][0] < last[1]) {
                    last[1] = Math.Max(last[1], intervals[i][1]);
                } else {
                    merged.Add(intervals[i]);
                }
            }

            if (merged.Count >= 3) {
                return true;
            }
        }

        return false;
    }
}
```

```go
func checkValidCuts(n int, rectangles [][]int) bool {
    m := len(rectangles)
    for axis := 0; axis < 2; axis++ {
        intervals := make([][2]int, m)
        for i, rect := range rectangles {
            intervals[i] = [2]int{rect[axis], rect[axis+2]}
        }

        sort.Slice(intervals, func(i, j int) bool {
            return intervals[i][0] < intervals[j][0]
        })

        merged := [][2]int{intervals[0]}
        for i := 1; i < m; i++ {
            last := &merged[len(merged)-1]
            if intervals[i][0] < last[1] {
                if intervals[i][1] > last[1] {
                    last[1] = intervals[i][1]
                }
            } else {
                merged = append(merged, intervals[i])
            }
        }

        if len(merged) >= 3 {
            return true
        }
    }

    return false
}
```

```kotlin
class Solution {
    fun checkValidCuts(n: Int, rectangles: Array<IntArray>): Boolean {
        val m = rectangles.size
        for (axis in 0..1) {
            val intervals = Array(m) { intArrayOf(rectangles[it][axis], rectangles[it][axis + 2]) }
            intervals.sortBy { it[0] }

            val merged = mutableListOf(intervals[0])
            for (i in 1 until m) {
                val last = merged.last()
                if (intervals[i][0] < last[1]) {
                    last[1] = maxOf(last[1], intervals[i][1])
                } else {
                    merged.add(intervals[i])
                }
            }

            if (merged.size >= 3) {
                return true
            }
        }

        return false
    }
}
```

```swift
class Solution {
    func checkValidCuts(_ n: Int, _ rectangles: [[Int]]) -> Bool {
        for axis in 0...1 {
            let intervals = rectangles
                .map { [$0[axis], $0[axis + 2]] }
                .sorted { $0[0] < $1[0] }

            var merged = [intervals[0]]
            for i in 1..<intervals.count {
                let lastIdx = merged.count - 1
                if intervals[i][0] < merged[lastIdx][1] {
                    merged[lastIdx][1] = max(merged[lastIdx][1], intervals[i][1])
                } else {
                    merged.append(intervals[i])
                }
            }

            if merged.count >= 3 {
                return true
            }
        }

        return false
    }
}
```

```rust
impl Solution {
    pub fn check_valid_cuts(n: i32, rectangles: Vec<Vec<i32>>) -> bool {
        let _ = n;
        for axis in 0..2 {
            let mut intervals: Vec<(i32, i32)> = rectangles
                .iter()
                .map(|r| (r[axis], r[axis + 2]))
                .collect();
            intervals.sort_unstable_by_key(|&(start, _)| start);

            let mut merged = vec![intervals[0]];
            for &(start, end) in &intervals[1..] {
                let last = merged.last_mut().unwrap();
                if start < last.1 {
                    last.1 = last.1.max(end);
                } else {
                    merged.push((start, end));
                }
            }

            if merged.len() >= 3 {
                return true;
            }
        }

        false
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @param {number[][]} rectangles
     * @return {boolean}
     */
    checkValidCuts(n: number, rectangles: number[][]): boolean {
        for (let axis = 0; axis < 2; axis++) {
            const intervals: [number, number][] = rectangles
                .map((r): [number, number] => [r[axis], r[axis + 2]])
                .sort((a, b) => a[0] - b[0]);

            const merged: [number, number][] = [intervals[0]];
            for (let i = 1; i < intervals.length; i++) {
                const last = merged[merged.length - 1];
                if (intervals[i][0] < last[1]) {
                    last[1] = Math.max(last[1], intervals[i][1]);
                } else {
                    merged.push(intervals[i]);
                }
            }

            if (merged.length >= 3) {
                return true;
            }
        }

        return false;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \log m)$
- Space complexity: $O(m)$

> Where $m$ is the number of rectangles.

---

## 3. Sorting + Running Maximum (Space Optimized)

### Intuition

Notice that in the Merge Intervals approach we only ever inspect `merged[-1][1]` (the farthest end seen so far) and the count of non-overlapping blocks. We do not need to copy intervals into a separate array or build the `merged` list at all.

Instead, we can sort `rectangles` directly by `startX` (and then by `startY`), maintain a single integer `maxEnd`, and increment `cuts` whenever the next rectangle starts at or after `maxEnd`. Because every rectangle has `start < end`, two rectangles with the same start never trigger a false cut regardless of their relative order.

### Algorithm

1. For each axis (`axis = 0` for x, `axis = 1` for y):
    - Sort `rectangles` by `rect[axis]` ascending.
    - Initialize `maxEnd = rectangles[0][axis + 2]` and `cuts = 0`.
    - For `i` from `1` to `m - 1`:
        - If `rectangles[i][axis] >= maxEnd`, increment `cuts`. If `cuts == 2`, return `true`.
        - Update `maxEnd = max(maxEnd, rectangles[i][axis + 2])`.
2. Return `false`.

::tabs-start

```python
class Solution:
    def checkValidCuts(self, n: int, rectangles: List[List[int]]) -> bool:
        for axis in (0, 1):
            rectangles.sort(key=lambda r: r[axis])
            max_end = rectangles[0][axis + 2]
            cuts = 0

            for i in range(1, len(rectangles)):
                if rectangles[i][axis] >= max_end:
                    cuts += 1
                    if cuts == 2:
                        return True
                if rectangles[i][axis + 2] > max_end:
                    max_end = rectangles[i][axis + 2]

        return False
```

```java
public class Solution {
    public boolean checkValidCuts(int n, int[][] rectangles) {
        for (int axis = 0; axis < 2; axis++) {
            final int a = axis;
            Arrays.sort(rectangles, (x, y) -> Integer.compare(x[a], y[a]));

            int maxEnd = rectangles[0][axis + 2];
            int cuts = 0;
            for (int i = 1; i < rectangles.length; i++) {
                if (rectangles[i][axis] >= maxEnd) {
                    cuts++;
                    if (cuts == 2) {
                        return true;
                    }
                }
                maxEnd = Math.max(maxEnd, rectangles[i][axis + 2]);
            }
        }

        return false;
    }
}
```

```cpp
class Solution {
public:
    bool checkValidCuts(int n, vector<vector<int>>& rectangles) {
        for (int axis = 0; axis < 2; axis++) {
            sort(rectangles.begin(), rectangles.end(),
                 [axis](const vector<int>& a, const vector<int>& b) {
                     return a[axis] < b[axis];
                 });

            int maxEnd = rectangles[0][axis + 2];
            int cuts = 0;
            for (int i = 1; i < (int)rectangles.size(); i++) {
                if (rectangles[i][axis] >= maxEnd) {
                    cuts++;
                    if (cuts == 2) {
                        return true;
                    }
                }
                maxEnd = max(maxEnd, rectangles[i][axis + 2]);
            }
        }

        return false;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @param {number[][]} rectangles
     * @return {boolean}
     */
    checkValidCuts(n, rectangles) {
        for (let axis = 0; axis < 2; axis++) {
            rectangles.sort((a, b) => a[axis] - b[axis]);

            let maxEnd = rectangles[0][axis + 2];
            let cuts = 0;
            for (let i = 1; i < rectangles.length; i++) {
                if (rectangles[i][axis] >= maxEnd) {
                    cuts++;
                    if (cuts === 2) {
                        return true;
                    }
                }
                if (rectangles[i][axis + 2] > maxEnd) {
                    maxEnd = rectangles[i][axis + 2];
                }
            }
        }

        return false;
    }
}
```

```csharp
public class Solution {
    public bool CheckValidCuts(int n, int[][] rectangles) {
        for (int axis = 0; axis < 2; axis++) {
            int a = axis;
            Array.Sort(rectangles, (x, y) => x[a].CompareTo(y[a]));

            int maxEnd = rectangles[0][axis + 2];
            int cuts = 0;
            for (int i = 1; i < rectangles.Length; i++) {
                if (rectangles[i][axis] >= maxEnd) {
                    cuts++;
                    if (cuts == 2) {
                        return true;
                    }
                }
                maxEnd = Math.Max(maxEnd, rectangles[i][axis + 2]);
            }
        }

        return false;
    }
}
```

```go
func checkValidCuts(n int, rectangles [][]int) bool {
    for axis := 0; axis < 2; axis++ {
        sort.Slice(rectangles, func(i, j int) bool {
            return rectangles[i][axis] < rectangles[j][axis]
        })

        maxEnd := rectangles[0][axis+2]
        cuts := 0
        for i := 1; i < len(rectangles); i++ {
            if rectangles[i][axis] >= maxEnd {
                cuts++
                if cuts == 2 {
                    return true
                }
            }
            if rectangles[i][axis+2] > maxEnd {
                maxEnd = rectangles[i][axis+2]
            }
        }
    }

    return false
}
```

```kotlin
class Solution {
    fun checkValidCuts(n: Int, rectangles: Array<IntArray>): Boolean {
        for (axis in 0..1) {
            rectangles.sortBy { it[axis] }

            var maxEnd = rectangles[0][axis + 2]
            var cuts = 0
            for (i in 1 until rectangles.size) {
                if (rectangles[i][axis] >= maxEnd) {
                    cuts++
                    if (cuts == 2) {
                        return true
                    }
                }
                maxEnd = maxOf(maxEnd, rectangles[i][axis + 2])
            }
        }

        return false
    }
}
```

```swift
class Solution {
    func checkValidCuts(_ n: Int, _ rectangles: [[Int]]) -> Bool {
        var rects = rectangles
        for axis in 0...1 {
            rects.sort { $0[axis] < $1[axis] }

            var maxEnd = rects[0][axis + 2]
            var cuts = 0
            for i in 1..<rects.count {
                if rects[i][axis] >= maxEnd {
                    cuts += 1
                    if cuts == 2 {
                        return true
                    }
                }
                if rects[i][axis + 2] > maxEnd {
                    maxEnd = rects[i][axis + 2]
                }
            }
        }

        return false
    }
}
```

```rust
impl Solution {
    pub fn check_valid_cuts(n: i32, mut rectangles: Vec<Vec<i32>>) -> bool {
        let _ = n;
        for axis in 0..2 {
            rectangles.sort_unstable_by_key(|r| r[axis]);

            let mut max_end = rectangles[0][axis + 2];
            let mut cuts = 0;
            for rect in &rectangles[1..] {
                if rect[axis] >= max_end {
                    cuts += 1;
                    if cuts == 2 {
                        return true;
                    }
                }
                max_end = max_end.max(rect[axis + 2]);
            }
        }

        false
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @param {number[][]} rectangles
     * @return {boolean}
     */
    checkValidCuts(n: number, rectangles: number[][]): boolean {
        for (let axis = 0; axis < 2; axis++) {
            rectangles.sort((a, b) => a[axis] - b[axis]);

            let maxEnd = rectangles[0][axis + 2];
            let cuts = 0;
            for (let i = 1; i < rectangles.length; i++) {
                if (rectangles[i][axis] >= maxEnd) {
                    cuts++;
                    if (cuts === 2) {
                        return true;
                    }
                }
                if (rectangles[i][axis + 2] > maxEnd) {
                    maxEnd = rectangles[i][axis + 2];
                }
            }
        }

        return false;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \log m)$
- Space complexity: $O(1)$ or $O(m)$ depending on the sorting algorithm.

> Where $m$ is the number of rectangles.

---

## Common Pitfalls

### Merging Touching Intervals Instead of Only Strictly Overlapping Ones

A cut is allowed to run directly along a rectangle's edge, so two rectangles spanning `[0, 1]` and `[1, 2]` CAN be separated by a cut at `1`. Merging when `start <= maxEnd` (instead of `start < maxEnd`) merges touching sections together and returns `false` on valid inputs like `[[0,0,1,3],[1,0,2,3],[2,0,3,3]]`.

### Checking Cuts Against `n` or Sweeping All Coordinates

Since `n` can be as large as $10^9$, any algorithm that iterates over grid coordinates `0..n` will time out and exceed memory limits. The value `n` is not needed at all—only the rectangle endpoints determine where cuts can be placed.

### Mixing Horizontal and Vertical Cuts

The problem requires both cuts to be in the same direction (either two horizontal cuts or two vertical cuts). Finding one valid vertical cut and one valid horizontal cut does **not** satisfy the requirement; each axis must be evaluated independently for at least `2` cuts (`3` sections).
