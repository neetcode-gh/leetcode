## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Sorting** - Ordering intervals or timeline events so overlaps can be resolved in a single pass
- **Intervals** - Understanding how closed intervals `[start, end]` overlap and merge
- **Line Sweep Algorithm** - Tracking the number of active intervals across sorted start and end events

---

## 1. Line Sweep

### Intuition

Since `days` can be as large as $10^9$, checking each day individually would be far too slow. Instead, we only care about the days where meetings start or stop.

Each meeting `[start, end]` covers every integer day from `start` through `end` inclusive, so it increases the number of active meetings by `+1` on day `start` and decreases it by `-1` on day `end + 1`. If we sort all such events chronologically and sweep across them while maintaining the count of `active` meetings, any gap before an event while `active == 0` consists entirely of free days. After all events finish, any remaining days from the last event through `days` are also free.

### Algorithm

1. Create an `events` list. For each meeting `[start, end]`, append `(start, 1)` and `(end + 1, -1)`.
2. Sort `events` by day in ascending order.
3. Initialize `active = 0`, `prevDay = 1`, and `freeDays = 0`.
4. For each `(day, delta)` in `events`:
    - If `active == 0`, add `day - prevDay` to `freeDays`.
    - Update `active += delta` and `prevDay = day`.
5. Add the remaining tail `days - prevDay + 1` to `freeDays` and return `freeDays`.

::tabs-start

```python
class Solution:
    def countDays(self, days: int, meetings: List[List[int]]) -> int:
        events = []
        for start, end in meetings:
            events.append((start, 1))
            events.append((end + 1, -1))
        events.sort()

        active = 0
        prevDay = 1
        freeDays = 0
        for day, delta in events:
            if active == 0:
                freeDays += day - prevDay
            active += delta
            prevDay = day

        return freeDays + days - prevDay + 1
```

```java
class Solution {
    public int countDays(int days, int[][] meetings) {
        int n = meetings.length;
        int[][] events = new int[2 * n][2];
        for (int i = 0; i < n; i++) {
            events[2 * i][0] = meetings[i][0];
            events[2 * i][1] = 1;
            events[2 * i + 1][0] = meetings[i][1] + 1;
            events[2 * i + 1][1] = -1;
        }
        Arrays.sort(events, (a, b) -> Integer.compare(a[0], b[0]));

        int active = 0;
        int prevDay = 1;
        int freeDays = 0;
        for (int[] event : events) {
            int day = event[0];
            int delta = event[1];
            if (active == 0) {
                freeDays += day - prevDay;
            }
            active += delta;
            prevDay = day;
        }

        return freeDays + days - prevDay + 1;
    }
}
```

```cpp
class Solution {
public:
    int countDays(int days, vector<vector<int>>& meetings) {
        vector<pair<int, int>> events;
        events.reserve(meetings.size() * 2);
        for (const auto& meeting : meetings) {
            events.push_back({meeting[0], 1});
            events.push_back({meeting[1] + 1, -1});
        }
        sort(events.begin(), events.end());

        int active = 0;
        int prevDay = 1;
        int freeDays = 0;
        for (const auto& [day, delta] : events) {
            if (active == 0) {
                freeDays += day - prevDay;
            }
            active += delta;
            prevDay = day;
        }

        return freeDays + days - prevDay + 1;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} days
     * @param {number[][]} meetings
     * @return {number}
     */
    countDays(days, meetings) {
        const events = [];
        for (const [start, end] of meetings) {
            events.push([start, 1]);
            events.push([end + 1, -1]);
        }
        events.sort((a, b) => a[0] - b[0]);

        let active = 0;
        let prevDay = 1;
        let freeDays = 0;
        for (const [day, delta] of events) {
            if (active === 0) {
                freeDays += day - prevDay;
            }
            active += delta;
            prevDay = day;
        }

        return freeDays + days - prevDay + 1;
    }
}
```

```csharp
public class Solution {
    public int CountDays(int days, int[][] meetings) {
        int n = meetings.Length;
        int[][] events = new int[2 * n][];
        for (int i = 0; i < n; i++) {
            events[2 * i] = new int[] { meetings[i][0], 1 };
            events[2 * i + 1] = new int[] { meetings[i][1] + 1, -1 };
        }
        Array.Sort(events, (a, b) => a[0].CompareTo(b[0]));

        int active = 0;
        int prevDay = 1;
        int freeDays = 0;
        foreach (int[] e in events) {
            int day = e[0];
            int delta = e[1];
            if (active == 0) {
                freeDays += day - prevDay;
            }
            active += delta;
            prevDay = day;
        }

        return freeDays + days - prevDay + 1;
    }
}
```

```go
func countDays(days int, meetings [][]int) int {
    events := make([][2]int, 0, len(meetings)*2)
    for _, m := range meetings {
        events = append(events, [2]int{m[0], 1})
        events = append(events, [2]int{m[1] + 1, -1})
    }
    sort.Slice(events, func(i, j int) bool {
        return events[i][0] < events[j][0]
    })

    active := 0
    prevDay := 1
    freeDays := 0
    for _, e := range events {
        day, delta := e[0], e[1]
        if active == 0 {
            freeDays += day - prevDay
        }
        active += delta
        prevDay = day
    }

    return freeDays + days - prevDay + 1
}
```

```kotlin
class Solution {
    fun countDays(days: Int, meetings: Array<IntArray>): Int {
        val events = ArrayList<IntArray>(meetings.size * 2)
        for (meeting in meetings) {
            events.add(intArrayOf(meeting[0], 1))
            events.add(intArrayOf(meeting[1] + 1, -1))
        }
        events.sortBy { it[0] }

        var active = 0
        var prevDay = 1
        var freeDays = 0
        for (event in events) {
            val day = event[0]
            val delta = event[1]
            if (active == 0) {
                freeDays += day - prevDay
            }
            active += delta
            prevDay = day
        }

        return freeDays + days - prevDay + 1
    }
}
```

```swift
class Solution {
    func countDays(_ days: Int, _ meetings: [[Int]]) -> Int {
        var events: [(Int, Int)] = []
        events.reserveCapacity(meetings.count * 2)
        for meeting in meetings {
            events.append((meeting[0], 1))
            events.append((meeting[1] + 1, -1))
        }
        events.sort { $0.0 < $1.0 }

        var active = 0
        var prevDay = 1
        var freeDays = 0
        for (day, delta) in events {
            if active == 0 {
                freeDays += day - prevDay
            }
            active += delta
            prevDay = day
        }

        return freeDays + days - prevDay + 1
    }
}
```

```rust
impl Solution {
    pub fn count_days(days: i32, meetings: Vec<Vec<i32>>) -> i32 {
        let mut events = Vec::with_capacity(meetings.len() * 2);
        for meeting in meetings {
            events.push((meeting[0], 1));
            events.push((meeting[1] + 1, -1));
        }
        events.sort_unstable_by_key(|e| e.0);

        let mut active = 0;
        let mut prev_day = 1;
        let mut free_days = 0;
        for (day, delta) in events {
            if active == 0 {
                free_days += day - prev_day;
            }
            active += delta;
            prev_day = day;
        }

        free_days + days - prev_day + 1
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} days
     * @param {number[][]} meetings
     * @return {number}
     */
    countDays(days: number, meetings: number[][]): number {
        const events: [number, number][] = [];
        for (const [start, end] of meetings) {
            events.push([start, 1]);
            events.push([end + 1, -1]);
        }
        events.sort((a, b) => a[0] - b[0]);

        let active = 0;
        let prevDay = 1;
        let freeDays = 0;
        for (const [day, delta] of events) {
            if (active === 0) {
                freeDays += day - prevDay;
            }
            active += delta;
            prevDay = day;
        }

        return freeDays + days - prevDay + 1;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n)$
- Space complexity: $O(n)$

> Where $n$ is the number of meetings.

---

## 2. Sorting

### Intuition

Instead of creating separate start and end events, we can sort the `meetings` directly by their start day. As we scan through the sorted meetings, we only need to maintain a single variable `latestEnd`: the furthest day covered by any meeting seen so far.

If the next meeting starts strictly after `latestEnd + 1`, then every day strictly between `latestEnd` and `start` is free, contributing `start - latestEnd - 1` free days. Whether or not there was a gap, we extend `latestEnd = max(latestEnd, end)`. Once all meetings are processed, every day after `latestEnd` through `days` is also free.

### Algorithm

1. Sort `meetings` by their start day in ascending order.
2. Initialize `latestEnd = 0` and `freeDays = 0`.
3. For each `[start, end]` in `meetings`:
    - If `start > latestEnd + 1`, add `start - latestEnd - 1` to `freeDays`.
    - Update `latestEnd = max(latestEnd, end)`.
4. Add the trailing free days `days - latestEnd` to `freeDays` and return the result.

::tabs-start

```python
class Solution:
    def countDays(self, days: int, meetings: List[List[int]]) -> int:
        meetings.sort(key=lambda x: x[0])
        latestEnd = 0
        freeDays = 0

        for start, end in meetings:
            if start > latestEnd + 1:
                freeDays += start - latestEnd - 1
            latestEnd = max(latestEnd, end)

        return freeDays + days - latestEnd
```

```java
class Solution {
    public int countDays(int days, int[][] meetings) {
        Arrays.sort(meetings, (a, b) -> Integer.compare(a[0], b[0]));
        int latestEnd = 0;
        int freeDays = 0;

        for (int[] meeting : meetings) {
            int start = meeting[0];
            int end = meeting[1];
            if (start > latestEnd + 1) {
                freeDays += start - latestEnd - 1;
            }
            latestEnd = Math.max(latestEnd, end);
        }

        return freeDays + days - latestEnd;
    }
}
```

```cpp
class Solution {
public:
    int countDays(int days, vector<vector<int>>& meetings) {
        sort(meetings.begin(), meetings.end());
        int latestEnd = 0;
        int freeDays = 0;

        for (const auto& meeting : meetings) {
            int start = meeting[0];
            int end = meeting[1];
            if (start > latestEnd + 1) {
                freeDays += start - latestEnd - 1;
            }
            latestEnd = max(latestEnd, end);
        }

        return freeDays + days - latestEnd;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} days
     * @param {number[][]} meetings
     * @return {number}
     */
    countDays(days, meetings) {
        meetings.sort((a, b) => a[0] - b[0]);
        let latestEnd = 0;
        let freeDays = 0;

        for (const [start, end] of meetings) {
            if (start > latestEnd + 1) {
                freeDays += start - latestEnd - 1;
            }
            latestEnd = Math.max(latestEnd, end);
        }

        return freeDays + days - latestEnd;
    }
}
```

```csharp
public class Solution {
    public int CountDays(int days, int[][] meetings) {
        Array.Sort(meetings, (a, b) => a[0].CompareTo(b[0]));
        int latestEnd = 0;
        int freeDays = 0;

        foreach (int[] meeting in meetings) {
            int start = meeting[0];
            int end = meeting[1];
            if (start > latestEnd + 1) {
                freeDays += start - latestEnd - 1;
            }
            latestEnd = Math.Max(latestEnd, end);
        }

        return freeDays + days - latestEnd;
    }
}
```

```go
func countDays(days int, meetings [][]int) int {
    sort.Slice(meetings, func(i, j int) bool {
        return meetings[i][0] < meetings[j][0]
    })

    latestEnd := 0
    freeDays := 0
    for _, meeting := range meetings {
        start, end := meeting[0], meeting[1]
        if start > latestEnd+1 {
            freeDays += start - latestEnd - 1
        }
        if end > latestEnd {
            latestEnd = end
        }
    }

    return freeDays + days - latestEnd
}
```

```kotlin
class Solution {
    fun countDays(days: Int, meetings: Array<IntArray>): Int {
        meetings.sortBy { it[0] }
        var latestEnd = 0
        var freeDays = 0

        for (meeting in meetings) {
            val start = meeting[0]
            val end = meeting[1]
            if (start > latestEnd + 1) {
                freeDays += start - latestEnd - 1
            }
            latestEnd = maxOf(latestEnd, end)
        }

        return freeDays + days - latestEnd
    }
}
```

```swift
class Solution {
    func countDays(_ days: Int, _ meetings: [[Int]]) -> Int {
        let sorted = meetings.sorted { $0[0] < $1[0] }
        var latestEnd = 0
        var freeDays = 0

        for meeting in sorted {
            let start = meeting[0]
            let end = meeting[1]
            if start > latestEnd + 1 {
                freeDays += start - latestEnd - 1
            }
            latestEnd = max(latestEnd, end)
        }

        return freeDays + days - latestEnd
    }
}
```

```rust
impl Solution {
    pub fn count_days(days: i32, meetings: Vec<Vec<i32>>) -> i32 {
        let mut meetings = meetings;
        meetings.sort_unstable_by_key(|m| m[0]);

        let mut latest_end = 0;
        let mut free_days = 0;
        for meeting in meetings {
            let (start, end) = (meeting[0], meeting[1]);
            if start > latest_end + 1 {
                free_days += start - latest_end - 1;
            }
            latest_end = latest_end.max(end);
        }

        free_days + days - latest_end
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} days
     * @param {number[][]} meetings
     * @return {number}
     */
    countDays(days: number, meetings: number[][]): number {
        meetings.sort((a, b) => a[0] - b[0]);
        let latestEnd = 0;
        let freeDays = 0;

        for (const [start, end] of meetings) {
            if (start > latestEnd + 1) {
                freeDays += start - latestEnd - 1;
            }
            latestEnd = Math.max(latestEnd, end);
        }

        return freeDays + days - latestEnd;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n)$
- Space complexity: $O(1)$ or $O(n)$ depending on the sorting algorithm.

> Where $n$ is the number of meetings.

---

## Common Pitfalls

### Off-by-One Errors on Closed Endpoints

Because meeting intervals `[start, end]` are inclusive on both ends, adjacent intervals like `[1, 2]` and `[3, 6]` leave zero free days between them. Comparing `start > latestEnd` instead of `start > latestEnd + 1` (or adding `start - latestEnd` instead of `start - latestEnd - 1`) overcounts free days by `1` at every boundary. Similarly, in the line sweep approach, the closing event must be placed at `end + 1`, not `end`.

### Forgetting Leading or Trailing Free Days

Meetings do not necessarily start on day `1` or end on day `days`. Initializing `latestEnd = 0` automatically captures leading free days (`1` through `firstStart - 1`), and adding `days - latestEnd` after the loop accounts for trailing free days.

### Overwriting `latestEnd` Without Taking the Maximum

When a shorter meeting is nested inside an earlier longer meeting (for example, `[2, 9]` followed by `[4, 6]`), setting `latestEnd = end` directly shrinks the covered boundary back to `6` and falsely counts days `7` through `9` as free. Always update with `latestEnd = max(latestEnd, end)`.
