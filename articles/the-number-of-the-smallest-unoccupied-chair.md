## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Sorting** - Ordering arrivals or timeline events chronologically
- **Min-Heap (Priority Queue)** - Efficiently retrieving the smallest available chair and the earliest departing friend
- **Sweep Line Algorithm** - Processing arrival and departure events in chronological order with proper tie-breaking

---

## 1. Event Sweep + Min-Heap

### Intuition

We can turn every friend's stay into two discrete timeline events: a **departure** event at `leave` and an **arrival** event at `arrival`.

By sorting events by timestamp and placing departures before arrivals at the same timestamp, every chair that frees up at time `t` is returned to a single min-heap `available` before any friend arriving at time `t` picks a chair. A counter `nextChair` lazily allocates never-used chairs so we never need to pre-populate the heap.

### Algorithm

1. For each friend `i`, create two events: `(times[i][0], 1, i)` for arrival and `(times[i][1], 0, i)` for departure.
2. Sort all `2n` events by `(time, type)` ascending so departures (`0`) are processed before arrivals (`1`) at identical timestamps.
3. Maintain an empty min-heap `available`, a counter `nextChair = 0`, and an array `assigned` of size `n`.
4. Sweep through the sorted events:
    - If `type == 0` (departure), push `assigned[friend]` back into `available`.
    - If `type == 1` (arrival):
        - Pop the smallest chair from `available` if non-empty; otherwise take `nextChair` and increment `nextChair`.
        - If `friend == targetFriend`, return `chair`.
        - Record `assigned[friend] = chair`.
5. Return `-1`.

::tabs-start

```python
class Solution:
    def smallestChair(self, times: List[List[int]], targetFriend: int) -> int:
        events = []
        for i, (arrival, leave) in enumerate(times):
            events.append((arrival, 1, i))
            events.append((leave, 0, i))
        events.sort()

        available = []
        assigned = [0] * len(times)
        next_chair = 0

        for _, event_type, friend in events:
            if event_type == 0:
                heapq.heappush(available, assigned[friend])
            else:
                if available:
                    chair = heapq.heappop(available)
                else:
                    chair = next_chair
                    next_chair += 1
                if friend == targetFriend:
                    return chair
                assigned[friend] = chair

        return -1
```

```java
public class Solution {
    public int smallestChair(int[][] times, int targetFriend) {
        int n = times.length;
        int[][] events = new int[2 * n][3];
        for (int i = 0; i < n; i++) {
            events[2 * i] = new int[] { times[i][0], 1, i };
            events[2 * i + 1] = new int[] { times[i][1], 0, i };
        }

        Arrays.sort(events, (a, b) -> a[0] != b[0]
            ? Integer.compare(a[0], b[0])
            : Integer.compare(a[1], b[1]));

        PriorityQueue<Integer> available = new PriorityQueue<>();
        int[] assigned = new int[n];
        int nextChair = 0;

        for (int[] ev : events) {
            int type = ev[1], friend = ev[2];
            if (type == 0) {
                available.offer(assigned[friend]);
            } else {
                int chair = available.isEmpty() ? nextChair++ : available.poll();
                if (friend == targetFriend) {
                    return chair;
                }
                assigned[friend] = chair;
            }
        }

        return -1;
    }
}
```

```cpp
class Solution {
public:
    int smallestChair(vector<vector<int>>& times, int targetFriend) {
        int n = times.size();
        vector<array<int, 3>> events;
        events.reserve(2 * n);
        for (int i = 0; i < n; i++) {
            events.push_back({times[i][0], 1, i});
            events.push_back({times[i][1], 0, i});
        }
        sort(events.begin(), events.end());

        priority_queue<int, vector<int>, greater<int>> available;
        vector<int> assigned(n, 0);
        int nextChair = 0;

        for (const auto& [time, type, friendIdx] : events) {
            if (type == 0) {
                available.push(assigned[friendIdx]);
            } else {
                int chair;
                if (!available.empty()) {
                    chair = available.top();
                    available.pop();
                } else {
                    chair = nextChair++;
                }
                if (friendIdx == targetFriend) {
                    return chair;
                }
                assigned[friendIdx] = chair;
            }
        }

        return -1;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} times
     * @param {number} targetFriend
     * @return {number}
     */
    smallestChair(times, targetFriend) {
        const n = times.length;
        const events = [];
        for (let i = 0; i < n; i++) {
            events.push([times[i][0], 1, i]);
            events.push([times[i][1], 0, i]);
        }
        events.sort((a, b) => a[0] - b[0] || a[1] - b[1]);

        const available = new PriorityQueue((a, b) => a - b);
        const assigned = new Int32Array(n);
        let nextChair = 0;

        for (const [, type, friend] of events) {
            if (type === 0) {
                available.enqueue(assigned[friend]);
            } else {
                const chair = available.isEmpty()
                    ? nextChair++
                    : available.dequeue();
                if (friend === targetFriend) {
                    return chair;
                }
                assigned[friend] = chair;
            }
        }

        return -1;
    }
}
```

```csharp
public class Solution {
    public int SmallestChair(int[][] times, int targetFriend) {
        int n = times.Length;
        int[][] events = new int[2 * n][];
        for (int i = 0; i < n; i++) {
            events[2 * i] = new int[] { times[i][0], 1, i };
            events[2 * i + 1] = new int[] { times[i][1], 0, i };
        }

        Array.Sort(events, (a, b) => a[0] != b[0]
            ? a[0].CompareTo(b[0])
            : a[1].CompareTo(b[1]));

        var available = new PriorityQueue<int, int>();
        int[] assigned = new int[n];
        int nextChair = 0;

        foreach (var ev in events) {
            int type = ev[1], friend = ev[2];
            if (type == 0) {
                available.Enqueue(assigned[friend], assigned[friend]);
            } else {
                int chair = available.Count > 0 ? available.Dequeue() : nextChair++;
                if (friend == targetFriend) {
                    return chair;
                }
                assigned[friend] = chair;
            }
        }

        return -1;
    }
}
```

```go
func smallestChair(times [][]int, targetFriend int) int {
    n := len(times)
    events := make([][3]int, 0, 2*n)
    for i, t := range times {
        events = append(events, [3]int{t[0], 1, i})
        events = append(events, [3]int{t[1], 0, i})
    }

    sort.Slice(events, func(i, j int) bool {
        if events[i][0] != events[j][0] {
            return events[i][0] < events[j][0]
        }
        return events[i][1] < events[j][1]
    })

    available := &IntHeap{}
    heap.Init(available)
    assigned := make([]int, n)
    nextChair := 0

    for _, ev := range events {
        evType, friend := ev[1], ev[2]
        if evType == 0 {
            heap.Push(available, assigned[friend])
        } else {
            var chair int
            if available.Len() > 0 {
                chair = heap.Pop(available).(int)
            } else {
                chair = nextChair
                nextChair++
            }
            if friend == targetFriend {
                return chair
            }
            assigned[friend] = chair
        }
    }

    return -1
}

type IntHeap []int

func (h IntHeap) Len() int           { return len(h) }
func (h IntHeap) Less(i, j int) bool { return h[i] < h[j] }
func (h IntHeap) Swap(i, j int)      { h[i], h[j] = h[j], h[i] }
func (h *IntHeap) Push(x any)        { *h = append(*h, x.(int)) }
func (h *IntHeap) Pop() any {
    old := *h
    n := len(old)
    x := old[n-1]
    *h = old[:n-1]
    return x
}
```

```kotlin
class Solution {
    fun smallestChair(times: Array<IntArray>, targetFriend: Int): Int {
        val n = times.size
        val events = Array(2 * n) { IntArray(3) }
        for (i in 0 until n) {
            events[2 * i] = intArrayOf(times[i][0], 1, i)
            events[2 * i + 1] = intArrayOf(times[i][1], 0, i)
        }

        events.sortWith(compareBy({ it[0] }, { it[1] }))

        val available = java.util.PriorityQueue<Int>()
        val assigned = IntArray(n)
        var nextChair = 0

        for (ev in events) {
            val type = ev[1]
            val friend = ev[2]
            if (type == 0) {
                available.offer(assigned[friend])
            } else {
                val chair = if (available.isNotEmpty()) available.poll() else nextChair++
                if (friend == targetFriend) {
                    return chair
                }
                assigned[friend] = chair
            }
        }

        return -1
    }
}
```

```swift
class Solution {
    func smallestChair(_ times: [[Int]], _ targetFriend: Int) -> Int {
        let n = times.count
        var events = [(Int, Int, Int)]()
        events.reserveCapacity(2 * n)
        for i in 0..<n {
            events.append((times[i][0], 1, i))
            events.append((times[i][1], 0, i))
        }
        events.sort { $0.0 != $1.0 ? $0.0 < $1.0 : $0.1 < $1.1 }

        var available = MinHeap<Int> { $0 < $1 }
        var assigned = [Int](repeating: 0, count: n)
        var nextChair = 0

        for (_, type, friend) in events {
            if type == 0 {
                available.insert(assigned[friend])
            } else {
                let chair: Int
                if let c = available.remove() {
                    chair = c
                } else {
                    chair = nextChair
                    nextChair += 1
                }
                if friend == targetFriend {
                    return chair
                }
                assigned[friend] = chair
            }
        }

        return -1
    }
}

struct MinHeap<T> {
    var elements: [T] = []
    let comparator: (T, T) -> Bool

    init(comparator: @escaping (T, T) -> Bool) {
        self.comparator = comparator
    }

    var isEmpty: Bool { elements.isEmpty }

    func peek() -> T? { elements.first }

    mutating func insert(_ value: T) {
        elements.append(value)
        siftUp(from: elements.count - 1)
    }

    mutating func remove() -> T? {
        guard !elements.isEmpty else { return nil }
        elements.swapAt(0, elements.count - 1)
        let removed = elements.removeLast()
        if !elements.isEmpty { siftDown(from: 0) }
        return removed
    }

    private mutating func siftUp(from index: Int) {
        var child = index
        var parent = (child - 1) / 2
        while child > 0 && comparator(elements[child], elements[parent]) {
            elements.swapAt(child, parent)
            child = parent
            parent = (child - 1) / 2
        }
    }

    private mutating func siftDown(from index: Int) {
        var parent = index
        while true {
            let left = 2 * parent + 1
            let right = 2 * parent + 2
            var candidate = parent
            if left < elements.count && comparator(elements[left], elements[candidate]) {
                candidate = left
            }
            if right < elements.count && comparator(elements[right], elements[candidate]) {
                candidate = right
            }
            if candidate == parent { return }
            elements.swapAt(parent, candidate)
            parent = candidate
        }
    }
}
```

```rust
impl Solution {
    pub fn smallest_chair(times: Vec<Vec<i32>>, target_friend: i32) -> i32 {
        use std::cmp::Reverse;

        let n = times.len();
        let mut events = Vec::with_capacity(2 * n);
        for (i, t) in times.iter().enumerate() {
            events.push((t[0], 1, i));
            events.push((t[1], 0, i));
        }
        events.sort_unstable();

        let mut available: BinaryHeap<Reverse<usize>> = BinaryHeap::new();
        let mut assigned = vec![0usize; n];
        let mut next_chair = 0usize;

        for (_, ev_type, friend) in events {
            if ev_type == 0 {
                available.push(Reverse(assigned[friend]));
            } else {
                let chair = if let Some(Reverse(c)) = available.pop() {
                    c
                } else {
                    let c = next_chair;
                    next_chair += 1;
                    c
                };
                if friend == target_friend as usize {
                    return chair as i32;
                }
                assigned[friend] = chair;
            }
        }

        -1
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} times
     * @param {number} targetFriend
     * @return {number}
     */
    smallestChair(times: number[][], targetFriend: number): number {
        const n = times.length;
        const events: [number, number, number][] = [];
        for (let i = 0; i < n; i++) {
            events.push([times[i][0], 1, i]);
            events.push([times[i][1], 0, i]);
        }
        events.sort((a, b) => a[0] - b[0] || a[1] - b[1]);

        const available = new PriorityQueue((a: number, b: number) => a - b);
        const assigned = new Int32Array(n);
        let nextChair = 0;

        for (const [, type, friend] of events) {
            if (type === 0) {
                available.enqueue(assigned[friend]);
            } else {
                const chair: number = available.isEmpty()
                    ? nextChair++
                    : available.dequeue();
                if (friend === targetFriend) {
                    return chair;
                }
                assigned[friend] = chair;
            }
        }

        return -1;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n)$
- Space complexity: $O(n)$

> Where $n$ is the number of friends.

---

## 2. Two Min-Heaps

### Intuition

Instead of creating and sorting $2n$ events, we can sort only the $n$ friends by arrival time and track occupied chairs dynamically with a second min-heap `leaving` keyed by departure time.

When a friend arrives at `arrival`, we release every occupied chair whose departure time is `<= arrival` from `leaving` into `available`. Then we assign the smallest chair from `available` (or `nextChair` if none were freed). Because we only sort $n$ intervals and never touch friends arriving after `targetArrival`, this performs less work in practice.

### Algorithm

1. Save `targetArrival = times[targetFriend][0]` and sort `times` by arrival time ascending.
2. Initialize two min-heaps:
    - `available` storing freed chair indices.
    - `leaving` storing `(leaveTime, chair)` ordered by `leaveTime`.
    - A counter `nextChair = 0`.
3. For each `[arrival, leave]` in sorted `times`:
    - While `leaving` is non-empty and its earliest `leaveTime <= arrival`, pop it and push its `chair` into `available`.
    - Pop the smallest chair from `available` if non-empty; otherwise take `nextChair` and increment `nextChair`.
    - If `arrival == targetArrival`, return `chair`.
    - Push `(leave, chair)` into `leaving`.
4. Return `-1`.

::tabs-start

```python
class Solution:
    def smallestChair(self, times: List[List[int]], targetFriend: int) -> int:
        target_arrival = times[targetFriend][0]
        times.sort()

        available = []
        leaving = []
        next_chair = 0

        for arrival, leave in times:
            while leaving and leaving[0][0] <= arrival:
                _, chair = heapq.heappop(leaving)
                heapq.heappush(available, chair)

            if available:
                chair = heapq.heappop(available)
            else:
                chair = next_chair
                next_chair += 1

            if arrival == target_arrival:
                return chair

            heapq.heappush(leaving, (leave, chair))

        return -1
```

```java
public class Solution {
    public int smallestChair(int[][] times, int targetFriend) {
        int targetArrival = times[targetFriend][0];
        Arrays.sort(times, (a, b) -> Integer.compare(a[0], b[0]));

        PriorityQueue<Integer> available = new PriorityQueue<>();
        PriorityQueue<int[]> leaving = new PriorityQueue<>((a, b) -> Integer.compare(a[0], b[0]));
        int nextChair = 0;

        for (int[] time : times) {
            int arrival = time[0], leave = time[1];
            while (!leaving.isEmpty() && leaving.peek()[0] <= arrival) {
                available.offer(leaving.poll()[1]);
            }

            int chair = available.isEmpty() ? nextChair++ : available.poll();
            if (arrival == targetArrival) {
                return chair;
            }

            leaving.offer(new int[] { leave, chair });
        }

        return -1;
    }
}
```

```cpp
class Solution {
public:
    int smallestChair(vector<vector<int>>& times, int targetFriend) {
        int targetArrival = times[targetFriend][0];
        sort(times.begin(), times.end());

        priority_queue<int, vector<int>, greater<int>> available;
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> leaving;
        int nextChair = 0;

        for (const auto& time : times) {
            int arrival = time[0], leave = time[1];
            while (!leaving.empty() && leaving.top().first <= arrival) {
                available.push(leaving.top().second);
                leaving.pop();
            }

            int chair;
            if (!available.empty()) {
                chair = available.top();
                available.pop();
            } else {
                chair = nextChair++;
            }

            if (arrival == targetArrival) {
                return chair;
            }

            leaving.push({leave, chair});
        }

        return -1;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} times
     * @param {number} targetFriend
     * @return {number}
     */
    smallestChair(times, targetFriend) {
        const targetArrival = times[targetFriend][0];
        times.sort((a, b) => a[0] - b[0]);

        const available = new PriorityQueue((a, b) => a - b);
        const leaving = new PriorityQueue((a, b) => a[0] - b[0]);
        let nextChair = 0;

        for (const [arrival, leave] of times) {
            while (!leaving.isEmpty() && leaving.front()[0] <= arrival) {
                available.enqueue(leaving.dequeue()[1]);
            }

            const chair = available.isEmpty()
                ? nextChair++
                : available.dequeue();
            if (arrival === targetArrival) {
                return chair;
            }

            leaving.enqueue([leave, chair]);
        }

        return -1;
    }
}
```

```csharp
public class Solution {
    public int SmallestChair(int[][] times, int targetFriend) {
        int targetArrival = times[targetFriend][0];
        Array.Sort(times, (a, b) => a[0].CompareTo(b[0]));

        var available = new PriorityQueue<int, int>();
        var leaving = new PriorityQueue<(int leave, int chair), int>();
        int nextChair = 0;

        foreach (var time in times) {
            int arrival = time[0], leave = time[1];
            while (leaving.Count > 0 && leaving.Peek().leave <= arrival) {
                int freed = leaving.Dequeue().chair;
                available.Enqueue(freed, freed);
            }

            int chair = available.Count > 0 ? available.Dequeue() : nextChair++;
            if (arrival == targetArrival) {
                return chair;
            }

            leaving.Enqueue((leave, chair), leave);
        }

        return -1;
    }
}
```

```go
func smallestChair(times [][]int, targetFriend int) int {
    targetArrival := times[targetFriend][0]
    sort.Slice(times, func(i, j int) bool {
        return times[i][0] < times[j][0]
    })

    available := &IntHeap{}
    leaving := &LeaveHeap{}
    heap.Init(available)
    heap.Init(leaving)
    nextChair := 0

    for _, t := range times {
        arrival, leave := t[0], t[1]
        for leaving.Len() > 0 && (*leaving)[0][0] <= arrival {
            freed := heap.Pop(leaving).([2]int)[1]
            heap.Push(available, freed)
        }

        var chair int
        if available.Len() > 0 {
            chair = heap.Pop(available).(int)
        } else {
            chair = nextChair
            nextChair++
        }

        if arrival == targetArrival {
            return chair
        }

        heap.Push(leaving, [2]int{leave, chair})
    }

    return -1
}

type IntHeap []int

func (h IntHeap) Len() int           { return len(h) }
func (h IntHeap) Less(i, j int) bool { return h[i] < h[j] }
func (h IntHeap) Swap(i, j int)      { h[i], h[j] = h[j], h[i] }
func (h *IntHeap) Push(x any)        { *h = append(*h, x.(int)) }
func (h *IntHeap) Pop() any {
    old := *h
    n := len(old)
    x := old[n-1]
    *h = old[:n-1]
    return x
}

type LeaveHeap [][2]int

func (h LeaveHeap) Len() int           { return len(h) }
func (h LeaveHeap) Less(i, j int) bool { return h[i][0] < h[j][0] }
func (h LeaveHeap) Swap(i, j int)      { h[i], h[j] = h[j], h[i] }
func (h *LeaveHeap) Push(x any)        { *h = append(*h, x.([2]int)) }
func (h *LeaveHeap) Pop() any {
    old := *h
    n := len(old)
    x := old[n-1]
    *h = old[:n-1]
    return x
}
```

```kotlin
class Solution {
    fun smallestChair(times: Array<IntArray>, targetFriend: Int): Int {
        val targetArrival = times[targetFriend][0]
        times.sortBy { it[0] }

        val available = java.util.PriorityQueue<Int>()
        val leaving = java.util.PriorityQueue<IntArray>(compareBy { it[0] })
        var nextChair = 0

        for (time in times) {
            val arrival = time[0]
            val leave = time[1]
            while (leaving.isNotEmpty() && leaving.peek()[0] <= arrival) {
                available.offer(leaving.poll()[1])
            }

            val chair = if (available.isNotEmpty()) available.poll() else nextChair++
            if (arrival == targetArrival) {
                return chair
            }

            leaving.offer(intArrayOf(leave, chair))
        }

        return -1
    }
}
```

```swift
class Solution {
    func smallestChair(_ times: [[Int]], _ targetFriend: Int) -> Int {
        let targetArrival = times[targetFriend][0]
        let sortedTimes = times.sorted { $0[0] < $1[0] }

        var available = MinHeap<Int> { $0 < $1 }
        var leaving = MinHeap<(Int, Int)> { $0.0 < $1.0 }
        var nextChair = 0

        for time in sortedTimes {
            let arrival = time[0], leave = time[1]
            while let top = leaving.peek(), top.0 <= arrival {
                available.insert(leaving.remove()!.1)
            }

            let chair: Int
            if let c = available.remove() {
                chair = c
            } else {
                chair = nextChair
                nextChair += 1
            }

            if arrival == targetArrival {
                return chair
            }

            leaving.insert((leave, chair))
        }

        return -1
    }
}

struct MinHeap<T> {
    var elements: [T] = []
    let comparator: (T, T) -> Bool

    init(comparator: @escaping (T, T) -> Bool) {
        self.comparator = comparator
    }

    var isEmpty: Bool { elements.isEmpty }

    func peek() -> T? { elements.first }

    mutating func insert(_ value: T) {
        elements.append(value)
        siftUp(from: elements.count - 1)
    }

    mutating func remove() -> T? {
        guard !elements.isEmpty else { return nil }
        elements.swapAt(0, elements.count - 1)
        let removed = elements.removeLast()
        if !elements.isEmpty { siftDown(from: 0) }
        return removed
    }

    private mutating func siftUp(from index: Int) {
        var child = index
        var parent = (child - 1) / 2
        while child > 0 && comparator(elements[child], elements[parent]) {
            elements.swapAt(child, parent)
            child = parent
            parent = (child - 1) / 2
        }
    }

    private mutating func siftDown(from index: Int) {
        var parent = index
        while true {
            let left = 2 * parent + 1
            let right = 2 * parent + 2
            var candidate = parent
            if left < elements.count && comparator(elements[left], elements[candidate]) {
                candidate = left
            }
            if right < elements.count && comparator(elements[right], elements[candidate]) {
                candidate = right
            }
            if candidate == parent { return }
            elements.swapAt(parent, candidate)
            parent = candidate
        }
    }
}
```

```rust
impl Solution {
    pub fn smallest_chair(mut times: Vec<Vec<i32>>, target_friend: i32) -> i32 {
        use std::cmp::Reverse;

        let target_arrival = times[target_friend as usize][0];
        times.sort_unstable_by_key(|t| t[0]);

        let mut available: BinaryHeap<Reverse<i32>> = BinaryHeap::new();
        let mut leaving: BinaryHeap<Reverse<(i32, i32)>> = BinaryHeap::new();
        let mut next_chair = 0;

        for time in &times {
            let (arrival, leave) = (time[0], time[1]);
            while let Some(&Reverse((leave_time, chair))) = leaving.peek() {
                if leave_time <= arrival {
                    leaving.pop();
                    available.push(Reverse(chair));
                } else {
                    break;
                }
            }

            let chair = if let Some(Reverse(c)) = available.pop() {
                c
            } else {
                let c = next_chair;
                next_chair += 1;
                c
            };

            if arrival == target_arrival {
                return chair;
            }

            leaving.push(Reverse((leave, chair)));
        }

        -1
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} times
     * @param {number} targetFriend
     * @return {number}
     */
    smallestChair(times: number[][], targetFriend: number): number {
        const targetArrival = times[targetFriend][0];
        times.sort((a, b) => a[0] - b[0]);

        const available = new PriorityQueue((a: number, b: number) => a - b);
        const leaving = new PriorityQueue(
            (a: [number, number], b: [number, number]) => a[0] - b[0],
        );
        let nextChair = 0;

        for (const [arrival, leave] of times) {
            while (!leaving.isEmpty() && leaving.front()[0] <= arrival) {
                available.enqueue(leaving.dequeue()[1]);
            }

            const chair: number = available.isEmpty()
                ? nextChair++
                : available.dequeue();
            if (arrival === targetArrival) {
                return chair;
            }

            leaving.enqueue([leave, chair]);
        }

        return -1;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n)$
- Space complexity: $O(n)$

> Where $n$ is the number of friends.

---

## Common Pitfalls

### Losing Track of `targetFriend` After Sorting

Sorting `times` directly changes the index of `targetFriend` in the array. Save `targetArrival = times[targetFriend][0]` before sorting (valid because all arrival times are distinct), or sort an array of original friend indices instead.

### Processing Arrivals Before Departures at the Same Timestamp

A chair becomes available at the exact moment its occupant leaves, so a friend arriving at `t` can take a chair vacated at `t`. Always use `<=` (not `<`) when releasing chairs from the `leaving` heap, and in the event sweep approach sort departure events before arrival events when timestamps are equal.

### Reusing the Earliest-Freed Chair Instead of the Smallest-Numbered Chair

If multiple friends leave before the next arrival, the friend who left earliest might not have been sitting in the smallest-numbered chair. Moving all newly freed chairs from the `leaving` heap into a separate `available` min-heap ordered by chair index guarantees the arriving friend always takes the smallest chair number.
