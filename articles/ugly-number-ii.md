## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Heap / Priority Queue** - Repeatedly extracting the minimum element while inserting newly generated candidates
- **Hash Set** - Tracking previously seen values to prevent duplicate entries in a sequence
- **Dynamic Programming (1D) & Multi-Pointer Merging** - Building a sorted sequence by merging multiple virtual sorted streams

---

## 1. Min-Heap + Hash Set

### Intuition

Every ugly number after `1` is formed by multiplying an earlier ugly number by `2`, `3`, or `5`. If we always expand the smallest unprocessed ugly number next, we are guaranteed to pop ugly numbers in strictly increasing order.

A min-heap lets us repeatedly extract the smallest candidate ugly number `curr`. Each time we pop `curr`, we generate `curr * 2`, `curr * 3`, and `curr * 5`. Because the same number can be reached in multiple ways (for example, `6 = 2 * 3 = 3 * 2`), we use a hash set to ensure each value is pushed into the heap only once. After popping `n` times, the last popped value is the `n`th ugly number.

### Algorithm

1. Initialize a min-heap containing `1` and a hash set `seen` containing `1`.
2. Repeat `n` times:
   - Pop the smallest value `curr` from the min-heap.
   - For each factor `f` in `[2, 3, 5]`:
     - Compute `nxt = curr * f` using a 64-bit integer to avoid 32-bit overflow.
     - If `nxt` is not in `seen`, add `nxt` to `seen` and push `nxt` onto the min-heap.
3. Return `curr` (cast to a 32-bit integer where required).

::tabs-start

```python
class Solution:
    def nthUglyNumber(self, n: int) -> int:
        min_heap = [1]
        seen = {1}
        factors = [2, 3, 5]
        curr = 1

        for _ in range(n):
            curr = heapq.heappop(min_heap)
            for f in factors:
                nxt = curr * f
                if nxt not in seen:
                    seen.add(nxt)
                    heapq.heappush(min_heap, nxt)

        return curr
```

```java
class Solution {
    public int nthUglyNumber(int n) {
        PriorityQueue<Long> minHeap = new PriorityQueue<>();
        Set<Long> seen = new HashSet<>();
        int[] factors = {2, 3, 5};

        minHeap.offer(1L);
        seen.add(1L);
        long curr = 1;

        for (int i = 0; i < n; i++) {
            curr = minHeap.poll();
            for (int f : factors) {
                long nxt = curr * f;
                if (seen.add(nxt)) {
                    minHeap.offer(nxt);
                }
            }
        }

        return (int) curr;
    }
}
```

```cpp
class Solution {
public:
    int nthUglyNumber(int n) {
        priority_queue<long long, vector<long long>, greater<long long>> minHeap;
        unordered_set<long long> seen;
        int factors[3] = {2, 3, 5};

        minHeap.push(1);
        seen.insert(1);
        long long curr = 1;

        for (int i = 0; i < n; i++) {
            curr = minHeap.top();
            minHeap.pop();
            for (int f : factors) {
                long long nxt = curr * f;
                if (seen.insert(nxt).second) {
                    minHeap.push(nxt);
                }
            }
        }

        return (int) curr;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @return {number}
     */
    nthUglyNumber(n) {
        const minHeap = new MinPriorityQueue();
        const seen = new Set([1]);
        const factors = [2, 3, 5];

        minHeap.push(1);
        let curr = 1;

        for (let i = 0; i < n; i++) {
            curr = minHeap.pop();
            for (const f of factors) {
                const nxt = curr * f;
                if (!seen.has(nxt)) {
                    seen.add(nxt);
                    minHeap.push(nxt);
                }
            }
        }

        return curr;
    }
}
```

```csharp
public class Solution {
    public int NthUglyNumber(int n) {
        PriorityQueue<long, long> minHeap = new PriorityQueue<long, long>();
        HashSet<long> seen = new HashSet<long> { 1L };
        int[] factors = { 2, 3, 5 };

        minHeap.Enqueue(1L, 1L);
        long curr = 1L;

        for (int i = 0; i < n; i++) {
            curr = minHeap.Dequeue();
            foreach (int f in factors) {
                long nxt = curr * f;
                if (seen.Add(nxt)) {
                    minHeap.Enqueue(nxt, nxt);
                }
            }
        }

        return (int)curr;
    }
}
```

```go
type MinHeap []int64

func (h MinHeap) Len() int           { return len(h) }
func (h MinHeap) Less(i, j int) bool { return h[i] < h[j] }
func (h MinHeap) Swap(i, j int)      { h[i], h[j] = h[j], h[i] }
func (h *MinHeap) Push(x any)        { *h = append(*h, x.(int64)) }
func (h *MinHeap) Pop() any {
    old := *h
    n := len(old)
    x := old[n-1]
    *h = old[:n-1]
    return x
}

func nthUglyNumber(n int) int {
    minHeap := &MinHeap{1}
    heap.Init(minHeap)
    seen := map[int64]bool{1: true}
    factors := []int64{2, 3, 5}
    var curr int64 = 1

    for i := 0; i < n; i++ {
        curr = heap.Pop(minHeap).(int64)
        for _, f := range factors {
            nxt := curr * f
            if !seen[nxt] {
                seen[nxt] = true
                heap.Push(minHeap, nxt)
            }
        }
    }

    return int(curr)
}
```

```kotlin
class Solution {
    fun nthUglyNumber(n: Int): Int {
        val minHeap = PriorityQueue<Long>()
        val seen = HashSet<Long>()
        val factors = intArrayOf(2, 3, 5)

        minHeap.offer(1L)
        seen.add(1L)
        var curr = 1L

        for (i in 0 until n) {
            curr = minHeap.poll()
            for (f in factors) {
                val nxt = curr * f
                if (seen.add(nxt)) {
                    minHeap.offer(nxt)
                }
            }
        }

        return curr.toInt()
    }
}
```

```swift
class Solution {
    func nthUglyNumber(_ n: Int) -> Int {
        var minHeap = Heap<Int>()
        var seen: Set<Int> = [1]
        let factors = [2, 3, 5]

        minHeap.insert(1)
        var curr = 1

        for _ in 0..<n {
            curr = minHeap.removeMin()
            for f in factors {
                let nxt = curr * f
                if seen.insert(nxt).inserted {
                    minHeap.insert(nxt)
                }
            }
        }

        return curr
    }
}
```

```rust
impl Solution {
    pub fn nth_ugly_number(n: i32) -> i32 {
        let mut min_heap = BinaryHeap::new();
        let mut seen = HashSet::new();
        let factors = [2i64, 3, 5];

        min_heap.push(Reverse(1i64));
        seen.insert(1i64);
        let mut curr = 1i64;

        for _ in 0..n {
            curr = min_heap.pop().unwrap().0;
            for &f in &factors {
                let nxt = curr * f;
                if seen.insert(nxt) {
                    min_heap.push(Reverse(nxt));
                }
            }
        }

        curr as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @return {number}
     */
    nthUglyNumber(n: number): number {
        const minHeap = new MinPriorityQueue();
        const seen = new Set<number>([1]);
        const factors = [2, 3, 5];

        minHeap.push(1);
        let curr = 1;

        for (let i = 0; i < n; i++) {
            curr = minHeap.pop();
            for (const f of factors) {
                const nxt = curr * f;
                if (!seen.has(nxt)) {
                    seen.add(nxt);
                    minHeap.push(nxt);
                }
            }
        }

        return curr;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n)$
- Space complexity: $O(n)$

> Where $n$ is the target 1-based index. Each of the $n$ iterations pushes at most $3$ elements into the heap, so the heap and hash set each hold at most $O(n)$ elements.

---

## 2. Dynamic Programming (Three Pointers)

### Intuition

Instead of storing all future candidates in a heap, observe that the sequence of ugly numbers is simply the sorted merge of three virtual lists:

- `dp[0] * 2, dp[1] * 2, dp[2] * 2, ...`
- `dp[0] * 3, dp[1] * 3, dp[2] * 3, ...`
- `dp[0] * 5, dp[1] * 5, dp[2] * 5, ...`

Because `dp` is built in increasing order, each of these three streams is already sorted. We only need three pointers `i2`, `i3`, and `i5` tracking the next unused index in `dp` for each prime factor. At each step, the next ugly number is `min(dp[i2] * 2, dp[i3] * 3, dp[i5] * 5)`, and we advance every pointer whose candidate matches that minimum so duplicate values are skipped automatically.

### Algorithm

1. Create an array `dp` of size `n` with `dp[0] = 1`.
2. Initialize three pointers `i2 = 0`, `i3 = 0`, `i5 = 0`.
3. For `i` from `1` to `n - 1`:
   - Compute `next2 = dp[i2] * 2`, `next3 = dp[i3] * 3`, and `next5 = dp[i5] * 5`.
   - Set `dp[i] = min(next2, next3, next5)`.
   - If `dp[i] == next2`, increment `i2`.
   - If `dp[i] == next3`, increment `i3`.
   - If `dp[i] == next5`, increment `i5`.
4. Return `dp[n - 1]`.

::tabs-start

```python
class Solution:
    def nthUglyNumber(self, n: int) -> int:
        dp = [1] * n
        i2 = i3 = i5 = 0

        for i in range(1, n):
            next2 = dp[i2] * 2
            next3 = dp[i3] * 3
            next5 = dp[i5] * 5
            dp[i] = min(next2, next3, next5)

            if dp[i] == next2:
                i2 += 1
            if dp[i] == next3:
                i3 += 1
            if dp[i] == next5:
                i5 += 1

        return dp[n - 1]
```

```java
class Solution {
    public int nthUglyNumber(int n) {
        long[] dp = new long[n];
        dp[0] = 1;
        int i2 = 0, i3 = 0, i5 = 0;

        for (int i = 1; i < n; i++) {
            long next2 = dp[i2] * 2;
            long next3 = dp[i3] * 3;
            long next5 = dp[i5] * 5;
            dp[i] = Math.min(next2, Math.min(next3, next5));

            if (dp[i] == next2) {
                i2++;
            }
            if (dp[i] == next3) {
                i3++;
            }
            if (dp[i] == next5) {
                i5++;
            }
        }

        return (int) dp[n - 1];
    }
}
```

```cpp
class Solution {
public:
    int nthUglyNumber(int n) {
        vector<long long> dp(n);
        dp[0] = 1;
        int i2 = 0, i3 = 0, i5 = 0;

        for (int i = 1; i < n; i++) {
            long long next2 = dp[i2] * 2;
            long long next3 = dp[i3] * 3;
            long long next5 = dp[i5] * 5;
            dp[i] = min({next2, next3, next5});

            if (dp[i] == next2) {
                i2++;
            }
            if (dp[i] == next3) {
                i3++;
            }
            if (dp[i] == next5) {
                i5++;
            }
        }

        return (int) dp[n - 1];
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @return {number}
     */
    nthUglyNumber(n) {
        const dp = new Array(n).fill(1);
        let i2 = 0;
        let i3 = 0;
        let i5 = 0;

        for (let i = 1; i < n; i++) {
            const next2 = dp[i2] * 2;
            const next3 = dp[i3] * 3;
            const next5 = dp[i5] * 5;
            dp[i] = Math.min(next2, next3, next5);

            if (dp[i] === next2) {
                i2++;
            }
            if (dp[i] === next3) {
                i3++;
            }
            if (dp[i] === next5) {
                i5++;
            }
        }

        return dp[n - 1];
    }
}
```

```csharp
public class Solution {
    public int NthUglyNumber(int n) {
        long[] dp = new long[n];
        dp[0] = 1;
        int i2 = 0, i3 = 0, i5 = 0;

        for (int i = 1; i < n; i++) {
            long next2 = dp[i2] * 2;
            long next3 = dp[i3] * 3;
            long next5 = dp[i5] * 5;
            dp[i] = Math.Min(next2, Math.Min(next3, next5));

            if (dp[i] == next2) {
                i2++;
            }
            if (dp[i] == next3) {
                i3++;
            }
            if (dp[i] == next5) {
                i5++;
            }
        }

        return (int)dp[n - 1];
    }
}
```

```go
func nthUglyNumber(n int) int {
    dp := make([]int64, n)
    dp[0] = 1
    i2, i3, i5 := 0, 0, 0

    for i := 1; i < n; i++ {
        next2 := dp[i2] * 2
        next3 := dp[i3] * 3
        next5 := dp[i5] * 5
        nextVal := next2
        if next3 < nextVal {
            nextVal = next3
        }
        if next5 < nextVal {
            nextVal = next5
        }
        dp[i] = nextVal

        if dp[i] == next2 {
            i2++
        }
        if dp[i] == next3 {
            i3++
        }
        if dp[i] == next5 {
            i5++
        }
    }

    return int(dp[n-1])
}
```

```kotlin
class Solution {
    fun nthUglyNumber(n: Int): Int {
        val dp = LongArray(n)
        dp[0] = 1L
        var i2 = 0
        var i3 = 0
        var i5 = 0

        for (i in 1 until n) {
            val next2 = dp[i2] * 2
            val next3 = dp[i3] * 3
            val next5 = dp[i5] * 5
            dp[i] = minOf(next2, minOf(next3, next5))

            if (dp[i] == next2) i2++
            if (dp[i] == next3) i3++
            if (dp[i] == next5) i5++
        }

        return dp[n - 1].toInt()
    }
}
```

```swift
class Solution {
    func nthUglyNumber(_ n: Int) -> Int {
        var dp = Array(repeating: 1, count: n)
        var i2 = 0
        var i3 = 0
        var i5 = 0

        for i in 1..<n {
            let next2 = dp[i2] * 2
            let next3 = dp[i3] * 3
            let next5 = dp[i5] * 5
            dp[i] = min(next2, min(next3, next5))

            if dp[i] == next2 { i2 += 1 }
            if dp[i] == next3 { i3 += 1 }
            if dp[i] == next5 { i5 += 1 }
        }

        return dp[n - 1]
    }
}
```

```rust
impl Solution {
    pub fn nth_ugly_number(n: i32) -> i32 {
        let n = n as usize;
        let mut dp = vec![1i64; n];
        let (mut i2, mut i3, mut i5) = (0, 0, 0);

        for i in 1..n {
            let next2 = dp[i2] * 2;
            let next3 = dp[i3] * 3;
            let next5 = dp[i5] * 5;
            dp[i] = next2.min(next3).min(next5);

            if dp[i] == next2 {
                i2 += 1;
            }
            if dp[i] == next3 {
                i3 += 1;
            }
            if dp[i] == next5 {
                i5 += 1;
            }
        }

        dp[n - 1] as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @return {number}
     */
    nthUglyNumber(n: number): number {
        const dp: number[] = new Array(n).fill(1);
        let i2 = 0;
        let i3 = 0;
        let i5 = 0;

        for (let i = 1; i < n; i++) {
            const next2 = dp[i2] * 2;
            const next3 = dp[i3] * 3;
            const next5 = dp[i5] * 5;
            dp[i] = Math.min(next2, next3, next5);

            if (dp[i] === next2) {
                i2++;
            }
            if (dp[i] === next3) {
                i3++;
            }
            if (dp[i] === next5) {
                i5++;
            }
        }

        return dp[n - 1];
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the target 1-based index. Each iteration performs constant work to compute the next ugly number.

---

## Common Pitfalls

### Using `else if` When Advancing Pointers

In the three-pointer DP approach, using `else if` instead of independent `if` statements causes duplicate ugly numbers to appear in `dp`. For example, when `next2 == 6` (`3 * 2`) and `next3 == 6` (`2 * 3`), both `i2` and `i3` must advance; otherwise `6` will be chosen again on the next iteration.

### 32-Bit Integer Overflow on Intermediate Products

Although the 1690th ugly number (`2123366400`) fits inside a signed 32-bit integer, multiplying large ugly numbers by `2`, `3`, or `5` during candidate generation exceeds $2^{31} - 1$. In fixed-width integer languages like C++, Java, C#, Go, Kotlin, and Rust, store candidate values in 64-bit integers and cast only the final result.
