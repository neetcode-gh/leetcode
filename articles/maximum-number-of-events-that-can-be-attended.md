## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Greedy Algorithms** - Deciding which event deserves a day by looking at which one runs out of time first
- **Sorting** - Ordering events by start day or end day so a single pass can process them
- **Heap / Priority Queue** - Always retrieving the smallest end day among the events that are currently available

---

## 1. Greedy (Sort by End Day and Scan for a Free Day)

### Intuition

Sort the events by end day so we handle the earliest deadline first. Give each event the earliest free day in its range `[start, end]`. If every day in the range is already taken, skip the event. A boolean array tracks which days are taken.

To see why this works, consider an optimal schedule that agrees with the choices so far. Suppose it puts the current event on a later day. We can move it to the earliest free day. If another event occupies that day in the optimal schedule, swap the two events. The other event has already started and its deadline is at least as late as the current event's, so it can use the later day. If the schedule omits the current event entirely, putting it on the chosen day displaces at most one event. Either way, we can keep the greedy choice without reducing the number of events attended.

### Algorithm

1. Sort `events` by end day.
2. Create a boolean array `used` that covers every possible day.
3. Initialize `res = 0`.
4. For each event `[start, end]`:
    - For each day `d` from `start` to `end`:
        - If `used[d]` is false, mark it as used, increment `res`, and stop scanning this event.
5. Return `res`.

::tabs-start

```python
class Solution:
    def maxEvents(self, events: List[List[int]]) -> int:
        events.sort(key=lambda e: e[1])
        used = [False] * 100002
        res = 0

        for start, end in events:
            for d in range(start, end + 1):
                if not used[d]:
                    used[d] = True
                    res += 1
                    break

        return res
```

```java
public class Solution {
    public int maxEvents(int[][] events) {
        Arrays.sort(events, (a, b) -> Integer.compare(a[1], b[1]));
        boolean[] used = new boolean[100002];
        int res = 0;

        for (int[] event : events) {
            for (int d = event[0]; d <= event[1]; d++) {
                if (!used[d]) {
                    used[d] = true;
                    res++;
                    break;
                }
            }
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int maxEvents(vector<vector<int>>& events) {
        sort(events.begin(), events.end(), [](const vector<int>& a, const vector<int>& b) {
            return a[1] < b[1];
        });
        vector<bool> used(100002, false);
        int res = 0;

        for (auto& event : events) {
            for (int d = event[0]; d <= event[1]; d++) {
                if (!used[d]) {
                    used[d] = true;
                    res++;
                    break;
                }
            }
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} events
     * @return {number}
     */
    maxEvents(events) {
        events.sort((a, b) => a[1] - b[1]);
        const used = new Array(100002).fill(false);
        let res = 0;

        for (const [start, end] of events) {
            for (let d = start; d <= end; d++) {
                if (!used[d]) {
                    used[d] = true;
                    res++;
                    break;
                }
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int MaxEvents(int[][] events) {
        Array.Sort(events, (a, b) => a[1].CompareTo(b[1]));
        bool[] used = new bool[100002];
        int res = 0;

        foreach (int[] e in events) {
            for (int d = e[0]; d <= e[1]; d++) {
                if (!used[d]) {
                    used[d] = true;
                    res++;
                    break;
                }
            }
        }

        return res;
    }
}
```

```go
func maxEvents(events [][]int) int {
    sort.Slice(events, func(i, j int) bool {
        return events[i][1] < events[j][1]
    })
    used := make([]bool, 100002)
    res := 0

    for _, event := range events {
        for d := event[0]; d <= event[1]; d++ {
            if !used[d] {
                used[d] = true
                res++
                break
            }
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun maxEvents(events: Array<IntArray>): Int {
        events.sortBy { it[1] }
        val used = BooleanArray(100002)
        var res = 0

        for (event in events) {
            for (d in event[0]..event[1]) {
                if (!used[d]) {
                    used[d] = true
                    res++
                    break
                }
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func maxEvents(_ events: [[Int]]) -> Int {
        let sortedEvents = events.sorted { $0[1] < $1[1] }
        var used = Array(repeating: false, count: 100002)
        var res = 0

        for event in sortedEvents {
            for d in event[0]...event[1] {
                if !used[d] {
                    used[d] = true
                    res += 1
                    break
                }
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn max_events(mut events: Vec<Vec<i32>>) -> i32 {
        events.sort_by_key(|e| e[1]);
        let mut used = vec![false; 100002];
        let mut res = 0;

        for event in &events {
            for d in event[0]..=event[1] {
                if !used[d as usize] {
                    used[d as usize] = true;
                    res += 1;
                    break;
                }
            }
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} events
     * @return {number}
     */
    maxEvents(events: number[][]): number {
        events.sort((a, b) => a[1] - b[1]);
        const used: boolean[] = new Array(100002).fill(false);
        let res = 0;

        for (const [start, end] of events) {
            for (let d = start; d <= end; d++) {
                if (!used[d]) {
                    used[d] = true;
                    res++;
                    break;
                }
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n + n \cdot D)$
- Space complexity: $O(D + n)$

> Where $n$ is the number of events and $D = 10^5$ is the maximum allowed day. The `used` array covers the full calendar even when all events end early. Sorting can use another $O(n)$ space, for example when Swift creates a sorted copy.

---

## 2. Greedy (Sort by Start Day and Min-Heap of End Days)

### Intuition

Walk through the days in order. On each day, among all events that have already started and not yet ended, attend the one that ends soonest. Attending any other would risk letting that urgent event expire for no benefit.

A min-heap of end days gives us the most urgent event in $O(\log n)$. Sorting by start day lets us add events to the heap exactly when they become available. When the heap is empty, we jump straight to the start day of the next event instead of stepping through empty days. After we use a day, any event on the heap whose end day is before the new day has expired, so we discard it.

### Algorithm

1. Sort `events` by start day.
2. Set `i = 0`, `day = 0`, and `res = 0`, and create an empty min-heap of end days.
3. While there are unprocessed events or the heap is not empty:
    - If the heap is empty, set `day` to the start day of `events[i]`.
    - Push the end day of every event with start day `<= day` into the heap, advancing `i`.
    - Pop the smallest end day from the heap (attend that event), increment `res`, and increment `day`.
    - Pop from the heap while its smallest end day is less than `day`, since those events can no longer be attended.
4. Return `res`.

::tabs-start

```python
class Solution:
    def maxEvents(self, events: List[List[int]]) -> int:
        events.sort()
        min_heap = []
        i, n = 0, len(events)
        day = res = 0

        while i < n or min_heap:
            if not min_heap:
                day = events[i][0]

            while i < n and events[i][0] <= day:
                heapq.heappush(min_heap, events[i][1])
                i += 1

            heapq.heappop(min_heap)
            res += 1
            day += 1

            while min_heap and min_heap[0] < day:
                heapq.heappop(min_heap)

        return res
```

```java
public class Solution {
    public int maxEvents(int[][] events) {
        Arrays.sort(events, (a, b) -> Integer.compare(a[0], b[0]));
        PriorityQueue<Integer> minHeap = new PriorityQueue<>();
        int n = events.length;
        int i = 0, day = 0, res = 0;

        while (i < n || !minHeap.isEmpty()) {
            if (minHeap.isEmpty()) {
                day = events[i][0];
            }

            while (i < n && events[i][0] <= day) {
                minHeap.offer(events[i][1]);
                i++;
            }

            minHeap.poll();
            res++;
            day++;

            while (!minHeap.isEmpty() && minHeap.peek() < day) {
                minHeap.poll();
            }
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int maxEvents(vector<vector<int>>& events) {
        sort(events.begin(), events.end());
        priority_queue<int, vector<int>, greater<int>> minHeap;
        int n = events.size();
        int i = 0, day = 0, res = 0;

        while (i < n || !minHeap.empty()) {
            if (minHeap.empty()) {
                day = events[i][0];
            }

            while (i < n && events[i][0] <= day) {
                minHeap.push(events[i][1]);
                i++;
            }

            minHeap.pop();
            res++;
            day++;

            while (!minHeap.empty() && minHeap.top() < day) {
                minHeap.pop();
            }
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} events
     * @return {number}
     */
    maxEvents(events) {
        events.sort((a, b) => a[0] - b[0]);
        const minHeap = new MinPriorityQueue();
        const n = events.length;
        let i = 0, day = 0, res = 0;

        while (i < n || minHeap.size() > 0) {
            if (minHeap.size() === 0) {
                day = events[i][0];
            }

            while (i < n && events[i][0] <= day) {
                minHeap.push(events[i][1]);
                i++;
            }

            minHeap.pop();
            res++;
            day++;

            while (minHeap.size() > 0 && minHeap.front() < day) {
                minHeap.pop();
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int MaxEvents(int[][] events) {
        Array.Sort(events, (a, b) => a[0].CompareTo(b[0]));
        PriorityQueue<int, int> minHeap = new PriorityQueue<int, int>();
        int n = events.Length;
        int i = 0, day = 0, res = 0;

        while (i < n || minHeap.Count > 0) {
            if (minHeap.Count == 0) {
                day = events[i][0];
            }

            while (i < n && events[i][0] <= day) {
                minHeap.Enqueue(events[i][1], events[i][1]);
                i++;
            }

            minHeap.Dequeue();
            res++;
            day++;

            while (minHeap.Count > 0 && minHeap.Peek() < day) {
                minHeap.Dequeue();
            }
        }

        return res;
    }
}
```

```go
type IntHeap []int

func (h IntHeap) Len() int           { return len(h) }
func (h IntHeap) Less(i, j int) bool { return h[i] < h[j] }
func (h IntHeap) Swap(i, j int)      { h[i], h[j] = h[j], h[i] }
func (h *IntHeap) Push(x interface{}) {
    *h = append(*h, x.(int))
}
func (h *IntHeap) Pop() interface{} {
    old := *h
    n := len(old)
    x := old[n-1]
    *h = old[:n-1]
    return x
}

func maxEvents(events [][]int) int {
    sort.Slice(events, func(i, j int) bool {
        return events[i][0] < events[j][0]
    })
    minHeap := &IntHeap{}
    n := len(events)
    i, day, res := 0, 0, 0

    for i < n || minHeap.Len() > 0 {
        if minHeap.Len() == 0 {
            day = events[i][0]
        }

        for i < n && events[i][0] <= day {
            heap.Push(minHeap, events[i][1])
            i++
        }

        heap.Pop(minHeap)
        res++
        day++

        for minHeap.Len() > 0 && (*minHeap)[0] < day {
            heap.Pop(minHeap)
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun maxEvents(events: Array<IntArray>): Int {
        events.sortBy { it[0] }
        val minHeap = PriorityQueue<Int>()
        val n = events.size
        var i = 0
        var day = 0
        var res = 0

        while (i < n || minHeap.isNotEmpty()) {
            if (minHeap.isEmpty()) {
                day = events[i][0]
            }

            while (i < n && events[i][0] <= day) {
                minHeap.offer(events[i][1])
                i++
            }

            minHeap.poll()
            res++
            day++

            while (minHeap.isNotEmpty() && minHeap.peek() < day) {
                minHeap.poll()
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func maxEvents(_ events: [[Int]]) -> Int {
        let sortedEvents = events.sorted { $0[0] < $1[0] }
        var minHeap = Heap<Int>()
        let n = sortedEvents.count
        var i = 0
        var day = 0
        var res = 0

        while i < n || !minHeap.isEmpty {
            if minHeap.isEmpty {
                day = sortedEvents[i][0]
            }

            while i < n && sortedEvents[i][0] <= day {
                minHeap.insert(sortedEvents[i][1])
                i += 1
            }

            minHeap.removeMin()
            res += 1
            day += 1

            while let earliest = minHeap.min, earliest < day {
                minHeap.removeMin()
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn max_events(mut events: Vec<Vec<i32>>) -> i32 {
        events.sort_unstable_by_key(|e| e[0]);
        let mut min_heap = BinaryHeap::new();
        let n = events.len();
        let (mut i, mut day, mut res) = (0, 0, 0);

        while i < n || !min_heap.is_empty() {
            if min_heap.is_empty() {
                day = events[i][0];
            }

            while i < n && events[i][0] <= day {
                min_heap.push(Reverse(events[i][1]));
                i += 1;
            }

            min_heap.pop();
            res += 1;
            day += 1;

            while let Some(&Reverse(end)) = min_heap.peek() {
                if end >= day {
                    break;
                }
                min_heap.pop();
            }
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} events
     * @return {number}
     */
    maxEvents(events: number[][]): number {
        events.sort((a, b) => a[0] - b[0]);
        const minHeap = new MinPriorityQueue<number>();
        const n = events.length;
        let i = 0, day = 0, res = 0;

        while (i < n || minHeap.size() > 0) {
            if (minHeap.size() === 0) {
                day = events[i][0];
            }

            while (i < n && events[i][0] <= day) {
                minHeap.push(events[i][1]);
                i++;
            }

            minHeap.pop();
            res++;
            day++;

            while (minHeap.size() > 0 && minHeap.front() < day) {
                minHeap.pop();
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n)$
- Space complexity: $O(n)$

> Where $n$ is the number of events.

---

## Common Pitfalls

### Choosing the Wrong Event for a Day

Picking the event that starts first, or the one that ends last, can waste days. On any day, the event that ends soonest is the one with the least time left, so it is the one to attend. Only the smallest end day matters, which is why a min-heap on end days works.

### Forgetting to Drop Expired Events

An event stays in the heap after its end day has passed unless you remove it. If you attend such an event, you count a day that does not exist for it. After advancing the day, pop every heap entry whose end day is smaller than the new day.

### Stepping Through Every Empty Day

If the heap is empty and the next event starts far in the future, advancing one day at a time is wasted work, and forgetting to move forward at all causes an infinite loop. Jump `day` directly to the next event's start day when nothing is available.
