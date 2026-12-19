## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Sorting with Custom Comparators** - Ordering pairs of numbers by the value of the fraction they form
- **Heap / Priority Queue** - Repeatedly extracting the smallest item from a changing set of candidates
- **Binary Search on the Answer** - Searching over a numeric range by counting how many items fall below a guess
- **Two Pointers** - Sweeping a sorted array with an index that only moves forward

---

## 1. Sorting All Fractions

### Intuition

Every pair of indices `i < j` gives one fraction `arr[i] / arr[j]`, and there are only $n(n - 1) / 2$ of them. The most direct idea is to build all of them, sort them from smallest to largest, and read off the `k`-th one.

Comparing two fractions `a / b` and `c / d` does not need division. Since all numbers are positive, `a / b < c / d` exactly when `a * d < c * b`, and every product stays below $9 \cdot 10^8$, so it fits in a 32-bit integer.

### Algorithm

1. Create a list of every pair `[arr[i], arr[j]]` with `i < j`.
2. Sort the list so that `[a, b]` comes before `[c, d]` when `a * d < c * b`.
3. Return the pair at position `k - 1`.

::tabs-start

```python
class Solution:
    def kthSmallestPrimeFraction(self, arr: List[int], k: int) -> List[int]:
        from functools import cmp_to_key

        n = len(arr)
        pairs = []
        for i in range(n):
            for j in range(i + 1, n):
                pairs.append([arr[i], arr[j]])

        pairs.sort(key=cmp_to_key(lambda a, b: a[0] * b[1] - b[0] * a[1]))
        return pairs[k - 1]
```

```java
public class Solution {
    public int[] kthSmallestPrimeFraction(int[] arr, int k) {
        int n = arr.length;
        List<int[]> pairs = new ArrayList<>();
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                pairs.add(new int[]{arr[i], arr[j]});
            }
        }

        pairs.sort((a, b) -> a[0] * b[1] - b[0] * a[1]);
        return pairs.get(k - 1);
    }
}
```

```cpp
class Solution {
public:
    vector<int> kthSmallestPrimeFraction(vector<int>& arr, int k) {
        int n = arr.size();
        vector<vector<int>> pairs;
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                pairs.push_back({arr[i], arr[j]});
            }
        }

        sort(pairs.begin(), pairs.end(), [](const vector<int>& a, const vector<int>& b) {
            return a[0] * b[1] < b[0] * a[1];
        });
        return pairs[k - 1];
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} arr
     * @param {number} k
     * @return {number[]}
     */
    kthSmallestPrimeFraction(arr, k) {
        const n = arr.length;
        const pairs = [];
        for (let i = 0; i < n; i++) {
            for (let j = i + 1; j < n; j++) {
                pairs.push([arr[i], arr[j]]);
            }
        }

        pairs.sort((a, b) => a[0] * b[1] - b[0] * a[1]);
        return pairs[k - 1];
    }
}
```

```csharp
public class Solution {
    public int[] KthSmallestPrimeFraction(int[] arr, int k) {
        int n = arr.Length;
        List<int[]> pairs = new List<int[]>();
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                pairs.Add(new int[] { arr[i], arr[j] });
            }
        }

        pairs.Sort((a, b) => a[0] * b[1] - b[0] * a[1]);
        return pairs[k - 1];
    }
}
```

```go
func kthSmallestPrimeFraction(arr []int, k int) []int {
    n := len(arr)
    pairs := [][]int{}
    for i := 0; i < n; i++ {
        for j := i + 1; j < n; j++ {
            pairs = append(pairs, []int{arr[i], arr[j]})
        }
    }

    sort.Slice(pairs, func(a, b int) bool {
        return pairs[a][0]*pairs[b][1] < pairs[b][0]*pairs[a][1]
    })
    return pairs[k-1]
}
```

```kotlin
class Solution {
    fun kthSmallestPrimeFraction(arr: IntArray, k: Int): IntArray {
        val n = arr.size
        val pairs = ArrayList<IntArray>()
        for (i in 0 until n) {
            for (j in i + 1 until n) {
                pairs.add(intArrayOf(arr[i], arr[j]))
            }
        }

        pairs.sortWith { a, b -> a[0] * b[1] - b[0] * a[1] }
        return pairs[k - 1]
    }
}
```

```swift
class Solution {
    func kthSmallestPrimeFraction(_ arr: [Int], _ k: Int) -> [Int] {
        let n = arr.count
        var pairs = [[Int]]()
        for i in 0..<n {
            for j in (i + 1)..<n {
                pairs.append([arr[i], arr[j]])
            }
        }

        pairs.sort { $0[0] * $1[1] < $1[0] * $0[1] }
        return pairs[k - 1]
    }
}
```

```rust
impl Solution {
    pub fn kth_smallest_prime_fraction(arr: Vec<i32>, k: i32) -> Vec<i32> {
        let n = arr.len();
        let mut pairs: Vec<(i32, i32)> = Vec::new();
        for i in 0..n {
            for j in i + 1..n {
                pairs.push((arr[i], arr[j]));
            }
        }

        pairs.sort_by(|a, b| (a.0 * b.1).cmp(&(b.0 * a.1)));
        let (num, den) = pairs[k as usize - 1];
        vec![num, den]
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} arr
     * @param {number} k
     * @return {number[]}
     */
    kthSmallestPrimeFraction(arr: number[], k: number): number[] {
        const n = arr.length;
        const pairs: number[][] = [];
        for (let i = 0; i < n; i++) {
            for (let j = i + 1; j < n; j++) {
                pairs.push([arr[i], arr[j]]);
            }
        }

        pairs.sort((a, b) => a[0] * b[1] - b[0] * a[1]);
        return pairs[k - 1];
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^2 \log n)$
- Space complexity: $O(n^2)$

> Where $n$ is the length of `arr`.

---

## 2. Min-Heap

### Intuition

We do not need all fractions in order, only the first `k`. Think of each numerator `arr[i]` as owning a row of fractions `arr[i] / arr[j]` for `j > i`. Because `arr` is increasing, a bigger denominator gives a smaller fraction, so each row is already sorted when read from the last index backward. The smallest fraction in row `i` is `arr[i] / arr[n - 1]`.

That is the same shape as merging sorted lists. Put the first (smallest) fraction of every row in a min-heap. The top of the heap is the smallest fraction overall. Each time we pop it, the next candidate from that row is the same numerator with the previous denominator, so we push that one in. After `k - 1` pops, the top of the heap is the `k`-th smallest fraction.

### Algorithm

1. For every `i` from `0` to `n - 2`, push the pair of indices `(i, n - 1)` into a min-heap ordered by the value `arr[i] / arr[j]`.
2. Repeat `k - 1` times:
    - Pop `(i, j)` from the heap.
    - If `j - 1 > i`, push `(i, j - 1)`.
3. The top of the heap is the answer. Return `[arr[i], arr[j]]` for that pair.

::tabs-start

```python
class Solution:
    def kthSmallestPrimeFraction(self, arr: List[int], k: int) -> List[int]:
        n = len(arr)
        min_heap = [(arr[i] / arr[n - 1], i, n - 1) for i in range(n - 1)]
        heapq.heapify(min_heap)

        for _ in range(k - 1):
            _, i, j = heapq.heappop(min_heap)
            if j - 1 > i:
                heapq.heappush(min_heap, (arr[i] / arr[j - 1], i, j - 1))

        _, i, j = min_heap[0]
        return [arr[i], arr[j]]
```

```java
public class Solution {
    public int[] kthSmallestPrimeFraction(int[] arr, int k) {
        int n = arr.length;
        PriorityQueue<int[]> minHeap = new PriorityQueue<>(
            (a, b) -> arr[a[0]] * arr[b[1]] - arr[b[0]] * arr[a[1]]
        );
        for (int i = 0; i < n - 1; i++) {
            minHeap.offer(new int[]{i, n - 1});
        }

        for (int t = 1; t < k; t++) {
            int[] cur = minHeap.poll();
            int i = cur[0], j = cur[1];
            if (j - 1 > i) {
                minHeap.offer(new int[]{i, j - 1});
            }
        }

        int[] top = minHeap.peek();
        return new int[]{arr[top[0]], arr[top[1]]};
    }
}
```

```cpp
class Solution {
public:
    vector<int> kthSmallestPrimeFraction(vector<int>& arr, int k) {
        int n = arr.size();
        auto cmp = [&](const vector<int>& a, const vector<int>& b) {
            return arr[a[0]] * arr[b[1]] > arr[b[0]] * arr[a[1]];
        };
        priority_queue<vector<int>, vector<vector<int>>, decltype(cmp)> minHeap(cmp);
        for (int i = 0; i < n - 1; i++) {
            minHeap.push({i, n - 1});
        }

        for (int t = 1; t < k; t++) {
            vector<int> cur = minHeap.top();
            minHeap.pop();
            int i = cur[0], j = cur[1];
            if (j - 1 > i) {
                minHeap.push({i, j - 1});
            }
        }

        vector<int> top = minHeap.top();
        return {arr[top[0]], arr[top[1]]};
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} arr
     * @param {number} k
     * @return {number[]}
     */
    kthSmallestPrimeFraction(arr, k) {
        const n = arr.length;
        const minHeap = new PriorityQueue(
            (a, b) => arr[a[0]] * arr[b[1]] - arr[b[0]] * arr[a[1]]
        );
        for (let i = 0; i < n - 1; i++) {
            minHeap.push([i, n - 1]);
        }

        for (let t = 1; t < k; t++) {
            const [i, j] = minHeap.pop();
            if (j - 1 > i) {
                minHeap.push([i, j - 1]);
            }
        }

        const [i, j] = minHeap.front();
        return [arr[i], arr[j]];
    }
}
```

```csharp
public class Solution {
    public int[] KthSmallestPrimeFraction(int[] arr, int k) {
        int n = arr.Length;
        PriorityQueue<int[], double> minHeap = new PriorityQueue<int[], double>();
        for (int i = 0; i < n - 1; i++) {
            minHeap.Enqueue(new int[] { i, n - 1 }, (double) arr[i] / arr[n - 1]);
        }

        for (int t = 1; t < k; t++) {
            int[] cur = minHeap.Dequeue();
            int i = cur[0], j = cur[1];
            if (j - 1 > i) {
                minHeap.Enqueue(new int[] { i, j - 1 }, (double) arr[i] / arr[j - 1]);
            }
        }

        int[] top = minHeap.Peek();
        return new int[] { arr[top[0]], arr[top[1]] };
    }
}
```

```go
type FractionHeap struct {
    arr   []int
    pairs [][]int
}

func (h FractionHeap) Len() int { return len(h.pairs) }
func (h FractionHeap) Less(a, b int) bool {
    x, y := h.pairs[a], h.pairs[b]
    return h.arr[x[0]]*h.arr[y[1]] < h.arr[y[0]]*h.arr[x[1]]
}
func (h FractionHeap) Swap(a, b int)       { h.pairs[a], h.pairs[b] = h.pairs[b], h.pairs[a] }
func (h *FractionHeap) Push(x interface{}) { h.pairs = append(h.pairs, x.([]int)) }
func (h *FractionHeap) Pop() interface{} {
    old := h.pairs
    n := len(old)
    x := old[n-1]
    h.pairs = old[:n-1]
    return x
}

func kthSmallestPrimeFraction(arr []int, k int) []int {
    n := len(arr)
    minHeap := &FractionHeap{arr: arr}
    for i := 0; i < n-1; i++ {
        minHeap.pairs = append(minHeap.pairs, []int{i, n - 1})
    }
    heap.Init(minHeap)

    for t := 1; t < k; t++ {
        cur := heap.Pop(minHeap).([]int)
        i, j := cur[0], cur[1]
        if j-1 > i {
            heap.Push(minHeap, []int{i, j - 1})
        }
    }

    top := minHeap.pairs[0]
    return []int{arr[top[0]], arr[top[1]]}
}
```

```kotlin
class Solution {
    fun kthSmallestPrimeFraction(arr: IntArray, k: Int): IntArray {
        val n = arr.size
        val minHeap = PriorityQueue<IntArray> { a, b ->
            arr[a[0]] * arr[b[1]] - arr[b[0]] * arr[a[1]]
        }
        for (i in 0 until n - 1) {
            minHeap.offer(intArrayOf(i, n - 1))
        }

        repeat(k - 1) {
            val (i, j) = minHeap.poll()
            if (j - 1 > i) {
                minHeap.offer(intArrayOf(i, j - 1))
            }
        }

        val top = minHeap.peek()
        return intArrayOf(arr[top[0]], arr[top[1]])
    }
}
```

```swift
struct Fraction: Comparable {
    let num: Int
    let den: Int
    let i: Int
    let j: Int

    static func < (lhs: Fraction, rhs: Fraction) -> Bool {
        return lhs.num * rhs.den < rhs.num * lhs.den
    }
}

class Solution {
    func kthSmallestPrimeFraction(_ arr: [Int], _ k: Int) -> [Int] {
        let n = arr.count
        var minHeap = Heap<Fraction>()
        for i in 0..<(n - 1) {
            minHeap.insert(Fraction(num: arr[i], den: arr[n - 1], i: i, j: n - 1))
        }

        for _ in 1..<k {
            let cur = minHeap.popMin()!
            if cur.j - 1 > cur.i {
                minHeap.insert(Fraction(num: cur.num, den: arr[cur.j - 1], i: cur.i, j: cur.j - 1))
            }
        }

        let top = minHeap.min!
        return [top.num, top.den]
    }
}
```

```rust
#[derive(PartialEq, Eq)]
struct Fraction {
    num: i32,
    den: i32,
    i: usize,
    j: usize,
}

impl Ord for Fraction {
    fn cmp(&self, other: &Self) -> Ordering {
        (other.num * self.den).cmp(&(self.num * other.den))
    }
}

impl PartialOrd for Fraction {
    fn partial_cmp(&self, other: &Self) -> Option<Ordering> {
        Some(self.cmp(other))
    }
}

impl Solution {
    pub fn kth_smallest_prime_fraction(arr: Vec<i32>, k: i32) -> Vec<i32> {
        let n = arr.len();
        let mut min_heap = BinaryHeap::new();
        for i in 0..n - 1 {
            min_heap.push(Fraction { num: arr[i], den: arr[n - 1], i, j: n - 1 });
        }

        for _ in 1..k {
            let cur = min_heap.pop().unwrap();
            if cur.j - 1 > cur.i {
                min_heap.push(Fraction { num: cur.num, den: arr[cur.j - 1], i: cur.i, j: cur.j - 1 });
            }
        }

        let top = min_heap.peek().unwrap();
        vec![top.num, top.den]
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} arr
     * @param {number} k
     * @return {number[]}
     */
    kthSmallestPrimeFraction(arr: number[], k: number): number[] {
        const n = arr.length;
        const minHeap = new PriorityQueue(
            (a: number[], b: number[]) => arr[a[0]] * arr[b[1]] - arr[b[0]] * arr[a[1]]
        );
        for (let i = 0; i < n - 1; i++) {
            minHeap.push([i, n - 1]);
        }

        for (let t = 1; t < k; t++) {
            const [i, j] = minHeap.pop();
            if (j - 1 > i) {
                minHeap.push([i, j - 1]);
            }
        }

        const [i, j] = minHeap.front();
        return [arr[i], arr[j]];
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O((n + k) \log n)$
- Space complexity: $O(n)$

> Where $n$ is the length of `arr` and $k$ is the rank of the fraction we want.

---

## 3. Binary Search on the Fraction Value

### Intuition

Every fraction lies between `0` and `1`, so we can binary search directly on the fraction value instead of on indices. For a guess `mid`, count how many fractions are smaller than `mid`. If exactly `k` fractions are smaller than `mid`, then the `k`-th smallest fraction is the largest one below `mid`, and we can return it. If fewer than `k` are smaller, `mid` is too low; if more, it is too high.

Counting is done with two pointers. For a fixed numerator `arr[i]`, the fractions `arr[i] / arr[j]` that are smaller than `mid` are the ones with a large enough denominator, which means a suffix of `j` values. As `i` grows, `arr[i]` grows, so the first valid `j` can only move to the right. We never move `j` back, so one sweep counts everything in linear time. During that same sweep we track the largest fraction below `mid`, which is the best candidate for the answer.

### Algorithm

1. Set `lo = 0` and `hi = 1`.
2. Loop:
    - Let `mid = (lo + hi) / 2`, `count = 0`, `j = 1`, and `best = [0, 1]`.
    - For each `i` from `0` to `n - 2`:
        - While `j < n` and `arr[i] >= mid * arr[j]`, move `j` forward.
        - Add `n - j` to `count`, since those denominators give fractions below `mid`.
        - If `j < n` and `arr[i] / arr[j]` is larger than `best`, set `best = [arr[i], arr[j]]`. Fractions are compared by cross-multiplication.
    - If `count == k`, return `best`.
    - If `count < k`, set `lo = mid`. Otherwise set `hi = mid`.

::tabs-start

```python
class Solution:
    def kthSmallestPrimeFraction(self, arr: List[int], k: int) -> List[int]:
        n = len(arr)
        lo, hi = 0.0, 1.0
        while True:
            mid = (lo + hi) / 2
            count, j = 0, 1
            best = [0, 1]
            for i in range(n - 1):
                while j < n and arr[i] >= mid * arr[j]:
                    j += 1
                count += n - j
                if j < n and best[0] * arr[j] < arr[i] * best[1]:
                    best = [arr[i], arr[j]]

            if count == k:
                return best
            if count < k:
                lo = mid
            else:
                hi = mid
```

```java
public class Solution {
    public int[] kthSmallestPrimeFraction(int[] arr, int k) {
        int n = arr.length;
        double lo = 0, hi = 1;
        while (true) {
            double mid = (lo + hi) / 2;
            int count = 0, j = 1;
            int[] best = {0, 1};
            for (int i = 0; i < n - 1; i++) {
                while (j < n && arr[i] >= mid * arr[j]) {
                    j++;
                }
                count += n - j;
                if (j < n && best[0] * arr[j] < arr[i] * best[1]) {
                    best = new int[] {arr[i], arr[j]};
                }
            }

            if (count == k) {
                return best;
            }
            if (count < k) {
                lo = mid;
            } else {
                hi = mid;
            }
        }
    }
}
```

```cpp
class Solution {
public:
    vector<int> kthSmallestPrimeFraction(vector<int>& arr, int k) {
        int n = arr.size();
        double lo = 0, hi = 1;
        while (true) {
            double mid = (lo + hi) / 2;
            int count = 0, j = 1;
            vector<int> best = {0, 1};
            for (int i = 0; i < n - 1; i++) {
                while (j < n && arr[i] >= mid * arr[j]) {
                    j++;
                }
                count += n - j;
                if (j < n && best[0] * arr[j] < arr[i] * best[1]) {
                    best = {arr[i], arr[j]};
                }
            }

            if (count == k) {
                return best;
            }
            if (count < k) {
                lo = mid;
            } else {
                hi = mid;
            }
        }
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} arr
     * @param {number} k
     * @return {number[]}
     */
    kthSmallestPrimeFraction(arr, k) {
        const n = arr.length;
        let lo = 0;
        let hi = 1;
        while (true) {
            const mid = (lo + hi) / 2;
            let count = 0;
            let j = 1;
            let best = [0, 1];
            for (let i = 0; i < n - 1; i++) {
                while (j < n && arr[i] >= mid * arr[j]) {
                    j++;
                }
                count += n - j;
                if (j < n && best[0] * arr[j] < arr[i] * best[1]) {
                    best = [arr[i], arr[j]];
                }
            }

            if (count === k) {
                return best;
            }
            if (count < k) {
                lo = mid;
            } else {
                hi = mid;
            }
        }
    }
}
```

```csharp
public class Solution {
    public int[] KthSmallestPrimeFraction(int[] arr, int k) {
        int n = arr.Length;
        double lo = 0, hi = 1;
        while (true) {
            double mid = (lo + hi) / 2;
            int count = 0, j = 1;
            int[] best = { 0, 1 };
            for (int i = 0; i < n - 1; i++) {
                while (j < n && arr[i] >= mid * arr[j]) {
                    j++;
                }
                count += n - j;
                if (j < n && best[0] * arr[j] < arr[i] * best[1]) {
                    best = new[] { arr[i], arr[j] };
                }
            }

            if (count == k) {
                return best;
            }
            if (count < k) {
                lo = mid;
            } else {
                hi = mid;
            }
        }
    }
}
```

```go
func kthSmallestPrimeFraction(arr []int, k int) []int {
    n := len(arr)
    lo, hi := 0.0, 1.0
    for {
        mid := (lo + hi) / 2
        count, j := 0, 1
        best := []int{0, 1}
        for i := 0; i < n-1; i++ {
            for j < n && float64(arr[i]) >= mid*float64(arr[j]) {
                j++
            }
            count += n - j
            if j < n && best[0]*arr[j] < arr[i]*best[1] {
                best = []int{arr[i], arr[j]}
            }
        }

        if count == k {
            return best
        }
        if count < k {
            lo = mid
        } else {
            hi = mid
        }
    }
}
```

```kotlin
class Solution {
    fun kthSmallestPrimeFraction(arr: IntArray, k: Int): IntArray {
        val n = arr.size
        var lo = 0.0
        var hi = 1.0
        while (true) {
            val mid = (lo + hi) / 2
            var count = 0
            var j = 1
            var best = intArrayOf(0, 1)
            for (i in 0 until n - 1) {
                while (j < n && arr[i] >= mid * arr[j]) {
                    j++
                }
                count += n - j
                if (j < n && best[0] * arr[j] < arr[i] * best[1]) {
                    best = intArrayOf(arr[i], arr[j])
                }
            }

            if (count == k) {
                return best
            }
            if (count < k) {
                lo = mid
            } else {
                hi = mid
            }
        }
    }
}
```

```swift
class Solution {
    func kthSmallestPrimeFraction(_ arr: [Int], _ k: Int) -> [Int] {
        let n = arr.count
        var lo = 0.0
        var hi = 1.0
        while true {
            let mid = (lo + hi) / 2
            var count = 0
            var j = 1
            var best = [0, 1]
            for i in 0..<(n - 1) {
                while j < n && Double(arr[i]) >= mid * Double(arr[j]) {
                    j += 1
                }
                count += n - j
                if j < n && best[0] * arr[j] < arr[i] * best[1] {
                    best = [arr[i], arr[j]]
                }
            }

            if count == k {
                return best
            }
            if count < k {
                lo = mid
            } else {
                hi = mid
            }
        }
    }
}
```

```rust
impl Solution {
    pub fn kth_smallest_prime_fraction(arr: Vec<i32>, k: i32) -> Vec<i32> {
        let n = arr.len();
        let k = k as usize;
        let (mut lo, mut hi) = (0.0f64, 1.0f64);
        loop {
            let mid = (lo + hi) / 2.0;
            let mut count = 0;
            let mut j = 1;
            let mut best = (0, 1);
            for i in 0..n - 1 {
                while j < n && arr[i] as f64 >= mid * arr[j] as f64 {
                    j += 1;
                }
                count += n - j;
                if j < n && best.0 * arr[j] < arr[i] * best.1 {
                    best = (arr[i], arr[j]);
                }
            }

            if count == k {
                return vec![best.0, best.1];
            }
            if count < k {
                lo = mid;
            } else {
                hi = mid;
            }
        }
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} arr
     * @param {number} k
     * @return {number[]}
     */
    kthSmallestPrimeFraction(arr: number[], k: number): number[] {
        const n = arr.length;
        let lo = 0;
        let hi = 1;
        while (true) {
            const mid = (lo + hi) / 2;
            let count = 0;
            let j = 1;
            let best = [0, 1];
            for (let i = 0; i < n - 1; i++) {
                while (j < n && arr[i] >= mid * arr[j]) {
                    j++;
                }
                count += n - j;
                if (j < n && best[0] * arr[j] < arr[i] * best[1]) {
                    best = [arr[i], arr[j]];
                }
            }

            if (count === k) {
                return best;
            }
            if (count < k) {
                lo = mid;
            } else {
                hi = mid;
            }
        }
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log m)$
- Space complexity: $O(1)$

> Where $n$ is the length of `arr` and $m$ is the inverse of the search precision. The smallest gap between two distinct fractions is about $1 / (3 \cdot 10^4)^2$, so $m$ is about $9 \cdot 10^8$ and the search needs roughly $\log m \approx 30$ halvings before `mid` separates two neighboring fractions.

---

## Common Pitfalls

### Using Integer Division to Compare Fractions

Computing `arr[i] / arr[j]` with integer division gives `0` for every pair, so every comparison looks like a tie. Compare with cross-multiplication (`a * d < c * b`) or convert to floating point before dividing.

### Pushing Pairs With the Numerator Index at or After the Denominator

A fraction must use `i < j`. When the heap pops `(i, j)` and moves to the next denominator `j - 1`, it must stop once `j - 1 == i`. Pushing past that point creates fractions like `arr[i] / arr[i]` or values above `1` that do not belong to the problem.

### Returning the Fraction Value Instead of the Pair

The answer is the two array elements `[arr[i], arr[j]]`, not the decimal value of the fraction. Track the indices or the numerator and denominator alongside the value so you can return the pair.
