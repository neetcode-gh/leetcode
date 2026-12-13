## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Queues & Deques** - Appending recent events and evicting expired ones from the front in $O(1)$ time
- **Sliding Window** - Maintaining counts over a fixed 300-second time range
- **Circular Arrays (Modulo Indexing)** - Mapping timestamps into fixed-size ring buffers using `timestamp % 300`

---

## 1. Queue

### Intuition

Because calls arrive in monotonically non-decreasing chronological order, the oldest recorded hits always sit at the front of a FIFO queue. Recording a hit simply appends its `timestamp` to the back of the queue.

When `getHits(timestamp)` is called, any entry with `timestamp - front >= 300` falls outside the past 5 minutes and will never be valid for future queries either. We pop all expired timestamps from the front and return the remaining queue size.

### Algorithm

1. Initialize an empty queue `hits`.
2. In `hit(timestamp)`:
    - Enqueue `timestamp` at the back of `hits`.
3. In `getHits(timestamp)`:
    - While `hits` is non-empty and `timestamp - hits.front() >= 300`:
        - Dequeue the front element.
    - Return the number of elements remaining in `hits`.

::tabs-start

```python
class HitCounter:
    def __init__(self):
        self.hits = deque()

    def hit(self, timestamp: int) -> None:
        self.hits.append(timestamp)

    def getHits(self, timestamp: int) -> int:
        while self.hits and timestamp - self.hits[0] >= 300:
            self.hits.popleft()
        return len(self.hits)
```

```java
class HitCounter {
    private Queue<Integer> hits;

    public HitCounter() {
        hits = new ArrayDeque<>();
    }

    public void hit(int timestamp) {
        hits.offer(timestamp);
    }

    public int getHits(int timestamp) {
        while (!hits.isEmpty() && timestamp - hits.peek() >= 300) {
            hits.poll();
        }
        return hits.size();
    }
}
```

```cpp
class HitCounter {
private:
    queue<int> hits;

public:
    HitCounter() {}

    void hit(int timestamp) {
        hits.push(timestamp);
    }

    int getHits(int timestamp) {
        while (!hits.empty() && timestamp - hits.front() >= 300) {
            hits.pop();
        }
        return hits.size();
    }
};
```

```javascript
class HitCounter {
    constructor() {
        this.hits = new Queue();
    }

    /**
     * @param {number} timestamp
     * @return {void}
     */
    hit(timestamp) {
        this.hits.enqueue(timestamp);
    }

    /**
     * @param {number} timestamp
     * @return {number}
     */
    getHits(timestamp) {
        while (!this.hits.isEmpty() && timestamp - this.hits.front() >= 300) {
            this.hits.dequeue();
        }
        return this.hits.size();
    }
}
```

```csharp
public class HitCounter {
    private Queue<int> hits;

    public HitCounter() {
        hits = new Queue<int>();
    }

    public void Hit(int timestamp) {
        hits.Enqueue(timestamp);
    }

    public int GetHits(int timestamp) {
        while (hits.Count > 0 && timestamp - hits.Peek() >= 300) {
            hits.Dequeue();
        }
        return hits.Count;
    }
}
```

```go
type HitCounter struct {
    hits []int
}

func Constructor() HitCounter {
    return HitCounter{hits: []int{}}
}

func (this *HitCounter) Hit(timestamp int) {
    this.hits = append(this.hits, timestamp)
}

func (this *HitCounter) GetHits(timestamp int) int {
    for len(this.hits) > 0 && timestamp-this.hits[0] >= 300 {
        this.hits = this.hits[1:]
    }
    return len(this.hits)
}
```

```kotlin
class HitCounter() {
    private val hits = ArrayDeque<Int>()

    fun hit(timestamp: Int) {
        hits.addLast(timestamp)
    }

    fun getHits(timestamp: Int): Int {
        while (hits.isNotEmpty() && timestamp - hits.first() >= 300) {
            hits.removeFirst()
        }
        return hits.size
    }
}
```

```swift
class HitCounter {
    private var hits: [Int]
    private var head: Int

    init() {
        hits = []
        head = 0
    }

    func hit(_ timestamp: Int) {
        hits.append(timestamp)
    }

    func getHits(_ timestamp: Int) -> Int {
        while head < hits.count && timestamp - hits[head] >= 300 {
            head += 1
        }
        if head > 0 && head * 2 >= hits.count {
            hits.removeFirst(head)
            head = 0
        }
        return hits.count - head
    }
}
```

```rust
use std::collections::VecDeque;

struct HitCounter {
    hits: VecDeque<i32>,
}

impl HitCounter {
    pub fn new() -> Self {
        Self {
            hits: VecDeque::new(),
        }
    }

    pub fn hit(&mut self, timestamp: i32) {
        self.hits.push_back(timestamp);
    }

    pub fn get_hits(&mut self, timestamp: i32) -> i32 {
        while let Some(&front) = self.hits.front() {
            if timestamp - front >= 300 {
                self.hits.pop_front();
            } else {
                break;
            }
        }
        self.hits.len() as i32
    }
}
```

```typescript
class HitCounter {
    private hits: any;

    constructor() {
        this.hits = new Queue();
    }

    /**
     * @param {number} timestamp
     * @return {void}
     */
    hit(timestamp: number): void {
        this.hits.enqueue(timestamp);
    }

    /**
     * @param {number} timestamp
     * @return {number}
     */
    getHits(timestamp: number): number {
        while (!this.hits.isEmpty() && timestamp - this.hits.front() >= 300) {
            this.hits.dequeue();
        }
        return this.hits.size();
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(1)$ for `hit()`, and $O(1)$ amortized for `getHits()` ($O(n)$ in the worst case for a single call).
- Space complexity: $O(n)$

> Where $n$ is the number of hits received within the past 300 seconds.

---

## 2. Deque With Pairs (Follow-Up)

### Intuition

If millions of hits arrive during the same second, storing every hit as its own queue entry wastes memory and slows down eviction. Since timestamps are monotonically non-decreasing, all hits with the same timestamp arrive consecutively and can be collapsed into a single `(timestamp, count)` pair.

By keeping a deque of `(timestamp, count)` pairs alongside a running `total`, we only store at most one entry per distinct second in the 300-second window. This directly addresses the follow-up: both space and eviction work are bounded by the 300-second window size rather than the hit volume per second.

### Algorithm

1. Maintain a deque `hits` of `(timestamp, count)` pairs and an integer `total = 0`.
2. In `hit(timestamp)`:
    - If `hits` is non-empty and its back entry has the same `timestamp`, increment that entry's `count`.
    - Otherwise, push `(timestamp, 1)` to the back of `hits`.
    - Increment `total` by `1`.
3. In `getHits(timestamp)`:
    - While `hits` is non-empty and `timestamp - hits.front().timestamp >= 300`:
        - Subtract `hits.front().count` from `total` and pop the front entry.
    - Return `total`.

::tabs-start

```python
class HitCounter:
    def __init__(self):
        self.hits = deque()
        self.total = 0

    def hit(self, timestamp: int) -> None:
        if self.hits and self.hits[-1][0] == timestamp:
            self.hits[-1][1] += 1
        else:
            self.hits.append([timestamp, 1])
        self.total += 1

    def getHits(self, timestamp: int) -> int:
        while self.hits and timestamp - self.hits[0][0] >= 300:
            self.total -= self.hits.popleft()[1]
        return self.total
```

```java
class HitCounter {
    private Deque<int[]> hits;
    private int total;

    public HitCounter() {
        hits = new ArrayDeque<>();
        total = 0;
    }

    public void hit(int timestamp) {
        if (!hits.isEmpty() && hits.peekLast()[0] == timestamp) {
            hits.peekLast()[1]++;
        } else {
            hits.offerLast(new int[]{timestamp, 1});
        }
        total++;
    }

    public int getHits(int timestamp) {
        while (!hits.isEmpty() && timestamp - hits.peekFirst()[0] >= 300) {
            total -= hits.pollFirst()[1];
        }
        return total;
    }
}
```

```cpp
class HitCounter {
private:
    deque<pair<int, int>> hits;
    int total;

public:
    HitCounter() : total(0) {}

    void hit(int timestamp) {
        if (!hits.empty() && hits.back().first == timestamp) {
            hits.back().second++;
        } else {
            hits.push_back({timestamp, 1});
        }
        total++;
    }

    int getHits(int timestamp) {
        while (!hits.empty() && timestamp - hits.front().first >= 300) {
            total -= hits.front().second;
            hits.pop_front();
        }
        return total;
    }
};
```

```javascript
class HitCounter {
    constructor() {
        this.hits = new Deque();
        this.total = 0;
    }

    /**
     * @param {number} timestamp
     * @return {void}
     */
    hit(timestamp) {
        if (!this.hits.isEmpty() && this.hits.back()[0] === timestamp) {
            this.hits.back()[1]++;
        } else {
            this.hits.pushBack([timestamp, 1]);
        }
        this.total++;
    }

    /**
     * @param {number} timestamp
     * @return {number}
     */
    getHits(timestamp) {
        while (!this.hits.isEmpty() && timestamp - this.hits.front()[0] >= 300) {
            this.total -= this.hits.popFront()[1];
        }
        return this.total;
    }
}
```

```csharp
public class HitCounter {
    private LinkedList<int[]> hits;
    private int total;

    public HitCounter() {
        hits = new LinkedList<int[]>();
        total = 0;
    }

    public void Hit(int timestamp) {
        if (hits.Count > 0 && hits.Last.Value[0] == timestamp) {
            hits.Last.Value[1]++;
        } else {
            hits.AddLast(new int[] { timestamp, 1 });
        }
        total++;
    }

    public int GetHits(int timestamp) {
        while (hits.Count > 0 && timestamp - hits.First.Value[0] >= 300) {
            total -= hits.First.Value[1];
            hits.RemoveFirst();
        }
        return total;
    }
}
```

```go
type hitEntry struct {
    timestamp int
    count     int
}

type HitCounter struct {
    hits  []hitEntry
    total int
}

func Constructor() HitCounter {
    return HitCounter{hits: []hitEntry{}}
}

func (this *HitCounter) Hit(timestamp int) {
    n := len(this.hits)
    if n > 0 && this.hits[n-1].timestamp == timestamp {
        this.hits[n-1].count++
    } else {
        this.hits = append(this.hits, hitEntry{timestamp: timestamp, count: 1})
    }
    this.total++
}

func (this *HitCounter) GetHits(timestamp int) int {
    for len(this.hits) > 0 && timestamp-this.hits[0].timestamp >= 300 {
        this.total -= this.hits[0].count
        this.hits = this.hits[1:]
    }
    return this.total
}
```

```kotlin
class HitCounter() {
    private val hits = ArrayDeque<IntArray>()
    private var total = 0

    fun hit(timestamp: Int) {
        if (hits.isNotEmpty() && hits.last()[0] == timestamp) {
            hits.last()[1]++
        } else {
            hits.addLast(intArrayOf(timestamp, 1))
        }
        total++
    }

    fun getHits(timestamp: Int): Int {
        while (hits.isNotEmpty() && timestamp - hits.first()[0] >= 300) {
            total -= hits.removeFirst()[1]
        }
        return total
    }
}
```

```swift
class HitCounter {
    private var hits: [(Int, Int)]
    private var head: Int
    private var total: Int

    init() {
        hits = []
        head = 0
        total = 0
    }

    func hit(_ timestamp: Int) {
        if head < hits.count && hits[hits.count - 1].0 == timestamp {
            hits[hits.count - 1].1 += 1
        } else {
            hits.append((timestamp, 1))
        }
        total += 1
    }

    func getHits(_ timestamp: Int) -> Int {
        while head < hits.count && timestamp - hits[head].0 >= 300 {
            total -= hits[head].1
            head += 1
        }
        if head > 0 && head * 2 >= hits.count {
            hits.removeFirst(head)
            head = 0
        }
        return total
    }
}
```

```rust
use std::collections::VecDeque;

struct HitCounter {
    hits: VecDeque<(i32, i32)>,
    total: i32,
}

impl HitCounter {
    pub fn new() -> Self {
        Self {
            hits: VecDeque::new(),
            total: 0,
        }
    }

    pub fn hit(&mut self, timestamp: i32) {
        if let Some(last) = self.hits.back_mut() {
            if last.0 == timestamp {
                last.1 += 1;
                self.total += 1;
                return;
            }
        }
        self.hits.push_back((timestamp, 1));
        self.total += 1;
    }

    pub fn get_hits(&mut self, timestamp: i32) -> i32 {
        while let Some(&(ts, cnt)) = self.hits.front() {
            if timestamp - ts >= 300 {
                self.total -= cnt;
                self.hits.pop_front();
            } else {
                break;
            }
        }
        self.total
    }
}
```

```typescript
class HitCounter {
    private hits: any;
    private total: number;

    constructor() {
        this.hits = new Deque();
        this.total = 0;
    }

    /**
     * @param {number} timestamp
     * @return {void}
     */
    hit(timestamp: number): void {
        if (!this.hits.isEmpty() && this.hits.back()[0] === timestamp) {
            this.hits.back()[1]++;
        } else {
            this.hits.pushBack([timestamp, 1]);
        }
        this.total++;
    }

    /**
     * @param {number} timestamp
     * @return {number}
     */
    getHits(timestamp: number): number {
        while (!this.hits.isEmpty() && timestamp - this.hits.front()[0] >= 300) {
            this.total -= this.hits.popFront()[1];
        }
        return this.total;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(1)$ for `hit()`, and $O(1)$ amortized for `getHits()` (bounded by at most 300 evictions per call).
- Space complexity: $O(1)$

> Because timestamps are grouped by second and expired after 300 seconds, the deque holds at most $W = 300$ distinct entries regardless of the hit rate.

---

## 3. Circular Array (Fixed-Size Buckets)

### Intuition

Since the sliding window is fixed at 300 seconds, any two distinct timestamps within the same 300-second window map to distinct indices under `timestamp % 300`. We can maintain two fixed-size arrays of length 300: `times[i]` stores the latest timestamp assigned to bucket `i`, and `hits[i]` stores how many hits occurred at that timestamp.

When a hit arrives at `timestamp`, we check bucket `idx = timestamp % 300`. If `times[idx] != timestamp`, the bucket holds stale data from an earlier 300-second cycle, so we overwrite `times[idx] = timestamp` and reset `hits[idx] = 1`; otherwise we increment `hits[idx]`. To answer `getHits(timestamp)`, we sum `hits[i]` over all 300 buckets whose `times[i]` is strictly within 300 seconds of `timestamp`.

### Algorithm

1. Initialize two arrays `times` and `hits`, each of fixed length `300`, filled with `0`.
2. In `hit(timestamp)`:
    - Compute `idx = timestamp % 300`.
    - If `times[idx] != timestamp`, set `times[idx] = timestamp` and `hits[idx] = 1`.
    - Otherwise, increment `hits[idx]` by `1`.
3. In `getHits(timestamp)`:
    - Initialize `total = 0`.
    - For `i` from `0` to `299`:
        - If `timestamp - times[i] < 300`, add `hits[i]` to `total`.
    - Return `total`.

::tabs-start

```python
class HitCounter:
    def __init__(self):
        self.times = [0] * 300
        self.hits = [0] * 300

    def hit(self, timestamp: int) -> None:
        idx = timestamp % 300
        if self.times[idx] != timestamp:
            self.times[idx] = timestamp
            self.hits[idx] = 1
        else:
            self.hits[idx] += 1

    def getHits(self, timestamp: int) -> int:
        total = 0
        for i in range(300):
            if timestamp - self.times[i] < 300:
                total += self.hits[i]
        return total
```

```java
class HitCounter {
    private int[] times;
    private int[] hits;

    public HitCounter() {
        times = new int[300];
        hits = new int[300];
    }

    public void hit(int timestamp) {
        int idx = timestamp % 300;
        if (times[idx] != timestamp) {
            times[idx] = timestamp;
            hits[idx] = 1;
        } else {
            hits[idx]++;
        }
    }

    public int getHits(int timestamp) {
        int total = 0;
        for (int i = 0; i < 300; i++) {
            if (timestamp - times[i] < 300) {
                total += hits[i];
            }
        }
        return total;
    }
}
```

```cpp
class HitCounter {
private:
    int times[300] = {};
    int hits[300] = {};

public:
    HitCounter() {}

    void hit(int timestamp) {
        int idx = timestamp % 300;
        if (times[idx] != timestamp) {
            times[idx] = timestamp;
            hits[idx] = 1;
        } else {
            hits[idx]++;
        }
    }

    int getHits(int timestamp) {
        int total = 0;
        for (int i = 0; i < 300; i++) {
            if (timestamp - times[i] < 300) {
                total += hits[i];
            }
        }
        return total;
    }
};
```

```javascript
class HitCounter {
    constructor() {
        this.times = new Array(300).fill(0);
        this.hits = new Array(300).fill(0);
    }

    /**
     * @param {number} timestamp
     * @return {void}
     */
    hit(timestamp) {
        const idx = timestamp % 300;
        if (this.times[idx] !== timestamp) {
            this.times[idx] = timestamp;
            this.hits[idx] = 1;
        } else {
            this.hits[idx]++;
        }
    }

    /**
     * @param {number} timestamp
     * @return {number}
     */
    getHits(timestamp) {
        let total = 0;
        for (let i = 0; i < 300; i++) {
            if (timestamp - this.times[i] < 300) {
                total += this.hits[i];
            }
        }
        return total;
    }
}
```

```csharp
public class HitCounter {
    private int[] times;
    private int[] hits;

    public HitCounter() {
        times = new int[300];
        hits = new int[300];
    }

    public void Hit(int timestamp) {
        int idx = timestamp % 300;
        if (times[idx] != timestamp) {
            times[idx] = timestamp;
            hits[idx] = 1;
        } else {
            hits[idx]++;
        }
    }

    public int GetHits(int timestamp) {
        int total = 0;
        for (int i = 0; i < 300; i++) {
            if (timestamp - times[i] < 300) {
                total += hits[i];
            }
        }
        return total;
    }
}
```

```go
type HitCounter struct {
    times [300]int
    hits  [300]int
}

func Constructor() HitCounter {
    return HitCounter{}
}

func (this *HitCounter) Hit(timestamp int) {
    idx := timestamp % 300
    if this.times[idx] != timestamp {
        this.times[idx] = timestamp
        this.hits[idx] = 1
    } else {
        this.hits[idx]++
    }
}

func (this *HitCounter) GetHits(timestamp int) int {
    total := 0
    for i := 0; i < 300; i++ {
        if timestamp-this.times[i] < 300 {
            total += this.hits[i]
        }
    }
    return total
}
```

```kotlin
class HitCounter() {
    private val times = IntArray(300)
    private val hits = IntArray(300)

    fun hit(timestamp: Int) {
        val idx = timestamp % 300
        if (times[idx] != timestamp) {
            times[idx] = timestamp
            hits[idx] = 1
        } else {
            hits[idx]++
        }
    }

    fun getHits(timestamp: Int): Int {
        var total = 0
        for (i in 0 until 300) {
            if (timestamp - times[i] < 300) {
                total += hits[i]
            }
        }
        return total
    }
}
```

```swift
class HitCounter {
    private var times: [Int]
    private var hits: [Int]

    init() {
        times = Array(repeating: 0, count: 300)
        hits = Array(repeating: 0, count: 300)
    }

    func hit(_ timestamp: Int) {
        let idx = timestamp % 300
        if times[idx] != timestamp {
            times[idx] = timestamp
            hits[idx] = 1
        } else {
            hits[idx] += 1
        }
    }

    func getHits(_ timestamp: Int) -> Int {
        var total = 0
        for i in 0..<300 {
            if timestamp - times[i] < 300 {
                total += hits[i]
            }
        }
        return total
    }
}
```

```rust
struct HitCounter {
    times: [i32; 300],
    hits: [i32; 300],
}

impl HitCounter {
    pub fn new() -> Self {
        Self {
            times: [0; 300],
            hits: [0; 300],
        }
    }

    pub fn hit(&mut self, timestamp: i32) {
        let idx = (timestamp % 300) as usize;
        if self.times[idx] != timestamp {
            self.times[idx] = timestamp;
            self.hits[idx] = 1;
        } else {
            self.hits[idx] += 1;
        }
    }

    pub fn get_hits(&mut self, timestamp: i32) -> i32 {
        let mut total = 0;
        for i in 0..300 {
            if timestamp - self.times[i] < 300 {
                total += self.hits[i];
            }
        }
        total
    }
}
```

```typescript
class HitCounter {
    private times: number[];
    private hits: number[];

    constructor() {
        this.times = new Array(300).fill(0);
        this.hits = new Array(300).fill(0);
    }

    /**
     * @param {number} timestamp
     * @return {void}
     */
    hit(timestamp: number): void {
        const idx = timestamp % 300;
        if (this.times[idx] !== timestamp) {
            this.times[idx] = timestamp;
            this.hits[idx] = 1;
        } else {
            this.hits[idx]++;
        }
    }

    /**
     * @param {number} timestamp
     * @return {number}
     */
    getHits(timestamp: number): number {
        let total = 0;
        for (let i = 0; i < 300; i++) {
            if (timestamp - this.times[i] < 300) {
                total += this.hits[i];
            }
        }
        return total;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(1)$ for `hit()` and $O(1)$ for `getHits()` (always inspects 300 buckets).
- Space complexity: $O(1)$

> Both arrays have a fixed size of $W = 300$, independent of the total number of hits or timestamps.

---

## Common Pitfalls

### Off-by-One Error on the 300-Second Window

The valid window at `timestamp` covers `[timestamp - 299, timestamp]` (inclusive of `timestamp`, exclusive of `timestamp - 300`). A hit at `t = 1` is still counted at `getHits(300)` (`300 - 1 = 299 < 300`) and expires at `getHits(301)` (`301 - 1 = 300 >= 300`). Using `> 300` instead of `>= 300` when evicting (or `<= 300` instead of `< 300` when summing) includes expired hits.

### Forgetting to Reset Stale Buckets in the Circular Array

In the fixed-size circular array, multiple timestamps map to the same slot `timestamp % 300` (such as `t = 1` and `t = 301`). Incrementing `hits[idx]` without checking `times[idx] != timestamp` combines counts from completely different 5-minute cycles.

### Not Handling Multiple Hits at the Same Timestamp

Several hits can arrive at the exact same second. If a compressed deque or bucket overwrites the count instead of incrementing it when the timestamp matches, simultaneous hits are lost.
