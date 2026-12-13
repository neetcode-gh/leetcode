## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Sorting & Merging Intervals** - Combining overlapping intervals and identifying gaps between merged ranges
- **Line Sweep Algorithm** - Tracking active intervals across sorted start and end events
- **Heap / Priority Queue** - Performing a $k$-way merge over pre-sorted lists in $O(N \log k)$ time

---

## 1. Sorting

### Intuition

Whether two working intervals belong to the same employee or different employees does not affect when everyone is free: a moment in time is busy if **at least one** employee is working. Therefore, we can ignore which employee owns each interval, flatten all intervals into a single list, and sort them by start time.

Once sorted, scanning from left to right lets us track `prevEnd`, the furthest end time of all busy intervals seen so far. Whenever the next interval begins strictly after `prevEnd`, no employee is working between `prevEnd` and `interval.start`, so `[prevEnd, interval.start]` is a common finite free-time interval.

### Algorithm

1. Collect all intervals from every employee into a single list `intervals`.
2. Sort `intervals` by `start` in ascending order.
3. Initialize `res = []` and `prevEnd = intervals[0].end`.
4. Iterate through each `interval` in `intervals`:
    - If `interval.start > prevEnd`, append `Interval(prevEnd, interval.start)` to `res`.
    - Update `prevEnd = max(prevEnd, interval.end)`.
5. Return `res`.

::tabs-start

```python
"""
# Definition for an Interval.
class Interval:
    def __init__(self, start: int = None, end: int = None):
        self.start = start
        self.end = end
"""

class Solution:
    def employeeFreeTime(self, schedule: '[[Interval]]') -> '[Interval]':
        intervals = [interval for emp in schedule for interval in emp]
        intervals.sort(key=lambda x: x.start)

        res = []
        prevEnd = intervals[0].end
        for interval in intervals:
            if interval.start > prevEnd:
                res.append(Interval(prevEnd, interval.start))
            prevEnd = max(prevEnd, interval.end)

        return res
```

```java
/*
// Definition for an Interval.
class Interval {
    public int start;
    public int end;

    public Interval() {}

    public Interval(int _start, int _end) {
        start = _start;
        end = _end;
    }
};
*/

class Solution {
    public List<Interval> employeeFreeTime(List<List<Interval>> schedule) {
        List<Interval> intervals = new ArrayList<>();
        for (List<Interval> emp : schedule) {
            intervals.addAll(emp);
        }
        intervals.sort((a, b) -> Integer.compare(a.start, b.start));

        List<Interval> res = new ArrayList<>();
        int prevEnd = intervals.get(0).end;
        for (Interval interval : intervals) {
            if (interval.start > prevEnd) {
                res.add(new Interval(prevEnd, interval.start));
            }
            prevEnd = Math.max(prevEnd, interval.end);
        }

        return res;
    }
}
```

```cpp
/*
// Definition for an Interval.
class Interval {
public:
    int start;
    int end;

    Interval() {}

    Interval(int _start, int _end) {
        start = _start;
        end = _end;
    }
};
*/

class Solution {
public:
    vector<Interval> employeeFreeTime(vector<vector<Interval>> schedule) {
        vector<Interval> intervals;
        for (const auto& emp : schedule) {
            for (const auto& interval : emp) {
                intervals.push_back(interval);
            }
        }
        sort(intervals.begin(), intervals.end(), [](const Interval& a, const Interval& b) {
            return a.start < b.start;
        });

        vector<Interval> res;
        int prevEnd = intervals[0].end;
        for (const auto& interval : intervals) {
            if (interval.start > prevEnd) {
                res.push_back(Interval(prevEnd, interval.start));
            }
            prevEnd = max(prevEnd, interval.end);
        }

        return res;
    }
};
```

```javascript
/**
 * // Definition for an Interval.
 * function Interval(start, end) {
 *    this.start = start;
 *    this.end = end;
 * };
 */

class Solution {
    /**
     * @param {Interval[][]} schedule
     * @return {Interval[]}
     */
    employeeFreeTime(schedule) {
        const intervals = [];
        for (const emp of schedule) {
            for (const interval of emp) {
                intervals.push(interval);
            }
        }
        intervals.sort((a, b) => a.start - b.start);

        const res = [];
        let prevEnd = intervals[0].end;
        for (const interval of intervals) {
            if (interval.start > prevEnd) {
                res.push(new Interval(prevEnd, interval.start));
            }
            prevEnd = Math.max(prevEnd, interval.end);
        }

        return res;
    }
}
```

```csharp
/*
// Definition for an Interval.
public class Interval {
    public int start, end;
    public Interval(int start, int end) {
        this.start = start;
        this.end = end;
    }
}
*/

public class Solution {
    public List<Interval> EmployeeFreeTime(List<List<Interval>> schedule) {
        List<Interval> intervals = new List<Interval>();
        foreach (List<Interval> emp in schedule) {
            intervals.AddRange(emp);
        }
        intervals.Sort((a, b) => a.start.CompareTo(b.start));

        List<Interval> res = new List<Interval>();
        int prevEnd = intervals[0].end;
        foreach (Interval interval in intervals) {
            if (interval.start > prevEnd) {
                res.Add(new Interval(prevEnd, interval.start));
            }
            prevEnd = Math.Max(prevEnd, interval.end);
        }

        return res;
    }
}
```

```go
/**
 * Definition for an Interval.
 * type Interval struct {
 *     Start int
 *     End   int
 * }
 */

func employeeFreeTime(schedule [][]*Interval) []*Interval {
    _ = heap.Init
    intervals := []*Interval{}
    for _, emp := range schedule {
        intervals = append(intervals, emp...)
    }
    sort.Slice(intervals, func(i, j int) bool {
        return intervals[i].Start < intervals[j].Start
    })

    res := []*Interval{}
    prevEnd := intervals[0].End
    for _, interval := range intervals {
        if interval.Start > prevEnd {
            res = append(res, &Interval{Start: prevEnd, End: interval.Start})
        }
        if interval.End > prevEnd {
            prevEnd = interval.End
        }
    }

    return res
}
```

```kotlin
/**
 * Definition of Interval:
 * class Interval(var start: Int, var end: Int) {}
 */

class Solution {
    fun employeeFreeTime(schedule: List<List<Interval>>): List<Interval> {
        val intervals = mutableListOf<Interval>()
        for (emp in schedule) {
            intervals.addAll(emp)
        }
        intervals.sortBy { it.start }

        val res = mutableListOf<Interval>()
        var prevEnd = intervals[0].end
        for (interval in intervals) {
            if (interval.start > prevEnd) {
                res.add(Interval(prevEnd, interval.start))
            }
            prevEnd = maxOf(prevEnd, interval.end)
        }

        return res
    }
}
```

```swift
/**
 * Definition of Interval:
 * class Interval {
 *     var start: Int
 *     var end: Int
 *     init(_ start: Int, _ end: Int) {
 *         self.start = start
 *         self.end = end
 *     }
 * }
 */

class Solution {
    func employeeFreeTime(_ schedule: [[Interval]]) -> [Interval] {
        var intervals: [Interval] = []
        for emp in schedule {
            intervals.append(contentsOf: emp)
        }
        intervals.sort { $0.start < $1.start }

        var res: [Interval] = []
        var prevEnd = intervals[0].end
        for interval in intervals {
            if interval.start > prevEnd {
                res.append(Interval(prevEnd, interval.start))
            }
            prevEnd = max(prevEnd, interval.end)
        }

        return res
    }
}
```

```rust
/**
 * Definition of Interval:
 * #[derive(Debug, Clone)]
 * pub struct Interval {
 *     pub start: i32,
 *     pub end: i32,
 * }
 *
 * impl Interval {
 *     pub fn new(start: i32, end: i32) -> Self {
 *         Interval { start, end }
 *     }
 * }
 */

impl Solution {
    pub fn employee_free_time(schedule: Vec<Vec<Interval>>) -> Vec<Interval> {
        let mut intervals: Vec<Interval> = schedule.into_iter().flatten().collect();
        intervals.sort_unstable_by_key(|iv| iv.start);

        let mut res = Vec::new();
        let mut prev_end = intervals[0].end;
        for interval in intervals {
            if interval.start > prev_end {
                res.push(Interval::new(prev_end, interval.start));
            }
            prev_end = prev_end.max(interval.end);
        }

        res
    }
}
```

```typescript
/**
 * // Definition for an Interval.
 * function Interval(start, end) {
 *    this.start = start;
 *    this.end = end;
 * };
 */

class Solution {
    /**
     * @param {Interval[][]} schedule
     * @return {Interval[]}
     */
    employeeFreeTime(schedule: Interval[][]): Interval[] {
        const intervals: Interval[] = [];
        for (const emp of schedule) {
            for (const interval of emp) {
                intervals.push(interval);
            }
        }
        intervals.sort((a, b) => a.start - b.start);

        const res: Interval[] = [];
        let prevEnd = intervals[0].end;
        for (const interval of intervals) {
            if (interval.start > prevEnd) {
                res.push(new Interval(prevEnd, interval.start));
            }
            prevEnd = Math.max(prevEnd, interval.end);
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(N \log N)$
- Space complexity: $O(N)$

> Where $N$ is the total number of intervals across all employees.

---

## 2. Line Sweep

### Intuition

We can also model the schedule as a timeline of balance changes. Every working interval `[start, end]` creates two events: `(start, +1)` when an employee becomes busy and `(end, -1)` when that shift finishes.

Sorting all events by timestamp and tracking the number of currently `active` employees reveals every common free gap directly. Whenever `active` drops to `0`, all employees are free starting at that timestamp (`prevTime`). When the next event arrives at a strictly later timestamp while `active == 0`, the interval `[prevTime, time]` is a valid positive-length free period. Checking `time > prevTime` automatically skips zero-length touching boundaries like `[3, 3]`.

### Algorithm

1. For every interval across all employees, append `(interval.start, 1)` and `(interval.end, -1)` to `events`.
2. Sort `events` by timestamp in ascending order.
3. Initialize `active = 0`, `prevTime = -1`, and `res = []`.
4. For each `(time, delta)` in `events`:
    - If `active == 0`, `prevTime != -1`, and `time > prevTime`, append `Interval(prevTime, time)` to `res`.
    - Update `active += delta`.
    - If `active == 0`, set `prevTime = time`.
5. Return `res`.

::tabs-start

```python
"""
# Definition for an Interval.
class Interval:
    def __init__(self, start: int = None, end: int = None):
        self.start = start
        self.end = end
"""

class Solution:
    def employeeFreeTime(self, schedule: '[[Interval]]') -> '[Interval]':
        events = []
        for emp in schedule:
            for interval in emp:
                events.append((interval.start, 1))
                events.append((interval.end, -1))
        events.sort()

        res = []
        active = 0
        prevTime = -1
        for time, delta in events:
            if active == 0 and prevTime != -1 and time > prevTime:
                res.append(Interval(prevTime, time))
            active += delta
            if active == 0:
                prevTime = time

        return res
```

```java
/*
// Definition for an Interval.
class Interval {
    public int start;
    public int end;

    public Interval() {}

    public Interval(int _start, int _end) {
        start = _start;
        end = _end;
    }
};
*/

class Solution {
    public List<Interval> employeeFreeTime(List<List<Interval>> schedule) {
        List<int[]> events = new ArrayList<>();
        for (List<Interval> emp : schedule) {
            for (Interval interval : emp) {
                events.add(new int[]{interval.start, 1});
                events.add(new int[]{interval.end, -1});
            }
        }
        events.sort((a, b) -> Integer.compare(a[0], b[0]));

        List<Interval> res = new ArrayList<>();
        int active = 0;
        int prevTime = -1;
        for (int[] event : events) {
            int time = event[0];
            int delta = event[1];
            if (active == 0 && prevTime != -1 && time > prevTime) {
                res.add(new Interval(prevTime, time));
            }
            active += delta;
            if (active == 0) {
                prevTime = time;
            }
        }

        return res;
    }
}
```

```cpp
/*
// Definition for an Interval.
class Interval {
public:
    int start;
    int end;

    Interval() {}

    Interval(int _start, int _end) {
        start = _start;
        end = _end;
    }
};
*/

class Solution {
public:
    vector<Interval> employeeFreeTime(vector<vector<Interval>> schedule) {
        vector<pair<int, int>> events;
        for (const auto& emp : schedule) {
            for (const auto& interval : emp) {
                events.push_back({interval.start, 1});
                events.push_back({interval.end, -1});
            }
        }
        sort(events.begin(), events.end());

        vector<Interval> res;
        int active = 0;
        int prevTime = -1;
        for (const auto& [time, delta] : events) {
            if (active == 0 && prevTime != -1 && time > prevTime) {
                res.push_back(Interval(prevTime, time));
            }
            active += delta;
            if (active == 0) {
                prevTime = time;
            }
        }

        return res;
    }
};
```

```javascript
/**
 * // Definition for an Interval.
 * function Interval(start, end) {
 *    this.start = start;
 *    this.end = end;
 * };
 */

class Solution {
    /**
     * @param {Interval[][]} schedule
     * @return {Interval[]}
     */
    employeeFreeTime(schedule) {
        const events = [];
        for (const emp of schedule) {
            for (const interval of emp) {
                events.push([interval.start, 1]);
                events.push([interval.end, -1]);
            }
        }
        events.sort((a, b) => a[0] - b[0]);

        const res = [];
        let active = 0;
        let prevTime = -1;
        for (const [time, delta] of events) {
            if (active === 0 && prevTime !== -1 && time > prevTime) {
                res.push(new Interval(prevTime, time));
            }
            active += delta;
            if (active === 0) {
                prevTime = time;
            }
        }

        return res;
    }
}
```

```csharp
/*
// Definition for an Interval.
public class Interval {
    public int start, end;
    public Interval(int start, int end) {
        this.start = start;
        this.end = end;
    }
}
*/

public class Solution {
    public List<Interval> EmployeeFreeTime(List<List<Interval>> schedule) {
        List<int[]> events = new List<int[]>();
        foreach (List<Interval> emp in schedule) {
            foreach (Interval interval in emp) {
                events.Add(new int[] { interval.start, 1 });
                events.Add(new int[] { interval.end, -1 });
            }
        }
        events.Sort((a, b) => a[0].CompareTo(b[0]));

        List<Interval> res = new List<Interval>();
        int active = 0;
        int prevTime = -1;
        foreach (int[] e in events) {
            int time = e[0];
            int delta = e[1];
            if (active == 0 && prevTime != -1 && time > prevTime) {
                res.Add(new Interval(prevTime, time));
            }
            active += delta;
            if (active == 0) {
                prevTime = time;
            }
        }

        return res;
    }
}
```

```go
/**
 * Definition for an Interval.
 * type Interval struct {
 *     Start int
 *     End   int
 * }
 */

func employeeFreeTime(schedule [][]*Interval) []*Interval {
    _ = heap.Init
    events := [][2]int{}
    for _, emp := range schedule {
        for _, interval := range emp {
            events = append(events, [2]int{interval.Start, 1})
            events = append(events, [2]int{interval.End, -1})
        }
    }
    sort.Slice(events, func(i, j int) bool {
        return events[i][0] < events[j][0]
    })

    res := []*Interval{}
    active := 0
    prevTime := -1
    for _, e := range events {
        time, delta := e[0], e[1]
        if active == 0 && prevTime != -1 && time > prevTime {
            res = append(res, &Interval{Start: prevTime, End: time})
        }
        active += delta
        if active == 0 {
            prevTime = time
        }
    }

    return res
}
```

```kotlin
/**
 * Definition of Interval:
 * class Interval(var start: Int, var end: Int) {}
 */

class Solution {
    fun employeeFreeTime(schedule: List<List<Interval>>): List<Interval> {
        val events = mutableListOf<IntArray>()
        for (emp in schedule) {
            for (interval in emp) {
                events.add(intArrayOf(interval.start, 1))
                events.add(intArrayOf(interval.end, -1))
            }
        }
        events.sortBy { it[0] }

        val res = mutableListOf<Interval>()
        var active = 0
        var prevTime = -1
        for (event in events) {
            val time = event[0]
            val delta = event[1]
            if (active == 0 && prevTime != -1 && time > prevTime) {
                res.add(Interval(prevTime, time))
            }
            active += delta
            if (active == 0) {
                prevTime = time
            }
        }

        return res
    }
}
```

```swift
/**
 * Definition of Interval:
 * class Interval {
 *     var start: Int
 *     var end: Int
 *     init(_ start: Int, _ end: Int) {
 *         self.start = start
 *         self.end = end
 *     }
 * }
 */

class Solution {
    func employeeFreeTime(_ schedule: [[Interval]]) -> [Interval] {
        var events: [(Int, Int)] = []
        for emp in schedule {
            for interval in emp {
                events.append((interval.start, 1))
                events.append((interval.end, -1))
            }
        }
        events.sort { $0.0 < $1.0 }

        var res: [Interval] = []
        var active = 0
        var prevTime = -1
        for (time, delta) in events {
            if active == 0 && prevTime != -1 && time > prevTime {
                res.append(Interval(prevTime, time))
            }
            active += delta
            if active == 0 {
                prevTime = time
            }
        }

        return res
    }
}
```

```rust
/**
 * Definition of Interval:
 * #[derive(Debug, Clone)]
 * pub struct Interval {
 *     pub start: i32,
 *     pub end: i32,
 * }
 *
 * impl Interval {
 *     pub fn new(start: i32, end: i32) -> Self {
 *         Interval { start, end }
 *     }
 * }
 */

impl Solution {
    pub fn employee_free_time(schedule: Vec<Vec<Interval>>) -> Vec<Interval> {
        let mut events = Vec::new();
        for emp in schedule {
            for interval in emp {
                events.push((interval.start, 1));
                events.push((interval.end, -1));
            }
        }
        events.sort_unstable_by_key(|e| e.0);

        let mut res = Vec::new();
        let mut active = 0;
        let mut prev_time = -1;
        for (time, delta) in events {
            if active == 0 && prev_time != -1 && time > prev_time {
                res.push(Interval::new(prev_time, time));
            }
            active += delta;
            if active == 0 {
                prev_time = time;
            }
        }

        res
    }
}
```

```typescript
/**
 * // Definition for an Interval.
 * function Interval(start, end) {
 *    this.start = start;
 *    this.end = end;
 * };
 */

class Solution {
    /**
     * @param {Interval[][]} schedule
     * @return {Interval[]}
     */
    employeeFreeTime(schedule: Interval[][]): Interval[] {
        const events: [number, number][] = [];
        for (const emp of schedule) {
            for (const interval of emp) {
                events.push([interval.start, 1]);
                events.push([interval.end, -1]);
            }
        }
        events.sort((a, b) => a[0] - b[0]);

        const res: Interval[] = [];
        let active = 0;
        let prevTime = -1;
        for (const [time, delta] of events) {
            if (active === 0 && prevTime !== -1 && time > prevTime) {
                res.push(new Interval(prevTime, time));
            }
            active += delta;
            if (active === 0) {
                prevTime = time;
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(N \log N)$
- Space complexity: $O(N)$

> Where $N$ is the total number of intervals across all employees.

---

## 3. Min-Heap (K-Way Merge)

### Intuition

Both previous approaches sort all $N$ intervals from scratch, ignoring a crucial guarantee in the problem statement: **each employee's schedule is already sorted**.

Instead of sorting everything at once, we can merge the $k$ sorted lists on the fly using a min-heap of size $k$ (one active interval per employee). At every step, we pop the interval with the earliest `start` time, compare it against `prevEnd` to detect any gap, update `prevEnd`, and push the next interval from that same employee into the heap. This improves the time complexity from $O(N \log N)$ to $O(N \log k)$ and reduces auxiliary space from $O(N)$ to $O(k)$.

### Algorithm

1. Initialize a min-heap ordered by interval `start` time, and set `prevEnd` to the smallest `start` time among the first intervals of all employees.
2. Push `(schedule[i][0].start, i, 0)` into the min-heap for each employee `i`.
3. While the min-heap is not empty:
    - Pop the earliest entry `(start, empId, jobIdx)`.
    - Let `interval = schedule[empId][jobIdx]`.
    - If `prevEnd < interval.start`, append `Interval(prevEnd, interval.start)` to `res`.
    - Update `prevEnd = max(prevEnd, interval.end)`.
    - If `jobIdx + 1 < len(schedule[empId])`, push `(schedule[empId][jobIdx + 1].start, empId, jobIdx + 1)` into the heap.
4. Return `res`.

::tabs-start

```python
"""
# Definition for an Interval.
class Interval:
    def __init__(self, start: int = None, end: int = None):
        self.start = start
        self.end = end
"""

class Solution:
    def employeeFreeTime(self, schedule: '[[Interval]]') -> '[Interval]':
        minHeap = [(emp[0].start, empId, 0) for empId, emp in enumerate(schedule)]
        heapq.heapify(minHeap)

        res = []
        prevEnd = minHeap[0][0]
        while minHeap:
            start, empId, jobIdx = heapq.heappop(minHeap)
            if prevEnd < start:
                res.append(Interval(prevEnd, start))
            prevEnd = max(prevEnd, schedule[empId][jobIdx].end)
            if jobIdx + 1 < len(schedule[empId]):
                nextStart = schedule[empId][jobIdx + 1].start
                heapq.heappush(minHeap, (nextStart, empId, jobIdx + 1))

        return res
```

```java
/*
// Definition for an Interval.
class Interval {
    public int start;
    public int end;

    public Interval() {}

    public Interval(int _start, int _end) {
        start = _start;
        end = _end;
    }
};
*/

class Solution {
    public List<Interval> employeeFreeTime(List<List<Interval>> schedule) {
        PriorityQueue<int[]> minHeap = new PriorityQueue<>(
            (a, b) -> Integer.compare(
                schedule.get(a[0]).get(a[1]).start,
                schedule.get(b[0]).get(b[1]).start
            )
        );

        int prevEnd = Integer.MAX_VALUE;
        for (int i = 0; i < schedule.size(); i++) {
            minHeap.offer(new int[]{i, 0});
            prevEnd = Math.min(prevEnd, schedule.get(i).get(0).start);
        }

        List<Interval> res = new ArrayList<>();
        while (!minHeap.isEmpty()) {
            int[] entry = minHeap.poll();
            int empId = entry[0], jobIdx = entry[1];
            Interval interval = schedule.get(empId).get(jobIdx);

            if (prevEnd < interval.start) {
                res.add(new Interval(prevEnd, interval.start));
            }
            prevEnd = Math.max(prevEnd, interval.end);

            if (jobIdx + 1 < schedule.get(empId).size()) {
                minHeap.offer(new int[]{empId, jobIdx + 1});
            }
        }

        return res;
    }
}
```

```cpp
/*
// Definition for an Interval.
class Interval {
public:
    int start;
    int end;

    Interval() {}

    Interval(int _start, int _end) {
        start = _start;
        end = _end;
    }
};
*/

class Solution {
public:
    vector<Interval> employeeFreeTime(vector<vector<Interval>> schedule) {
        using Entry = tuple<int, int, int>;
        priority_queue<Entry, vector<Entry>, greater<Entry>> minHeap;

        int prevEnd = INT_MAX;
        for (int i = 0; i < (int)schedule.size(); i++) {
            minHeap.push({schedule[i][0].start, i, 0});
            prevEnd = min(prevEnd, schedule[i][0].start);
        }

        vector<Interval> res;
        while (!minHeap.empty()) {
            auto [start, empId, jobIdx] = minHeap.top();
            minHeap.pop();

            if (prevEnd < start) {
                res.push_back(Interval(prevEnd, start));
            }
            prevEnd = max(prevEnd, schedule[empId][jobIdx].end);

            if (jobIdx + 1 < (int)schedule[empId].size()) {
                minHeap.push({schedule[empId][jobIdx + 1].start, empId, jobIdx + 1});
            }
        }

        return res;
    }
};
```

```javascript
/**
 * // Definition for an Interval.
 * function Interval(start, end) {
 *    this.start = start;
 *    this.end = end;
 * };
 */

class Solution {
    /**
     * @param {Interval[][]} schedule
     * @return {Interval[]}
     */
    employeeFreeTime(schedule) {
        const minHeap = new MinPriorityQueue((entry) => entry[0]);
        let prevEnd = Infinity;

        for (let i = 0; i < schedule.length; i++) {
            minHeap.enqueue([schedule[i][0].start, i, 0]);
            prevEnd = Math.min(prevEnd, schedule[i][0].start);
        }

        const res = [];
        while (minHeap.size() > 0) {
            const [start, empId, jobIdx] = minHeap.dequeue();
            if (prevEnd < start) {
                res.push(new Interval(prevEnd, start));
            }
            prevEnd = Math.max(prevEnd, schedule[empId][jobIdx].end);

            if (jobIdx + 1 < schedule[empId].length) {
                minHeap.enqueue([
                    schedule[empId][jobIdx + 1].start,
                    empId,
                    jobIdx + 1,
                ]);
            }
        }

        return res;
    }
}
```

```csharp
/*
// Definition for an Interval.
public class Interval {
    public int start, end;
    public Interval(int start, int end) {
        this.start = start;
        this.end = end;
    }
}
*/

public class Solution {
    public List<Interval> EmployeeFreeTime(List<List<Interval>> schedule) {
        PriorityQueue<int[], int> minHeap = new PriorityQueue<int[], int>();
        int prevEnd = int.MaxValue;

        for (int i = 0; i < schedule.Count; i++) {
            minHeap.Enqueue(new int[] { i, 0 }, schedule[i][0].start);
            prevEnd = Math.Min(prevEnd, schedule[i][0].start);
        }

        List<Interval> res = new List<Interval>();
        while (minHeap.Count > 0) {
            int[] entry = minHeap.Dequeue();
            int empId = entry[0], jobIdx = entry[1];
            Interval interval = schedule[empId][jobIdx];

            if (prevEnd < interval.start) {
                res.Add(new Interval(prevEnd, interval.start));
            }
            prevEnd = Math.Max(prevEnd, interval.end);

            if (jobIdx + 1 < schedule[empId].Count) {
                minHeap.Enqueue(
                    new int[] { empId, jobIdx + 1 },
                    schedule[empId][jobIdx + 1].start
                );
            }
        }

        return res;
    }
}
```

```go
/**
 * Definition for an Interval.
 * type Interval struct {
 *     Start int
 *     End   int
 * }
 */

type intervalHeap struct {
    data     [][2]int
    schedule [][]*Interval
}

func (h intervalHeap) Len() int { return len(h.data) }
func (h intervalHeap) Less(i, j int) bool {
    a, b := h.data[i], h.data[j]
    return h.schedule[a[0]][a[1]].Start < h.schedule[b[0]][b[1]].Start
}
func (h intervalHeap) Swap(i, j int) { h.data[i], h.data[j] = h.data[j], h.data[i] }
func (h *intervalHeap) Push(x interface{}) {
    h.data = append(h.data, x.([2]int))
}
func (h *intervalHeap) Pop() interface{} {
    old := h.data
    n := len(old)
    item := old[n-1]
    h.data = old[:n-1]
    return item
}

func employeeFreeTime(schedule [][]*Interval) []*Interval {
    h := &intervalHeap{schedule: schedule}
    prevEnd := math.MaxInt32

    for i := range schedule {
        heap.Push(h, [2]int{i, 0})
        if schedule[i][0].Start < prevEnd {
            prevEnd = schedule[i][0].Start
        }
    }

    res := []*Interval{}
    for h.Len() > 0 {
        entry := heap.Pop(h).([2]int)
        empId, jobIdx := entry[0], entry[1]
        interval := schedule[empId][jobIdx]

        if prevEnd < interval.Start {
            res = append(res, &Interval{Start: prevEnd, End: interval.Start})
        }
        if interval.End > prevEnd {
            prevEnd = interval.End
        }

        if jobIdx+1 < len(schedule[empId]) {
            heap.Push(h, [2]int{empId, jobIdx + 1})
        }
    }

    return res
}
```

```kotlin
/**
 * Definition of Interval:
 * class Interval(var start: Int, var end: Int) {}
 */

class Solution {
    fun employeeFreeTime(schedule: List<List<Interval>>): List<Interval> {
        val minHeap = PriorityQueue<IntArray> { a, b ->
            schedule[a[0]][a[1]].start.compareTo(schedule[b[0]][b[1]].start)
        }
        var prevEnd = Int.MAX_VALUE

        for (i in schedule.indices) {
            minHeap.offer(intArrayOf(i, 0))
            prevEnd = minOf(prevEnd, schedule[i][0].start)
        }

        val res = mutableListOf<Interval>()
        while (minHeap.isNotEmpty()) {
            val entry = minHeap.poll()
            val empId = entry[0]
            val jobIdx = entry[1]
            val interval = schedule[empId][jobIdx]

            if (prevEnd < interval.start) {
                res.add(Interval(prevEnd, interval.start))
            }
            prevEnd = maxOf(prevEnd, interval.end)

            if (jobIdx + 1 < schedule[empId].size) {
                minHeap.offer(intArrayOf(empId, jobIdx + 1))
            }
        }

        return res
    }
}
```

```swift
/**
 * Definition of Interval:
 * class Interval {
 *     var start: Int
 *     var end: Int
 *     init(_ start: Int, _ end: Int) {
 *         self.start = start
 *         self.end = end
 *     }
 * }
 */

class Solution {
    func employeeFreeTime(_ schedule: [[Interval]]) -> [Interval] {
        var heap: [(Int, Int, Int)] = []

        func push(_ val: (Int, Int, Int)) {
            heap.append(val)
            var i = heap.count - 1
            while i > 0 {
                let p = (i - 1) / 2
                if heap[i].0 < heap[p].0 {
                    heap.swapAt(i, p)
                    i = p
                } else {
                    break
                }
            }
        }

        func pop() -> (Int, Int, Int) {
            let top = heap[0]
            let last = heap.removeLast()
            if !heap.isEmpty {
                heap[0] = last
                var i = 0
                let n = heap.count
                while true {
                    let l = 2 * i + 1
                    let r = 2 * i + 2
                    var smallest = i
                    if l < n && heap[l].0 < heap[smallest].0 { smallest = l }
                    if r < n && heap[r].0 < heap[smallest].0 { smallest = r }
                    if smallest == i { break }
                    heap.swapAt(i, smallest)
                    i = smallest
                }
            }
            return top
        }

        var prevEnd = Int.max
        for i in 0..<schedule.count {
            push((schedule[i][0].start, i, 0))
            prevEnd = min(prevEnd, schedule[i][0].start)
        }

        var res: [Interval] = []
        while !heap.isEmpty {
            let (start, empId, jobIdx) = pop()
            if prevEnd < start {
                res.append(Interval(prevEnd, start))
            }
            prevEnd = max(prevEnd, schedule[empId][jobIdx].end)

            if jobIdx + 1 < schedule[empId].count {
                push((schedule[empId][jobIdx + 1].start, empId, jobIdx + 1))
            }
        }

        return res
    }
}
```

```rust
/**
 * Definition of Interval:
 * #[derive(Debug, Clone)]
 * pub struct Interval {
 *     pub start: i32,
 *     pub end: i32,
 * }
 *
 * impl Interval {
 *     pub fn new(start: i32, end: i32) -> Self {
 *         Interval { start, end }
 *     }
 * }
 */

use std::cmp::Reverse;
use std::collections::BinaryHeap;

impl Solution {
    pub fn employee_free_time(schedule: Vec<Vec<Interval>>) -> Vec<Interval> {
        let mut min_heap: BinaryHeap<Reverse<(i32, usize, usize)>> = BinaryHeap::new();
        let mut prev_end = i32::MAX;

        for (i, emp) in schedule.iter().enumerate() {
            min_heap.push(Reverse((emp[0].start, i, 0)));
            prev_end = prev_end.min(emp[0].start);
        }

        let mut res = Vec::new();
        while let Some(Reverse((start, emp_id, job_idx))) = min_heap.pop() {
            if prev_end < start {
                res.push(Interval::new(prev_end, start));
            }
            prev_end = prev_end.max(schedule[emp_id][job_idx].end);

            if job_idx + 1 < schedule[emp_id].len() {
                min_heap.push(Reverse((
                    schedule[emp_id][job_idx + 1].start,
                    emp_id,
                    job_idx + 1,
                )));
            }
        }

        res
    }
}
```

```typescript
/**
 * // Definition for an Interval.
 * function Interval(start, end) {
 *    this.start = start;
 *    this.end = end;
 * };
 */

class Solution {
    /**
     * @param {Interval[][]} schedule
     * @return {Interval[]}
     */
    employeeFreeTime(schedule: Interval[][]): Interval[] {
        const minHeap = new MinPriorityQueue((entry: number[]) => entry[0]);
        let prevEnd = Infinity;

        for (let i = 0; i < schedule.length; i++) {
            minHeap.enqueue([schedule[i][0].start, i, 0]);
            prevEnd = Math.min(prevEnd, schedule[i][0].start);
        }

        const res: Interval[] = [];
        while (minHeap.size() > 0) {
            const [start, empId, jobIdx] = minHeap.dequeue();
            if (prevEnd < start) {
                res.push(new Interval(prevEnd, start));
            }
            prevEnd = Math.max(prevEnd, schedule[empId][jobIdx].end);

            if (jobIdx + 1 < schedule[empId].length) {
                minHeap.enqueue([
                    schedule[empId][jobIdx + 1].start,
                    empId,
                    jobIdx + 1,
                ]);
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(N \log k)$
- Space complexity: $O(k)$

> Where $N$ is the total number of intervals across all employees and $k$ is the number of employees.

---

## Common Pitfalls

### Including Zero-Length Intervals

Intervals that touch at an endpoint (such as `[1, 3]` and `[3, 5]`) leave no positive-length gap between them. Always use a strict inequality (`interval.start > prevEnd` or `time > prevTime`) so zero-length intervals like `[3, 3]` are excluded from the output.

### Initializing `prevEnd` to `0` Instead of the Earliest Start Time

If all employees start working after time `0` (for example, at time `1`), initializing `prevEnd = 0` falsely emits `[0, 1]` as a finite common free-time interval, even though `[-inf, 1]` is unbounded and must be discarded. Initialize `prevEnd` using the earliest interval's start or end time instead.

### Failing to Keep the Maximum `prevEnd`

When a short interval is completely contained inside an earlier longer interval (such as `[1, 10]` followed by `[2, 5]`), assigning `prevEnd = interval.end` shrinks the merged busy boundary and creates phantom free-time gaps. Always update with `prevEnd = max(prevEnd, interval.end)`.
