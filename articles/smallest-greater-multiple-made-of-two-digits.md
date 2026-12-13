## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Depth-First Search & Backtracking** - Recursively generating candidate numbers digit by digit with pruning
- **Breadth-First Search** - Generating numbers in strictly ascending numerical order level by level
- **Modular Arithmetic & 64-Bit Overflow Prevention** - Detecting divisibility by `k` while avoiding 32-bit signed integer overflow

---

## 1. Depth-First Search (Backtracking)

### Intuition

A signed 32-bit integer has at most $D = 10$ decimal digits (`2147483647`). Using at most two distinct digits, there are at most $2^1 + 2^2 + \dots + 2^{10} = 2046$ positive numbers within the 32-bit limit.

Because the entire search space is tiny, we can recursively explore every valid positive integer formed by appending our sorted unique digits. Whenever we reach a value `val` that is strictly greater than `k` and divisible by `k`, we update our best answer and stop extending that branch—since appending more digits only produces larger numbers. We also prune any branch whose current value is already at least `best`.

### Algorithm

1. Collect the distinct digits from `{digit1, digit2}` in ascending order.
2. Initialize `best = 2147483648` (one greater than the 32-bit signed maximum).
3. Define `dfs(val, best)`:
    - If `val >= best`, return `best` immediately (branch cannot improve the answer).
    - If `val > k` and `val % k == 0`, return `val`.
    - For each allowed digit `d`:
        - Compute `nxt = val * 10 + d` using 64-bit arithmetic.
        - If `nxt <= 2147483647`, update `best = dfs(nxt, best)`.
    - Return `best`.
4. Start `dfs` from every nonzero digit in `digits`.
5. If `best > 2147483647`, return `-1`; otherwise return `best`.

::tabs-start

```python
class Solution:
    def findInteger(self, k: int, digit1: int, digit2: int) -> int:
        LIMIT = (1 << 31) - 1
        digits = sorted({digit1, digit2})
        best = LIMIT + 1

        def dfs(val: int) -> None:
            nonlocal best
            if val >= best:
                return
            if val > k and val % k == 0:
                best = val
                return
            for d in digits:
                nxt = val * 10 + d
                if nxt <= LIMIT:
                    dfs(nxt)

        for d in digits:
            if d > 0:
                dfs(d)

        return -1 if best > LIMIT else best
```

```java
class Solution {
    public int findInteger(int k, int digit1, int digit2) {
        int[] digits = digit1 == digit2
            ? new int[]{digit1}
            : new int[]{Math.min(digit1, digit2), Math.max(digit1, digit2)};
        long best = (long) Integer.MAX_VALUE + 1;

        for (int d : digits) {
            if (d > 0) {
                best = dfs(d, k, digits, best);
            }
        }
        return best > Integer.MAX_VALUE ? -1 : (int) best;
    }

    private long dfs(long val, int k, int[] digits, long best) {
        if (val >= best) {
            return best;
        }
        if (val > k && val % k == 0) {
            return val;
        }
        for (int d : digits) {
            long nxt = val * 10 + d;
            if (nxt <= Integer.MAX_VALUE) {
                best = dfs(nxt, k, digits, best);
            }
        }
        return best;
    }
}
```

```cpp
class Solution {
public:
    int findInteger(int k, int digit1, int digit2) {
        vector<int> digits;
        if (digit1 == digit2) {
            digits = {digit1};
        } else {
            digits = {min(digit1, digit2), max(digit1, digit2)};
        }

        long long best = (long long)INT_MAX + 1;
        for (int d : digits) {
            if (d > 0) {
                best = dfs(d, k, digits, best);
            }
        }
        return best > INT_MAX ? -1 : (int)best;
    }

private:
    long long dfs(long long val, int k, const vector<int>& digits, long long best) {
        if (val >= best) {
            return best;
        }
        if (val > k && val % k == 0) {
            return val;
        }
        for (int d : digits) {
            long long nxt = val * 10 + d;
            if (nxt <= INT_MAX) {
                best = dfs(nxt, k, digits, best);
            }
        }
        return best;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} k
     * @param {number} digit1
     * @param {number} digit2
     * @return {number}
     */
    findInteger(k, digit1, digit2) {
        const LIMIT = 2147483647;
        const digits =
            digit1 === digit2
                ? [digit1]
                : [Math.min(digit1, digit2), Math.max(digit1, digit2)];
        let best = LIMIT + 1;

        const dfs = (val) => {
            if (val >= best) {
                return;
            }
            if (val > k && val % k === 0) {
                best = val;
                return;
            }
            for (const d of digits) {
                const nxt = val * 10 + d;
                if (nxt <= LIMIT) {
                    dfs(nxt);
                }
            }
        };

        for (const d of digits) {
            if (d > 0) {
                dfs(d);
            }
        }
        return best > LIMIT ? -1 : best;
    }
}
```

```csharp
public class Solution {
    public int FindInteger(int k, int digit1, int digit2) {
        int[] digits = digit1 == digit2
            ? new int[] { digit1 }
            : new int[] { Math.Min(digit1, digit2), Math.Max(digit1, digit2) };
        long best = (long)int.MaxValue + 1;

        foreach (int d in digits) {
            if (d > 0) {
                best = Dfs(d, k, digits, best);
            }
        }
        return best > int.MaxValue ? -1 : (int)best;
    }

    private long Dfs(long val, int k, int[] digits, long best) {
        if (val >= best) {
            return best;
        }
        if (val > k && val % k == 0) {
            return val;
        }
        foreach (int d in digits) {
            long nxt = val * 10 + d;
            if (nxt <= int.MaxValue) {
                best = Dfs(nxt, k, digits, best);
            }
        }
        return best;
    }
}
```

```go
func findInteger(k int, digit1 int, digit2 int) int {
    const limit int64 = 2147483647
    var digits []int
    if digit1 == digit2 {
        digits = []int{digit1}
    } else if digit1 < digit2 {
        digits = []int{digit1, digit2}
    } else {
        digits = []int{digit2, digit1}
    }

    best := limit + 1
    var dfs func(val int64)
    dfs = func(val int64) {
        if val >= best {
            return
        }
        if val > int64(k) && val%int64(k) == 0 {
            best = val
            return
        }
        for _, d := range digits {
            nxt := val*10 + int64(d)
            if nxt <= limit {
                dfs(nxt)
            }
        }
    }

    for _, d := range digits {
        if d > 0 {
            dfs(int64(d))
        }
    }
    if best > limit {
        return -1
    }
    return int(best)
}
```

```kotlin
class Solution {
    fun findInteger(k: Int, digit1: Int, digit2: Int): Int {
        val digits = if (digit1 == digit2) {
            intArrayOf(digit1)
        } else {
            intArrayOf(minOf(digit1, digit2), maxOf(digit1, digit2))
        }
        val limit = Int.MAX_VALUE.toLong()
        var best = limit + 1

        fun dfs(value: Long) {
            if (value >= best) return
            if (value > k && value % k == 0L) {
                best = value
                return
            }
            for (d in digits) {
                val nxt = value * 10 + d
                if (nxt <= limit) {
                    dfs(nxt)
                }
            }
        }

        for (d in digits) {
            if (d > 0) {
                dfs(d.toLong())
            }
        }
        return if (best > limit) -1 else best.toInt()
    }
}
```

```swift
class Solution {
    func findInteger(_ k: Int, _ digit1: Int, _ digit2: Int) -> Int {
        let limit = 2_147_483_647
        let digits = digit1 == digit2 ? [digit1] : [min(digit1, digit2), max(digit1, digit2)]
        var best = limit + 1

        func dfs(_ val: Int) {
            if val >= best { return }
            if val > k && val % k == 0 {
                best = val
                return
            }
            for d in digits {
                let nxt = val * 10 + d
                if nxt <= limit {
                    dfs(nxt)
                }
            }
        }

        for d in digits where d > 0 {
            dfs(d)
        }
        return best > limit ? -1 : best
    }
}
```

```rust
impl Solution {
    pub fn find_integer(k: i32, digit1: i32, digit2: i32) -> i32 {
        let digits = if digit1 == digit2 {
            vec![digit1 as i64]
        } else {
            vec![digit1.min(digit2) as i64, digit1.max(digit2) as i64]
        };

        fn dfs(val: i64, k: i64, digits: &[i64], mut best: i64) -> i64 {
            if val >= best {
                return best;
            }
            if val > k && val % k == 0 {
                return val;
            }
            for &d in digits {
                let nxt = val * 10 + d;
                if nxt <= i32::MAX as i64 {
                    best = dfs(nxt, k, digits, best);
                }
            }
            best
        }

        let mut best = i32::MAX as i64 + 1;
        for &d in &digits {
            if d > 0 {
                best = dfs(d, k as i64, &digits, best);
            }
        }
        if best > i32::MAX as i64 {
            -1
        } else {
            best as i32
        }
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} k
     * @param {number} digit1
     * @param {number} digit2
     * @return {number}
     */
    findInteger(k: number, digit1: number, digit2: number): number {
        const LIMIT = 2147483647;
        const digits: number[] =
            digit1 === digit2
                ? [digit1]
                : [Math.min(digit1, digit2), Math.max(digit1, digit2)];
        let best = LIMIT + 1;

        const dfs = (val: number): void => {
            if (val >= best) {
                return;
            }
            if (val > k && val % k === 0) {
                best = val;
                return;
            }
            for (const d of digits) {
                const nxt = val * 10 + d;
                if (nxt <= LIMIT) {
                    dfs(nxt);
                }
            }
        };

        for (const d of digits) {
            if (d > 0) {
                dfs(d);
            }
        }
        return best > LIMIT ? -1 : best;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(2^D)$
- Space complexity: $O(D)$

> Where $D = 10$ is the maximum number of decimal digits in a 32-bit signed integer. At most $2^{D+1} - 2 = 2046$ numbers are visited, and the recursion stack depth is at most $D$.

---

## 2. Breadth-First Search

### Intuition

Instead of searching the full tree to find the minimum valid multiple, we can generate candidate numbers in **strictly ascending order** using Breadth-First Search (BFS).

By sorting the unique digits in ascending order and seeding a FIFO queue with the nonzero digits, every level of the BFS corresponds to numbers of a fixed digit length, and within each level values appear from smallest to largest. Consequently, the very first dequeued value that satisfies `val > k` and `val % k == 0` is guaranteed to be the smallest possible answer, so we can return immediately.

### Algorithm

1. Collect the distinct digits from `{digit1, digit2}` in ascending order.
2. Initialize a FIFO queue with all nonzero digits from `digits`.
3. While the queue is not empty:
    - Pop the front value `val`.
    - If `val > k` and `val % k == 0`, return `val`.
    - For each `d` in `digits`:
        - Compute `nxt = val * 10 + d` using 64-bit arithmetic.
        - If `nxt <= 2147483647`, enqueue `nxt`.
4. If the queue empties without finding a valid multiple, return `-1`.

::tabs-start

```python
class Solution:
    def findInteger(self, k: int, digit1: int, digit2: int) -> int:
        LIMIT = (1 << 31) - 1
        digits = sorted({digit1, digit2})
        q = deque(d for d in digits if d > 0)

        while q:
            val = q.popleft()
            if val > k and val % k == 0:
                return val
            for d in digits:
                nxt = val * 10 + d
                if nxt <= LIMIT:
                    q.append(nxt)

        return -1
```

```java
class Solution {
    public int findInteger(int k, int digit1, int digit2) {
        int[] digits = digit1 == digit2
            ? new int[]{digit1}
            : new int[]{Math.min(digit1, digit2), Math.max(digit1, digit2)};
        Queue<Long> q = new ArrayDeque<>();
        for (int d : digits) {
            if (d > 0) {
                q.offer((long) d);
            }
        }

        while (!q.isEmpty()) {
            long val = q.poll();
            if (val > k && val % k == 0) {
                return (int) val;
            }
            for (int d : digits) {
                long nxt = val * 10 + d;
                if (nxt <= Integer.MAX_VALUE) {
                    q.offer(nxt);
                }
            }
        }
        return -1;
    }
}
```

```cpp
class Solution {
public:
    int findInteger(int k, int digit1, int digit2) {
        vector<int> digits;
        if (digit1 == digit2) {
            digits = {digit1};
        } else {
            digits = {min(digit1, digit2), max(digit1, digit2)};
        }

        queue<long long> q;
        for (int d : digits) {
            if (d > 0) {
                q.push(d);
            }
        }

        while (!q.empty()) {
            long long val = q.front();
            q.pop();
            if (val > k && val % k == 0) {
                return (int)val;
            }
            for (int d : digits) {
                long long nxt = val * 10 + d;
                if (nxt <= INT_MAX) {
                    q.push(nxt);
                }
            }
        }
        return -1;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} k
     * @param {number} digit1
     * @param {number} digit2
     * @return {number}
     */
    findInteger(k, digit1, digit2) {
        const LIMIT = 2147483647;
        const digits =
            digit1 === digit2
                ? [digit1]
                : [Math.min(digit1, digit2), Math.max(digit1, digit2)];
        const q = digits.filter((d) => d > 0);

        for (let i = 0; i < q.length; i++) {
            const val = q[i];
            if (val > k && val % k === 0) {
                return val;
            }
            for (const d of digits) {
                const nxt = val * 10 + d;
                if (nxt <= LIMIT) {
                    q.push(nxt);
                }
            }
        }
        return -1;
    }
}
```

```csharp
public class Solution {
    public int FindInteger(int k, int digit1, int digit2) {
        int[] digits = digit1 == digit2
            ? new int[] { digit1 }
            : new int[] { Math.Min(digit1, digit2), Math.Max(digit1, digit2) };
        var q = new Queue<long>();
        foreach (int d in digits) {
            if (d > 0) {
                q.Enqueue(d);
            }
        }

        while (q.Count > 0) {
            long val = q.Dequeue();
            if (val > k && val % k == 0) {
                return (int)val;
            }
            foreach (int d in digits) {
                long nxt = val * 10 + d;
                if (nxt <= int.MaxValue) {
                    q.Enqueue(nxt);
                }
            }
        }
        return -1;
    }
}
```

```go
func findInteger(k int, digit1 int, digit2 int) int {
    const limit int64 = 2147483647
    var digits []int
    if digit1 == digit2 {
        digits = []int{digit1}
    } else if digit1 < digit2 {
        digits = []int{digit1, digit2}
    } else {
        digits = []int{digit2, digit1}
    }

    var q []int64
    for _, d := range digits {
        if d > 0 {
            q = append(q, int64(d))
        }
    }

    for i := 0; i < len(q); i++ {
        val := q[i]
        if val > int64(k) && val%int64(k) == 0 {
            return int(val)
        }
        for _, d := range digits {
            nxt := val*10 + int64(d)
            if nxt <= limit {
                q = append(q, nxt)
            }
        }
    }
    return -1
}
```

```kotlin
class Solution {
    fun findInteger(k: Int, digit1: Int, digit2: Int): Int {
        val digits = if (digit1 == digit2) {
            intArrayOf(digit1)
        } else {
            intArrayOf(minOf(digit1, digit2), maxOf(digit1, digit2))
        }
        val q = kotlin.collections.ArrayDeque<Long>()
        for (d in digits) {
            if (d > 0) {
                q.addLast(d.toLong())
            }
        }

        while (q.isNotEmpty()) {
            val value = q.removeFirst()
            if (value > k && value % k == 0L) {
                return value.toInt()
            }
            for (d in digits) {
                val nxt = value * 10 + d
                if (nxt <= Int.MAX_VALUE) {
                    q.addLast(nxt)
                }
            }
        }
        return -1
    }
}
```

```swift
class Solution {
    func findInteger(_ k: Int, _ digit1: Int, _ digit2: Int) -> Int {
        let limit = 2_147_483_647
        let digits = digit1 == digit2 ? [digit1] : [min(digit1, digit2), max(digit1, digit2)]
        var q = digits.filter { $0 > 0 }
        var head = 0

        while head < q.count {
            let val = q[head]
            head += 1
            if val > k && val % k == 0 {
                return val
            }
            for d in digits {
                let nxt = val * 10 + d
                if nxt <= limit {
                    q.append(nxt)
                }
            }
        }
        return -1
    }
}
```

```rust
use std::collections::VecDeque;

impl Solution {
    pub fn find_integer(k: i32, digit1: i32, digit2: i32) -> i32 {
        let digits = if digit1 == digit2 {
            vec![digit1 as i64]
        } else {
            vec![digit1.min(digit2) as i64, digit1.max(digit2) as i64]
        };

        let mut q = VecDeque::new();
        for &d in &digits {
            if d > 0 {
                q.push_back(d);
            }
        }

        while let Some(val) = q.pop_front() {
            if val > k as i64 && val % k as i64 == 0 {
                return val as i32;
            }
            for &d in &digits {
                let nxt = val * 10 + d;
                if nxt <= i32::MAX as i64 {
                    q.push_back(nxt);
                }
            }
        }
        -1
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} k
     * @param {number} digit1
     * @param {number} digit2
     * @return {number}
     */
    findInteger(k: number, digit1: number, digit2: number): number {
        const LIMIT = 2147483647;
        const digits: number[] =
            digit1 === digit2
                ? [digit1]
                : [Math.min(digit1, digit2), Math.max(digit1, digit2)];
        const q: number[] = digits.filter((d) => d > 0);

        for (let i = 0; i < q.length; i++) {
            const val = q[i];
            if (val > k && val % k === 0) {
                return val;
            }
            for (const d of digits) {
                const nxt = val * 10 + d;
                if (nxt <= LIMIT) {
                    q.push(nxt);
                }
            }
        }
        return -1;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(2^D)$
- Space complexity: $O(2^D)$

> Where $D = 10$ is the maximum number of decimal digits in a 32-bit signed integer.

---

## 3. Breadth-First Search with Remainder Pruning

### Intuition

Suppose BFS visits two numbers `u < v` that are both strictly greater than `k` and share the same remainder modulo `k` (`u % k == v % k`). Any sequence of digits appended to `v` to reach a multiple of `k` would also produce a valid multiple of `k` when appended to `u`—and that result would be strictly smaller than the one from `v` while still remaining strictly greater than `k` and within the 32-bit bound.

Therefore, once we expand any candidate `val > k` with remainder `rem = val % k`, we never need to expand another candidate `> k` with the same remainder. Crucially, we do **not** mark remainders for `val <= k`, because a number `val == k` has remainder `0` yet is not strictly greater than `k`, and skipping it could block a valid extension like `4 -> 40` when `k = 4`.

### Algorithm

1. Collect the distinct digits from `{digit1, digit2}` in ascending order.
2. Initialize a FIFO queue with all nonzero digits from `digits`, and a boolean array `visited` of size `k` initialized to `false`.
3. While the queue is not empty:
    - Pop the front value `val`.
    - If `val > k`:
        - Compute `rem = val % k`.
        - If `rem == 0`, return `val`.
        - If `visited[rem]` is `true`, continue (an earlier, smaller value `> k` already explored this remainder).
        - Set `visited[rem] = true`.
    - For each `d` in `digits`:
        - Compute `nxt = val * 10 + d`.
        - If `nxt <= 2147483647`, enqueue `nxt`.
4. Return `-1`.

::tabs-start

```python
class Solution:
    def findInteger(self, k: int, digit1: int, digit2: int) -> int:
        LIMIT = (1 << 31) - 1
        digits = sorted({digit1, digit2})
        q = deque(d for d in digits if d > 0)
        visited = [False] * k

        while q:
            val = q.popleft()
            if val > k:
                rem = val % k
                if rem == 0:
                    return val
                if visited[rem]:
                    continue
                visited[rem] = True
            for d in digits:
                nxt = val * 10 + d
                if nxt <= LIMIT:
                    q.append(nxt)

        return -1
```

```java
class Solution {
    public int findInteger(int k, int digit1, int digit2) {
        int[] digits = digit1 == digit2
            ? new int[]{digit1}
            : new int[]{Math.min(digit1, digit2), Math.max(digit1, digit2)};
        Queue<Long> q = new ArrayDeque<>();
        for (int d : digits) {
            if (d > 0) {
                q.offer((long) d);
            }
        }
        boolean[] visited = new boolean[k];

        while (!q.isEmpty()) {
            long val = q.poll();
            if (val > k) {
                int rem = (int) (val % k);
                if (rem == 0) {
                    return (int) val;
                }
                if (visited[rem]) {
                    continue;
                }
                visited[rem] = true;
            }
            for (int d : digits) {
                long nxt = val * 10 + d;
                if (nxt <= Integer.MAX_VALUE) {
                    q.offer(nxt);
                }
            }
        }
        return -1;
    }
}
```

```cpp
class Solution {
public:
    int findInteger(int k, int digit1, int digit2) {
        vector<int> digits;
        if (digit1 == digit2) {
            digits = {digit1};
        } else {
            digits = {min(digit1, digit2), max(digit1, digit2)};
        }

        queue<long long> q;
        for (int d : digits) {
            if (d > 0) {
                q.push(d);
            }
        }
        vector<bool> visited(k, false);

        while (!q.empty()) {
            long long val = q.front();
            q.pop();
            if (val > k) {
                int rem = val % k;
                if (rem == 0) {
                    return (int)val;
                }
                if (visited[rem]) {
                    continue;
                }
                visited[rem] = true;
            }
            for (int d : digits) {
                long long nxt = val * 10 + d;
                if (nxt <= INT_MAX) {
                    q.push(nxt);
                }
            }
        }
        return -1;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} k
     * @param {number} digit1
     * @param {number} digit2
     * @return {number}
     */
    findInteger(k, digit1, digit2) {
        const LIMIT = 2147483647;
        const digits =
            digit1 === digit2
                ? [digit1]
                : [Math.min(digit1, digit2), Math.max(digit1, digit2)];
        const q = digits.filter((d) => d > 0);
        const visited = new Uint8Array(k);

        for (let i = 0; i < q.length; i++) {
            const val = q[i];
            if (val > k) {
                const rem = val % k;
                if (rem === 0) {
                    return val;
                }
                if (visited[rem]) {
                    continue;
                }
                visited[rem] = 1;
            }
            for (const d of digits) {
                const nxt = val * 10 + d;
                if (nxt <= LIMIT) {
                    q.push(nxt);
                }
            }
        }
        return -1;
    }
}
```

```csharp
public class Solution {
    public int FindInteger(int k, int digit1, int digit2) {
        int[] digits = digit1 == digit2
            ? new int[] { digit1 }
            : new int[] { Math.Min(digit1, digit2), Math.Max(digit1, digit2) };
        var q = new Queue<long>();
        foreach (int d in digits) {
            if (d > 0) {
                q.Enqueue(d);
            }
        }
        bool[] visited = new bool[k];

        while (q.Count > 0) {
            long val = q.Dequeue();
            if (val > k) {
                int rem = (int)(val % k);
                if (rem == 0) {
                    return (int)val;
                }
                if (visited[rem]) {
                    continue;
                }
                visited[rem] = true;
            }
            foreach (int d in digits) {
                long nxt = val * 10 + d;
                if (nxt <= int.MaxValue) {
                    q.Enqueue(nxt);
                }
            }
        }
        return -1;
    }
}
```

```go
func findInteger(k int, digit1 int, digit2 int) int {
    const limit int64 = 2147483647
    var digits []int
    if digit1 == digit2 {
        digits = []int{digit1}
    } else if digit1 < digit2 {
        digits = []int{digit1, digit2}
    } else {
        digits = []int{digit2, digit1}
    }

    var q []int64
    for _, d := range digits {
        if d > 0 {
            q = append(q, int64(d))
        }
    }
    visited := make([]bool, k)

    for i := 0; i < len(q); i++ {
        val := q[i]
        if val > int64(k) {
            rem := int(val % int64(k))
            if rem == 0 {
                return int(val)
            }
            if visited[rem] {
                continue
            }
            visited[rem] = true
        }
        for _, d := range digits {
            nxt := val*10 + int64(d)
            if nxt <= limit {
                q = append(q, nxt)
            }
        }
    }
    return -1
}
```

```kotlin
class Solution {
    fun findInteger(k: Int, digit1: Int, digit2: Int): Int {
        val digits = if (digit1 == digit2) {
            intArrayOf(digit1)
        } else {
            intArrayOf(minOf(digit1, digit2), maxOf(digit1, digit2))
        }
        val q = kotlin.collections.ArrayDeque<Long>()
        for (d in digits) {
            if (d > 0) {
                q.addLast(d.toLong())
            }
        }
        val visited = BooleanArray(k)

        while (q.isNotEmpty()) {
            val value = q.removeFirst()
            if (value > k) {
                val rem = (value % k).toInt()
                if (rem == 0) {
                    return value.toInt()
                }
                if (visited[rem]) {
                    continue
                }
                visited[rem] = true
            }
            for (d in digits) {
                val nxt = value * 10 + d
                if (nxt <= Int.MAX_VALUE) {
                    q.addLast(nxt)
                }
            }
        }
        return -1
    }
}
```

```swift
class Solution {
    func findInteger(_ k: Int, _ digit1: Int, _ digit2: Int) -> Int {
        let limit = 2_147_483_647
        let digits = digit1 == digit2 ? [digit1] : [min(digit1, digit2), max(digit1, digit2)]
        var q = digits.filter { $0 > 0 }
        var visited = Array(repeating: false, count: k)
        var head = 0

        while head < q.count {
            let val = q[head]
            head += 1
            if val > k {
                let rem = val % k
                if rem == 0 {
                    return val
                }
                if visited[rem] {
                    continue
                }
                visited[rem] = true
            }
            for d in digits {
                let nxt = val * 10 + d
                if nxt <= limit {
                    q.append(nxt)
                }
            }
        }
        return -1
    }
}
```

```rust
use std::collections::VecDeque;

impl Solution {
    pub fn find_integer(k: i32, digit1: i32, digit2: i32) -> i32 {
        let digits = if digit1 == digit2 {
            vec![digit1 as i64]
        } else {
            vec![digit1.min(digit2) as i64, digit1.max(digit2) as i64]
        };

        let mut q = VecDeque::new();
        for &d in &digits {
            if d > 0 {
                q.push_back(d);
            }
        }
        let mut visited = vec![false; k as usize];

        while let Some(val) = q.pop_front() {
            if val > k as i64 {
                let rem = (val % k as i64) as usize;
                if rem == 0 {
                    return val as i32;
                }
                if visited[rem] {
                    continue;
                }
                visited[rem] = true;
            }
            for &d in &digits {
                let nxt = val * 10 + d;
                if nxt <= i32::MAX as i64 {
                    q.push_back(nxt);
                }
            }
        }
        -1
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} k
     * @param {number} digit1
     * @param {number} digit2
     * @return {number}
     */
    findInteger(k: number, digit1: number, digit2: number): number {
        const LIMIT = 2147483647;
        const digits: number[] =
            digit1 === digit2
                ? [digit1]
                : [Math.min(digit1, digit2), Math.max(digit1, digit2)];
        const q: number[] = digits.filter((d) => d > 0);
        const visited = new Uint8Array(k);

        for (let i = 0; i < q.length; i++) {
            const val = q[i];
            if (val > k) {
                const rem = val % k;
                if (rem === 0) {
                    return val;
                }
                if (visited[rem]) {
                    continue;
                }
                visited[rem] = 1;
            }
            for (const d of digits) {
                const nxt = val * 10 + d;
                if (nxt <= LIMIT) {
                    q.push(nxt);
                }
            }
        }
        return -1;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(\min(2^D, k))$
- Space complexity: $O(\min(2^D, k) + k)$

> Where $D = 10$ is the maximum number of decimal digits in a 32-bit signed integer. At most $15$ candidates satisfy `val <= k` (since $k \le 1000$) and at most $k - 1$ distinct nonzero remainders are expanded for `val > k`.

---

## Common Pitfalls

### Allowing Leading Zeros or Duplicate Digits

If `digit1 == 0` or `digit2 == 0` and you seed the BFS/DFS with `0`, `0 * 10 + 0` loops infinitely on `0` and produces duplicate values like `04` and `4`. Likewise, when `digit1 == digit2`, failing to deduplicate causes exponential blowup by generating every number $2^L$ times. Always deduplicate the digits and start only from nonzero digits.

### 32-Bit Signed Integer Overflow When Computing `val * 10 + d`

Computing `val * 10 + d` in a 32-bit `int` overflows when `val` is a 9- or 10-digit number (for example, `300000000 * 10`), causing negative wraparound that slips past `nxt <= Integer.MAX_VALUE`. Always compute `nxt` using a 64-bit integer type (`long`, `long long`, `int64`, `i64`) before comparing against `2147483647`.

### Marking Remainders as Visited When `val <= k`

In remainder-pruned BFS, if you mark `visited[val % k] = true` for candidates with `val <= k`, a candidate like `val = k` (for example, `k = 4, digit1 = 0, digit2 = 4`) marks remainder `0` as visited without returning a valid answer, or marks an intermediate remainder needed to reach a multiple strictly greater than `k`. Only track visited remainders once `val > k`.
