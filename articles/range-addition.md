## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Difference Arrays & Prefix Sums** - Recording range updates at boundary indices and reconstructing final values with a running sum
- **Line Sweep** - Modeling interval start and end events along an index axis
- **Binary Indexed Tree (Fenwick Tree)** - Supporting $O(\log n)$ point updates and prefix sum queries
- **Segment Tree with Lazy Propagation** - Handling range updates and queries in $O(\log n)$ time by deferring updates to child nodes

---

## 1. Brute Force

### Intuition

We can simulate each update directly on an array of `length` zeros. For every triple `[start, end, inc]`, we iterate from `start` through `end` inclusive and add `inc` to each element. This is straightforward to implement, though it becomes slow when both `length` and the number of updates are large.

### Algorithm

1. Initialize an array `res` of size `length` filled with `0`.
2. For each update `[start, end, inc]` in `updates`:
   - For every index `i` from `start` to `end` inclusive, add `inc` to `res[i]`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def getModifiedArray(self, length: int, updates: List[List[int]]) -> List[int]:
        res = [0] * length
        for start, end, inc in updates:
            for i in range(start, end + 1):
                res[i] += inc
        return res
```

```java
public class Solution {
    public int[] getModifiedArray(int length, int[][] updates) {
        int[] res = new int[length];
        for (int[] u : updates) {
            for (int i = u[0]; i <= u[1]; i++) {
                res[i] += u[2];
            }
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<int> getModifiedArray(int length, vector<vector<int>>& updates) {
        vector<int> res(length, 0);
        for (auto& u : updates) {
            for (int i = u[0]; i <= u[1]; i++) {
                res[i] += u[2];
            }
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} length
     * @param {number[][]} updates
     * @return {number[]}
     */
    getModifiedArray(length, updates) {
        const res = new Array(length).fill(0);
        for (const [start, end, inc] of updates) {
            for (let i = start; i <= end; i++) {
                res[i] += inc;
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int[] GetModifiedArray(int length, int[][] updates) {
        int[] res = new int[length];
        foreach (int[] u in updates) {
            for (int i = u[0]; i <= u[1]; i++) {
                res[i] += u[2];
            }
        }
        return res;
    }
}
```

```go
func getModifiedArray(length int, updates [][]int) []int {
    res := make([]int, length)
    for _, u := range updates {
        for i := u[0]; i <= u[1]; i++ {
            res[i] += u[2]
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun getModifiedArray(length: Int, updates: Array<IntArray>): IntArray {
        val res = IntArray(length)
        for (u in updates) {
            for (i in u[0]..u[1]) {
                res[i] += u[2]
            }
        }
        return res
    }
}
```

```swift
class Solution {
    func getModifiedArray(_ length: Int, _ updates: [[Int]]) -> [Int] {
        var res = [Int](repeating: 0, count: length)
        for u in updates {
            for i in u[0]...u[1] {
                res[i] += u[2]
            }
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn get_modified_array(length: i32, updates: Vec<Vec<i32>>) -> Vec<i32> {
        let mut res = vec![0; length as usize];
        for u in &updates {
            for i in u[0] as usize..=u[1] as usize {
                res[i] += u[2];
            }
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} length
     * @param {number[][]} updates
     * @return {number[]}
     */
    getModifiedArray(length: number, updates: number[][]): number[] {
        const res: number[] = new Array(length).fill(0);
        for (const [start, end, inc] of updates) {
            for (let i = start; i <= end; i++) {
                res[i] += inc;
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n * k)$
- Space complexity: $O(1)$ extra space.

> Where $n$ is $length$ and $k$ is the number of updates.

---

## 2. Binary Indexed Tree (Fenwick Tree)

### Intuition

A range addition on `[left, right]` is equivalent to adding `+delta` at `left` and `-delta` at `right + 1` in a difference array, where the value at any index `i` is the prefix sum of differences from `0` to `i`. Storing this difference array in a Binary Indexed Tree supports both point updates and prefix sum queries in $O(\log n)$ time, which is especially useful if queries were interleaved with updates.

### Algorithm

1. Create a 1-indexed `BIT` of internal size `length + 2` (so `right + 1` remains in bounds even when `right == length - 1`).
2. For each `[start, end, inc]` in `updates`, call `range_update(start, end, inc)`, which executes `update(start, inc)` and `update(end + 1, -inc)`.
3. For each index `i` from `0` to `length - 1`, compute `res[i] = bit.prefix_sum(i)`.
4. Return `res`.

::tabs-start

```python
class BIT:
    def __init__(self, size):
        self.n = size + 2
        self.tree = [0] * self.n

    def update(self, index, delta):
        index += 1
        while index < self.n:
            self.tree[index] += delta
            index += index & -index

    def prefix_sum(self, index):
        index += 1
        total = 0
        while index > 0:
            total += self.tree[index]
            index -= index & -index
        return total

    def range_update(self, left, right, delta):
        self.update(left, delta)
        self.update(right + 1, -delta)

class Solution:
    def getModifiedArray(self, length: int, updates: List[List[int]]) -> List[int]:
        bit = BIT(length)
        for start, end, inc in updates:
            bit.range_update(start, end, inc)
        return [bit.prefix_sum(i) for i in range(length)]
```

```java
class BIT {
    int[] tree;
    int n;

    public BIT(int size) {
        n = size + 2;
        tree = new int[n];
    }

    public void update(int index, int delta) {
        index++;
        while (index < n) {
            tree[index] += delta;
            index += index & -index;
        }
    }

    public int prefixSum(int index) {
        index++;
        int sum = 0;
        while (index > 0) {
            sum += tree[index];
            index -= index & -index;
        }
        return sum;
    }

    public void rangeUpdate(int left, int right, int delta) {
        update(left, delta);
        update(right + 1, -delta);
    }
}

public class Solution {
    public int[] getModifiedArray(int length, int[][] updates) {
        BIT bit = new BIT(length);
        for (int[] u : updates) {
            bit.rangeUpdate(u[0], u[1], u[2]);
        }
        int[] res = new int[length];
        for (int i = 0; i < length; i++) {
            res[i] = bit.prefixSum(i);
        }
        return res;
    }
}
```

```cpp
class BIT {
    vector<int> tree;
    int n;
public:
    BIT(int size) {
        n = size + 2;
        tree.assign(n, 0);
    }

    void update(int index, int delta) {
        index++;
        while (index < n) {
            tree[index] += delta;
            index += index & -index;
        }
    }

    int prefixSum(int index) {
        index++;
        int sum = 0;
        while (index > 0) {
            sum += tree[index];
            index -= index & -index;
        }
        return sum;
    }

    void rangeUpdate(int left, int right, int delta) {
        update(left, delta);
        update(right + 1, -delta);
    }
};

class Solution {
public:
    vector<int> getModifiedArray(int length, vector<vector<int>>& updates) {
        BIT bit(length);
        for (auto& u : updates) {
            bit.rangeUpdate(u[0], u[1], u[2]);
        }
        vector<int> res(length);
        for (int i = 0; i < length; i++) {
            res[i] = bit.prefixSum(i);
        }
        return res;
    }
};
```

```javascript
class BIT {
    /**
     * @constructor
     * @param {number} size
     */
    constructor(size) {
        this.n = size + 2;
        this.tree = new Array(this.n).fill(0);
    }

    /**
     * @param {number} index
     * @param {number} delta
     * @return {void}
     */
    update(index, delta) {
        index++;
        while (index < this.n) {
            this.tree[index] += delta;
            index += index & -index;
        }
    }

    /**
     * @param {number} index
     * @return {number}
     */
    prefixSum(index) {
        index++;
        let sum = 0;
        while (index > 0) {
            sum += this.tree[index];
            index -= index & -index;
        }
        return sum;
    }

    /**
     * @param {number} left
     * @param {number} right
     * @param {number} delta
     * @return {void}
     */
    rangeUpdate(left, right, delta) {
        this.update(left, delta);
        this.update(right + 1, -delta);
    }
}

class Solution {
    /**
     * @param {number} length
     * @param {number[][]} updates
     * @return {number[]}
     */
    getModifiedArray(length, updates) {
        const bit = new BIT(length);
        for (const [start, end, inc] of updates) {
            bit.rangeUpdate(start, end, inc);
        }
        const res = new Array(length);
        for (let i = 0; i < length; i++) {
            res[i] = bit.prefixSum(i);
        }
        return res;
    }
}
```

```csharp
public class BIT {
    private int[] tree;
    private int n;

    public BIT(int size) {
        n = size + 2;
        tree = new int[n];
    }

    public void Update(int index, int delta) {
        index++;
        while (index < n) {
            tree[index] += delta;
            index += index & -index;
        }
    }

    public int PrefixSum(int index) {
        index++;
        int sum = 0;
        while (index > 0) {
            sum += tree[index];
            index -= index & -index;
        }
        return sum;
    }

    public void RangeUpdate(int left, int right, int delta) {
        Update(left, delta);
        Update(right + 1, -delta);
    }
}

public class Solution {
    public int[] GetModifiedArray(int length, int[][] updates) {
        BIT bit = new BIT(length);
        foreach (int[] u in updates) {
            bit.RangeUpdate(u[0], u[1], u[2]);
        }
        int[] res = new int[length];
        for (int i = 0; i < length; i++) {
            res[i] = bit.PrefixSum(i);
        }
        return res;
    }
}
```

```go
type BIT struct {
    tree []int
    n    int
}

func NewBIT(size int) *BIT {
    n := size + 2
    return &BIT{
        tree: make([]int, n),
        n:    n,
    }
}

func (b *BIT) Update(index, delta int) {
    index++
    for index < b.n {
        b.tree[index] += delta
        index += index & -index
    }
}

func (b *BIT) PrefixSum(index int) int {
    index++
    sum := 0
    for index > 0 {
        sum += b.tree[index]
        index -= index & -index
    }
    return sum
}

func (b *BIT) RangeUpdate(left, right, delta int) {
    b.Update(left, delta)
    b.Update(right+1, -delta)
}

func getModifiedArray(length int, updates [][]int) []int {
    bit := NewBIT(length)
    for _, u := range updates {
        bit.RangeUpdate(u[0], u[1], u[2])
    }
    res := make([]int, length)
    for i := 0; i < length; i++ {
        res[i] = bit.PrefixSum(i)
    }
    return res
}
```

```kotlin
class BIT(size: Int) {
    private val n = size + 2
    private val tree = IntArray(n)

    fun update(index: Int, delta: Int) {
        var i = index + 1
        while (i < n) {
            tree[i] += delta
            i += i and -i
        }
    }

    fun prefixSum(index: Int): Int {
        var i = index + 1
        var sum = 0
        while (i > 0) {
            sum += tree[i]
            i -= i and -i
        }
        return sum
    }

    fun rangeUpdate(left: Int, right: Int, delta: Int) {
        update(left, delta)
        update(right + 1, -delta)
    }
}

class Solution {
    fun getModifiedArray(length: Int, updates: Array<IntArray>): IntArray {
        val bit = BIT(length)
        for (u in updates) {
            bit.rangeUpdate(u[0], u[1], u[2])
        }
        return IntArray(length) { bit.prefixSum(it) }
    }
}
```

```swift
class BIT {
    private var tree: [Int]
    private var n: Int

    init(_ size: Int) {
        n = size + 2
        tree = [Int](repeating: 0, count: n)
    }

    func update(_ index: Int, _ delta: Int) {
        var i = index + 1
        while i < n {
            tree[i] += delta
            i += i & -i
        }
    }

    func prefixSum(_ index: Int) -> Int {
        var i = index + 1
        var sum = 0
        while i > 0 {
            sum += tree[i]
            i -= i & -i
        }
        return sum
    }

    func rangeUpdate(_ left: Int, _ right: Int, _ delta: Int) {
        update(left, delta)
        update(right + 1, -delta)
    }
}

class Solution {
    func getModifiedArray(_ length: Int, _ updates: [[Int]]) -> [Int] {
        let bit = BIT(length)
        for u in updates {
            bit.rangeUpdate(u[0], u[1], u[2])
        }
        return (0..<length).map { bit.prefixSum($0) }
    }
}
```

```rust
struct BIT {
    tree: Vec<i32>,
    n: usize,
}

impl BIT {
    fn new(size: usize) -> Self {
        let n = size + 2;
        BIT { tree: vec![0; n], n }
    }

    fn update(&mut self, index: usize, delta: i32) {
        let mut i = index + 1;
        while i < self.n {
            self.tree[i] += delta;
            i += i & i.wrapping_neg();
        }
    }

    fn prefix_sum(&self, index: usize) -> i32 {
        let mut i = index + 1;
        let mut sum = 0;
        while i > 0 {
            sum += self.tree[i];
            i -= i & i.wrapping_neg();
        }
        sum
    }

    fn range_update(&mut self, left: usize, right: usize, delta: i32) {
        self.update(left, delta);
        self.update(right + 1, -delta);
    }
}

impl Solution {
    pub fn get_modified_array(length: i32, updates: Vec<Vec<i32>>) -> Vec<i32> {
        let n = length as usize;
        let mut bit = BIT::new(n);
        for u in &updates {
            bit.range_update(u[0] as usize, u[1] as usize, u[2]);
        }
        (0..n).map(|i| bit.prefix_sum(i)).collect()
    }
}
```

```typescript
class BIT {
    n: number;
    tree: number[];

    /**
     * @constructor
     * @param {number} size
     */
    constructor(size: number) {
        this.n = size + 2;
        this.tree = new Array(this.n).fill(0);
    }

    /**
     * @param {number} index
     * @param {number} delta
     * @return {void}
     */
    update(index: number, delta: number): void {
        index++;
        while (index < this.n) {
            this.tree[index] += delta;
            index += index & -index;
        }
    }

    /**
     * @param {number} index
     * @return {number}
     */
    prefixSum(index: number): number {
        index++;
        let sum = 0;
        while (index > 0) {
            sum += this.tree[index];
            index -= index & -index;
        }
        return sum;
    }

    /**
     * @param {number} left
     * @param {number} right
     * @param {number} delta
     * @return {void}
     */
    rangeUpdate(left: number, right: number, delta: number): void {
        this.update(left, delta);
        this.update(right + 1, -delta);
    }
}

class Solution {
    /**
     * @param {number} length
     * @param {number[][]} updates
     * @return {number[]}
     */
    getModifiedArray(length: number, updates: number[][]): number[] {
        const bit = new BIT(length);
        for (const [start, end, inc] of updates) {
            bit.rangeUpdate(start, end, inc);
        }
        const res: number[] = new Array(length);
        for (let i = 0; i < length; i++) {
            res[i] = bit.prefixSum(i);
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O((n + k) \log n)$
- Space complexity: $O(n)$

> Where $n$ is $length$ and $k$ is the number of updates.

---

## 3. Segment Tree

### Intuition

A Segment Tree with lazy propagation natively supports range additions and range/point queries in $O(\log n)$ time. When an update completely covers a node's interval `[lo, hi]`, we record the pending increment in `lazy[treeidx]` rather than descending into every leaf, propagating deferred values down to child nodes only when a later update or query traverses them.

### Algorithm

1. Initialize a `SegmentTree` of size `length` with `tree` and `lazy` arrays of length `4 * length` filled with `0`.
2. For each `[start, end, inc]` in `updates`, call `update_range(start, end, inc)`:
   - Propagate any pending lazy value at the current node.
   - If the node's interval `[lo, hi]` lies completely inside `[start, end]`, add `inc` to `lazy[treeidx]`, propagate it, and return.
   - Otherwise, recurse on both children and recompute `tree[treeidx]` as their sum.
3. For each index `i` from `0` to `length - 1`, query the single-element range `[i, i]` to populate `res[i]`, and return `res`.

::tabs-start

```python
class SegmentTree:
    def __init__(self, N):
        self.n = N
        self.tree = [0] * (4 * N)
        self.lazy = [0] * (4 * N)

    def propagate(self, treeidx, lo, hi):
        if self.lazy[treeidx] != 0:
            self.tree[treeidx] += self.lazy[treeidx] * (hi - lo + 1)
            if lo != hi:
                self.lazy[2 * treeidx + 1] += self.lazy[treeidx]
                self.lazy[2 * treeidx + 2] += self.lazy[treeidx]
            self.lazy[treeidx] = 0

    def update(self, treeidx, lo, hi, left, right, val):
        self.propagate(treeidx, lo, hi)
        if lo > right or hi < left:
            return
        if lo >= left and hi <= right:
            self.lazy[treeidx] += val
            self.propagate(treeidx, lo, hi)
            return
        mid = (lo + hi) // 2
        self.update(2 * treeidx + 1, lo, mid, left, right, val)
        self.update(2 * treeidx + 2, mid + 1, hi, left, right, val)
        self.tree[treeidx] = self.tree[2 * treeidx + 1] + self.tree[2 * treeidx + 2]

    def query(self, treeidx, lo, hi, left, right):
        self.propagate(treeidx, lo, hi)
        if lo > right or hi < left:
            return 0
        if lo >= left and hi <= right:
            return self.tree[treeidx]
        mid = (lo + hi) // 2
        return (self.query(2 * treeidx + 1, lo, mid, left, right) +
                self.query(2 * treeidx + 2, mid + 1, hi, left, right))

    def update_range(self, left, right, val):
        self.update(0, 0, self.n - 1, left, right, val)

    def query_range(self, left, right):
        return self.query(0, 0, self.n - 1, left, right)

class Solution:
    def getModifiedArray(self, length: int, updates: List[List[int]]) -> List[int]:
        segTree = SegmentTree(length)
        for start, end, inc in updates:
            segTree.update_range(start, end, inc)
        return [segTree.query_range(i, i) for i in range(length)]
```

```java
class SegmentTree {
    int n;
    long[] tree;
    long[] lazy;

    SegmentTree(int N) {
        this.n = N;
        tree = new long[4 * N];
        lazy = new long[4 * N];
    }

    void propagate(int treeidx, int lo, int hi) {
        if (lazy[treeidx] != 0) {
            tree[treeidx] += lazy[treeidx] * (hi - lo + 1);
            if (lo != hi) {
                lazy[2 * treeidx + 1] += lazy[treeidx];
                lazy[2 * treeidx + 2] += lazy[treeidx];
            }
            lazy[treeidx] = 0;
        }
    }

    void update(int treeidx, int lo, int hi, int left, int right, int val) {
        propagate(treeidx, lo, hi);
        if (lo > right || hi < left) return;
        if (lo >= left && hi <= right) {
            lazy[treeidx] += val;
            propagate(treeidx, lo, hi);
            return;
        }
        int mid = (lo + hi) / 2;
        update(2 * treeidx + 1, lo, mid, left, right, val);
        update(2 * treeidx + 2, mid + 1, hi, left, right, val);
        tree[treeidx] = tree[2 * treeidx + 1] + tree[2 * treeidx + 2];
    }

    long query(int treeidx, int lo, int hi, int left, int right) {
        propagate(treeidx, lo, hi);
        if (lo > right || hi < left) return 0;
        if (lo >= left && hi <= right) return tree[treeidx];
        int mid = (lo + hi) / 2;
        return query(2 * treeidx + 1, lo, mid, left, right) +
               query(2 * treeidx + 2, mid + 1, hi, left, right);
    }

    void update(int left, int right, int val) {
        update(0, 0, n - 1, left, right, val);
    }

    long query(int left, int right) {
        return query(0, 0, n - 1, left, right);
    }
}

public class Solution {
    public int[] getModifiedArray(int length, int[][] updates) {
        SegmentTree segTree = new SegmentTree(length);
        for (int[] u : updates) {
            segTree.update(u[0], u[1], u[2]);
        }
        int[] res = new int[length];
        for (int i = 0; i < length; i++) {
            res[i] = (int) segTree.query(i, i);
        }
        return res;
    }
}
```

```cpp
class SegmentTree {
public:
    int n;
    vector<long long> tree;
    vector<long long> lazy;

    SegmentTree(int N) {
        this->n = N;
        tree.assign(4 * N, 0);
        lazy.assign(4 * N, 0);
    }

    void propagate(int treeidx, int lo, int hi) {
        if (lazy[treeidx] != 0) {
            tree[treeidx] += lazy[treeidx] * (hi - lo + 1);
            if (lo != hi) {
                lazy[2 * treeidx + 1] += lazy[treeidx];
                lazy[2 * treeidx + 2] += lazy[treeidx];
            }
            lazy[treeidx] = 0;
        }
    }

    void update(int treeidx, int lo, int hi, int left, int right, int val) {
        propagate(treeidx, lo, hi);
        if (lo > right || hi < left) return;
        if (lo >= left && hi <= right) {
            lazy[treeidx] += val;
            propagate(treeidx, lo, hi);
            return;
        }
        int mid = (lo + hi) / 2;
        update(2 * treeidx + 1, lo, mid, left, right, val);
        update(2 * treeidx + 2, mid + 1, hi, left, right, val);
        tree[treeidx] = tree[2 * treeidx + 1] + tree[2 * treeidx + 2];
    }

    long long query(int treeidx, int lo, int hi, int left, int right) {
        propagate(treeidx, lo, hi);
        if (lo > right || hi < left) return 0;
        if (lo >= left && hi <= right) return tree[treeidx];
        int mid = (lo + hi) / 2;
        return query(2 * treeidx + 1, lo, mid, left, right) +
               query(2 * treeidx + 2, mid + 1, hi, left, right);
    }

    void update(int left, int right, int val) {
        update(0, 0, n - 1, left, right, val);
    }

    long long query(int left, int right) {
        return query(0, 0, n - 1, left, right);
    }
};

class Solution {
public:
    vector<int> getModifiedArray(int length, vector<vector<int>>& updates) {
        SegmentTree segTree(length);
        for (auto& u : updates) {
            segTree.update(u[0], u[1], u[2]);
        }
        vector<int> res(length);
        for (int i = 0; i < length; i++) {
            res[i] = (int) segTree.query(i, i);
        }
        return res;
    }
};
```

```javascript
class SegmentTree {
    /**
     * @param {number} N
     */
    constructor(N) {
        this.n = N;
        this.tree = new Array(4 * N).fill(0);
        this.lazy = new Array(4 * N).fill(0);
    }

    /**
     * @param {number} treeidx
     * @param {number} lo
     * @param {number} hi
     * @return {void}
     */
    propagate(treeidx, lo, hi) {
        if (this.lazy[treeidx] !== 0) {
            this.tree[treeidx] += this.lazy[treeidx] * (hi - lo + 1);
            if (lo !== hi) {
                this.lazy[2 * treeidx + 1] += this.lazy[treeidx];
                this.lazy[2 * treeidx + 2] += this.lazy[treeidx];
            }
            this.lazy[treeidx] = 0;
        }
    }

    /**
     * @param {number} treeidx
     * @param {number} lo
     * @param {number} hi
     * @param {number} left
     * @param {number} right
     * @param {number} val
     * @return {void}
     */
    update(treeidx, lo, hi, left, right, val) {
        this.propagate(treeidx, lo, hi);
        if (lo > right || hi < left) return;
        if (lo >= left && hi <= right) {
            this.lazy[treeidx] += val;
            this.propagate(treeidx, lo, hi);
            return;
        }
        const mid = Math.floor((lo + hi) / 2);
        this.update(2 * treeidx + 1, lo, mid, left, right, val);
        this.update(2 * treeidx + 2, mid + 1, hi, left, right, val);
        this.tree[treeidx] =
            this.tree[2 * treeidx + 1] + this.tree[2 * treeidx + 2];
    }

    /**
     * @param {number} treeidx
     * @param {number} lo
     * @param {number} hi
     * @param {number} left
     * @param {number} right
     * @return {number}
     */
    query(treeidx, lo, hi, left, right) {
        this.propagate(treeidx, lo, hi);
        if (lo > right || hi < left) return 0;
        if (lo >= left && hi <= right) return this.tree[treeidx];
        const mid = Math.floor((lo + hi) / 2);
        return (
            this.query(2 * treeidx + 1, lo, mid, left, right) +
            this.query(2 * treeidx + 2, mid + 1, hi, left, right)
        );
    }

    /**
     * @param {number} left
     * @param {number} right
     * @param {number} val
     * @return {void}
     */
    updateRange(left, right, val) {
        this.update(0, 0, this.n - 1, left, right, val);
    }

    /**
     * @param {number} left
     * @param {number} right
     * @return {number}
     */
    queryRange(left, right) {
        return this.query(0, 0, this.n - 1, left, right);
    }
}

class Solution {
    /**
     * @param {number} length
     * @param {number[][]} updates
     * @return {number[]}
     */
    getModifiedArray(length, updates) {
        const segTree = new SegmentTree(length);
        for (const [start, end, inc] of updates) {
            segTree.updateRange(start, end, inc);
        }
        const res = new Array(length);
        for (let i = 0; i < length; i++) {
            res[i] = segTree.queryRange(i, i);
        }
        return res;
    }
}
```

```csharp
public class SegmentTree {
    public int n;
    public long[] tree;
    public long[] lazy;

    public SegmentTree(int N) {
        this.n = N;
        tree = new long[4 * N];
        lazy = new long[4 * N];
    }

    public void Propagate(int treeidx, int lo, int hi) {
        if (lazy[treeidx] != 0) {
            tree[treeidx] += lazy[treeidx] * (hi - lo + 1);
            if (lo != hi) {
                lazy[2 * treeidx + 1] += lazy[treeidx];
                lazy[2 * treeidx + 2] += lazy[treeidx];
            }
            lazy[treeidx] = 0;
        }
    }

    public void Update(int treeidx, int lo, int hi, int left, int right, int val) {
        Propagate(treeidx, lo, hi);
        if (lo > right || hi < left) return;
        if (lo >= left && hi <= right) {
            lazy[treeidx] += val;
            Propagate(treeidx, lo, hi);
            return;
        }
        int mid = (lo + hi) / 2;
        Update(2 * treeidx + 1, lo, mid, left, right, val);
        Update(2 * treeidx + 2, mid + 1, hi, left, right, val);
        tree[treeidx] = tree[2 * treeidx + 1] + tree[2 * treeidx + 2];
    }

    public long Query(int treeidx, int lo, int hi, int left, int right) {
        Propagate(treeidx, lo, hi);
        if (lo > right || hi < left) return 0;
        if (lo >= left && hi <= right) return tree[treeidx];
        int mid = (lo + hi) / 2;
        return Query(2 * treeidx + 1, lo, mid, left, right) +
               Query(2 * treeidx + 2, mid + 1, hi, left, right);
    }

    public void Update(int left, int right, int val) {
        Update(0, 0, n - 1, left, right, val);
    }

    public long Query(int left, int right) {
        return Query(0, 0, n - 1, left, right);
    }
}

public class Solution {
    public int[] GetModifiedArray(int length, int[][] updates) {
        SegmentTree segTree = new SegmentTree(length);
        foreach (int[] u in updates) {
            segTree.Update(u[0], u[1], u[2]);
        }
        int[] res = new int[length];
        for (int i = 0; i < length; i++) {
            res[i] = (int) segTree.Query(i, i);
        }
        return res;
    }
}
```

```go
type SegmentTree struct {
    n    int
    tree []int
    lazy []int
}

func NewSegmentTree(n int) *SegmentTree {
    return &SegmentTree{
        n:    n,
        tree: make([]int, 4*n),
        lazy: make([]int, 4*n),
    }
}

func (st *SegmentTree) propagate(treeIdx, lo, hi int) {
    if st.lazy[treeIdx] != 0 {
        st.tree[treeIdx] += st.lazy[treeIdx] * (hi - lo + 1)
        if lo != hi {
            st.lazy[2*treeIdx+1] += st.lazy[treeIdx]
            st.lazy[2*treeIdx+2] += st.lazy[treeIdx]
        }
        st.lazy[treeIdx] = 0
    }
}

func (st *SegmentTree) updateRange(treeIdx, lo, hi, left, right, val int) {
    st.propagate(treeIdx, lo, hi)
    if lo > right || hi < left {
        return
    }
    if lo >= left && hi <= right {
        st.lazy[treeIdx] += val
        st.propagate(treeIdx, lo, hi)
        return
    }
    mid := (lo + hi) / 2
    st.updateRange(2*treeIdx+1, lo, mid, left, right, val)
    st.updateRange(2*treeIdx+2, mid+1, hi, left, right, val)
    st.tree[treeIdx] = st.tree[2*treeIdx+1] + st.tree[2*treeIdx+2]
}

func (st *SegmentTree) queryRange(treeIdx, lo, hi, left, right int) int {
    st.propagate(treeIdx, lo, hi)
    if lo > right || hi < left {
        return 0
    }
    if lo >= left && hi <= right {
        return st.tree[treeIdx]
    }
    mid := (lo + hi) / 2
    return st.queryRange(2*treeIdx+1, lo, mid, left, right) +
        st.queryRange(2*treeIdx+2, mid+1, hi, left, right)
}

func (st *SegmentTree) Update(left, right, val int) {
    st.updateRange(0, 0, st.n-1, left, right, val)
}

func (st *SegmentTree) Query(left, right int) int {
    return st.queryRange(0, 0, st.n-1, left, right)
}

func getModifiedArray(length int, updates [][]int) []int {
    segTree := NewSegmentTree(length)
    for _, u := range updates {
        segTree.Update(u[0], u[1], u[2])
    }
    res := make([]int, length)
    for i := 0; i < length; i++ {
        res[i] = segTree.Query(i, i)
    }
    return res
}
```

```kotlin
class SegmentTree(private val n: Int) {
    private val tree = LongArray(4 * n)
    private val lazy = LongArray(4 * n)

    private fun propagate(treeIdx: Int, lo: Int, hi: Int) {
        if (lazy[treeIdx] != 0L) {
            tree[treeIdx] += lazy[treeIdx] * (hi - lo + 1)
            if (lo != hi) {
                lazy[2 * treeIdx + 1] += lazy[treeIdx]
                lazy[2 * treeIdx + 2] += lazy[treeIdx]
            }
            lazy[treeIdx] = 0L
        }
    }

    private fun updateRange(treeIdx: Int, lo: Int, hi: Int, left: Int, right: Int, value: Int) {
        propagate(treeIdx, lo, hi)
        if (lo > right || hi < left) return
        if (lo >= left && hi <= right) {
            lazy[treeIdx] += value
            propagate(treeIdx, lo, hi)
            return
        }
        val mid = (lo + hi) / 2
        updateRange(2 * treeIdx + 1, lo, mid, left, right, value)
        updateRange(2 * treeIdx + 2, mid + 1, hi, left, right, value)
        tree[treeIdx] = tree[2 * treeIdx + 1] + tree[2 * treeIdx + 2]
    }

    private fun queryRange(treeIdx: Int, lo: Int, hi: Int, left: Int, right: Int): Long {
        propagate(treeIdx, lo, hi)
        if (lo > right || hi < left) return 0L
        if (lo >= left && hi <= right) return tree[treeIdx]
        val mid = (lo + hi) / 2
        return queryRange(2 * treeIdx + 1, lo, mid, left, right) +
            queryRange(2 * treeIdx + 2, mid + 1, hi, left, right)
    }

    fun update(left: Int, right: Int, value: Int) {
        updateRange(0, 0, n - 1, left, right, value)
    }

    fun query(left: Int, right: Int): Long {
        return queryRange(0, 0, n - 1, left, right)
    }
}

class Solution {
    fun getModifiedArray(length: Int, updates: Array<IntArray>): IntArray {
        val segTree = SegmentTree(length)
        for (u in updates) {
            segTree.update(u[0], u[1], u[2])
        }
        return IntArray(length) { segTree.query(it, it).toInt() }
    }
}
```

```swift
class SegmentTree {
    let n: Int
    var tree: [Int]
    var lazy: [Int]

    init(_ N: Int) {
        self.n = N
        self.tree = [Int](repeating: 0, count: 4 * N)
        self.lazy = [Int](repeating: 0, count: 4 * N)
    }

    func propagate(_ treeidx: Int, _ lo: Int, _ hi: Int) {
        if lazy[treeidx] != 0 {
            tree[treeidx] += lazy[treeidx] * (hi - lo + 1)
            if lo != hi {
                lazy[2 * treeidx + 1] += lazy[treeidx]
                lazy[2 * treeidx + 2] += lazy[treeidx]
            }
            lazy[treeidx] = 0
        }
    }

    func update(_ treeidx: Int, _ lo: Int, _ hi: Int, _ left: Int, _ right: Int, _ val: Int) {
        propagate(treeidx, lo, hi)
        if lo > right || hi < left {
            return
        }
        if lo >= left && hi <= right {
            lazy[treeidx] += val
            propagate(treeidx, lo, hi)
            return
        }
        let mid = (lo + hi) / 2
        update(2 * treeidx + 1, lo, mid, left, right, val)
        update(2 * treeidx + 2, mid + 1, hi, left, right, val)
        tree[treeidx] = tree[2 * treeidx + 1] + tree[2 * treeidx + 2]
    }

    func query(_ treeidx: Int, _ lo: Int, _ hi: Int, _ left: Int, _ right: Int) -> Int {
        propagate(treeidx, lo, hi)
        if lo > right || hi < left {
            return 0
        }
        if lo >= left && hi <= right {
            return tree[treeidx]
        }
        let mid = (lo + hi) / 2
        return query(2 * treeidx + 1, lo, mid, left, right) +
            query(2 * treeidx + 2, mid + 1, hi, left, right)
    }

    func updateRange(_ left: Int, _ right: Int, _ val: Int) {
        update(0, 0, n - 1, left, right, val)
    }

    func queryRange(_ left: Int, _ right: Int) -> Int {
        return query(0, 0, n - 1, left, right)
    }
}

class Solution {
    func getModifiedArray(_ length: Int, _ updates: [[Int]]) -> [Int] {
        let segTree = SegmentTree(length)
        for u in updates {
            segTree.updateRange(u[0], u[1], u[2])
        }
        return (0..<length).map { segTree.queryRange($0, $0) }
    }
}
```

```rust
struct SegmentTree {
    n: usize,
    tree: Vec<i64>,
    lazy: Vec<i64>,
}

impl SegmentTree {
    fn new(n: usize) -> Self {
        Self {
            n,
            tree: vec![0; 4 * n],
            lazy: vec![0; 4 * n],
        }
    }

    fn propagate(&mut self, ti: usize, lo: usize, hi: usize) {
        if self.lazy[ti] != 0 {
            self.tree[ti] += self.lazy[ti] * (hi - lo + 1) as i64;
            if lo != hi {
                self.lazy[2 * ti + 1] += self.lazy[ti];
                self.lazy[2 * ti + 2] += self.lazy[ti];
            }
            self.lazy[ti] = 0;
        }
    }

    fn update_inner(&mut self, ti: usize, lo: usize, hi: usize, left: usize, right: usize, val: i64) {
        self.propagate(ti, lo, hi);
        if lo > right || hi < left {
            return;
        }
        if lo >= left && hi <= right {
            self.lazy[ti] += val;
            self.propagate(ti, lo, hi);
            return;
        }
        let mid = (lo + hi) / 2;
        self.update_inner(2 * ti + 1, lo, mid, left, right, val);
        self.update_inner(2 * ti + 2, mid + 1, hi, left, right, val);
        self.tree[ti] = self.tree[2 * ti + 1] + self.tree[2 * ti + 2];
    }

    fn query_inner(&mut self, ti: usize, lo: usize, hi: usize, left: usize, right: usize) -> i64 {
        self.propagate(ti, lo, hi);
        if lo > right || hi < left {
            return 0;
        }
        if lo >= left && hi <= right {
            return self.tree[ti];
        }
        let mid = (lo + hi) / 2;
        self.query_inner(2 * ti + 1, lo, mid, left, right)
            + self.query_inner(2 * ti + 2, mid + 1, hi, left, right)
    }

    fn update(&mut self, left: usize, right: usize, val: i64) {
        let n = self.n;
        self.update_inner(0, 0, n - 1, left, right, val);
    }

    fn query(&mut self, left: usize, right: usize) -> i64 {
        let n = self.n;
        self.query_inner(0, 0, n - 1, left, right)
    }
}

impl Solution {
    pub fn get_modified_array(length: i32, updates: Vec<Vec<i32>>) -> Vec<i32> {
        let n = length as usize;
        let mut seg_tree = SegmentTree::new(n);
        for u in &updates {
            seg_tree.update(u[0] as usize, u[1] as usize, u[2] as i64);
        }
        (0..n).map(|i| seg_tree.query(i, i) as i32).collect()
    }
}
```

```typescript
class SegmentTree {
    n: number;
    tree: number[];
    lazy: number[];

    /**
     * @param {number} N
     */
    constructor(N: number) {
        this.n = N;
        this.tree = new Array(4 * N).fill(0);
        this.lazy = new Array(4 * N).fill(0);
    }

    /**
     * @param {number} treeidx
     * @param {number} lo
     * @param {number} hi
     * @return {void}
     */
    propagate(treeidx: number, lo: number, hi: number): void {
        if (this.lazy[treeidx] !== 0) {
            this.tree[treeidx] += this.lazy[treeidx] * (hi - lo + 1);
            if (lo !== hi) {
                this.lazy[2 * treeidx + 1] += this.lazy[treeidx];
                this.lazy[2 * treeidx + 2] += this.lazy[treeidx];
            }
            this.lazy[treeidx] = 0;
        }
    }

    /**
     * @param {number} treeidx
     * @param {number} lo
     * @param {number} hi
     * @param {number} left
     * @param {number} right
     * @param {number} val
     * @return {void}
     */
    update(treeidx: number, lo: number, hi: number, left: number, right: number, val: number): void {
        this.propagate(treeidx, lo, hi);
        if (lo > right || hi < left) return;
        if (lo >= left && hi <= right) {
            this.lazy[treeidx] += val;
            this.propagate(treeidx, lo, hi);
            return;
        }
        const mid = Math.floor((lo + hi) / 2);
        this.update(2 * treeidx + 1, lo, mid, left, right, val);
        this.update(2 * treeidx + 2, mid + 1, hi, left, right, val);
        this.tree[treeidx] =
            this.tree[2 * treeidx + 1] + this.tree[2 * treeidx + 2];
    }

    /**
     * @param {number} treeidx
     * @param {number} lo
     * @param {number} hi
     * @param {number} left
     * @param {number} right
     * @return {number}
     */
    query(treeidx: number, lo: number, hi: number, left: number, right: number): number {
        this.propagate(treeidx, lo, hi);
        if (lo > right || hi < left) return 0;
        if (lo >= left && hi <= right) return this.tree[treeidx];
        const mid = Math.floor((lo + hi) / 2);
        return (
            this.query(2 * treeidx + 1, lo, mid, left, right) +
            this.query(2 * treeidx + 2, mid + 1, hi, left, right)
        );
    }

    /**
     * @param {number} left
     * @param {number} right
     * @param {number} val
     * @return {void}
     */
    updateRange(left: number, right: number, val: number): void {
        this.update(0, 0, this.n - 1, left, right, val);
    }

    /**
     * @param {number} left
     * @param {number} right
     * @return {number}
     */
    queryRange(left: number, right: number): number {
        return this.query(0, 0, this.n - 1, left, right);
    }
}

class Solution {
    /**
     * @param {number} length
     * @param {number[][]} updates
     * @return {number[]}
     */
    getModifiedArray(length: number, updates: number[][]): number[] {
        const segTree = new SegmentTree(length);
        for (const [start, end, inc] of updates) {
            segTree.updateRange(start, end, inc);
        }
        const res: number[] = new Array(length);
        for (let i = 0; i < length; i++) {
            res[i] = segTree.queryRange(i, i);
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O((n + k) \log n)$
- Space complexity: $O(n)$

> Where $n$ is $length$ and $k$ is the number of updates.

---

## 4. Line Sweep

### Intuition

Because all updates are given upfront and we only read the final array once at the end, we do not need a tree data structure at all. Using a difference array directly in `res`, each update `[start, end, inc]` marks `+inc` at `start` (where the increment begins) and `-inc` at `end + 1` (immediately after the range ends). A single prefix sum pass across `res` then accumulates all active increments at every index in $O(n + k)$ total time.

### Algorithm

1. Initialize `res` of size `length` filled with `0`.
2. For each `[start, end, inc]` in `updates`:
   - Add `inc` to `res[start]`.
   - If `end + 1 < length`, subtract `inc` from `res[end + 1]`.
3. For `i` from `1` to `length - 1`, set `res[i] += res[i - 1]`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def getModifiedArray(self, length: int, updates: List[List[int]]) -> List[int]:
        res = [0] * length
        for start, end, inc in updates:
            res[start] += inc
            if end + 1 < length:
                res[end + 1] -= inc
        for i in range(1, length):
            res[i] += res[i - 1]
        return res
```

```java
public class Solution {
    public int[] getModifiedArray(int length, int[][] updates) {
        int[] res = new int[length];
        for (int[] u : updates) {
            res[u[0]] += u[2];
            if (u[1] + 1 < length) {
                res[u[1] + 1] -= u[2];
            }
        }
        for (int i = 1; i < length; i++) {
            res[i] += res[i - 1];
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<int> getModifiedArray(int length, vector<vector<int>>& updates) {
        vector<int> res(length, 0);
        for (auto& u : updates) {
            res[u[0]] += u[2];
            if (u[1] + 1 < length) {
                res[u[1] + 1] -= u[2];
            }
        }
        for (int i = 1; i < length; i++) {
            res[i] += res[i - 1];
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} length
     * @param {number[][]} updates
     * @return {number[]}
     */
    getModifiedArray(length, updates) {
        const res = new Array(length).fill(0);
        for (const [start, end, inc] of updates) {
            res[start] += inc;
            if (end + 1 < length) {
                res[end + 1] -= inc;
            }
        }
        for (let i = 1; i < length; i++) {
            res[i] += res[i - 1];
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int[] GetModifiedArray(int length, int[][] updates) {
        int[] res = new int[length];
        foreach (int[] u in updates) {
            res[u[0]] += u[2];
            if (u[1] + 1 < length) {
                res[u[1] + 1] -= u[2];
            }
        }
        for (int i = 1; i < length; i++) {
            res[i] += res[i - 1];
        }
        return res;
    }
}
```

```go
func getModifiedArray(length int, updates [][]int) []int {
    res := make([]int, length)
    for _, u := range updates {
        res[u[0]] += u[2]
        if u[1]+1 < length {
            res[u[1]+1] -= u[2]
        }
    }
    for i := 1; i < length; i++ {
        res[i] += res[i-1]
    }
    return res
}
```

```kotlin
class Solution {
    fun getModifiedArray(length: Int, updates: Array<IntArray>): IntArray {
        val res = IntArray(length)
        for (u in updates) {
            res[u[0]] += u[2]
            if (u[1] + 1 < length) {
                res[u[1] + 1] -= u[2]
            }
        }
        for (i in 1 until length) {
            res[i] += res[i - 1]
        }
        return res
    }
}
```

```swift
class Solution {
    func getModifiedArray(_ length: Int, _ updates: [[Int]]) -> [Int] {
        var res = [Int](repeating: 0, count: length)
        for u in updates {
            res[u[0]] += u[2]
            if u[1] + 1 < length {
                res[u[1] + 1] -= u[2]
            }
        }
        for i in stride(from: 1, to: length, by: 1) {
            res[i] += res[i - 1]
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn get_modified_array(length: i32, updates: Vec<Vec<i32>>) -> Vec<i32> {
        let n = length as usize;
        let mut res = vec![0; n];
        for u in &updates {
            res[u[0] as usize] += u[2];
            if (u[1] as usize) + 1 < n {
                res[u[1] as usize + 1] -= u[2];
            }
        }
        for i in 1..n {
            res[i] += res[i - 1];
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} length
     * @param {number[][]} updates
     * @return {number[]}
     */
    getModifiedArray(length: number, updates: number[][]): number[] {
        const res: number[] = new Array(length).fill(0);
        for (const [start, end, inc] of updates) {
            res[start] += inc;
            if (end + 1 < length) {
                res[end + 1] -= inc;
            }
        }
        for (let i = 1; i < length; i++) {
            res[i] += res[i - 1];
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n + k)$
- Space complexity: $O(1)$ extra space.

> Where $n$ is $length$ and $k$ is the number of updates.

---

## Common Pitfalls

### Subtracting at `end` Instead of `end + 1`

Each update `[start, end, inc]` is inclusive of both endpoints, so `inc` must still be active at index `end` and cancel out starting at `end + 1`. Subtracting `inc` at `res[end]` causes every update to stop one index too early.

### Out-of-Bounds Write When `end == length - 1`

When an update extends to the last index of the array, `end + 1` equals `length` and is out of bounds for an array of size `length`. Guard the decrement with `if end + 1 < length` so the cancellation beyond the array end is safely skipped.

### Using Brute Force on Large Constraints

With `length` up to $10^5$ and up to $10^4$ updates, applying every update element-by-element takes up to $10^9$ operations and can time out. Prefer the $O(n + k)$ line sweep (difference array) since no intermediate queries occur between updates.
