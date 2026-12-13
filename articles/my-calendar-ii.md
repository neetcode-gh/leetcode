## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Interval Overlap Detection** - Checking half-open interval intersections using `start1 < end2 && start2 < end1`
- **Sweep Line Algorithm** - Tracking concurrent bookings using `+1` / `-1` boundary deltas in sorted order
- **Dynamic Segment Tree** - Supporting range maximum queries and range additions over large coordinate ranges ($0$ to $10^9$)

---

## 1. Track Single and Double Bookings

### Intuition

A new interval `[startTime, endTime)` causes a triple booking if and only if it overlaps with some time range that is already double-booked.

We can maintain two lists: `bookings` (all accepted events) and `overlaps` (all intervals covered by two existing events). On each call to `book`, we first check whether the candidate interval intersects any interval in `overlaps`. If it does, we reject it immediately. Otherwise, we record its intersection with every overlapping interval in `bookings` into `overlaps`, add the new interval to `bookings`, and return `true`.

### Algorithm

1. Maintain two lists: `bookings` and `overlaps`.
2. When `book(startTime, endTime)` is called:
    - For each `[a, b)` in `overlaps`:
        - If `startTime < b` and `endTime > a`, return `false`.
    - For each `[a, b)` in `bookings`:
        - If `startTime < b` and `endTime > a`, append `[max(startTime, a), min(endTime, b))` to `overlaps`.
    - Append `[startTime, endTime)` to `bookings` and return `true`.

::tabs-start

```python
class MyCalendarTwo:

    def __init__(self):
        self.bookings = []
        self.overlaps = []

    def book(self, startTime: int, endTime: int) -> bool:
        for a, b in self.overlaps:
            if startTime < b and endTime > a:
                return False

        for a, b in self.bookings:
            if startTime < b and endTime > a:
                self.overlaps.append((max(startTime, a), min(endTime, b)))

        self.bookings.append((startTime, endTime))
        return True
```

```java
public class MyCalendarTwo {
    private List<int[]> bookings;
    private List<int[]> overlaps;

    public MyCalendarTwo() {
        bookings = new ArrayList<>();
        overlaps = new ArrayList<>();
    }

    public boolean book(int startTime, int endTime) {
        for (int[] interval : overlaps) {
            if (startTime < interval[1] && endTime > interval[0]) {
                return false;
            }
        }

        for (int[] interval : bookings) {
            if (startTime < interval[1] && endTime > interval[0]) {
                overlaps.add(new int[] {
                    Math.max(startTime, interval[0]),
                    Math.min(endTime, interval[1])
                });
            }
        }

        bookings.add(new int[] { startTime, endTime });
        return true;
    }
}
```

```cpp
class MyCalendarTwo {
private:
    vector<pair<int, int>> bookings;
    vector<pair<int, int>> overlaps;

public:
    MyCalendarTwo() {}

    bool book(int startTime, int endTime) {
        for (const auto& [a, b] : overlaps) {
            if (startTime < b && endTime > a) {
                return false;
            }
        }

        for (const auto& [a, b] : bookings) {
            if (startTime < b && endTime > a) {
                overlaps.push_back({max(startTime, a), min(endTime, b)});
            }
        }

        bookings.push_back({startTime, endTime});
        return true;
    }
};
```

```javascript
class MyCalendarTwo {
    constructor() {
        this.bookings = [];
        this.overlaps = [];
    }

    /**
     * @param {number} startTime
     * @param {number} endTime
     * @return {boolean}
     */
    book(startTime, endTime) {
        for (const [a, b] of this.overlaps) {
            if (startTime < b && endTime > a) {
                return false;
            }
        }

        for (const [a, b] of this.bookings) {
            if (startTime < b && endTime > a) {
                this.overlaps.push([
                    Math.max(startTime, a),
                    Math.min(endTime, b),
                ]);
            }
        }

        this.bookings.push([startTime, endTime]);
        return true;
    }
}
```

```csharp
public class MyCalendarTwo {
    private List<int[]> bookings;
    private List<int[]> overlaps;

    public MyCalendarTwo() {
        bookings = new List<int[]>();
        overlaps = new List<int[]>();
    }

    public bool Book(int startTime, int endTime) {
        foreach (var interval in overlaps) {
            if (startTime < interval[1] && endTime > interval[0]) {
                return false;
            }
        }

        foreach (var interval in bookings) {
            if (startTime < interval[1] && endTime > interval[0]) {
                overlaps.Add(new int[] {
                    Math.Max(startTime, interval[0]),
                    Math.Min(endTime, interval[1])
                });
            }
        }

        bookings.Add(new int[] { startTime, endTime });
        return true;
    }
}
```

```go
type MyCalendarTwo struct {
    bookings [][2]int
    overlaps [][2]int
}

func Constructor() MyCalendarTwo {
    return MyCalendarTwo{}
}

func (this *MyCalendarTwo) Book(startTime int, endTime int) bool {
    for _, interval := range this.overlaps {
        if startTime < interval[1] && endTime > interval[0] {
            return false
        }
    }

    for _, interval := range this.bookings {
        if startTime < interval[1] && endTime > interval[0] {
            start := startTime
            if interval[0] > start {
                start = interval[0]
            }
            end := endTime
            if interval[1] < end {
                end = interval[1]
            }
            this.overlaps = append(this.overlaps, [2]int{start, end})
        }
    }

    this.bookings = append(this.bookings, [2]int{startTime, endTime})
    return true
}
```

```kotlin
class MyCalendarTwo() {
    private val bookings = mutableListOf<IntArray>()
    private val overlaps = mutableListOf<IntArray>()

    fun book(startTime: Int, endTime: Int): Boolean {
        for (interval in overlaps) {
            if (startTime < interval[1] && endTime > interval[0]) {
                return false
            }
        }

        for (interval in bookings) {
            if (startTime < interval[1] && endTime > interval[0]) {
                overlaps.add(intArrayOf(maxOf(startTime, interval[0]), minOf(endTime, interval[1])))
            }
        }

        bookings.add(intArrayOf(startTime, endTime))
        return true
    }
}
```

```swift
class MyCalendarTwo {
    private var bookings = [(Int, Int)]()
    private var overlaps = [(Int, Int)]()

    init() {}

    func book(_ startTime: Int, _ endTime: Int) -> Bool {
        for (a, b) in overlaps {
            if startTime < b && endTime > a {
                return false
            }
        }

        for (a, b) in bookings {
            if startTime < b && endTime > a {
                overlaps.append((max(startTime, a), min(endTime, b)))
            }
        }

        bookings.append((startTime, endTime))
        return true
    }
}
```

```rust
struct MyCalendarTwo {
    bookings: Vec<(i32, i32)>,
    overlaps: Vec<(i32, i32)>,
}

impl MyCalendarTwo {
    fn new() -> Self {
        Self {
            bookings: Vec::new(),
            overlaps: Vec::new(),
        }
    }

    fn book(&mut self, start_time: i32, end_time: i32) -> bool {
        for &(a, b) in &self.overlaps {
            if start_time < b && end_time > a {
                return false;
            }
        }

        for &(a, b) in &self.bookings {
            if start_time < b && end_time > a {
                self.overlaps.push((start_time.max(a), end_time.min(b)));
            }
        }

        self.bookings.push((start_time, end_time));
        true
    }
}
```

```typescript
class MyCalendarTwo {
    private bookings: [number, number][] = [];
    private overlaps: [number, number][] = [];

    constructor() {}

    /**
     * @param {number} startTime
     * @param {number} endTime
     * @return {boolean}
     */
    book(startTime: number, endTime: number): boolean {
        for (const [a, b] of this.overlaps) {
            if (startTime < b && endTime > a) {
                return false;
            }
        }

        for (const [a, b] of this.bookings) {
            if (startTime < b && endTime > a) {
                this.overlaps.push([
                    Math.max(startTime, a),
                    Math.min(endTime, b),
                ]);
            }
        }

        this.bookings.push([startTime, endTime]);
        return true;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$ per `book` call ($O(n^2)$ total for $n$ calls)
- Space complexity: $O(n)$

> Where $n$ is the number of `book` calls. Because double-booked intervals are pairwise disjoint and each is bounded by endpoints of accepted bookings, `overlaps` stores at most $O(n)$ intervals.

---

## 2. Sweep Line (Boundary Count)

### Intuition

Instead of tracking intervals explicitly, we can treat every booking `[startTime, endTime)` as a `+1` delta at `startTime` and a `-1` delta at `endTime` in a map of boundary counts.

To test a new booking, we optimistically add `+1` at `startTime` and `-1` at `endTime`, then sweep through the keys in sorted order accumulating the number of active events. If the running total ever reaches `3`, we undo both delta updates (pruning zero entries) and return `false`. This pattern also generalizes cleanly to any $k$-booking limit by changing the threshold from `2` to `k - 1`.

### Algorithm

1. Maintain a map `events` mapping timestamps to their net booking change (`+1` for starts, `-1` for ends).
2. When `book(startTime, endTime)` is called:
    - Increment `events[startTime]` by `1` and decrement `events[endTime]` by `1`.
    - Iterate over the entries of `events` in ascending timestamp order, accumulating `active += delta`.
    - If `active > 2`:
        - Revert the updates (`events[startTime] -= 1`, `events[endTime] += 1`) and remove either key if its count returns to `0`.
        - Return `false`.
    - Return `true`.

::tabs-start

```python
class MyCalendarTwo:

    def __init__(self):
        self.events = {}

    def book(self, startTime: int, endTime: int) -> bool:
        self.events[startTime] = self.events.get(startTime, 0) + 1
        self.events[endTime] = self.events.get(endTime, 0) - 1

        active = 0
        for t in sorted(self.events):
            active += self.events[t]
            if active > 2:
                self.events[startTime] -= 1
                if self.events[startTime] == 0:
                    del self.events[startTime]
                self.events[endTime] += 1
                if self.events[endTime] == 0:
                    del self.events[endTime]
                return False

        return True
```

```java
public class MyCalendarTwo {
    private TreeMap<Integer, Integer> events;

    public MyCalendarTwo() {
        events = new TreeMap<>();
    }

    public boolean book(int startTime, int endTime) {
        events.put(startTime, events.getOrDefault(startTime, 0) + 1);
        events.put(endTime, events.getOrDefault(endTime, 0) - 1);

        int active = 0;
        for (int delta : events.values()) {
            active += delta;
            if (active > 2) {
                events.put(startTime, events.get(startTime) - 1);
                if (events.get(startTime) == 0) {
                    events.remove(startTime);
                }
                events.put(endTime, events.get(endTime) + 1);
                if (events.get(endTime) == 0) {
                    events.remove(endTime);
                }
                return false;
            }
        }

        return true;
    }
}
```

```cpp
class MyCalendarTwo {
private:
    map<int, int> events;

public:
    MyCalendarTwo() {}

    bool book(int startTime, int endTime) {
        events[startTime]++;
        events[endTime]--;

        int active = 0;
        for (const auto& [time, delta] : events) {
            active += delta;
            if (active > 2) {
                if (--events[startTime] == 0) {
                    events.erase(startTime);
                }
                if (++events[endTime] == 0) {
                    events.erase(endTime);
                }
                return false;
            }
        }

        return true;
    }
};
```

```javascript
class MyCalendarTwo {
    constructor() {
        this.events = new Map();
    }

    /**
     * @param {number} startTime
     * @param {number} endTime
     * @return {boolean}
     */
    book(startTime, endTime) {
        this.events.set(startTime, (this.events.get(startTime) || 0) + 1);
        this.events.set(endTime, (this.events.get(endTime) || 0) - 1);

        const keys = Array.from(this.events.keys()).sort((a, b) => a - b);
        let active = 0;
        for (const t of keys) {
            active += this.events.get(t);
            if (active > 2) {
                const startVal = this.events.get(startTime) - 1;
                if (startVal === 0) this.events.delete(startTime);
                else this.events.set(startTime, startVal);

                const endVal = this.events.get(endTime) + 1;
                if (endVal === 0) this.events.delete(endTime);
                else this.events.set(endTime, endVal);

                return false;
            }
        }

        return true;
    }
}
```

```csharp
public class MyCalendarTwo {
    private SortedDictionary<int, int> events;

    public MyCalendarTwo() {
        events = new SortedDictionary<int, int>();
    }

    public bool Book(int startTime, int endTime) {
        if (!events.ContainsKey(startTime)) events[startTime] = 0;
        if (!events.ContainsKey(endTime)) events[endTime] = 0;
        events[startTime]++;
        events[endTime]--;

        int active = 0;
        foreach (var kvp in events) {
            active += kvp.Value;
            if (active > 2) {
                events[startTime]--;
                if (events[startTime] == 0) {
                    events.Remove(startTime);
                }
                events[endTime]++;
                if (events[endTime] == 0) {
                    events.Remove(endTime);
                }
                return false;
            }
        }

        return true;
    }
}
```

```go
type MyCalendarTwo struct {
    events map[int]int
}

func Constructor() MyCalendarTwo {
    return MyCalendarTwo{events: make(map[int]int)}
}

func (this *MyCalendarTwo) Book(startTime int, endTime int) bool {
    this.events[startTime]++
    this.events[endTime]--

    keys := make([]int, 0, len(this.events))
    for k := range this.events {
        keys = append(keys, k)
    }
    sort.Ints(keys)

    active := 0
    for _, k := range keys {
        active += this.events[k]
        if active > 2 {
            this.events[startTime]--
            if this.events[startTime] == 0 {
                delete(this.events, startTime)
            }
            this.events[endTime]++
            if this.events[endTime] == 0 {
                delete(this.events, endTime)
            }
            return false
        }
    }

    return true
}
```

```kotlin
class MyCalendarTwo() {
    private val events = TreeMap<Int, Int>()

    fun book(startTime: Int, endTime: Int): Boolean {
        events[startTime] = events.getOrDefault(startTime, 0) + 1
        events[endTime] = events.getOrDefault(endTime, 0) - 1

        var active = 0
        for (delta in events.values) {
            active += delta
            if (active > 2) {
                val startVal = events[startTime]!! - 1
                if (startVal == 0) events.remove(startTime) else events[startTime] = startVal

                val endVal = events[endTime]!! + 1
                if (endVal == 0) events.remove(endTime) else events[endTime] = endVal

                return false
            }
        }

        return true
    }
}
```

```swift
class MyCalendarTwo {
    private var events = [Int: Int]()

    init() {}

    func book(_ startTime: Int, _ endTime: Int) -> Bool {
        events[startTime, default: 0] += 1
        events[endTime, default: 0] -= 1

        var active = 0
        for key in events.keys.sorted() {
            active += events[key]!
            if active > 2 {
                events[startTime]! -= 1
                if events[startTime] == 0 {
                    events.removeValue(forKey: startTime)
                }
                events[endTime]! += 1
                if events[endTime] == 0 {
                    events.removeValue(forKey: endTime)
                }
                return false
            }
        }

        return true
    }
}
```

```rust
struct MyCalendarTwo {
    events: BTreeMap<i32, i32>,
}

impl MyCalendarTwo {
    fn new() -> Self {
        Self {
            events: BTreeMap::new(),
        }
    }

    fn book(&mut self, start_time: i32, end_time: i32) -> bool {
        *self.events.entry(start_time).or_insert(0) += 1;
        *self.events.entry(end_time).or_insert(0) -= 1;

        let mut active = 0;
        for &delta in self.events.values() {
            active += delta;
            if active > 2 {
                if let Some(v) = self.events.get_mut(&start_time) {
                    *v -= 1;
                    if *v == 0 {
                        self.events.remove(&start_time);
                    }
                }
                if let Some(v) = self.events.get_mut(&end_time) {
                    *v += 1;
                    if *v == 0 {
                        self.events.remove(&end_time);
                    }
                }
                return false;
            }
        }

        true
    }
}
```

```typescript
class MyCalendarTwo {
    private events: Map<number, number> = new Map();

    constructor() {}

    /**
     * @param {number} startTime
     * @param {number} endTime
     * @return {boolean}
     */
    book(startTime: number, endTime: number): boolean {
        this.events.set(startTime, (this.events.get(startTime) || 0) + 1);
        this.events.set(endTime, (this.events.get(endTime) || 0) - 1);

        const keys = Array.from(this.events.keys()).sort((a, b) => a - b);
        let active = 0;
        for (const t of keys) {
            active += this.events.get(t)!;
            if (active > 2) {
                const startVal = this.events.get(startTime)! - 1;
                if (startVal === 0) this.events.delete(startTime);
                else this.events.set(startTime, startVal);

                const endVal = this.events.get(endTime)! + 1;
                if (endVal === 0) this.events.delete(endTime);
                else this.events.set(endTime, endVal);

                return false;
            }
        }

        return true;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$ per `book` call with a balanced ordered map ($O(n \log n)$ per call in languages that sort map keys), giving $O(n^2)$ or $O(n^2 \log n)$ total.
- Space complexity: $O(n)$

> Where $n$ is the number of `book` calls.

---

## 3. Dynamic Segment Tree

### Intuition

Both previous approaches scan all existing bookings on every `book` call. To answer each booking in logarithmic time with respect to the coordinate range $C = 10^9$, we can model the timeline `[0, 10^9 - 1]` with a **dynamic segment tree** that creates child nodes lazily only when updated.

Each node covers a range `[l, r]` and stores two values: `lazy` (the number of bookings covering all of `[l, r]`) and `maxVal` (the maximum booking count anywhere inside `[l, r]`, equal to `lazy + max(left.maxVal, right.maxVal)`). Because all additions are non-negative, queries never need to allocate child nodes—a missing child simply contributes `0`, and we add `node.lazy` on the way back up.

### Algorithm

1. Maintain a root node representing the inclusive integer range `[0, 10^9]` with `maxVal = 0` and `lazy = 0`.
2. Define `query(node, l, r, ql, qr)`:
    - If `node` does not exist, return `0`.
    - If `ql <= l` and `r <= qr`, return `node.maxVal`.
    - Compute `mid = l + (r - l) / 2` and query whichever child ranges intersect `[ql, qr]`, taking their maximum `res`.
    - Return `res + node.lazy`.
3. Define `update(node, l, r, ql, qr)`:
    - If `ql <= l` and `r <= qr`, increment both `node.lazy` and `node.maxVal` by `1` and return.
    - Compute `mid = l + (r - l) / 2`. Create missing child nodes on demand and recurse on the intersecting halves.
    - Update `node.maxVal = node.lazy + max(leftMax, rightMax)`.
4. In `book(startTime, endTime)`:
    - Query the maximum count over `[startTime, endTime - 1]`. If it is `>= 2`, return `false`.
    - Otherwise, call `update` on `[startTime, endTime - 1]` and return `true`.

::tabs-start

```python
class SegNode:
    __slots__ = ("left", "right", "max_val", "lazy")

    def __init__(self):
        self.left = None
        self.right = None
        self.max_val = 0
        self.lazy = 0


class MyCalendarTwo:

    def __init__(self):
        self.root = SegNode()
        self.max_coord = 10**9

    def _query(self, node: Optional[SegNode], l: int, r: int, ql: int, qr: int) -> int:
        if node is None:
            return 0
        if ql <= l and r <= qr:
            return node.max_val

        mid = (l + r) // 2
        res = 0
        if ql <= mid:
            res = max(res, self._query(node.left, l, mid, ql, qr))
        if qr > mid:
            res = max(res, self._query(node.right, mid + 1, r, ql, qr))
        return res + node.lazy

    def _update(self, node: SegNode, l: int, r: int, ql: int, qr: int) -> None:
        if ql <= l and r <= qr:
            node.lazy += 1
            node.max_val += 1
            return

        mid = (l + r) // 2
        if ql <= mid:
            if node.left is None:
                node.left = SegNode()
            self._update(node.left, l, mid, ql, qr)
        if qr > mid:
            if node.right is None:
                node.right = SegNode()
            self._update(node.right, mid + 1, r, ql, qr)

        left_max = node.left.max_val if node.left else 0
        right_max = node.right.max_val if node.right else 0
        node.max_val = node.lazy + max(left_max, right_max)

    def book(self, startTime: int, endTime: int) -> bool:
        if self._query(self.root, 0, self.max_coord, startTime, endTime - 1) >= 2:
            return False
        self._update(self.root, 0, self.max_coord, startTime, endTime - 1)
        return True
```

```java
public class MyCalendarTwo {
    private class Node {
        Node left, right;
        int maxVal, lazy;
    }

    private final Node root;
    private final int maxCoord = 1_000_000_000;

    public MyCalendarTwo() {
        root = new Node();
    }

    private int query(Node node, int l, int r, int ql, int qr) {
        if (node == null) {
            return 0;
        }
        if (ql <= l && r <= qr) {
            return node.maxVal;
        }

        int mid = l + (r - l) / 2;
        int res = 0;
        if (ql <= mid) {
            res = Math.max(res, query(node.left, l, mid, ql, qr));
        }
        if (qr > mid) {
            res = Math.max(res, query(node.right, mid + 1, r, ql, qr));
        }
        return res + node.lazy;
    }

    private void update(Node node, int l, int r, int ql, int qr) {
        if (ql <= l && r <= qr) {
            node.lazy++;
            node.maxVal++;
            return;
        }

        int mid = l + (r - l) / 2;
        if (ql <= mid) {
            if (node.left == null) {
                node.left = new Node();
            }
            update(node.left, l, mid, ql, qr);
        }
        if (qr > mid) {
            if (node.right == null) {
                node.right = new Node();
            }
            update(node.right, mid + 1, r, ql, qr);
        }

        int leftMax = node.left != null ? node.left.maxVal : 0;
        int rightMax = node.right != null ? node.right.maxVal : 0;
        node.maxVal = node.lazy + Math.max(leftMax, rightMax);
    }

    public boolean book(int startTime, int endTime) {
        if (query(root, 0, maxCoord, startTime, endTime - 1) >= 2) {
            return false;
        }
        update(root, 0, maxCoord, startTime, endTime - 1);
        return true;
    }
}
```

```cpp
class MyCalendarTwo {
private:
    struct Node {
        int left = 0;
        int right = 0;
        int maxVal = 0;
        int lazy = 0;
    };

    vector<Node> nodes;
    const int maxCoord = 1000000000;

    int query(int idx, int l, int r, int ql, int qr) {
        if (idx == 0) {
            return 0;
        }
        if (ql <= l && r <= qr) {
            return nodes[idx].maxVal;
        }

        int mid = l + (r - l) / 2;
        int res = 0;
        if (ql <= mid) {
            res = max(res, query(nodes[idx].left, l, mid, ql, qr));
        }
        if (qr > mid) {
            res = max(res, query(nodes[idx].right, mid + 1, r, ql, qr));
        }
        return res + nodes[idx].lazy;
    }

    void update(int idx, int l, int r, int ql, int qr) {
        if (ql <= l && r <= qr) {
            nodes[idx].lazy++;
            nodes[idx].maxVal++;
            return;
        }

        int mid = l + (r - l) / 2;
        if (ql <= mid) {
            if (nodes[idx].left == 0) {
                nodes[idx].left = nodes.size();
                nodes.push_back(Node{});
            }
            update(nodes[idx].left, l, mid, ql, qr);
        }
        if (qr > mid) {
            if (nodes[idx].right == 0) {
                nodes[idx].right = nodes.size();
                nodes.push_back(Node{});
            }
            update(nodes[idx].right, mid + 1, r, ql, qr);
        }

        int leftMax = nodes[nodes[idx].left].maxVal;
        int rightMax = nodes[nodes[idx].right].maxVal;
        nodes[idx].maxVal = nodes[idx].lazy + max(leftMax, rightMax);
    }

public:
    MyCalendarTwo() {
        nodes.push_back(Node{}); // sentinel 0
        nodes.push_back(Node{}); // root 1
    }

    bool book(int startTime, int endTime) {
        if (query(1, 0, maxCoord, startTime, endTime - 1) >= 2) {
            return false;
        }
        update(1, 0, maxCoord, startTime, endTime - 1);
        return true;
    }
};
```

```javascript
class SegNode {
    constructor() {
        this.left = null;
        this.right = null;
        this.maxVal = 0;
        this.lazy = 0;
    }
}

class MyCalendarTwo {
    constructor() {
        this.root = new SegNode();
        this.maxCoord = 1e9;
    }

    _query(node, l, r, ql, qr) {
        if (!node) return 0;
        if (ql <= l && r <= qr) return node.maxVal;

        const mid = Math.floor((l + r) / 2);
        let res = 0;
        if (ql <= mid) {
            res = Math.max(res, this._query(node.left, l, mid, ql, qr));
        }
        if (qr > mid) {
            res = Math.max(res, this._query(node.right, mid + 1, r, ql, qr));
        }
        return res + node.lazy;
    }

    _update(node, l, r, ql, qr) {
        if (ql <= l && r <= qr) {
            node.lazy++;
            node.maxVal++;
            return;
        }

        const mid = Math.floor((l + r) / 2);
        if (ql <= mid) {
            if (!node.left) node.left = new SegNode();
            this._update(node.left, l, mid, ql, qr);
        }
        if (qr > mid) {
            if (!node.right) node.right = new SegNode();
            this._update(node.right, mid + 1, r, ql, qr);
        }

        const leftMax = node.left ? node.left.maxVal : 0;
        const rightMax = node.right ? node.right.maxVal : 0;
        node.maxVal = node.lazy + Math.max(leftMax, rightMax);
    }

    /**
     * @param {number} startTime
     * @param {number} endTime
     * @return {boolean}
     */
    book(startTime, endTime) {
        if (this._query(this.root, 0, this.maxCoord, startTime, endTime - 1) >= 2) {
            return false;
        }
        this._update(this.root, 0, this.maxCoord, startTime, endTime - 1);
        return true;
    }
}
```

```csharp
public class MyCalendarTwo {
    private class Node {
        public Node left, right;
        public int maxVal, lazy;
    }

    private readonly Node root;
    private const int MaxCoord = 1_000_000_000;

    public MyCalendarTwo() {
        root = new Node();
    }

    private int Query(Node node, int l, int r, int ql, int qr) {
        if (node == null) {
            return 0;
        }
        if (ql <= l && r <= qr) {
            return node.maxVal;
        }

        int mid = l + (r - l) / 2;
        int res = 0;
        if (ql <= mid) {
            res = Math.Max(res, Query(node.left, l, mid, ql, qr));
        }
        if (qr > mid) {
            res = Math.Max(res, Query(node.right, mid + 1, r, ql, qr));
        }
        return res + node.lazy;
    }

    private void Update(Node node, int l, int r, int ql, int qr) {
        if (ql <= l && r <= qr) {
            node.lazy++;
            node.maxVal++;
            return;
        }

        int mid = l + (r - l) / 2;
        if (ql <= mid) {
            if (node.left == null) {
                node.left = new Node();
            }
            Update(node.left, l, mid, ql, qr);
        }
        if (qr > mid) {
            if (node.right == null) {
                node.right = new Node();
            }
            Update(node.right, mid + 1, r, ql, qr);
        }

        int leftMax = node.left != null ? node.left.maxVal : 0;
        int rightMax = node.right != null ? node.right.maxVal : 0;
        node.maxVal = node.lazy + Math.Max(leftMax, rightMax);
    }

    public bool Book(int startTime, int endTime) {
        if (Query(root, 0, MaxCoord, startTime, endTime - 1) >= 2) {
            return false;
        }
        Update(root, 0, MaxCoord, startTime, endTime - 1);
        return true;
    }
}
```

```go
type segNode struct {
    left, right *segNode
    maxVal      int
    lazy        int
}

type MyCalendarTwo struct {
    root     *segNode
    maxCoord int
}

func Constructor() MyCalendarTwo {
    return MyCalendarTwo{
        root:     &segNode{},
        maxCoord: 1000000000,
    }
}

func (this *MyCalendarTwo) query(node *segNode, l, r, ql, qr int) int {
    if node == nil {
        return 0
    }
    if ql <= l && r <= qr {
        return node.maxVal
    }

    mid := l + (r-l)/2
    res := 0
    if ql <= mid {
        if v := this.query(node.left, l, mid, ql, qr); v > res {
            res = v
        }
    }
    if qr > mid {
        if v := this.query(node.right, mid+1, r, ql, qr); v > res {
            res = v
        }
    }
    return res + node.lazy
}

func (this *MyCalendarTwo) update(node *segNode, l, r, ql, qr int) {
    if ql <= l && r <= qr {
        node.lazy++
        node.maxVal++
        return
    }

    mid := l + (r-l)/2
    if ql <= mid {
        if node.left == nil {
            node.left = &segNode{}
        }
        this.update(node.left, l, mid, ql, qr)
    }
    if qr > mid {
        if node.right == nil {
            node.right = &segNode{}
        }
        this.update(node.right, mid+1, r, ql, qr)
    }

    leftMax, rightMax := 0, 0
    if node.left != nil {
        leftMax = node.left.maxVal
    }
    if node.right != nil {
        rightMax = node.right.maxVal
    }
    if leftMax > rightMax {
        node.maxVal = node.lazy + leftMax
    } else {
        node.maxVal = node.lazy + rightMax
    }
}

func (this *MyCalendarTwo) Book(startTime int, endTime int) bool {
    if this.query(this.root, 0, this.maxCoord, startTime, endTime-1) >= 2 {
        return false
    }
    this.update(this.root, 0, this.maxCoord, startTime, endTime-1)
    return true
}
```

```kotlin
class MyCalendarTwo() {
    private class Node {
        var left: Node? = null
        var right: Node? = null
        var maxVal: Int = 0
        var lazy: Int = 0
    }

    private val root = Node()
    private val maxCoord = 1_000_000_000

    private fun query(node: Node?, l: Int, r: Int, ql: Int, qr: Int): Int {
        if (node == null) return 0
        if (ql <= l && r <= qr) return node.maxVal

        val mid = l + (r - l) / 2
        var res = 0
        if (ql <= mid) {
            res = maxOf(res, query(node.left, l, mid, ql, qr))
        }
        if (qr > mid) {
            res = maxOf(res, query(node.right, mid + 1, r, ql, qr))
        }
        return res + node.lazy
    }

    private fun update(node: Node, l: Int, r: Int, ql: Int, qr: Int) {
        if (ql <= l && r <= qr) {
            node.lazy++
            node.maxVal++
            return
        }

        val mid = l + (r - l) / 2
        if (ql <= mid) {
            if (node.left == null) node.left = Node()
            update(node.left!!, l, mid, ql, qr)
        }
        if (qr > mid) {
            if (node.right == null) node.right = Node()
            update(node.right!!, mid + 1, r, ql, qr)
        }

        val leftMax = node.left?.maxVal ?: 0
        val rightMax = node.right?.maxVal ?: 0
        node.maxVal = node.lazy + maxOf(leftMax, rightMax)
    }

    fun book(startTime: Int, endTime: Int): Boolean {
        if (query(root, 0, maxCoord, startTime, endTime - 1) >= 2) {
            return false
        }
        update(root, 0, maxCoord, startTime, endTime - 1)
        return true
    }
}
```

```swift
class MyCalendarTwo {
    private class Node {
        var left: Node?
        var right: Node?
        var maxVal = 0
        var lazy = 0
    }

    private let root = Node()
    private let maxCoord = 1_000_000_000

    init() {}

    private func query(_ node: Node?, _ l: Int, _ r: Int, _ ql: Int, _ qr: Int) -> Int {
        guard let node = node else { return 0 }
        if ql <= l && r <= qr {
            return node.maxVal
        }

        let mid = l + (r - l) / 2
        var res = 0
        if ql <= mid {
            res = max(res, query(node.left, l, mid, ql, qr))
        }
        if qr > mid {
            res = max(res, query(node.right, mid + 1, r, ql, qr))
        }
        return res + node.lazy
    }

    private func update(_ node: Node, _ l: Int, _ r: Int, _ ql: Int, _ qr: Int) {
        if ql <= l && r <= qr {
            node.lazy += 1
            node.maxVal += 1
            return
        }

        let mid = l + (r - l) / 2
        if ql <= mid {
            if node.left == nil {
                node.left = Node()
            }
            update(node.left!, l, mid, ql, qr)
        }
        if qr > mid {
            if node.right == nil {
                node.right = Node()
            }
            update(node.right!, mid + 1, r, ql, qr)
        }

        let leftMax = node.left?.maxVal ?? 0
        let rightMax = node.right?.maxVal ?? 0
        node.maxVal = node.lazy + max(leftMax, rightMax)
    }

    func book(_ startTime: Int, _ endTime: Int) -> Bool {
        if query(root, 0, maxCoord, startTime, endTime - 1) >= 2 {
            return false
        }
        update(root, 0, maxCoord, startTime, endTime - 1)
        return true
    }
}
```

```rust
#[derive(Default)]
struct SegNode {
    left: usize,
    right: usize,
    max_val: i32,
    lazy: i32,
}

struct MyCalendarTwo {
    nodes: Vec<SegNode>,
    max_coord: i32,
}

impl MyCalendarTwo {
    fn new() -> Self {
        Self {
            nodes: vec![SegNode::default(), SegNode::default()],
            max_coord: 1_000_000_000,
        }
    }

    fn query(&self, idx: usize, l: i32, r: i32, ql: i32, qr: i32) -> i32 {
        if idx == 0 {
            return 0;
        }
        if ql <= l && r <= qr {
            return self.nodes[idx].max_val;
        }

        let mid = l + (r - l) / 2;
        let mut res = 0;
        if ql <= mid {
            res = res.max(self.query(self.nodes[idx].left, l, mid, ql, qr));
        }
        if qr > mid {
            res = res.max(self.query(self.nodes[idx].right, mid + 1, r, ql, qr));
        }
        res + self.nodes[idx].lazy
    }

    fn update(&mut self, idx: usize, l: i32, r: i32, ql: i32, qr: i32) {
        if ql <= l && r <= qr {
            self.nodes[idx].lazy += 1;
            self.nodes[idx].max_val += 1;
            return;
        }

        let mid = l + (r - l) / 2;
        if ql <= mid {
            if self.nodes[idx].left == 0 {
                let child = self.nodes.len();
                self.nodes.push(SegNode::default());
                self.nodes[idx].left = child;
            }
            let left_idx = self.nodes[idx].left;
            self.update(left_idx, l, mid, ql, qr);
        }
        if qr > mid {
            if self.nodes[idx].right == 0 {
                let child = self.nodes.len();
                self.nodes.push(SegNode::default());
                self.nodes[idx].right = child;
            }
            let right_idx = self.nodes[idx].right;
            self.update(right_idx, mid + 1, r, ql, qr);
        }

        let left_max = self.nodes[self.nodes[idx].left].max_val;
        let right_max = self.nodes[self.nodes[idx].right].max_val;
        self.nodes[idx].max_val = self.nodes[idx].lazy + left_max.max(right_max);
    }

    fn book(&mut self, start_time: i32, end_time: i32) -> bool {
        if self.query(1, 0, self.max_coord, start_time, end_time - 1) >= 2 {
            return false;
        }
        self.update(1, 0, self.max_coord, start_time, end_time - 1);
        true
    }
}
```

```typescript
class SegNode {
    left: SegNode | null = null;
    right: SegNode | null = null;
    maxVal: number = 0;
    lazy: number = 0;
}

class MyCalendarTwo {
    private root: SegNode = new SegNode();
    private maxCoord: number = 1e9;

    constructor() {}

    private query(
        node: SegNode | null,
        l: number,
        r: number,
        ql: number,
        qr: number,
    ): number {
        if (!node) return 0;
        if (ql <= l && r <= qr) return node.maxVal;

        const mid = Math.floor((l + r) / 2);
        let res = 0;
        if (ql <= mid) {
            res = Math.max(res, this.query(node.left, l, mid, ql, qr));
        }
        if (qr > mid) {
            res = Math.max(res, this.query(node.right, mid + 1, r, ql, qr));
        }
        return res + node.lazy;
    }

    private update(
        node: SegNode,
        l: number,
        r: number,
        ql: number,
        qr: number,
    ): void {
        if (ql <= l && r <= qr) {
            node.lazy++;
            node.maxVal++;
            return;
        }

        const mid = Math.floor((l + r) / 2);
        if (ql <= mid) {
            if (!node.left) node.left = new SegNode();
            this.update(node.left, l, mid, ql, qr);
        }
        if (qr > mid) {
            if (!node.right) node.right = new SegNode();
            this.update(node.right, mid + 1, r, ql, qr);
        }

        const leftMax = node.left ? node.left.maxVal : 0;
        const rightMax = node.right ? node.right.maxVal : 0;
        node.maxVal = node.lazy + Math.max(leftMax, rightMax);
    }

    /**
     * @param {number} startTime
     * @param {number} endTime
     * @return {boolean}
     */
    book(startTime: number, endTime: number): boolean {
        if (
            this.query(this.root, 0, this.maxCoord, startTime, endTime - 1) >= 2
        ) {
            return false;
        }
        this.update(this.root, 0, this.maxCoord, startTime, endTime - 1);
        return true;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(\log C)$ per `book` call ($O(n \log C)$ total)
- Space complexity: $O(n \log C)$

> Where $n$ is the number of `book` calls and $C = 10^9$ is the coordinate range.

---

## Common Pitfalls

### Forgetting to Revert Failed Bookings in the Sweep Line Approach

When a candidate booking pushes the active count to `3`, leaving its `+1` at `startTime` and `-1` at `endTime` in the map corrupts all future calls. Always undo both deltas before returning `false`, and remove keys whose count returns to `0` so rejected bookings do not bloat the map.

### Treating Half-Open Intervals as Inclusive

Events are half-open `[startTime, endTime)`, meaning `[0, 5)` and `[5, 10)` do not overlap. Use strict inequalities `startTime < b && endTime > a` when checking intersections, and in the segment tree query and update `[startTime, endTime - 1]` rather than `[startTime, endTime]`.

### Checking Against `bookings` Only Instead of Separating Double Bookings

Seeing that a new event overlaps two existing events in `bookings` does **not** necessarily mean a triple booking occurred—for example, `[0, 10)` overlaps both `[0, 5)` and `[5, 10)`, yet the maximum concurrency is only `2`. You must check whether the new event intersects an already double-booked region (`overlaps`).
