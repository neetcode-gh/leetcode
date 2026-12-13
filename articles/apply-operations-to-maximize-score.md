## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Prime Factorization & Sieve of Eratosthenes** - Counting distinct prime factors efficiently via trial division or a sieve
- **Monotonic Stack** - Finding each element's nearest greater or greater-or-equal neighbors in linear time
- **Greedy Algorithms & Heaps / Sorting** - Selecting the largest available multipliers first to maximize a product
- **Modular Binary Exponentiation** - Computing $a^b \bmod (10^9 + 7)$ in $O(\log b)$ time without overflow

---

## 1. Trial Division + Monotonic Stack + Max-Heap

### Intuition

Instead of enumerating subarrays, count how many subarrays select each index `i`. Index `i` is selected in a subarray `[l, r]` (with `l <= i <= r`) if and only if every element to its left (`l..i-1`) has a strictly smaller prime score, and every element to its right (`i+1..r`) has a prime score less than or equal to `primeScore[i]` (because ties are broken by the smallest index).

Using a monotonic decreasing stack, we find for every index `i` the nearest index `left[i] < i` with `primeScore[left[i]] >= primeScore[i]` and the nearest index `right[i] > i` with `primeScore[right[i]] > primeScore[i]`. Then index `i` wins `(i - left[i]) * (right[i] - i)` distinct subarrays. Finally, we greedily multiply our answer by the largest values first using a max-heap and modular binary exponentiation.

### Algorithm

1. For each element `nums[i]`, compute its prime score by trial division up to $\sqrt{\text{nums}[i]}$, counting distinct prime factors.
2. Initialize `left[i] = -1` and `right[i] = n` for all `i`, and scan left to right with a monotonic decreasing stack:
    - While the stack top has a strictly smaller prime score than `primeScore[i]`, pop it and set its `right` boundary to `i`.
    - If the stack is non-empty, set `left[i]` to the stack top.
    - Push `i` onto the stack.
3. Insert `(nums[i], (i - left[i]) * (right[i] - i))` into a max-heap ordered by `nums[i]`.
4. While `k > 0`:
    - Pop the largest value `val` and its subarray count `count`.
    - Let `ops = min(k, count)`, multiply `res` by `val^ops mod (10^9 + 7)` using binary exponentiation, and subtract `ops` from `k`.
5. Return `res`.

::tabs-start

```python
class Solution:
    def maximumScore(self, nums: List[int], k: int) -> int:
        MOD = 10**9 + 7
        n = len(nums)

        primeScore = [0] * n
        for i, num in enumerate(nums):
            score = 0
            x = num
            f = 2
            while f * f <= x:
                if x % f == 0:
                    score += 1
                    while x % f == 0:
                        x //= f
                f += 1
            if x > 1:
                score += 1
            primeScore[i] = score

        left = [-1] * n
        right = [n] * n
        stack = []
        for i in range(n):
            while stack and primeScore[stack[-1]] < primeScore[i]:
                right[stack.pop()] = i
            if stack:
                left[i] = stack[-1]
            stack.append(i)

        maxHeap = [(-nums[i], (i - left[i]) * (right[i] - i)) for i in range(n)]
        heapq.heapify(maxHeap)

        res = 1
        while k > 0:
            negVal, count = heapq.heappop(maxHeap)
            ops = min(k, count)
            res = (res * pow(-negVal, ops, MOD)) % MOD
            k -= ops

        return res
```

```java
class Solution {
    private static final long MOD = 1_000_000_007L;

    private long modPow(long base, long exp) {
        long res = 1;
        base %= MOD;
        while (exp > 0) {
            if ((exp & 1) == 1) {
                res = (res * base) % MOD;
            }
            base = (base * base) % MOD;
            exp >>= 1;
        }
        return res;
    }

    public int maximumScore(int[] nums, int k) {
        int n = nums.length;
        int[] primeScore = new int[n];
        for (int i = 0; i < n; i++) {
            int score = 0;
            int x = nums[i];
            for (int f = 2; f * f <= x; f++) {
                if (x % f == 0) {
                    score++;
                    while (x % f == 0) {
                        x /= f;
                    }
                }
            }
            if (x > 1) {
                score++;
            }
            primeScore[i] = score;
        }

        int[] left = new int[n];
        int[] right = new int[n];
        Arrays.fill(left, -1);
        Arrays.fill(right, n);
        int[] stack = new int[n];
        int top = 0;

        for (int i = 0; i < n; i++) {
            while (top > 0 && primeScore[stack[top - 1]] < primeScore[i]) {
                right[stack[--top]] = i;
            }
            if (top > 0) {
                left[i] = stack[top - 1];
            }
            stack[top++] = i;
        }

        PriorityQueue<long[]> maxHeap = new PriorityQueue<>((a, b) -> Long.compare(b[0], a[0]));
        for (int i = 0; i < n; i++) {
            long count = (long) (i - left[i]) * (right[i] - i);
            maxHeap.offer(new long[]{nums[i], count});
        }

        long res = 1;
        long remaining = k;
        while (remaining > 0) {
            long[] cur = maxHeap.poll();
            long ops = Math.min(remaining, cur[1]);
            res = (res * modPow(cur[0], ops)) % MOD;
            remaining -= ops;
        }

        return (int) res;
    }
}
```

```cpp
class Solution {
    static constexpr long long MOD = 1000000007;

    long long modPow(long long base, long long exp) {
        long long res = 1;
        base %= MOD;
        while (exp > 0) {
            if (exp & 1) {
                res = (res * base) % MOD;
            }
            base = (base * base) % MOD;
            exp >>= 1;
        }
        return res;
    }

public:
    int maximumScore(vector<int>& nums, int k) {
        int n = nums.size();
        vector<int> primeScore(n, 0);
        for (int i = 0; i < n; i++) {
            int score = 0, x = nums[i];
            for (int f = 2; f * f <= x; f++) {
                if (x % f == 0) {
                    score++;
                    while (x % f == 0) {
                        x /= f;
                    }
                }
            }
            if (x > 1) {
                score++;
            }
            primeScore[i] = score;
        }

        vector<int> left(n, -1), right(n, n), stack;
        for (int i = 0; i < n; i++) {
            while (!stack.empty() && primeScore[stack.back()] < primeScore[i]) {
                right[stack.back()] = i;
                stack.pop_back();
            }
            if (!stack.empty()) {
                left[i] = stack.back();
            }
            stack.push_back(i);
        }

        priority_queue<pair<int, long long>> maxHeap;
        for (int i = 0; i < n; i++) {
            long long count = 1LL * (i - left[i]) * (right[i] - i);
            maxHeap.push({nums[i], count});
        }

        long long res = 1;
        long long remaining = k;
        while (remaining > 0) {
            auto [val, count] = maxHeap.top();
            maxHeap.pop();
            long long ops = min(remaining, count);
            res = (res * modPow(val, ops)) % MOD;
            remaining -= ops;
        }

        return (int)res;
    }
};
```

```javascript
/**
 * const { MaxPriorityQueue } = require('@datastructures-js/priority-queue');
 */

class Solution {
    /**
     * @param {number[]} nums
     * @param {number} k
     * @return {number}
     */
    maximumScore(nums, k) {
        const MOD = BigInt(1000000007);
        const n = nums.length;

        const modPow = (base, exp) => {
            let res = BigInt(1);
            let b = BigInt(base) % MOD;
            let e = exp;
            while (e > 0) {
                if (e % 2 === 1) {
                    res = (res * b) % MOD;
                }
                b = (b * b) % MOD;
                e = Math.floor(e / 2);
            }
            return res;
        };

        const primeScore = new Array(n).fill(0);
        for (let i = 0; i < n; i++) {
            let score = 0;
            let x = nums[i];
            for (let f = 2; f * f <= x; f++) {
                if (x % f === 0) {
                    score++;
                    while (x % f === 0) {
                        x = Math.floor(x / f);
                    }
                }
            }
            if (x > 1) {
                score++;
            }
            primeScore[i] = score;
        }

        const left = new Array(n).fill(-1);
        const right = new Array(n).fill(n);
        const stack = [];
        for (let i = 0; i < n; i++) {
            while (stack.length && primeScore[stack[stack.length - 1]] < primeScore[i]) {
                right[stack.pop()] = i;
            }
            if (stack.length) {
                left[i] = stack[stack.length - 1];
            }
            stack.push(i);
        }

        const maxHeap = new MaxPriorityQueue(entry => entry[0]);
        for (let i = 0; i < n; i++) {
            const count = (i - left[i]) * (right[i] - i);
            maxHeap.enqueue([nums[i], count]);
        }

        let res = BigInt(1);
        let remaining = k;
        while (remaining > 0) {
            const [val, count] = maxHeap.dequeue();
            const ops = Math.min(remaining, count);
            res = (res * modPow(val, ops)) % MOD;
            remaining -= ops;
        }

        return Number(res);
    }
}
```

```csharp
public class Solution {
    private const long MOD = 1_000_000_007L;

    private long ModPow(long baseVal, long exp) {
        long res = 1;
        baseVal %= MOD;
        while (exp > 0) {
            if ((exp & 1) == 1) {
                res = (res * baseVal) % MOD;
            }
            baseVal = (baseVal * baseVal) % MOD;
            exp >>= 1;
        }
        return res;
    }

    public int MaximumScore(int[] nums, int k) {
        int n = nums.Length;
        int[] primeScore = new int[n];
        for (int i = 0; i < n; i++) {
            int score = 0;
            int x = nums[i];
            for (int f = 2; f * f <= x; f++) {
                if (x % f == 0) {
                    score++;
                    while (x % f == 0) {
                        x /= f;
                    }
                }
            }
            if (x > 1) {
                score++;
            }
            primeScore[i] = score;
        }

        int[] left = new int[n];
        int[] right = new int[n];
        Array.Fill(left, -1);
        Array.Fill(right, n);
        var stack = new Stack<int>();
        for (int i = 0; i < n; i++) {
            while (stack.Count > 0 && primeScore[stack.Peek()] < primeScore[i]) {
                right[stack.Pop()] = i;
            }
            if (stack.Count > 0) {
                left[i] = stack.Peek();
            }
            stack.Push(i);
        }

        var maxHeap = new PriorityQueue<(int val, long count), int>();
        for (int i = 0; i < n; i++) {
            long count = (long)(i - left[i]) * (right[i] - i);
            maxHeap.Enqueue((nums[i], count), -nums[i]);
        }

        long res = 1;
        long remaining = k;
        while (remaining > 0) {
            var (val, count) = maxHeap.Dequeue();
            long ops = Math.Min(remaining, count);
            res = (res * ModPow(val, ops)) % MOD;
            remaining -= ops;
        }

        return (int)res;
    }
}
```

```go
type ScoreItem struct {
    val   int
    count int64
}

type ScoreMaxHeap []ScoreItem

func (h ScoreMaxHeap) Len() int            { return len(h) }
func (h ScoreMaxHeap) Less(i, j int) bool  { return h[i].val > h[j].val }
func (h ScoreMaxHeap) Swap(i, j int)       { h[i], h[j] = h[j], h[i] }
func (h *ScoreMaxHeap) Push(x interface{}) { *h = append(*h, x.(ScoreItem)) }
func (h *ScoreMaxHeap) Pop() interface{} {
    old := *h
    n := len(old)
    x := old[n-1]
    *h = old[:n-1]
    return x
}

func modPowScore(base, exp, mod int64) int64 {
    res := int64(1)
    base %= mod
    for exp > 0 {
        if exp&1 == 1 {
            res = (res * base) % mod
        }
        base = (base * base) % mod
        exp >>= 1
    }
    return res
}

func maximumScore(nums []int, k int) int {
    const mod int64 = 1000000007
    n := len(nums)

    primeScore := make([]int, n)
    for i, num := range nums {
        score := 0
        x := num
        for f := 2; f*f <= x; f++ {
            if x%f == 0 {
                score++
                for x%f == 0 {
                    x /= f
                }
            }
        }
        if x > 1 {
            score++
        }
        primeScore[i] = score
    }

    left := make([]int, n)
    right := make([]int, n)
    for i := 0; i < n; i++ {
        left[i] = -1
        right[i] = n
    }
    stack := []int{}
    for i := 0; i < n; i++ {
        for len(stack) > 0 && primeScore[stack[len(stack)-1]] < primeScore[i] {
            right[stack[len(stack)-1]] = i
            stack = stack[:len(stack)-1]
        }
        if len(stack) > 0 {
            left[i] = stack[len(stack)-1]
        }
        stack = append(stack, i)
    }

    h := make(ScoreMaxHeap, n)
    for i := 0; i < n; i++ {
        h[i] = ScoreItem{
            val:   nums[i],
            count: int64(i-left[i]) * int64(right[i]-i),
        }
    }
    heap.Init(&h)

    res := int64(1)
    remaining := int64(k)
    for remaining > 0 {
        item := heap.Pop(&h).(ScoreItem)
        ops := remaining
        if item.count < ops {
            ops = item.count
        }
        res = (res * modPowScore(int64(item.val), ops, mod)) % mod
        remaining -= ops
    }

    return int(res)
}
```

```kotlin
class Solution {
    private val mod = 1_000_000_007L

    private fun modPow(base: Long, exp: Long): Long {
        var res = 1L
        var b = base % mod
        var e = exp
        while (e > 0L) {
            if ((e and 1L) == 1L) {
                res = (res * b) % mod
            }
            b = (b * b) % mod
            e = e shr 1
        }
        return res
    }

    fun maximumScore(nums: IntArray, k: Int): Int {
        val n = nums.size
        val primeScore = IntArray(n)
        for (i in 0 until n) {
            var score = 0
            var x = nums[i]
            var f = 2
            while (f * f <= x) {
                if (x % f == 0) {
                    score++
                    while (x % f == 0) {
                        x /= f
                    }
                }
                f++
            }
            if (x > 1) {
                score++
            }
            primeScore[i] = score
        }

        val left = IntArray(n) { -1 }
        val right = IntArray(n) { n }
        val stack = IntArray(n)
        var top = 0
        for (i in 0 until n) {
            while (top > 0 && primeScore[stack[top - 1]] < primeScore[i]) {
                right[stack[--top]] = i
            }
            if (top > 0) {
                left[i] = stack[top - 1]
            }
            stack[top++] = i
        }

        val maxHeap = PriorityQueue<Pair<Int, Long>>(compareByDescending { it.first })
        for (i in 0 until n) {
            val count = (i - left[i]).toLong() * (right[i] - i)
            maxHeap.offer(nums[i] to count)
        }

        var res = 1L
        var remaining = k.toLong()
        while (remaining > 0L) {
            val (valNum, count) = maxHeap.poll()
            val ops = minOf(remaining, count)
            res = (res * modPow(valNum.toLong(), ops)) % mod
            remaining -= ops
        }

        return res.toInt()
    }
}
```

```swift
class Solution {
    struct Entry: Comparable {
        let val: Int
        let count: Int
        static func < (lhs: Entry, rhs: Entry) -> Bool {
            return lhs.val < rhs.val
        }
    }

    private func modPow(_ base: Int, _ exp: Int, _ mod: Int) -> Int {
        var res = 1
        var b = base % mod
        var e = exp
        while e > 0 {
            if e & 1 == 1 {
                res = (res * b) % mod
            }
            b = (b * b) % mod
            e >>= 1
        }
        return res
    }

    func maximumScore(_ nums: [Int], _ k: Int) -> Int {
        let mod = 1_000_000_007
        let n = nums.count

        var primeScore = Array(repeating: 0, count: n)
        for i in 0..<n {
            var score = 0
            var x = nums[i]
            var f = 2
            while f * f <= x {
                if x % f == 0 {
                    score += 1
                    while x % f == 0 {
                        x /= f
                    }
                }
                f += 1
            }
            if x > 1 {
                score += 1
            }
            primeScore[i] = score
        }

        var left = Array(repeating: -1, count: n)
        var right = Array(repeating: n, count: n)
        var stack = [Int]()
        for i in 0..<n {
            while let last = stack.last, primeScore[last] < primeScore[i] {
                right[stack.removeLast()] = i
            }
            if let last = stack.last {
                left[i] = last
            }
            stack.append(i)
        }

        var maxHeap = Heap<Entry>()
        for i in 0..<n {
            let count = (i - left[i]) * (right[i] - i)
            maxHeap.insert(Entry(val: nums[i], count: count))
        }

        var res = 1
        var remaining = k
        while remaining > 0 {
            let entry = maxHeap.popMax()!
            let ops = min(remaining, entry.count)
            res = (res * modPow(entry.val, ops, mod)) % mod
            remaining -= ops
        }

        return res
    }
}
```

```rust
impl Solution {
    fn mod_pow(mut base: i64, mut exp: i64, modulus: i64) -> i64 {
        let mut res = 1i64;
        base %= modulus;
        while exp > 0 {
            if exp & 1 == 1 {
                res = (res * base) % modulus;
            }
            base = (base * base) % modulus;
            exp >>= 1;
        }
        res
    }

    pub fn maximum_score(nums: Vec<i32>, k: i32) -> i32 {
        const MOD: i64 = 1_000_000_007;
        let n = nums.len();

        let mut prime_score = vec![0; n];
        for i in 0..n {
            let mut score = 0;
            let mut x = nums[i];
            let mut f = 2;
            while f * f <= x {
                if x % f == 0 {
                    score += 1;
                    while x % f == 0 {
                        x /= f;
                    }
                }
                f += 1;
            }
            if x > 1 {
                score += 1;
            }
            prime_score[i] = score;
        }

        let mut left = vec![-1i64; n];
        let mut right = vec![n as i64; n];
        let mut stack: Vec<usize> = Vec::new();
        for i in 0..n {
            while let Some(&last) = stack.last() {
                if prime_score[last] < prime_score[i] {
                    right[stack.pop().unwrap()] = i as i64;
                } else {
                    break;
                }
            }
            if let Some(&last) = stack.last() {
                left[i] = last as i64;
            }
            stack.push(i);
        }

        let mut max_heap = BinaryHeap::with_capacity(n);
        for i in 0..n {
            let count = (i as i64 - left[i]) * (right[i] - i as i64);
            max_heap.push((nums[i], count));
        }

        let mut res = 1i64;
        let mut remaining = k as i64;
        while remaining > 0 {
            let (val, count) = max_heap.pop().unwrap();
            let ops = remaining.min(count);
            res = (res * Self::mod_pow(val as i64, ops, MOD)) % MOD;
            remaining -= ops;
        }

        res as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number} k
     * @return {number}
     */
    maximumScore(nums: number[], k: number): number {
        const MOD = BigInt(1000000007);
        const n = nums.length;

        const modPow = (base: number, exp: number): bigint => {
            let res = BigInt(1);
            let b = BigInt(base) % MOD;
            let e = exp;
            while (e > 0) {
                if (e % 2 === 1) {
                    res = (res * b) % MOD;
                }
                b = (b * b) % MOD;
                e = Math.floor(e / 2);
            }
            return res;
        };

        const primeScore: number[] = new Array(n).fill(0);
        for (let i = 0; i < n; i++) {
            let score = 0;
            let x = nums[i];
            for (let f = 2; f * f <= x; f++) {
                if (x % f === 0) {
                    score++;
                    while (x % f === 0) {
                        x = Math.floor(x / f);
                    }
                }
            }
            if (x > 1) {
                score++;
            }
            primeScore[i] = score;
        }

        const left: number[] = new Array(n).fill(-1);
        const right: number[] = new Array(n).fill(n);
        const stack: number[] = [];
        for (let i = 0; i < n; i++) {
            while (stack.length && primeScore[stack[stack.length - 1]] < primeScore[i]) {
                right[stack.pop()!] = i;
            }
            if (stack.length) {
                left[i] = stack[stack.length - 1];
            }
            stack.push(i);
        }

        const maxHeap = new MaxPriorityQueue((entry: [number, number]) => entry[0]);
        for (let i = 0; i < n; i++) {
            const count = (i - left[i]) * (right[i] - i);
            maxHeap.enqueue([nums[i], count]);
        }

        let res = BigInt(1);
        let remaining = k;
        while (remaining > 0) {
            const [val, count]: [number, number] = maxHeap.dequeue();
            const ops = Math.min(remaining, count);
            res = (res * modPow(val, ops)) % MOD;
            remaining -= ops;
        }

        return Number(res);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \sqrt{M} + n \log n)$
- Space complexity: $O(n)$

> Where $n$ is the length of `nums` and $M$ is the maximum value in `nums`. Since $k \le n(n + 1) / 2$, each modular exponentiation takes $O(\log n)$ time, so all exponentiations together stay within $O(n \log n)$.

---

## 2. Sieve of Eratosthenes + Monotonic Stack + Sorting

### Intuition

Factorizing each element independently repeats work when many elements share factors or when values are large primes. Because every value in `nums` is at most $M = \max(\text{nums}) \le 10^5$, we can precompute the prime score of every integer from `1` to `M` in $O(M \log \log M)$ time using a Sieve of Eratosthenes: whenever `primeScore[p] == 0`, `p` is prime, so we increment `primeScore` for all multiples of `p`.

After finding each index's dominance range `[left[i], right[i]]` with the same monotonic stack, sorting the indices in descending order of `nums[i]` lets us consume up to `k` operations sequentially with better cache locality and lower constant factor than a priority queue.

### Algorithm

1. Find `maxVal = max(nums)` and create an array `scores` of size `maxVal + 1` initialized to `0`.
2. For each `p` from `2` to `maxVal`:
    - If `scores[p] == 0`, `p` is prime; increment `scores[x]` for every multiple `x = p, 2p, 3p, ... <= maxVal`.
3. Use a monotonic decreasing stack over `scores[nums[i]]` to compute `left[i]` and `right[i]` for every index `i`.
4. Sort all indices `0..n - 1` in descending order of `nums[i]`.
5. Iterate over the sorted indices while `k > 0`:
    - Compute `ops = min(k, (i - left[i]) * (right[i] - i))`.
    - Multiply `res` by `nums[i]^ops mod (10^9 + 7)` via binary exponentiation and subtract `ops` from `k`.
6. Return `res`.

::tabs-start

```python
class Solution:
    def maximumScore(self, nums: List[int], k: int) -> int:
        MOD = 10**9 + 7
        n = len(nums)
        maxVal = max(nums)

        scores = [0] * (maxVal + 1)
        for p in range(2, maxVal + 1):
            if scores[p] == 0:
                for multiple in range(p, maxVal + 1, p):
                    scores[multiple] += 1

        left = [-1] * n
        right = [n] * n
        stack = []
        for i, val in enumerate(nums):
            while stack and scores[nums[stack[-1]]] < scores[val]:
                right[stack.pop()] = i
            if stack:
                left[i] = stack[-1]
            stack.append(i)

        order = sorted(range(n), key=lambda i: nums[i], reverse=True)
        res = 1
        for i in order:
            ops = min(k, (i - left[i]) * (right[i] - i))
            res = (res * pow(nums[i], ops, MOD)) % MOD
            k -= ops
            if k == 0:
                break

        return res
```

```java
class Solution {
    private static final long MOD = 1_000_000_007L;

    private long modPow(long base, long exp) {
        long res = 1;
        base %= MOD;
        while (exp > 0) {
            if ((exp & 1) == 1) {
                res = (res * base) % MOD;
            }
            base = (base * base) % MOD;
            exp >>= 1;
        }
        return res;
    }

    public int maximumScore(int[] nums, int k) {
        int n = nums.length;
        int maxVal = 0;
        for (int num : nums) {
            if (num > maxVal) {
                maxVal = num;
            }
        }

        int[] scores = new int[maxVal + 1];
        for (int p = 2; p <= maxVal; p++) {
            if (scores[p] == 0) {
                for (int x = p; x <= maxVal; x += p) {
                    scores[x]++;
                }
            }
        }

        int[] left = new int[n];
        int[] right = new int[n];
        Arrays.fill(left, -1);
        Arrays.fill(right, n);
        int[] stack = new int[n];
        int top = 0;
        for (int i = 0; i < n; i++) {
            while (top > 0 && scores[nums[stack[top - 1]]] < scores[nums[i]]) {
                right[stack[--top]] = i;
            }
            if (top > 0) {
                left[i] = stack[top - 1];
            }
            stack[top++] = i;
        }

        Integer[] order = new Integer[n];
        for (int i = 0; i < n; i++) {
            order[i] = i;
        }
        Arrays.sort(order, (a, b) -> Integer.compare(nums[b], nums[a]));

        long res = 1;
        long remaining = k;
        for (int i : order) {
            long ops = Math.min(remaining, (long) (i - left[i]) * (right[i] - i));
            res = (res * modPow(nums[i], ops)) % MOD;
            remaining -= ops;
            if (remaining == 0) {
                break;
            }
        }

        return (int) res;
    }
}
```

```cpp
class Solution {
    static constexpr long long MOD = 1000000007;

    long long modPow(long long base, long long exp) {
        long long res = 1;
        base %= MOD;
        while (exp > 0) {
            if (exp & 1) {
                res = (res * base) % MOD;
            }
            base = (base * base) % MOD;
            exp >>= 1;
        }
        return res;
    }

public:
    int maximumScore(vector<int>& nums, int k) {
        int n = nums.size();
        int maxVal = *max_element(nums.begin(), nums.end());

        vector<int> scores(maxVal + 1, 0);
        for (int p = 2; p <= maxVal; p++) {
            if (scores[p] == 0) {
                for (int x = p; x <= maxVal; x += p) {
                    scores[x]++;
                }
            }
        }

        vector<int> left(n, -1), right(n, n), stack;
        for (int i = 0; i < n; i++) {
            while (!stack.empty() && scores[nums[stack.back()]] < scores[nums[i]]) {
                right[stack.back()] = i;
                stack.pop_back();
            }
            if (!stack.empty()) {
                left[i] = stack.back();
            }
            stack.push_back(i);
        }

        vector<int> order(n);
        iota(order.begin(), order.end(), 0);
        sort(order.begin(), order.end(), [&](int a, int b) {
            return nums[a] > nums[b];
        });

        long long res = 1;
        long long remaining = k;
        for (int i : order) {
            long long ops = min(remaining, 1LL * (i - left[i]) * (right[i] - i));
            res = (res * modPow(nums[i], ops)) % MOD;
            remaining -= ops;
            if (remaining == 0) {
                break;
            }
        }

        return (int)res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number} k
     * @return {number}
     */
    maximumScore(nums, k) {
        const MOD = BigInt(1000000007);
        const n = nums.length;
        let maxVal = 0;
        for (const num of nums) {
            if (num > maxVal) {
                maxVal = num;
            }
        }

        const modPow = (base, exp) => {
            let res = BigInt(1);
            let b = BigInt(base) % MOD;
            let e = exp;
            while (e > 0) {
                if (e % 2 === 1) {
                    res = (res * b) % MOD;
                }
                b = (b * b) % MOD;
                e = Math.floor(e / 2);
            }
            return res;
        };

        const scores = new Array(maxVal + 1).fill(0);
        for (let p = 2; p <= maxVal; p++) {
            if (scores[p] === 0) {
                for (let x = p; x <= maxVal; x += p) {
                    scores[x]++;
                }
            }
        }

        const left = new Array(n).fill(-1);
        const right = new Array(n).fill(n);
        const stack = [];
        for (let i = 0; i < n; i++) {
            while (stack.length && scores[nums[stack[stack.length - 1]]] < scores[nums[i]]) {
                right[stack.pop()] = i;
            }
            if (stack.length) {
                left[i] = stack[stack.length - 1];
            }
            stack.push(i);
        }

        const order = Array.from({ length: n }, (_, i) => i);
        order.sort((a, b) => nums[b] - nums[a]);

        let res = BigInt(1);
        let remaining = k;
        for (const i of order) {
            const ops = Math.min(remaining, (i - left[i]) * (right[i] - i));
            res = (res * modPow(nums[i], ops)) % MOD;
            remaining -= ops;
            if (remaining === 0) {
                break;
            }
        }

        return Number(res);
    }
}
```

```csharp
public class Solution {
    private const long MOD = 1_000_000_007L;

    private long ModPow(long baseVal, long exp) {
        long res = 1;
        baseVal %= MOD;
        while (exp > 0) {
            if ((exp & 1) == 1) {
                res = (res * baseVal) % MOD;
            }
            baseVal = (baseVal * baseVal) % MOD;
            exp >>= 1;
        }
        return res;
    }

    public int MaximumScore(int[] nums, int k) {
        int n = nums.Length;
        int maxVal = 0;
        foreach (int num in nums) {
            if (num > maxVal) {
                maxVal = num;
            }
        }

        int[] scores = new int[maxVal + 1];
        for (int p = 2; p <= maxVal; p++) {
            if (scores[p] == 0) {
                for (int x = p; x <= maxVal; x += p) {
                    scores[x]++;
                }
            }
        }

        int[] left = new int[n];
        int[] right = new int[n];
        Array.Fill(left, -1);
        Array.Fill(right, n);
        var stack = new Stack<int>();
        for (int i = 0; i < n; i++) {
            while (stack.Count > 0 && scores[nums[stack.Peek()]] < scores[nums[i]]) {
                right[stack.Pop()] = i;
            }
            if (stack.Count > 0) {
                left[i] = stack.Peek();
            }
            stack.Push(i);
        }

        int[] order = new int[n];
        for (int i = 0; i < n; i++) {
            order[i] = i;
        }
        Array.Sort(order, (a, b) => nums[b].CompareTo(nums[a]));

        long res = 1;
        long remaining = k;
        foreach (int i in order) {
            long ops = Math.Min(remaining, (long)(i - left[i]) * (right[i] - i));
            res = (res * ModPow(nums[i], ops)) % MOD;
            remaining -= ops;
            if (remaining == 0) {
                break;
            }
        }

        return (int)res;
    }
}
```

```go
func modPowSieve(base, exp, mod int64) int64 {
    res := int64(1)
    base %= mod
    for exp > 0 {
        if exp&1 == 1 {
            res = (res * base) % mod
        }
        base = (base * base) % mod
        exp >>= 1
    }
    return res
}

func maximumScore(nums []int, k int) int {
    const mod int64 = 1000000007
    n := len(nums)
    maxVal := 0
    for _, num := range nums {
        if num > maxVal {
            maxVal = num
        }
    }

    scores := make([]int, maxVal+1)
    for p := 2; p <= maxVal; p++ {
        if scores[p] == 0 {
            for x := p; x <= maxVal; x += p {
                scores[x]++
            }
        }
    }

    left := make([]int, n)
    right := make([]int, n)
    order := make([]int, n)
    for i := 0; i < n; i++ {
        left[i] = -1
        right[i] = n
        order[i] = i
    }

    stack := []int{}
    for i := 0; i < n; i++ {
        for len(stack) > 0 && scores[nums[stack[len(stack)-1]]] < scores[nums[i]] {
            right[stack[len(stack)-1]] = i
            stack = stack[:len(stack)-1]
        }
        if len(stack) > 0 {
            left[i] = stack[len(stack)-1]
        }
        stack = append(stack, i)
    }

    sort.Slice(order, func(a, b int) bool {
        return nums[order[a]] > nums[order[b]]
    })

    res := int64(1)
    remaining := int64(k)
    for _, i := range order {
        count := int64(i-left[i]) * int64(right[i]-i)
        ops := remaining
        if count < ops {
            ops = count
        }
        res = (res * modPowSieve(int64(nums[i]), ops, mod)) % mod
        remaining -= ops
        if remaining == 0 {
            break
        }
    }

    return int(res)
}
```

```kotlin
class Solution {
    private val mod = 1_000_000_007L

    private fun modPow(base: Long, exp: Long): Long {
        var res = 1L
        var b = base % mod
        var e = exp
        while (e > 0L) {
            if ((e and 1L) == 1L) {
                res = (res * b) % mod
            }
            b = (b * b) % mod
            e = e shr 1
        }
        return res
    }

    fun maximumScore(nums: IntArray, k: Int): Int {
        val n = nums.size
        var maxVal = 0
        for (num in nums) {
            if (num > maxVal) {
                maxVal = num
            }
        }

        val scores = IntArray(maxVal + 1)
        for (p in 2..maxVal) {
            if (scores[p] == 0) {
                var x = p
                while (x <= maxVal) {
                    scores[x]++
                    x += p
                }
            }
        }

        val left = IntArray(n) { -1 }
        val right = IntArray(n) { n }
        val stack = IntArray(n)
        var top = 0
        for (i in 0 until n) {
            while (top > 0 && scores[nums[stack[top - 1]]] < scores[nums[i]]) {
                right[stack[--top]] = i
            }
            if (top > 0) {
                left[i] = stack[top - 1]
            }
            stack[top++] = i
        }

        val order = nums.indices.sortedByDescending { nums[it] }
        var res = 1L
        var remaining = k.toLong()
        for (i in order) {
            val ops = minOf(remaining, (i - left[i]).toLong() * (right[i] - i))
            res = (res * modPow(nums[i].toLong(), ops)) % mod
            remaining -= ops
            if (remaining == 0L) {
                break
            }
        }

        return res.toInt()
    }
}
```

```swift
class Solution {
    private func modPow(_ base: Int, _ exp: Int, _ mod: Int) -> Int {
        var res = 1
        var b = base % mod
        var e = exp
        while e > 0 {
            if e & 1 == 1 {
                res = (res * b) % mod
            }
            b = (b * b) % mod
            e >>= 1
        }
        return res
    }

    func maximumScore(_ nums: [Int], _ k: Int) -> Int {
        let mod = 1_000_000_007
        let n = nums.count
        let maxVal = nums.max()!

        var scores = Array(repeating: 0, count: maxVal + 1)
        if maxVal >= 2 {
            for p in 2...maxVal {
                if scores[p] == 0 {
                    for x in stride(from: p, through: maxVal, by: p) {
                        scores[x] += 1
                    }
                }
            }
        }

        var left = Array(repeating: -1, count: n)
        var right = Array(repeating: n, count: n)
        var stack = [Int]()
        for i in 0..<n {
            while let last = stack.last, scores[nums[last]] < scores[nums[i]] {
                right[stack.removeLast()] = i
            }
            if let last = stack.last {
                left[i] = last
            }
            stack.append(i)
        }

        let order = nums.indices.sorted { nums[$0] > nums[$1] }
        var res = 1
        var remaining = k
        for i in order {
            let ops = min(remaining, (i - left[i]) * (right[i] - i))
            res = (res * modPow(nums[i], ops, mod)) % mod
            remaining -= ops
            if remaining == 0 {
                break
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    fn mod_pow(mut base: i64, mut exp: i64, modulus: i64) -> i64 {
        let mut res = 1i64;
        base %= modulus;
        while exp > 0 {
            if exp & 1 == 1 {
                res = (res * base) % modulus;
            }
            base = (base * base) % modulus;
            exp >>= 1;
        }
        res
    }

    pub fn maximum_score(nums: Vec<i32>, k: i32) -> i32 {
        const MOD: i64 = 1_000_000_007;
        let n = nums.len();
        let max_val = *nums.iter().max().unwrap() as usize;

        let mut scores = vec![0; max_val + 1];
        for p in 2..=max_val {
            if scores[p] == 0 {
                for x in (p..=max_val).step_by(p) {
                    scores[x] += 1;
                }
            }
        }

        let mut left = vec![-1i64; n];
        let mut right = vec![n as i64; n];
        let mut stack: Vec<usize> = Vec::new();
        for i in 0..n {
            while let Some(&last) = stack.last() {
                if scores[nums[last] as usize] < scores[nums[i] as usize] {
                    right[stack.pop().unwrap()] = i as i64;
                } else {
                    break;
                }
            }
            if let Some(&last) = stack.last() {
                left[i] = last as i64;
            }
            stack.push(i);
        }

        let mut order: Vec<usize> = (0..n).collect();
        order.sort_unstable_by(|&a, &b| nums[b].cmp(&nums[a]));

        let mut res = 1i64;
        let mut remaining = k as i64;
        for i in order {
            let ops = remaining.min((i as i64 - left[i]) * (right[i] - i as i64));
            res = (res * Self::mod_pow(nums[i] as i64, ops, MOD)) % MOD;
            remaining -= ops;
            if remaining == 0 {
                break;
            }
        }

        res as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number} k
     * @return {number}
     */
    maximumScore(nums: number[], k: number): number {
        const MOD = BigInt(1000000007);
        const n = nums.length;
        let maxVal = 0;
        for (const num of nums) {
            if (num > maxVal) {
                maxVal = num;
            }
        }

        const modPow = (base: number, exp: number): bigint => {
            let res = BigInt(1);
            let b = BigInt(base) % MOD;
            let e = exp;
            while (e > 0) {
                if (e % 2 === 1) {
                    res = (res * b) % MOD;
                }
                b = (b * b) % MOD;
                e = Math.floor(e / 2);
            }
            return res;
        };

        const scores: number[] = new Array(maxVal + 1).fill(0);
        for (let p = 2; p <= maxVal; p++) {
            if (scores[p] === 0) {
                for (let x = p; x <= maxVal; x += p) {
                    scores[x]++;
                }
            }
        }

        const left: number[] = new Array(n).fill(-1);
        const right: number[] = new Array(n).fill(n);
        const stack: number[] = [];
        for (let i = 0; i < n; i++) {
            while (stack.length && scores[nums[stack[stack.length - 1]]] < scores[nums[i]]) {
                right[stack.pop()!] = i;
            }
            if (stack.length) {
                left[i] = stack[stack.length - 1];
            }
            stack.push(i);
        }

        const order: number[] = Array.from({ length: n }, (_, i) => i);
        order.sort((a, b) => nums[b] - nums[a]);

        let res = BigInt(1);
        let remaining = k;
        for (const i of order) {
            const ops = Math.min(remaining, (i - left[i]) * (right[i] - i));
            res = (res * modPow(nums[i], ops)) % MOD;
            remaining -= ops;
            if (remaining === 0) {
                break;
            }
        }

        return Number(res);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(M \log \log M + n \log n)$
- Space complexity: $O(M + n)$

> Where $n$ is the length of `nums` and $M$ is the maximum value in `nums`.

---

## Common Pitfalls

### Wrong Tie-Breaking Inequality in the Monotonic Stack

When two elements have the same prime score, the problem specifies choosing the one with the smaller index. This means the left boundary must stop at any index with a **greater or equal** prime score (`>=`), while the right boundary only stops at a **strictly greater** prime score (`>`). Using `<` or `<=` on both sides will either double-count or omit subarrays containing equal prime scores.

### Overflow in Subarray Counts and Modular Multiplication

For $n = 10^5$, `(i - left[i]) * (right[i] - i)` can reach $2.5 \times 10^9$, which overflows 32-bit signed integers. Similarly, computing `(base * base) % (10^9 + 7)` can reach $10^{18}$, exceeding JavaScript's `Number.MAX_SAFE_INTEGER` ($9 \times 10^{15}$); use 64-bit integers in statically typed languages and `BigInt` in JavaScript and TypeScript.
