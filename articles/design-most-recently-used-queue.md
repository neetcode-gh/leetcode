## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Arrays & Dynamic Lists** - Removing an element at an arbitrary index and appending to the back
- **Square Root Decomposition** - Partitioning a sequence into $\sqrt{n}$-sized blocks to balance lookup and update costs
- **Fenwick Tree (Binary Indexed Tree)** - Maintaining dynamic prefix sums and locating the $k$-th active element via binary lifting

---

## 1. Array Simulation

### Intuition

The most direct way to model the queue is a dynamic array holding the current sequence `[1, 2, ..., n]`. Whenever `fetch(k)` is called, we remove the element at 0-based index `k - 1` and append it to the end of the array.

Because both $n$ and the number of `fetch` calls are at most $2000$, shifting at most $2000$ elements per call is still fast enough to pass all test cases while serving as a clean baseline.

### Algorithm

1. In the constructor, initialize a dynamic array `nums` with values `1` through `n`.
2. In `fetch(k)`:
   - Remove and save the element at index `k - 1`.
   - Append the saved element to the end of `nums`.
   - Return the saved element.

::tabs-start

```python
class MRUQueue:

    def __init__(self, n: int):
        self.nums = list(range(1, n + 1))

    def fetch(self, k: int) -> int:
        val = self.nums.pop(k - 1)
        self.nums.append(val)
        return val
```

```java
class MRUQueue {
    private List<Integer> nums;

    public MRUQueue(int n) {
        nums = new ArrayList<>(n);
        for (int i = 1; i <= n; i++) {
            nums.add(i);
        }
    }

    public int fetch(int k) {
        int val = nums.remove(k - 1);
        nums.add(val);
        return val;
    }
}
```

```cpp
class MRUQueue {
private:
    vector<int> nums;

public:
    MRUQueue(int n) : nums(n) {
        for (int i = 0; i < n; i++) {
            nums[i] = i + 1;
        }
    }

    int fetch(int k) {
        int val = nums[k - 1];
        nums.erase(nums.begin() + (k - 1));
        nums.push_back(val);
        return val;
    }
};
```

```javascript
class MRUQueue {
    /**
     * @param {number} n
     */
    constructor(n) {
        this.nums = Array.from({ length: n }, (_, i) => i + 1);
    }

    /**
     * @param {number} k
     * @return {number}
     */
    fetch(k) {
        const val = this.nums.splice(k - 1, 1)[0];
        this.nums.push(val);
        return val;
    }
}
```

```csharp
public class MRUQueue {
    private List<int> nums;

    public MRUQueue(int n) {
        nums = new List<int>(n);
        for (int i = 1; i <= n; i++) {
            nums.Add(i);
        }
    }

    public int Fetch(int k) {
        int val = nums[k - 1];
        nums.RemoveAt(k - 1);
        nums.Add(val);
        return val;
    }
}
```

```go
type MRUQueue struct {
    nums []int
}

func Constructor(n int) *MRUQueue {
    nums := make([]int, n)
    for i := 0; i < n; i++ {
        nums[i] = i + 1
    }
    return &MRUQueue{nums: nums}
}

func (q *MRUQueue) Fetch(k int) int {
    val := q.nums[k-1]
    copy(q.nums[k-1:], q.nums[k:])
    q.nums[len(q.nums)-1] = val
    return val
}
```

```kotlin
class MRUQueue(n: Int) {
    private val nums = MutableList(n) { it + 1 }

    fun fetch(k: Int): Int {
        val valAtK = nums.removeAt(k - 1)
        nums.add(valAtK)
        return valAtK
    }
}
```

```swift
class MRUQueue {
    private var nums: [Int]

    init(_ n: Int) {
        nums = Array(1...n)
    }

    func fetch(_ k: Int) -> Int {
        let val = nums.remove(at: k - 1)
        nums.append(val)
        return val
    }
}
```

```rust
struct MRUQueue {
    nums: Vec<i32>,
}

impl MRUQueue {
    fn new(n: i32) -> Self {
        Self {
            nums: (1..=n).collect(),
        }
    }

    fn fetch(&mut self, k: i32) -> i32 {
        let val = self.nums.remove((k - 1) as usize);
        self.nums.push(val);
        val
    }
}
```

```typescript
class MRUQueue {
    private nums: number[];

    /**
     * @param {number} n
     */
    constructor(n: number) {
        this.nums = Array.from({ length: n }, (_, i) => i + 1);
    }

    /**
     * @param {number} k
     * @return {number}
     */
    fetch(k: number): number {
        const val = this.nums.splice(k - 1, 1)[0];
        this.nums.push(val);
        return val;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$ for the constructor, $O(n)$ for `fetch`
- Space complexity: $O(n)$

> Where $n$ is the initial size of the queue.

---

## 2. Square Root Decomposition

### Intuition

To beat $O(n)$ per `fetch`, we can split the sequence into buckets of size $B = \lfloor\sqrt{n}\rfloor$. Instead of shifting all $n$ elements on a removal, we scan at most $O(\sqrt{n})$ bucket lengths to find the target bucket, remove the element from that bucket in $O(\sqrt{n})$ time, and append it to the last bucket (starting a new bucket whenever the last bucket reaches size $B$).

Removing empty buckets keeps the structure tidy, and rebuilding the buckets whenever their count exceeds $2B + 2$ guarantees that the number of buckets stays $O(\sqrt{n})$. Because creating $B + 1$ new buckets requires at least $B^2 = \Omega(n)$ fetches, rebuilding costs $O(n)$ work once per $\Omega(n)$ operations—only $O(1)$ amortized per `fetch`.

### Algorithm

1. Compute integer block size $B = \lfloor\sqrt{n}\rfloor$ and partition `1..n` into buckets of size at most $B$.
2. In `fetch(k)`:
   - Walk through `buckets`, subtracting `buckets[i].length` from `k` while `k > buckets[i].length`, to locate the target bucket `i`.
   - Remove the element at index `k - 1` from `buckets[i]`.
   - If `buckets[i]` becomes empty, remove it from `buckets`.
   - If `buckets` is empty or the last bucket already has size $B$, append a new empty bucket.
   - Append the removed element to the last bucket.
   - If `buckets.length > 2 * B + 2`, flatten and rebuild the buckets into fresh chunks of size $B$.
3. Return the fetched element.

::tabs-start

```python
class MRUQueue:

    def __init__(self, n: int):
        self.block_size = 1
        while (self.block_size + 1) * (self.block_size + 1) <= n:
            self.block_size += 1

        self.buckets = []
        for start in range(1, n + 1, self.block_size):
            end = min(n + 1, start + self.block_size)
            self.buckets.append(list(range(start, end)))

    def _rebuild(self) -> None:
        flat = [val for bucket in self.buckets for val in bucket]
        self.buckets = [
            flat[i : i + self.block_size]
            for i in range(0, len(flat), self.block_size)
        ]

    def fetch(self, k: int) -> int:
        idx = 0
        while k > len(self.buckets[idx]):
            k -= len(self.buckets[idx])
            idx += 1

        val = self.buckets[idx].pop(k - 1)
        if not self.buckets[idx]:
            self.buckets.pop(idx)

        if not self.buckets or len(self.buckets[-1]) == self.block_size:
            self.buckets.append([])
        self.buckets[-1].append(val)

        if len(self.buckets) > 2 * self.block_size + 2:
            self._rebuild()

        return val
```

```java
class MRUQueue {
    private int blockSize;
    private List<List<Integer>> buckets;

    public MRUQueue(int n) {
        blockSize = 1;
        while ((blockSize + 1) * (blockSize + 1) <= n) {
            blockSize++;
        }

        buckets = new ArrayList<>();
        for (int start = 1; start <= n; start += blockSize) {
            List<Integer> bucket = new ArrayList<>();
            int end = Math.min(n, start + blockSize - 1);
            for (int v = start; v <= end; v++) {
                bucket.add(v);
            }
            buckets.add(bucket);
        }
    }

    private void rebuild() {
        List<Integer> flat = new ArrayList<>();
        for (List<Integer> bucket : buckets) {
            flat.addAll(bucket);
        }
        buckets.clear();
        for (int i = 0; i < flat.size(); i += blockSize) {
            buckets.add(new ArrayList<>(flat.subList(i, Math.min(flat.size(), i + blockSize))));
        }
    }

    public int fetch(int k) {
        int idx = 0;
        while (k > buckets.get(idx).size()) {
            k -= buckets.get(idx).size();
            idx++;
        }

        int val = buckets.get(idx).remove(k - 1);
        if (buckets.get(idx).isEmpty()) {
            buckets.remove(idx);
        }

        if (buckets.isEmpty() || buckets.get(buckets.size() - 1).size() == blockSize) {
            buckets.add(new ArrayList<>());
        }
        buckets.get(buckets.size() - 1).add(val);

        if (buckets.size() > 2 * blockSize + 2) {
            rebuild();
        }
        return val;
    }
}
```

```cpp
class MRUQueue {
private:
    int blockSize;
    vector<vector<int>> buckets;

    void rebuild() {
        vector<int> flat;
        for (const auto& bucket : buckets) {
            flat.insert(flat.end(), bucket.begin(), bucket.end());
        }
        buckets.clear();
        for (int i = 0; i < (int)flat.size(); i += blockSize) {
            int end = min((int)flat.size(), i + blockSize);
            buckets.emplace_back(flat.begin() + i, flat.begin() + end);
        }
    }

public:
    MRUQueue(int n) {
        blockSize = 1;
        while ((blockSize + 1) * (blockSize + 1) <= n) {
            blockSize++;
        }

        for (int start = 1; start <= n; start += blockSize) {
            vector<int> bucket;
            int end = min(n, start + blockSize - 1);
            for (int v = start; v <= end; v++) {
                bucket.push_back(v);
            }
            buckets.push_back(move(bucket));
        }
    }

    int fetch(int k) {
        int idx = 0;
        while (k > (int)buckets[idx].size()) {
            k -= buckets[idx].size();
            idx++;
        }

        int val = buckets[idx][k - 1];
        buckets[idx].erase(buckets[idx].begin() + (k - 1));
        if (buckets[idx].empty()) {
            buckets.erase(buckets.begin() + idx);
        }

        if (buckets.empty() || (int)buckets.back().size() == blockSize) {
            buckets.emplace_back();
        }
        buckets.back().push_back(val);

        if ((int)buckets.size() > 2 * blockSize + 2) {
            rebuild();
        }
        return val;
    }
};
```

```javascript
class MRUQueue {
    /**
     * @param {number} n
     */
    constructor(n) {
        this.blockSize = 1;
        while ((this.blockSize + 1) * (this.blockSize + 1) <= n) {
            this.blockSize++;
        }

        this.buckets = [];
        for (let start = 1; start <= n; start += this.blockSize) {
            const bucket = [];
            const end = Math.min(n, start + this.blockSize - 1);
            for (let v = start; v <= end; v++) {
                bucket.push(v);
            }
            this.buckets.push(bucket);
        }
    }

    /**
     * @return {void}
     */
    rebuild() {
        const flat = [];
        for (const bucket of this.buckets) {
            for (const v of bucket) {
                flat.push(v);
            }
        }
        this.buckets = [];
        for (let i = 0; i < flat.length; i += this.blockSize) {
            this.buckets.push(flat.slice(i, i + this.blockSize));
        }
    }

    /**
     * @param {number} k
     * @return {number}
     */
    fetch(k) {
        let idx = 0;
        while (k > this.buckets[idx].length) {
            k -= this.buckets[idx].length;
            idx++;
        }

        const val = this.buckets[idx].splice(k - 1, 1)[0];
        if (this.buckets[idx].length === 0) {
            this.buckets.splice(idx, 1);
        }

        if (
            this.buckets.length === 0 ||
            this.buckets[this.buckets.length - 1].length === this.blockSize
        ) {
            this.buckets.push([]);
        }
        this.buckets[this.buckets.length - 1].push(val);

        if (this.buckets.length > 2 * this.blockSize + 2) {
            this.rebuild();
        }
        return val;
    }
}
```

```csharp
public class MRUQueue {
    private int blockSize;
    private List<List<int>> buckets;

    public MRUQueue(int n) {
        blockSize = 1;
        while ((blockSize + 1) * (blockSize + 1) <= n) {
            blockSize++;
        }

        buckets = new List<List<int>>();
        for (int start = 1; start <= n; start += blockSize) {
            List<int> bucket = new List<int>();
            int end = Math.Min(n, start + blockSize - 1);
            for (int v = start; v <= end; v++) {
                bucket.Add(v);
            }
            buckets.Add(bucket);
        }
    }

    private void Rebuild() {
        List<int> flat = new List<int>();
        foreach (var bucket in buckets) {
            flat.AddRange(bucket);
        }
        buckets.Clear();
        for (int i = 0; i < flat.Count; i += blockSize) {
            int count = Math.Min(blockSize, flat.Count - i);
            buckets.Add(flat.GetRange(i, count));
        }
    }

    public int Fetch(int k) {
        int idx = 0;
        while (k > buckets[idx].Count) {
            k -= buckets[idx].Count;
            idx++;
        }

        int val = buckets[idx][k - 1];
        buckets[idx].RemoveAt(k - 1);
        if (buckets[idx].Count == 0) {
            buckets.RemoveAt(idx);
        }

        if (buckets.Count == 0 || buckets[buckets.Count - 1].Count == blockSize) {
            buckets.Add(new List<int>());
        }
        buckets[buckets.Count - 1].Add(val);

        if (buckets.Count > 2 * blockSize + 2) {
            Rebuild();
        }
        return val;
    }
}
```

```go
type MRUQueue struct {
    blockSize int
    buckets   [][]int
}

func Constructor(n int) *MRUQueue {
    blockSize := 1
    for (blockSize+1)*(blockSize+1) <= n {
        blockSize++
    }

    buckets := [][]int{}
    for start := 1; start <= n; start += blockSize {
        end := start + blockSize - 1
        if end > n {
            end = n
        }
        bucket := make([]int, 0, end-start+1)
        for v := start; v <= end; v++ {
            bucket = append(bucket, v)
        }
        buckets = append(buckets, bucket)
    }
    return &MRUQueue{blockSize: blockSize, buckets: buckets}
}

func (q *MRUQueue) rebuild() {
    flat := []int{}
    for _, bucket := range q.buckets {
        flat = append(flat, bucket...)
    }
    q.buckets = q.buckets[:0]
    for i := 0; i < len(flat); i += q.blockSize {
        end := i + q.blockSize
        if end > len(flat) {
            end = len(flat)
        }
        chunk := make([]int, end-i)
        copy(chunk, flat[i:end])
        q.buckets = append(q.buckets, chunk)
    }
}

func (q *MRUQueue) Fetch(k int) int {
    idx := 0
    for k > len(q.buckets[idx]) {
        k -= len(q.buckets[idx])
        idx++
    }

    bucket := q.buckets[idx]
    val := bucket[k-1]
    q.buckets[idx] = append(bucket[:k-1], bucket[k:]...)
    if len(q.buckets[idx]) == 0 {
        q.buckets = append(q.buckets[:idx], q.buckets[idx+1:]...)
    }

    if len(q.buckets) == 0 || len(q.buckets[len(q.buckets)-1]) == q.blockSize {
        q.buckets = append(q.buckets, make([]int, 0, q.blockSize))
    }
    last := len(q.buckets) - 1
    q.buckets[last] = append(q.buckets[last], val)

    if len(q.buckets) > 2*q.blockSize+2 {
        q.rebuild()
    }
    return val
}
```

```kotlin
class MRUQueue(n: Int) {
    private var blockSize = 1
    private val buckets = mutableListOf<MutableList<Int>>()

    init {
        while ((blockSize + 1) * (blockSize + 1) <= n) {
            blockSize++
        }
        var start = 1
        while (start <= n) {
            val end = minOf(n, start + blockSize - 1)
            val bucket = mutableListOf<Int>()
            for (v in start..end) {
                bucket.add(v)
            }
            buckets.add(bucket)
            start += blockSize
        }
    }

    private fun rebuild() {
        val flat = mutableListOf<Int>()
        for (bucket in buckets) {
            flat.addAll(bucket)
        }
        buckets.clear()
        var i = 0
        while (i < flat.size) {
            val end = minOf(flat.size, i + blockSize)
            buckets.add(flat.subList(i, end).toMutableList())
            i += blockSize
        }
    }

    fun fetch(k: Int): Int {
        var rem = k
        var idx = 0
        while (rem > buckets[idx].size) {
            rem -= buckets[idx].size
            idx++
        }

        val valAtK = buckets[idx].removeAt(rem - 1)
        if (buckets[idx].isEmpty()) {
            buckets.removeAt(idx)
        }

        if (buckets.isEmpty() || buckets.last().size == blockSize) {
            buckets.add(mutableListOf())
        }
        buckets.last().add(valAtK)

        if (buckets.size > 2 * blockSize + 2) {
            rebuild()
        }
        return valAtK
    }
}
```

```swift
class MRUQueue {
    private var blockSize: Int
    private var buckets: [[Int]]

    init(_ n: Int) {
        blockSize = 1
        while (blockSize + 1) * (blockSize + 1) <= n {
            blockSize += 1
        }

        buckets = []
        var start = 1
        while start <= n {
            let end = min(n, start + blockSize - 1)
            buckets.append(Array(start...end))
            start += blockSize
        }
    }

    private func rebuild() {
        var flat: [Int] = []
        for bucket in buckets {
            flat.append(contentsOf: bucket)
        }
        buckets.removeAll(keepingCapacity: true)
        var i = 0
        while i < flat.count {
            let end = min(flat.count, i + blockSize)
            buckets.append(Array(flat[i..<end]))
            i += blockSize
        }
    }

    func fetch(_ k: Int) -> Int {
        var rem = k
        var idx = 0
        while rem > buckets[idx].count {
            rem -= buckets[idx].count
            idx += 1
        }

        let val = buckets[idx].remove(at: rem - 1)
        if buckets[idx].isEmpty {
            buckets.remove(at: idx)
        }

        if buckets.isEmpty || buckets[buckets.count - 1].count == blockSize {
            buckets.append([])
        }
        buckets[buckets.count - 1].append(val)

        if buckets.count > 2 * blockSize + 2 {
            rebuild()
        }
        return val
    }
}
```

```rust
struct MRUQueue {
    block_size: usize,
    buckets: Vec<Vec<i32>>,
}

impl MRUQueue {
    fn new(n: i32) -> Self {
        let n_usize = n as usize;
        let mut block_size = 1;
        while (block_size + 1) * (block_size + 1) <= n_usize {
            block_size += 1;
        }

        let mut buckets = Vec::new();
        let mut start = 1;
        while start <= n {
            let end = (start + block_size as i32 - 1).min(n);
            buckets.push((start..=end).collect());
            start += block_size as i32;
        }

        Self {
            block_size,
            buckets,
        }
    }

    fn rebuild(&mut self) {
        let mut flat = Vec::new();
        for bucket in &self.buckets {
            flat.extend_from_slice(bucket);
        }
        self.buckets.clear();
        for chunk in flat.chunks(self.block_size) {
            self.buckets.push(chunk.to_vec());
        }
    }

    fn fetch(&mut self, k: i32) -> i32 {
        let mut rem = k as usize;
        let mut idx = 0;
        while rem > self.buckets[idx].len() {
            rem -= self.buckets[idx].len();
            idx += 1;
        }

        let val = self.buckets[idx].remove(rem - 1);
        if self.buckets[idx].is_empty() {
            self.buckets.remove(idx);
        }

        if self.buckets.is_empty()
            || self.buckets.last().unwrap().len() == self.block_size
        {
            self.buckets.push(Vec::new());
        }
        self.buckets.last_mut().unwrap().push(val);

        if self.buckets.len() > 2 * self.block_size + 2 {
            self.rebuild();
        }
        val
    }
}
```

```typescript
class MRUQueue {
    private blockSize: number;
    private buckets: number[][];

    /**
     * @param {number} n
     */
    constructor(n: number) {
        this.blockSize = 1;
        while ((this.blockSize + 1) * (this.blockSize + 1) <= n) {
            this.blockSize++;
        }

        this.buckets = [];
        for (let start = 1; start <= n; start += this.blockSize) {
            const bucket: number[] = [];
            const end = Math.min(n, start + this.blockSize - 1);
            for (let v = start; v <= end; v++) {
                bucket.push(v);
            }
            this.buckets.push(bucket);
        }
    }

    /**
     * @return {void}
     */
    private rebuild(): void {
        const flat: number[] = [];
        for (const bucket of this.buckets) {
            for (const v of bucket) {
                flat.push(v);
            }
        }
        this.buckets = [];
        for (let i = 0; i < flat.length; i += this.blockSize) {
            this.buckets.push(flat.slice(i, i + this.blockSize));
        }
    }

    /**
     * @param {number} k
     * @return {number}
     */
    fetch(k: number): number {
        let idx = 0;
        while (k > this.buckets[idx].length) {
            k -= this.buckets[idx].length;
            idx++;
        }

        const val = this.buckets[idx].splice(k - 1, 1)[0];
        if (this.buckets[idx].length === 0) {
            this.buckets.splice(idx, 1);
        }

        if (
            this.buckets.length === 0 ||
            this.buckets[this.buckets.length - 1].length === this.blockSize
        ) {
            this.buckets.push([]);
        }
        this.buckets[this.buckets.length - 1].push(val);

        if (this.buckets.length > 2 * this.blockSize + 2) {
            this.rebuild();
        }
        return val;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$ for the constructor, $O(\sqrt{n})$ amortized for `fetch`
- Space complexity: $O(n)$

> Where $n$ is the initial size of the queue.

---

## 3. Fenwick Tree (Binary Indexed Tree)

### Intuition

Instead of physically moving elements to close gaps, we can assign each element a slot in a larger 1-indexed array of capacity `n + 2002` (enough for the initial `n` values plus up to `2000` fetches). Moving the $k$-th element to the back becomes two $O(\log m)$ operations: mark its old slot as empty (`-1`) and place its value into the next unused tail slot (`+1`).

A Fenwick Tree (Binary Indexed Tree) maintains prefix counts of occupied slots. Because every prefix sum is non-decreasing, we can walk down the tree's powers of two (binary lifting) to locate the $k$-th occupied slot in a single $O(\log m)$ pass rather than $O(\log^2 m)$ binary search.

### Algorithm

1. Allocate 1-indexed arrays `bit` and `values` of size `size = n + 2002`, and set `tail = n`.
2. Precompute `maxStep` as the largest power of two strictly less than `size`.
3. For each `i` from `1` to `n`, set `values[i] = i` and update `add(i, 1)` in the Fenwick Tree.
4. In `fetch(k)`:
   - Set `pos = 0` and iterate `step` from `maxStep` down to `1`, halving each time:
     - If `pos + step < size` and `bit[pos + step] < k`, subtract `bit[pos + step]` from `k` and advance `pos += step`.
   - The $k$-th occupied slot is `target = pos + 1`.
   - Read `val = values[target]`, call `add(target, -1)`, increment `tail`, set `values[tail] = val`, and call `add(tail, 1)`.
   - Return `val`.

::tabs-start

```python
class MRUQueue:

    def __init__(self, n: int):
        self.tail = n
        self.size = n + 2002
        self.bit = [0] * self.size
        self.values = [0] * self.size
        self.max_step = 1
        while (self.max_step << 1) < self.size:
            self.max_step <<= 1

        for i in range(1, n + 1):
            self.values[i] = i
            self._add(i, 1)

    def _add(self, i: int, delta: int) -> None:
        while i < self.size:
            self.bit[i] += delta
            i += i & -i

    def fetch(self, k: int) -> int:
        pos = 0
        step = self.max_step
        while step > 0:
            nxt = pos + step
            if nxt < self.size and self.bit[nxt] < k:
                k -= self.bit[nxt]
                pos = nxt
            step >>= 1

        target = pos + 1
        val = self.values[target]
        self._add(target, -1)
        self.tail += 1
        self.values[self.tail] = val
        self._add(self.tail, 1)
        return val
```

```java
class MRUQueue {
    private int tail;
    private int size;
    private int maxStep;
    private int[] bit;
    private int[] values;

    public MRUQueue(int n) {
        tail = n;
        size = n + 2002;
        bit = new int[size];
        values = new int[size];
        maxStep = 1;
        while ((maxStep << 1) < size) {
            maxStep <<= 1;
        }

        for (int i = 1; i <= n; i++) {
            values[i] = i;
            add(i, 1);
        }
    }

    private void add(int i, int delta) {
        for (; i < size; i += i & -i) {
            bit[i] += delta;
        }
    }

    public int fetch(int k) {
        int pos = 0;
        for (int step = maxStep; step > 0; step >>= 1) {
            int next = pos + step;
            if (next < size && bit[next] < k) {
                k -= bit[next];
                pos = next;
            }
        }

        int target = pos + 1;
        int val = values[target];
        add(target, -1);
        values[++tail] = val;
        add(tail, 1);
        return val;
    }
}
```

```cpp
class MRUQueue {
private:
    int tail;
    int size;
    int maxStep;
    vector<int> bit;
    vector<int> values;

    void add(int i, int delta) {
        for (; i < size; i += i & -i) {
            bit[i] += delta;
        }
    }

public:
    MRUQueue(int n) : tail(n), size(n + 2002), bit(n + 2002, 0), values(n + 2002, 0) {
        maxStep = 1;
        while ((maxStep << 1) < size) {
            maxStep <<= 1;
        }

        for (int i = 1; i <= n; i++) {
            values[i] = i;
            add(i, 1);
        }
    }

    int fetch(int k) {
        int pos = 0;
        for (int step = maxStep; step > 0; step >>= 1) {
            int next = pos + step;
            if (next < size && bit[next] < k) {
                k -= bit[next];
                pos = next;
            }
        }

        int target = pos + 1;
        int val = values[target];
        add(target, -1);
        values[++tail] = val;
        add(tail, 1);
        return val;
    }
};
```

```javascript
class MRUQueue {
    /**
     * @param {number} n
     */
    constructor(n) {
        this.tail = n;
        this.size = n + 2002;
        this.bit = new Array(this.size).fill(0);
        this.values = new Array(this.size).fill(0);
        this.maxStep = 1;
        while (this.maxStep << 1 < this.size) {
            this.maxStep <<= 1;
        }

        for (let i = 1; i <= n; i++) {
            this.values[i] = i;
            this.add(i, 1);
        }
    }

    /**
     * @param {number} i
     * @param {number} delta
     * @return {void}
     */
    add(i, delta) {
        for (; i < this.size; i += i & -i) {
            this.bit[i] += delta;
        }
    }

    /**
     * @param {number} k
     * @return {number}
     */
    fetch(k) {
        let pos = 0;
        for (let step = this.maxStep; step > 0; step >>= 1) {
            const next = pos + step;
            if (next < this.size && this.bit[next] < k) {
                k -= this.bit[next];
                pos = next;
            }
        }

        const target = pos + 1;
        const val = this.values[target];
        this.add(target, -1);
        this.values[++this.tail] = val;
        this.add(this.tail, 1);
        return val;
    }
}
```

```csharp
public class MRUQueue {
    private int tail;
    private int size;
    private int maxStep;
    private int[] bit;
    private int[] values;

    public MRUQueue(int n) {
        tail = n;
        size = n + 2002;
        bit = new int[size];
        values = new int[size];
        maxStep = 1;
        while ((maxStep << 1) < size) {
            maxStep <<= 1;
        }

        for (int i = 1; i <= n; i++) {
            values[i] = i;
            Add(i, 1);
        }
    }

    private void Add(int i, int delta) {
        for (; i < size; i += i & -i) {
            bit[i] += delta;
        }
    }

    public int Fetch(int k) {
        int pos = 0;
        for (int step = maxStep; step > 0; step >>= 1) {
            int next = pos + step;
            if (next < size && bit[next] < k) {
                k -= bit[next];
                pos = next;
            }
        }

        int target = pos + 1;
        int val = values[target];
        Add(target, -1);
        values[++tail] = val;
        Add(tail, 1);
        return val;
    }
}
```

```go
type MRUQueue struct {
    tail    int
    size    int
    maxStep int
    bit     []int
    values  []int
}

func Constructor(n int) *MRUQueue {
    size := n + 2002
    maxStep := 1
    for (maxStep << 1) < size {
        maxStep <<= 1
    }

    q := &MRUQueue{
        tail:    n,
        size:    size,
        maxStep: maxStep,
        bit:     make([]int, size),
        values:  make([]int, size),
    }
    for i := 1; i <= n; i++ {
        q.values[i] = i
        q.add(i, 1)
    }
    return q
}

func (q *MRUQueue) add(i, delta int) {
    for ; i < q.size; i += i & -i {
        q.bit[i] += delta
    }
}

func (q *MRUQueue) Fetch(k int) int {
    pos := 0
    for step := q.maxStep; step > 0; step >>= 1 {
        next := pos + step
        if next < q.size && q.bit[next] < k {
            k -= q.bit[next]
            pos = next
        }
    }

    target := pos + 1
    val := q.values[target]
    q.add(target, -1)
    q.tail++
    q.values[q.tail] = val
    q.add(q.tail, 1)
    return val
}
```

```kotlin
class MRUQueue(n: Int) {
    private var tail = n
    private val size = n + 2002
    private var maxStep = 1
    private val bit = IntArray(size)
    private val values = IntArray(size)

    init {
        while ((maxStep shl 1) < size) {
            maxStep = maxStep shl 1
        }
        for (i in 1..n) {
            values[i] = i
            add(i, 1)
        }
    }

    private fun add(index: Int, delta: Int) {
        var i = index
        while (i < size) {
            bit[i] += delta
            i += i and -i
        }
    }

    fun fetch(k: Int): Int {
        var rem = k
        var pos = 0
        var step = maxStep
        while (step > 0) {
            val next = pos + step
            if (next < size && bit[next] < rem) {
                rem -= bit[next]
                pos = next
            }
            step = step shr 1
        }

        val target = pos + 1
        val valAtK = values[target]
        add(target, -1)
        tail++
        values[tail] = valAtK
        add(tail, 1)
        return valAtK
    }
}
```

```swift
class MRUQueue {
    private var tail: Int
    private let size: Int
    private var maxStep: Int
    private var bit: [Int]
    private var values: [Int]

    init(_ n: Int) {
        tail = n
        size = n + 2002
        bit = Array(repeating: 0, count: size)
        values = Array(repeating: 0, count: size)
        maxStep = 1
        while (maxStep << 1) < size {
            maxStep <<= 1
        }

        for i in 1...n {
            values[i] = i
            add(i, 1)
        }
    }

    private func add(_ index: Int, _ delta: Int) {
        var i = index
        while i < size {
            bit[i] += delta
            i += i & -i
        }
    }

    func fetch(_ k: Int) -> Int {
        var rem = k
        var pos = 0
        var step = maxStep
        while step > 0 {
            let next = pos + step
            if next < size && bit[next] < rem {
                rem -= bit[next]
                pos = next
            }
            step >>= 1
        }

        let target = pos + 1
        let val = values[target]
        add(target, -1)
        tail += 1
        values[tail] = val
        add(tail, 1)
        return val
    }
}
```

```rust
struct MRUQueue {
    tail: usize,
    size: usize,
    max_step: usize,
    bit: Vec<i32>,
    values: Vec<i32>,
}

impl MRUQueue {
    fn new(n: i32) -> Self {
        let size = n as usize + 2002;
        let mut max_step = 1;
        while (max_step << 1) < size {
            max_step <<= 1;
        }

        let mut q = Self {
            tail: n as usize,
            size,
            max_step,
            bit: vec![0; size],
            values: vec![0; size],
        };
        for i in 1..=n as usize {
            q.values[i] = i as i32;
            q.add(i, 1);
        }
        q
    }

    fn add(&mut self, mut i: usize, delta: i32) {
        while i < self.size {
            self.bit[i] += delta;
            i += i & i.wrapping_neg();
        }
    }

    fn fetch(&mut self, mut k: i32) -> i32 {
        let mut pos = 0;
        let mut step = self.max_step;
        while step > 0 {
            let next = pos + step;
            if next < self.size && self.bit[next] < k {
                k -= self.bit[next];
                pos = next;
            }
            step >>= 1;
        }

        let target = pos + 1;
        let val = self.values[target];
        self.add(target, -1);
        self.tail += 1;
        self.values[self.tail] = val;
        self.add(self.tail, 1);
        val
    }
}
```

```typescript
class MRUQueue {
    private tail: number;
    private size: number;
    private maxStep: number;
    private bit: number[];
    private values: number[];

    /**
     * @param {number} n
     */
    constructor(n: number) {
        this.tail = n;
        this.size = n + 2002;
        this.bit = new Array(this.size).fill(0);
        this.values = new Array(this.size).fill(0);
        this.maxStep = 1;
        while (this.maxStep << 1 < this.size) {
            this.maxStep <<= 1;
        }

        for (let i = 1; i <= n; i++) {
            this.values[i] = i;
            this.add(i, 1);
        }
    }

    /**
     * @param {number} i
     * @param {number} delta
     * @return {void}
     */
    private add(i: number, delta: number): void {
        for (; i < this.size; i += i & -i) {
            this.bit[i] += delta;
        }
    }

    /**
     * @param {number} k
     * @return {number}
     */
    fetch(k: number): number {
        let pos = 0;
        for (let step = this.maxStep; step > 0; step >>= 1) {
            const next = pos + step;
            if (next < this.size && this.bit[next] < k) {
                k -= this.bit[next];
                pos = next;
            }
        }

        const target = pos + 1;
        const val = this.values[target];
        this.add(target, -1);
        this.values[++this.tail] = val;
        this.add(this.tail, 1);
        return val;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log(n + q))$ for the constructor, $O(\log(n + q))$ for `fetch`
- Space complexity: $O(n + q)$

> Where $n$ is the initial size of the queue and $q$ is the maximum number of `fetch` calls ($q \le 2000$).

---

## Common Pitfalls

### Off-by-One Indexing Between 1-Based `k` and 0-Based Arrays

The `fetch(k)` position is 1-based (`1 <= k <= n`), whereas arrays and lists are 0-indexed. Accessing `nums[k]` instead of `nums[k - 1]` skips the first element and throws an out-of-bounds error when fetching the last element (`k = n`).

### Using `<=` Instead of `<` During Fenwick Tree Binary Lifting

Binary lifting must find the largest prefix `pos` whose sum is strictly **less than** `k`, so that `pos + 1` is the first index where the prefix sum reaches `k`. Checking `bit[next] <= k` overshoots into trailing zero-valued (vacated) slots and returns an already-removed element.
