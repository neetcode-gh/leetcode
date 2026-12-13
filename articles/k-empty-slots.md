## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Array Inversion (Position-to-Time Mapping)** - Transforming a permutation of positions-by-day into an array of day-by-position
- **Sliding Window & Monotonic Queue** - Maintaining the minimum over a fixed-size window in $O(1)$ amortized time
- **Binary Indexed Tree (Fenwick Tree)** - Performing point updates and prefix-sum range queries in $O(\log n)$ time

---

## 1. Binary Indexed Tree (Fenwick Tree)

### Intuition

Instead of tracking intervals in advance, we can simulate the bulbs turning on day by day. On day `d`, bulb `p = bulbs[d - 1]` turns on. The only candidate pairs that become newly formed on day `d` are `(p - k - 1, p)` and `(p, p + k + 1)`.

For a candidate pair `(a, b)` to be valid on day `d`, both endpoints `a` and `b` must be lit, and there must be zero lit bulbs strictly between `a` and `b`. A Binary Indexed Tree (Fenwick Tree) lets us mark bulb `p` as lit with a `+1` point update and check whether the count of lit bulbs in `(a, b)` is `0` via a prefix-sum difference in $O(\log n)$ time. Since we iterate days in ascending order, the first day we find a valid pair is guaranteed to be the earliest answer.

### Algorithm

1. Allocate a boolean array `on` of size `n + 1` and a Fenwick Tree array `bit` of size `n + 1`, both initialized to false/zero.
2. For each day `d` from `1` to `n` (with `p = bulbs[d - 1]`):
    - Mark `on[p] = true` and add `1` at index `p` in `bit`.
    - Let `left = p - k - 1`. If `left >= 1`, `on[left]` is true, and `query(p - 1) - query(left) == 0`, return `d`.
    - Let `right = p + k + 1`. If `right <= n`, `on[right]` is true, and `query(right - 1) - query(p) == 0`, return `d`.
3. If no valid pair is formed after all `n` days, return `-1`.

::tabs-start

```python
class Solution:
    def kEmptySlots(self, bulbs: List[int], k: int) -> int:
        n = len(bulbs)
        bit = [0] * (n + 1)
        on = [False] * (n + 1)

        def update(idx: int) -> None:
            while idx <= n:
                bit[idx] += 1
                idx += idx & -idx

        def query(idx: int) -> int:
            total = 0
            while idx > 0:
                total += bit[idx]
                idx -= idx & -idx
            return total

        for day, pos in enumerate(bulbs, 1):
            on[pos] = True
            update(pos)

            left = pos - k - 1
            if left >= 1 and on[left] and query(pos - 1) - query(left) == 0:
                return day

            right = pos + k + 1
            if right <= n and on[right] and query(right - 1) - query(pos) == 0:
                return day

        return -1
```

```java
class Solution {
    public int kEmptySlots(int[] bulbs, int k) {
        int n = bulbs.length;
        int[] bit = new int[n + 1];
        boolean[] on = new boolean[n + 1];

        for (int d = 0; d < n; d++) {
            int pos = bulbs[d];
            on[pos] = true;
            update(bit, pos, n);

            int left = pos - k - 1;
            if (left >= 1 && on[left] && query(bit, pos - 1) - query(bit, left) == 0) {
                return d + 1;
            }

            int right = pos + k + 1;
            if (right <= n && on[right] && query(bit, right - 1) - query(bit, pos) == 0) {
                return d + 1;
            }
        }

        return -1;
    }

    private void update(int[] bit, int idx, int n) {
        while (idx <= n) {
            bit[idx]++;
            idx += idx & -idx;
        }
    }

    private int query(int[] bit, int idx) {
        int total = 0;
        while (idx > 0) {
            total += bit[idx];
            idx -= idx & -idx;
        }
        return total;
    }
}
```

```cpp
class Solution {
public:
    int kEmptySlots(vector<int>& bulbs, int k) {
        int n = bulbs.size();
        vector<int> bit(n + 1, 0);
        vector<bool> on(n + 1, false);

        auto update = [&](int idx) {
            while (idx <= n) {
                bit[idx]++;
                idx += idx & -idx;
            }
        };

        auto query = [&](int idx) {
            int total = 0;
            while (idx > 0) {
                total += bit[idx];
                idx -= idx & -idx;
            }
            return total;
        };

        for (int d = 0; d < n; d++) {
            int pos = bulbs[d];
            on[pos] = true;
            update(pos);

            int left = pos - k - 1;
            if (left >= 1 && on[left] && query(pos - 1) - query(left) == 0) {
                return d + 1;
            }

            int right = pos + k + 1;
            if (right <= n && on[right] && query(right - 1) - query(pos) == 0) {
                return d + 1;
            }
        }

        return -1;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} bulbs
     * @param {number} k
     * @return {number}
     */
    kEmptySlots(bulbs, k) {
        const n = bulbs.length;
        const bit = new Array(n + 1).fill(0);
        const on = new Array(n + 1).fill(false);

        const update = idx => {
            while (idx <= n) {
                bit[idx]++;
                idx += idx & -idx;
            }
        };

        const query = idx => {
            let total = 0;
            while (idx > 0) {
                total += bit[idx];
                idx -= idx & -idx;
            }
            return total;
        };

        for (let d = 0; d < n; d++) {
            const pos = bulbs[d];
            on[pos] = true;
            update(pos);

            const left = pos - k - 1;
            if (left >= 1 && on[left] && query(pos - 1) - query(left) === 0) {
                return d + 1;
            }

            const right = pos + k + 1;
            if (right <= n && on[right] && query(right - 1) - query(pos) === 0) {
                return d + 1;
            }
        }

        return -1;
    }
}
```

```csharp
public class Solution {
    public int KEmptySlots(int[] bulbs, int k) {
        int n = bulbs.Length;
        int[] bit = new int[n + 1];
        bool[] on = new bool[n + 1];

        for (int d = 0; d < n; d++) {
            int pos = bulbs[d];
            on[pos] = true;
            Update(bit, pos, n);

            int left = pos - k - 1;
            if (left >= 1 && on[left] && Query(bit, pos - 1) - Query(bit, left) == 0) {
                return d + 1;
            }

            int right = pos + k + 1;
            if (right <= n && on[right] && Query(bit, right - 1) - Query(bit, pos) == 0) {
                return d + 1;
            }
        }

        return -1;
    }

    private void Update(int[] bit, int idx, int n) {
        while (idx <= n) {
            bit[idx]++;
            idx += idx & -idx;
        }
    }

    private int Query(int[] bit, int idx) {
        int total = 0;
        while (idx > 0) {
            total += bit[idx];
            idx -= idx & -idx;
        }
        return total;
    }
}
```

```go
func kEmptySlots(bulbs []int, k int) int {
    n := len(bulbs)
    bit := make([]int, n+1)
    on := make([]bool, n+1)

    update := func(idx int) {
        for idx <= n {
            bit[idx]++
            idx += idx & -idx
        }
    }

    query := func(idx int) int {
        total := 0
        for idx > 0 {
            total += bit[idx]
            idx -= idx & -idx
        }
        return total
    }

    for d, pos := range bulbs {
        on[pos] = true
        update(pos)

        left := pos - k - 1
        if left >= 1 && on[left] && query(pos-1)-query(left) == 0 {
            return d + 1
        }

        right := pos + k + 1
        if right <= n && on[right] && query(right-1)-query(pos) == 0 {
            return d + 1
        }
    }

    return -1
}
```

```kotlin
class Solution {
    fun kEmptySlots(bulbs: IntArray, k: Int): Int {
        val n = bulbs.size
        val bit = IntArray(n + 1)
        val on = BooleanArray(n + 1)

        fun update(startIdx: Int) {
            var idx = startIdx
            while (idx <= n) {
                bit[idx]++
                idx += idx and -idx
            }
        }

        fun query(startIdx: Int): Int {
            var idx = startIdx
            var total = 0
            while (idx > 0) {
                total += bit[idx]
                idx -= idx and -idx
            }
            return total
        }

        for (d in bulbs.indices) {
            val pos = bulbs[d]
            on[pos] = true
            update(pos)

            val left = pos - k - 1
            if (left >= 1 && on[left] && query(pos - 1) - query(left) == 0) {
                return d + 1
            }

            val right = pos + k + 1
            if (right <= n && on[right] && query(right - 1) - query(pos) == 0) {
                return d + 1
            }
        }

        return -1
    }
}
```

```swift
class Solution {
    func kEmptySlots(_ bulbs: [Int], _ k: Int) -> Int {
        let n = bulbs.count
        var bit = Array(repeating: 0, count: n + 1)
        var on = Array(repeating: false, count: n + 1)

        func update(_ startIdx: Int) {
            var idx = startIdx
            while idx <= n {
                bit[idx] += 1
                idx += idx & -idx
            }
        }

        func query(_ startIdx: Int) -> Int {
            var idx = startIdx
            var total = 0
            while idx > 0 {
                total += bit[idx]
                idx -= idx & -idx
            }
            return total
        }

        for (d, pos) in bulbs.enumerated() {
            on[pos] = true
            update(pos)

            let left = pos - k - 1
            if left >= 1 && on[left] && query(pos - 1) - query(left) == 0 {
                return d + 1
            }

            let right = pos + k + 1
            if right <= n && on[right] && query(right - 1) - query(pos) == 0 {
                return d + 1
            }
        }

        return -1
    }
}
```

```rust
impl Solution {
    pub fn k_empty_slots(bulbs: Vec<i32>, k: i32) -> i32 {
        let n = bulbs.len();
        let k = k as usize;
        let mut bit = vec![0i32; n + 1];
        let mut on = vec![false; n + 1];

        let query = |bit: &[i32], mut idx: usize| -> i32 {
            let mut total = 0;
            while idx > 0 {
                total += bit[idx];
                idx -= idx & idx.wrapping_neg();
            }
            total
        };

        for (d, &p) in bulbs.iter().enumerate() {
            let pos = p as usize;
            on[pos] = true;
            let mut idx = pos;
            while idx <= n {
                bit[idx] += 1;
                idx += idx & idx.wrapping_neg();
            }

            if pos > k + 1 {
                let left = pos - k - 1;
                if on[left] && query(&bit, pos - 1) - query(&bit, left) == 0 {
                    return (d + 1) as i32;
                }
            }

            let right = pos + k + 1;
            if right <= n && on[right] && query(&bit, right - 1) - query(&bit, pos) == 0 {
                return (d + 1) as i32;
            }
        }

        -1
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} bulbs
     * @param {number} k
     * @return {number}
     */
    kEmptySlots(bulbs: number[], k: number): number {
        const n = bulbs.length;
        const bit = new Array<number>(n + 1).fill(0);
        const on = new Array<boolean>(n + 1).fill(false);

        const update = (idx: number): void => {
            while (idx <= n) {
                bit[idx]++;
                idx += idx & -idx;
            }
        };

        const query = (idx: number): number => {
            let total = 0;
            while (idx > 0) {
                total += bit[idx];
                idx -= idx & -idx;
            }
            return total;
        };

        for (let d = 0; d < n; d++) {
            const pos = bulbs[d];
            on[pos] = true;
            update(pos);

            const left = pos - k - 1;
            if (left >= 1 && on[left] && query(pos - 1) - query(left) === 0) {
                return d + 1;
            }

            const right = pos + k + 1;
            if (right <= n && on[right] && query(right - 1) - query(pos) === 0) {
                return d + 1;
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

> Where $n$ is the number of bulbs.

---

## 2. Monotonic Queue (Sliding Window Minimum)

### Intuition

We can invert the input into an array `days` where `days[i]` is the day bulb `i + 1` turns on. Two positions `left` and `right = left + k + 1` have all `k` intervening bulbs still off on the day both endpoints are lit if and only if every interior bulb turns on strictly later than both endpoints:

`min(days[left + 1 ... right - 1]) > max(days[left], days[right])`

When that condition holds, the pair becomes valid on day `max(days[left], days[right])`. Using a monotonic increasing deque of indices, we can maintain the sliding window minimum across every length-$k$ interior slice in $O(1)$ amortized time per position.

### Algorithm

1. If `k + 1 >= n`, return `-1` because no two bulbs can have `k` slots between them.
2. Build `days` of length `n` with `days[bulbs[d] - 1] = d + 1`. Initialize `ans = n + 1`.
3. If `k == 0`, check every adjacent pair `(i, i + 1)` and return the minimum of `max(days[i], days[i + 1])`.
4. Otherwise, maintain a monotonic increasing deque `dq` of indices into `days`. For `i` from `1` to `n - 2`:
    - Pop indices from the back of `dq` while `days[dq.back()] >= days[i]`.
    - Push `i` onto the back of `dq`.
    - If the front index falls outside the `k`-element interior (`dq.front() <= i - k`), pop from the front.
    - Once `i >= k`, let `left = i - k`, `right = i + 1`, and `cand = max(days[left], days[right])`. If `days[dq.front()] > cand`, update `ans = min(ans, cand)`.
5. Return `-1` if `ans == n + 1`, otherwise return `ans`.

::tabs-start

```python
class Solution:
    def kEmptySlots(self, bulbs: List[int], k: int) -> int:
        n = len(bulbs)
        if k + 1 >= n:
            return -1

        days = [0] * n
        for d, pos in enumerate(bulbs, 1):
            days[pos - 1] = d

        ans = n + 1
        if k == 0:
            for i in range(n - 1):
                ans = min(ans, max(days[i], days[i + 1]))
            return ans

        dq = deque()
        for i in range(1, n - 1):
            while dq and days[dq[-1]] >= days[i]:
                dq.pop()
            dq.append(i)
            if dq[0] <= i - k:
                dq.popleft()
            if i >= k:
                cand = max(days[i - k], days[i + 1])
                if days[dq[0]] > cand:
                    ans = min(ans, cand)

        return -1 if ans == n + 1 else ans
```

```java
class Solution {
    public int kEmptySlots(int[] bulbs, int k) {
        int n = bulbs.length;
        if (k + 1 >= n) {
            return -1;
        }

        int[] days = new int[n];
        for (int d = 0; d < n; d++) {
            days[bulbs[d] - 1] = d + 1;
        }

        int ans = n + 1;
        if (k == 0) {
            for (int i = 0; i < n - 1; i++) {
                ans = Math.min(ans, Math.max(days[i], days[i + 1]));
            }
            return ans;
        }

        int[] dq = new int[n];
        int head = 0, tail = 0;
        for (int i = 1; i < n - 1; i++) {
            while (head < tail && days[dq[tail - 1]] >= days[i]) {
                tail--;
            }
            dq[tail++] = i;
            if (dq[head] <= i - k) {
                head++;
            }
            if (i >= k) {
                int cand = Math.max(days[i - k], days[i + 1]);
                if (days[dq[head]] > cand) {
                    ans = Math.min(ans, cand);
                }
            }
        }

        return ans == n + 1 ? -1 : ans;
    }
}
```

```cpp
class Solution {
public:
    int kEmptySlots(vector<int>& bulbs, int k) {
        int n = bulbs.size();
        if (k + 1 >= n) {
            return -1;
        }

        vector<int> days(n);
        for (int d = 0; d < n; d++) {
            days[bulbs[d] - 1] = d + 1;
        }

        int ans = n + 1;
        if (k == 0) {
            for (int i = 0; i < n - 1; i++) {
                ans = min(ans, max(days[i], days[i + 1]));
            }
            return ans;
        }

        deque<int> dq;
        for (int i = 1; i < n - 1; i++) {
            while (!dq.empty() && days[dq.back()] >= days[i]) {
                dq.pop_back();
            }
            dq.push_back(i);
            if (dq.front() <= i - k) {
                dq.pop_front();
            }
            if (i >= k) {
                int cand = max(days[i - k], days[i + 1]);
                if (days[dq.front()] > cand) {
                    ans = min(ans, cand);
                }
            }
        }

        return ans == n + 1 ? -1 : ans;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} bulbs
     * @param {number} k
     * @return {number}
     */
    kEmptySlots(bulbs, k) {
        const n = bulbs.length;
        if (k + 1 >= n) {
            return -1;
        }

        const days = new Array(n);
        for (let d = 0; d < n; d++) {
            days[bulbs[d] - 1] = d + 1;
        }

        let ans = n + 1;
        if (k === 0) {
            for (let i = 0; i < n - 1; i++) {
                ans = Math.min(ans, Math.max(days[i], days[i + 1]));
            }
            return ans;
        }

        const dq = new Int32Array(n);
        let head = 0;
        let tail = 0;
        for (let i = 1; i < n - 1; i++) {
            while (head < tail && days[dq[tail - 1]] >= days[i]) {
                tail--;
            }
            dq[tail++] = i;
            if (dq[head] <= i - k) {
                head++;
            }
            if (i >= k) {
                const cand = Math.max(days[i - k], days[i + 1]);
                if (days[dq[head]] > cand) {
                    ans = Math.min(ans, cand);
                }
            }
        }

        return ans === n + 1 ? -1 : ans;
    }
}
```

```csharp
public class Solution {
    public int KEmptySlots(int[] bulbs, int k) {
        int n = bulbs.Length;
        if (k + 1 >= n) {
            return -1;
        }

        int[] days = new int[n];
        for (int d = 0; d < n; d++) {
            days[bulbs[d] - 1] = d + 1;
        }

        int ans = n + 1;
        if (k == 0) {
            for (int i = 0; i < n - 1; i++) {
                ans = Math.Min(ans, Math.Max(days[i], days[i + 1]));
            }
            return ans;
        }

        int[] dq = new int[n];
        int head = 0, tail = 0;
        for (int i = 1; i < n - 1; i++) {
            while (head < tail && days[dq[tail - 1]] >= days[i]) {
                tail--;
            }
            dq[tail++] = i;
            if (dq[head] <= i - k) {
                head++;
            }
            if (i >= k) {
                int cand = Math.Max(days[i - k], days[i + 1]);
                if (days[dq[head]] > cand) {
                    ans = Math.Min(ans, cand);
                }
            }
        }

        return ans == n + 1 ? -1 : ans;
    }
}
```

```go
func kEmptySlots(bulbs []int, k int) int {
    n := len(bulbs)
    if k+1 >= n {
        return -1
    }

    days := make([]int, n)
    for d, pos := range bulbs {
        days[pos-1] = d + 1
    }

    ans := n + 1
    if k == 0 {
        for i := 0; i < n-1; i++ {
            cand := days[i]
            if days[i+1] > cand {
                cand = days[i+1]
            }
            if cand < ans {
                ans = cand
            }
        }
        return ans
    }

    dq := make([]int, n)
    head, tail := 0, 0
    for i := 1; i < n-1; i++ {
        for head < tail && days[dq[tail-1]] >= days[i] {
            tail--
        }
        dq[tail] = i
        tail++
        if dq[head] <= i-k {
            head++
        }
        if i >= k {
            cand := days[i-k]
            if days[i+1] > cand {
                cand = days[i+1]
            }
            if days[dq[head]] > cand && cand < ans {
                ans = cand
            }
        }
    }

    if ans == n+1 {
        return -1
    }
    return ans
}
```

```kotlin
class Solution {
    fun kEmptySlots(bulbs: IntArray, k: Int): Int {
        val n = bulbs.size
        if (k + 1 >= n) {
            return -1
        }

        val days = IntArray(n)
        for (d in bulbs.indices) {
            days[bulbs[d] - 1] = d + 1
        }

        var ans = n + 1
        if (k == 0) {
            for (i in 0 until n - 1) {
                ans = minOf(ans, maxOf(days[i], days[i + 1]))
            }
            return ans
        }

        val dq = IntArray(n)
        var head = 0
        var tail = 0
        for (i in 1 until n - 1) {
            while (head < tail && days[dq[tail - 1]] >= days[i]) {
                tail--
            }
            dq[tail++] = i
            if (dq[head] <= i - k) {
                head++
            }
            if (i >= k) {
                val cand = maxOf(days[i - k], days[i + 1])
                if (days[dq[head]] > cand) {
                    ans = minOf(ans, cand)
                }
            }
        }

        return if (ans == n + 1) -1 else ans
    }
}
```

```swift
class Solution {
    func kEmptySlots(_ bulbs: [Int], _ k: Int) -> Int {
        let n = bulbs.count
        if k + 1 >= n {
            return -1
        }

        var days = Array(repeating: 0, count: n)
        for (d, pos) in bulbs.enumerated() {
            days[pos - 1] = d + 1
        }

        var ans = n + 1
        if k == 0 {
            for i in 0..<(n - 1) {
                ans = min(ans, max(days[i], days[i + 1]))
            }
            return ans
        }

        var dq = Array(repeating: 0, count: n)
        var head = 0
        var tail = 0
        for i in 1..<(n - 1) {
            while head < tail && days[dq[tail - 1]] >= days[i] {
                tail -= 1
            }
            dq[tail] = i
            tail += 1
            if dq[head] <= i - k {
                head += 1
            }
            if i >= k {
                let cand = max(days[i - k], days[i + 1])
                if days[dq[head]] > cand {
                    ans = min(ans, cand)
                }
            }
        }

        return ans == n + 1 ? -1 : ans
    }
}
```

```rust
impl Solution {
    pub fn k_empty_slots(bulbs: Vec<i32>, k: i32) -> i32 {
        let n = bulbs.len();
        let k = k as usize;
        if k + 1 >= n {
            return -1;
        }

        let mut days = vec![0; n];
        for (d, &pos) in bulbs.iter().enumerate() {
            days[pos as usize - 1] = d + 1;
        }

        let mut ans = n + 1;
        if k == 0 {
            for i in 0..(n - 1) {
                ans = ans.min(days[i].max(days[i + 1]));
            }
            return ans as i32;
        }

        let mut dq = VecDeque::new();
        for i in 1..(n - 1) {
            while let Some(&back) = dq.back() {
                if days[back] >= days[i] {
                    dq.pop_back();
                } else {
                    break;
                }
            }
            dq.push_back(i);
            if let Some(&front) = dq.front() {
                if front + k <= i {
                    dq.pop_front();
                }
            }
            if i >= k {
                let cand = days[i - k].max(days[i + 1]);
                if days[*dq.front().unwrap()] > cand {
                    ans = ans.min(cand);
                }
            }
        }

        if ans == n + 1 {
            -1
        } else {
            ans as i32
        }
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} bulbs
     * @param {number} k
     * @return {number}
     */
    kEmptySlots(bulbs: number[], k: number): number {
        const n = bulbs.length;
        if (k + 1 >= n) {
            return -1;
        }

        const days = new Array<number>(n);
        for (let d = 0; d < n; d++) {
            days[bulbs[d] - 1] = d + 1;
        }

        let ans = n + 1;
        if (k === 0) {
            for (let i = 0; i < n - 1; i++) {
                ans = Math.min(ans, Math.max(days[i], days[i + 1]));
            }
            return ans;
        }

        const dq = new Int32Array(n);
        let head = 0;
        let tail = 0;
        for (let i = 1; i < n - 1; i++) {
            while (head < tail && days[dq[tail - 1]] >= days[i]) {
                tail--;
            }
            dq[tail++] = i;
            if (dq[head] <= i - k) {
                head++;
            }
            if (i >= k) {
                const cand = Math.max(days[i - k], days[i + 1]);
                if (days[dq[head]] > cand) {
                    ans = Math.min(ans, cand);
                }
            }
        }

        return ans === n + 1 ? -1 : ans;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the number of bulbs.

---

## 3. Sliding Window (Two Pointers)

### Intuition

Using the same `days` array (`days[pos - 1] = day`), we can eliminate the deque entirely by noticing what happens when a candidate window `[left, right]` (where `right = left + k + 1`) fails at some interior index `i`.

Suppose every index `j` strictly between `left` and `i` satisfied `days[j] > max(days[left], days[right])`, while `days[i]` is smaller than either `days[left]` or `days[right]`. Then for any `j` in `(left, i)`, we have `days[i] < days[j]`, and `i` still lies strictly inside the window `[j, j + k + 1]`. Thus no window starting at any `j` between `left + 1` and `i - 1` can ever be valid either! The same argument holds when `i` reaches `right`: every `j` in `(left, right)` has `days[j] > days[right]`, so we can jump `left` directly to `i` in both cases. Each index is examined at most once, giving a clean single-pass $O(n)$ scan.

### Algorithm

1. Build `days` of length `n` with `days[bulbs[d] - 1] = d + 1`.
2. Initialize `ans = n + 1`, `left = 0`, and `right = k + 1`.
3. While `right < n`:
    - Set `i = left + 1`.
    - Advance `i` while `i < right` and `days[i] > days[left]` and `days[i] > days[right]`.
    - If `i == right`, every interior bulb turned on after both endpoints, so update `ans = min(ans, max(days[left], days[right]))`.
    - Jump the window forward: set `left = i` and `right = left + k + 1`.
4. Return `-1` if `ans == n + 1`, otherwise return `ans`.

::tabs-start

```python
class Solution:
    def kEmptySlots(self, bulbs: List[int], k: int) -> int:
        n = len(bulbs)
        days = [0] * n
        for d, pos in enumerate(bulbs, 1):
            days[pos - 1] = d

        ans = n + 1
        left = 0
        right = k + 1

        while right < n:
            i = left + 1
            while i < right and days[i] > days[left] and days[i] > days[right]:
                i += 1
            if i == right:
                ans = min(ans, max(days[left], days[right]))
            left = i
            right = left + k + 1

        return -1 if ans == n + 1 else ans
```

```java
class Solution {
    public int kEmptySlots(int[] bulbs, int k) {
        int n = bulbs.length;
        int[] days = new int[n];
        for (int d = 0; d < n; d++) {
            days[bulbs[d] - 1] = d + 1;
        }

        int ans = n + 1;
        int left = 0, right = k + 1;

        while (right < n) {
            int i = left + 1;
            while (i < right && days[i] > days[left] && days[i] > days[right]) {
                i++;
            }
            if (i == right) {
                ans = Math.min(ans, Math.max(days[left], days[right]));
            }
            left = i;
            right = left + k + 1;
        }

        return ans == n + 1 ? -1 : ans;
    }
}
```

```cpp
class Solution {
public:
    int kEmptySlots(vector<int>& bulbs, int k) {
        int n = bulbs.size();
        vector<int> days(n);
        for (int d = 0; d < n; d++) {
            days[bulbs[d] - 1] = d + 1;
        }

        int ans = n + 1;
        int left = 0, right = k + 1;

        while (right < n) {
            int i = left + 1;
            while (i < right && days[i] > days[left] && days[i] > days[right]) {
                i++;
            }
            if (i == right) {
                ans = min(ans, max(days[left], days[right]));
            }
            left = i;
            right = left + k + 1;
        }

        return ans == n + 1 ? -1 : ans;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} bulbs
     * @param {number} k
     * @return {number}
     */
    kEmptySlots(bulbs, k) {
        const n = bulbs.length;
        const days = new Array(n);
        for (let d = 0; d < n; d++) {
            days[bulbs[d] - 1] = d + 1;
        }

        let ans = n + 1;
        let left = 0;
        let right = k + 1;

        while (right < n) {
            let i = left + 1;
            while (i < right && days[i] > days[left] && days[i] > days[right]) {
                i++;
            }
            if (i === right) {
                ans = Math.min(ans, Math.max(days[left], days[right]));
            }
            left = i;
            right = left + k + 1;
        }

        return ans === n + 1 ? -1 : ans;
    }
}
```

```csharp
public class Solution {
    public int KEmptySlots(int[] bulbs, int k) {
        int n = bulbs.Length;
        int[] days = new int[n];
        for (int d = 0; d < n; d++) {
            days[bulbs[d] - 1] = d + 1;
        }

        int ans = n + 1;
        int left = 0, right = k + 1;

        while (right < n) {
            int i = left + 1;
            while (i < right && days[i] > days[left] && days[i] > days[right]) {
                i++;
            }
            if (i == right) {
                ans = Math.Min(ans, Math.Max(days[left], days[right]));
            }
            left = i;
            right = left + k + 1;
        }

        return ans == n + 1 ? -1 : ans;
    }
}
```

```go
func kEmptySlots(bulbs []int, k int) int {
    n := len(bulbs)
    days := make([]int, n)
    for d, pos := range bulbs {
        days[pos-1] = d + 1
    }

    ans, left, right := n+1, 0, k+1

    for right < n {
        i := left + 1
        for i < right && days[i] > days[left] && days[i] > days[right] {
            i++
        }
        if i == right {
            cand := days[left]
            if days[right] > cand {
                cand = days[right]
            }
            if cand < ans {
                ans = cand
            }
        }
        left = i
        right = left + k + 1
    }

    if ans == n+1 {
        return -1
    }
    return ans
}
```

```kotlin
class Solution {
    fun kEmptySlots(bulbs: IntArray, k: Int): Int {
        val n = bulbs.size
        val days = IntArray(n)
        for (d in bulbs.indices) {
            days[bulbs[d] - 1] = d + 1
        }

        var ans = n + 1
        var left = 0
        var right = k + 1

        while (right < n) {
            var i = left + 1
            while (i < right && days[i] > days[left] && days[i] > days[right]) {
                i++
            }
            if (i == right) {
                ans = minOf(ans, maxOf(days[left], days[right]))
            }
            left = i
            right = left + k + 1
        }

        return if (ans == n + 1) -1 else ans
    }
}
```

```swift
class Solution {
    func kEmptySlots(_ bulbs: [Int], _ k: Int) -> Int {
        let n = bulbs.count
        var days = Array(repeating: 0, count: n)
        for (d, pos) in bulbs.enumerated() {
            days[pos - 1] = d + 1
        }

        var ans = n + 1
        var left = 0
        var right = k + 1

        while right < n {
            var i = left + 1
            while i < right && days[i] > days[left] && days[i] > days[right] {
                i += 1
            }
            if i == right {
                ans = min(ans, max(days[left], days[right]))
            }
            left = i
            right = left + k + 1
        }

        return ans == n + 1 ? -1 : ans
    }
}
```

```rust
impl Solution {
    pub fn k_empty_slots(bulbs: Vec<i32>, k: i32) -> i32 {
        let n = bulbs.len();
        let k = k as usize;
        let mut days = vec![0; n];
        for (d, &pos) in bulbs.iter().enumerate() {
            days[pos as usize - 1] = d + 1;
        }

        let mut ans = n + 1;
        let mut left = 0;
        let mut right = k + 1;

        while right < n {
            let mut i = left + 1;
            while i < right && days[i] > days[left] && days[i] > days[right] {
                i += 1;
            }
            if i == right {
                ans = ans.min(days[left].max(days[right]));
            }
            left = i;
            right = left + k + 1;
        }

        if ans == n + 1 {
            -1
        } else {
            ans as i32
        }
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} bulbs
     * @param {number} k
     * @return {number}
     */
    kEmptySlots(bulbs: number[], k: number): number {
        const n = bulbs.length;
        const days = new Array<number>(n);
        for (let d = 0; d < n; d++) {
            days[bulbs[d] - 1] = d + 1;
        }

        let ans = n + 1;
        let left = 0;
        let right = k + 1;

        while (right < n) {
            let i = left + 1;
            while (i < right && days[i] > days[left] && days[i] > days[right]) {
                i++;
            }
            if (i === right) {
                ans = Math.min(ans, Math.max(days[left], days[right]));
            }
            left = i;
            right = left + k + 1;
        }

        return ans === n + 1 ? -1 : ans;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the number of bulbs.

---

## Common Pitfalls

### Returning the First Valid Window Found in the `days` Array

In the `days`-array approaches (Monotonic Queue and Two Pointers), windows are scanned from left to right by position, not in chronological order by day. Returning immediately upon finding the first valid window can return a later day than a valid window further to the right; you must scan all candidate windows and take the minimum of `max(days[left], days[right])`.

### Off-by-One Errors Between `k` Slots and Distance `k + 1`

Having exactly `k` bulbs between two lit bulbs means their positions differ by `k + 1`, not `k`. Similarly, `bulbs[i]` is 1-indexed (values in `1..n`) and the returned day is 1-indexed (`i + 1`), so converting between 0-indexed array positions and 1-indexed positions/days must be consistent everywhere.

### Mishandling `k = 0` or `k >= n - 1`

When `k = 0`, any two adjacent bulbs form a valid pair with zero bulbs between them, so a fixed-size deque over an interior of length `0` needs a dedicated fast path (or the two-pointer approach handles it naturally when `i == right` immediately). When `k >= n - 1`, no two indices differ by `k + 1`, so the function must return `-1` without out-of-bounds access.
