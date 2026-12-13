## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Intervals** - Understanding inclusive interval overlap conditions, including touching endpoints
- **Sorting** - Ordering interval boundaries or timeline events to process them chronologically
- **Sweep Line Algorithm** - Tracking active intervals across a timeline using `+1` / `-1` events
- **Two Pointers** - Advancing start and end pointers independently to count concurrent intervals

---

## 1. Sweep Line (Sorting Events)

### Intuition

Two intervals in the same group cannot share any point, so any set of mutually overlapping intervals must all go into different groups. By Dilworth's theorem (and greedy interval coloring), the minimum number of groups equals the maximum number of intervals active at any single point.

Because each interval `[left, right]` is inclusive, an interval starts being active at `left` and stops being active at `right + 1`. Converting every interval into two events `(left, +1)` and `(right + 1, -1)` and sweeping them in sorted order lets us track the exact number of concurrent intervals at every point.

### Algorithm

1. For each interval `[left, right]`, add two events: `(left, +1)` and `(right + 1, -1)`.
2. Sort all events by coordinate ascending, breaking ties by delta ascending so `-1` events are processed before `+1` events at the same coordinate.
3. Sweep through the sorted events while maintaining `cur` (active intervals) and `res` (maximum seen so far):
    - Update `cur += delta`.
    - Update `res = max(res, cur)`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def minGroups(self, intervals: List[List[int]]) -> int:
        events = []
        for left, right in intervals:
            events.append((left, 1))
            events.append((right + 1, -1))

        events.sort()

        cur = 0
        res = 0
        for _, delta in events:
            cur += delta
            res = max(res, cur)

        return res
```

```java
public class Solution {
    public int minGroups(int[][] intervals) {
        int n = intervals.length;
        int[][] events = new int[2 * n][2];
        for (int i = 0; i < n; i++) {
            events[2 * i][0] = intervals[i][0];
            events[2 * i][1] = 1;
            events[2 * i + 1][0] = intervals[i][1] + 1;
            events[2 * i + 1][1] = -1;
        }

        Arrays.sort(events, (a, b) -> a[0] != b[0]
            ? Integer.compare(a[0], b[0])
            : Integer.compare(a[1], b[1]));

        int cur = 0, res = 0;
        for (int[] event : events) {
            cur += event[1];
            res = Math.max(res, cur);
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int minGroups(vector<vector<int>>& intervals) {
        vector<pair<int, int>> events;
        events.reserve(intervals.size() * 2);
        for (const auto& interval : intervals) {
            events.push_back({interval[0], 1});
            events.push_back({interval[1] + 1, -1});
        }

        sort(events.begin(), events.end());

        int cur = 0, res = 0;
        for (const auto& [coord, delta] : events) {
            cur += delta;
            res = max(res, cur);
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} intervals
     * @return {number}
     */
    minGroups(intervals) {
        const events = [];
        for (const [left, right] of intervals) {
            events.push([left, 1]);
            events.push([right + 1, -1]);
        }

        events.sort((a, b) => a[0] - b[0] || a[1] - b[1]);

        let cur = 0;
        let res = 0;
        for (const [, delta] of events) {
            cur += delta;
            res = Math.max(res, cur);
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int MinGroups(int[][] intervals) {
        int n = intervals.Length;
        int[][] events = new int[2 * n][];
        for (int i = 0; i < n; i++) {
            events[2 * i] = new int[] { intervals[i][0], 1 };
            events[2 * i + 1] = new int[] { intervals[i][1] + 1, -1 };
        }

        Array.Sort(events, (a, b) => a[0] != b[0]
            ? a[0].CompareTo(b[0])
            : a[1].CompareTo(b[1]));

        int cur = 0, res = 0;
        foreach (var ev in events) {
            cur += ev[1];
            res = Math.Max(res, cur);
        }

        return res;
    }
}
```

```go
func minGroups(intervals [][]int) int {
    events := make([][2]int, 0, len(intervals)*2)
    for _, interval := range intervals {
        events = append(events, [2]int{interval[0], 1})
        events = append(events, [2]int{interval[1] + 1, -1})
    }

    sort.Slice(events, func(i, j int) bool {
        if events[i][0] != events[j][0] {
            return events[i][0] < events[j][0]
        }
        return events[i][1] < events[j][1]
    })

    cur, res := 0, 0
    for _, ev := range events {
        cur += ev[1]
        if cur > res {
            res = cur
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun minGroups(intervals: Array<IntArray>): Int {
        val events = Array(intervals.size * 2) { IntArray(2) }
        for (i in intervals.indices) {
            events[2 * i][0] = intervals[i][0]
            events[2 * i][1] = 1
            events[2 * i + 1][0] = intervals[i][1] + 1
            events[2 * i + 1][1] = -1
        }

        events.sortWith(compareBy({ it[0] }, { it[1] }))

        var cur = 0
        var res = 0
        for (ev in events) {
            cur += ev[1]
            res = maxOf(res, cur)
        }

        return res
    }
}
```

```swift
class Solution {
    func minGroups(_ intervals: [[Int]]) -> Int {
        var events = [(Int, Int)]()
        events.reserveCapacity(intervals.count * 2)
        for interval in intervals {
            events.append((interval[0], 1))
            events.append((interval[1] + 1, -1))
        }

        events.sort { $0.0 != $1.0 ? $0.0 < $1.0 : $0.1 < $1.1 }

        var cur = 0
        var res = 0
        for (_, delta) in events {
            cur += delta
            res = max(res, cur)
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn min_groups(intervals: Vec<Vec<i32>>) -> i32 {
        let mut events = Vec::with_capacity(intervals.len() * 2);
        for interval in &intervals {
            events.push((interval[0], 1));
            events.push((interval[1] + 1, -1));
        }

        events.sort_unstable();

        let mut cur = 0;
        let mut res = 0;
        for &(_, delta) in &events {
            cur += delta;
            res = res.max(cur);
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} intervals
     * @return {number}
     */
    minGroups(intervals: number[][]): number {
        const events: [number, number][] = [];
        for (const [left, right] of intervals) {
            events.push([left, 1]);
            events.push([right + 1, -1]);
        }

        events.sort((a, b) => a[0] - b[0] || a[1] - b[1]);

        let cur = 0;
        let res = 0;
        for (const [, delta] of events) {
            cur += delta;
            res = Math.max(res, cur);
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n)$
- Space complexity: $O(n)$

> Where $n$ is the number of intervals.

---

## 2. Two Pointers

### Intuition

Instead of pairing coordinates with `+1`/`-1` deltas and sorting $2n$ pairs, we can separate the `starts` and `ends` into two arrays of size $n$ and sort each independently.

When we consider the `i`-th smallest start time `starts[i]`, exactly `i + 1` intervals have started at or before `starts[i]`. Every interval whose end time is strictly less than `starts[i]` has already finished (since touching at an endpoint still counts as an intersection). Advancing a pointer `j` past all `ends[j] < starts[i]` leaves `i - j + 1` intervals active at `starts[i]`.

### Algorithm

1. Extract all start times into `starts` and all end times into `ends`.
2. Sort both `starts` and `ends` in ascending order.
3. Initialize `j = 0` and `res = 0`.
4. Iterate `i` from `0` to `n - 1`:
    - While `ends[j] < starts[i]`, increment `j` to expire intervals that ended before `starts[i]`.
    - Update `res = max(res, i - j + 1)`.
5. Return `res`.

::tabs-start

```python
class Solution:
    def minGroups(self, intervals: List[List[int]]) -> int:
        starts = sorted(interval[0] for interval in intervals)
        ends = sorted(interval[1] for interval in intervals)

        j = 0
        res = 0
        for i, start in enumerate(starts):
            while ends[j] < start:
                j += 1
            res = max(res, i - j + 1)

        return res
```

```java
public class Solution {
    public int minGroups(int[][] intervals) {
        int n = intervals.length;
        int[] starts = new int[n];
        int[] ends = new int[n];
        for (int i = 0; i < n; i++) {
            starts[i] = intervals[i][0];
            ends[i] = intervals[i][1];
        }

        Arrays.sort(starts);
        Arrays.sort(ends);

        int j = 0, res = 0;
        for (int i = 0; i < n; i++) {
            while (ends[j] < starts[i]) {
                j++;
            }
            res = Math.max(res, i - j + 1);
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int minGroups(vector<vector<int>>& intervals) {
        int n = intervals.size();
        vector<int> starts(n), ends(n);
        for (int i = 0; i < n; i++) {
            starts[i] = intervals[i][0];
            ends[i] = intervals[i][1];
        }

        sort(starts.begin(), starts.end());
        sort(ends.begin(), ends.end());

        int j = 0, res = 0;
        for (int i = 0; i < n; i++) {
            while (ends[j] < starts[i]) {
                j++;
            }
            res = max(res, i - j + 1);
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} intervals
     * @return {number}
     */
    minGroups(intervals) {
        const starts = intervals.map((p) => p[0]).sort((a, b) => a - b);
        const ends = intervals.map((p) => p[1]).sort((a, b) => a - b);

        let j = 0;
        let res = 0;
        for (let i = 0; i < starts.length; i++) {
            while (ends[j] < starts[i]) {
                j++;
            }
            res = Math.max(res, i - j + 1);
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int MinGroups(int[][] intervals) {
        int n = intervals.Length;
        int[] starts = new int[n];
        int[] ends = new int[n];
        for (int i = 0; i < n; i++) {
            starts[i] = intervals[i][0];
            ends[i] = intervals[i][1];
        }

        Array.Sort(starts);
        Array.Sort(ends);

        int j = 0, res = 0;
        for (int i = 0; i < n; i++) {
            while (ends[j] < starts[i]) {
                j++;
            }
            res = Math.Max(res, i - j + 1);
        }

        return res;
    }
}
```

```go
func minGroups(intervals [][]int) int {
    n := len(intervals)
    starts := make([]int, n)
    ends := make([]int, n)
    for i, interval := range intervals {
        starts[i] = interval[0]
        ends[i] = interval[1]
    }

    sort.Ints(starts)
    sort.Ints(ends)

    j, res := 0, 0
    for i, start := range starts {
        for ends[j] < start {
            j++
        }
        if i-j+1 > res {
            res = i - j + 1
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun minGroups(intervals: Array<IntArray>): Int {
        val n = intervals.size
        val starts = IntArray(n) { intervals[it][0] }
        val ends = IntArray(n) { intervals[it][1] }

        starts.sort()
        ends.sort()

        var j = 0
        var res = 0
        for (i in 0 until n) {
            while (ends[j] < starts[i]) {
                j++
            }
            res = maxOf(res, i - j + 1)
        }

        return res
    }
}
```

```swift
class Solution {
    func minGroups(_ intervals: [[Int]]) -> Int {
        let starts = intervals.map { $0[0] }.sorted()
        let ends = intervals.map { $0[1] }.sorted()

        var j = 0
        var res = 0
        for i in starts.indices {
            while ends[j] < starts[i] {
                j += 1
            }
            res = max(res, i - j + 1)
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn min_groups(intervals: Vec<Vec<i32>>) -> i32 {
        let mut starts: Vec<i32> = intervals.iter().map(|p| p[0]).collect();
        let mut ends: Vec<i32> = intervals.iter().map(|p| p[1]).collect();

        starts.sort_unstable();
        ends.sort_unstable();

        let mut j = 0;
        let mut res = 0;
        for i in 0..starts.len() {
            while ends[j] < starts[i] {
                j += 1;
            }
            res = res.max(i - j + 1);
        }

        res as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} intervals
     * @return {number}
     */
    minGroups(intervals: number[][]): number {
        const starts = intervals.map((p) => p[0]).sort((a, b) => a - b);
        const ends = intervals.map((p) => p[1]).sort((a, b) => a - b);

        let j = 0;
        let res = 0;
        for (let i = 0; i < starts.length; i++) {
            while (ends[j] < starts[i]) {
                j++;
            }
            res = Math.max(res, i - j + 1);
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n)$
- Space complexity: $O(n)$

> Where $n$ is the number of intervals.

---

## Common Pitfalls

### Treating Intervals as Half-Open Instead of Inclusive

Unlike meeting room problems where `[1, 3]` and `[3, 5]` do not conflict, here both endpoints are inclusive so `[1, 3]` and `[3, 5]` intersect at `3` and require 2 groups. Make sure to place the `-1` event at `right + 1` (not `right`), and in the two-pointer approach use strict inequality `ends[j] < starts[i]` (not `<=`).

### Breaking Event Ties in the Wrong Order

If you instead place `-1` events at `right` rather than `right + 1`, a start event at `x` must be processed before an end event at `x` so that touching intervals overlap. Placing the end event at `right + 1` and processing `-1` before `+1` avoids this off-by-one bug naturally.

### Forgetting Single-Point and Duplicate Intervals

A single-point interval like `[7, 7]` occupies point `7`, so its events are `(7, +1)` and `(8, -1)`. Duplicate intervals such as three copies of `[2, 4]` must each be processed separately—do not deduplicate input intervals.
