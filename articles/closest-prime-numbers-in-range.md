## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Sieve of Eratosthenes** - Finding all prime numbers up to a given upper bound efficiently
- **Segmented Sieve** - Sieving primes inside a sub-interval $[L, R]$ without allocating memory for $[0, L)$
- **Prime Number Properties** - Understanding prime gaps and why twin primes have the minimum gap among odd primes

---

## 1. Sieve of Eratosthenes

### Intuition

Any closest pair of primes in `[left, right]` must be **adjacent** primes in sorted order, because skipping a prime in between can only increase the difference.

We can compute all primes up to `right` in one pass using the Sieve of Eratosthenes, then scan from `left` to `right` while tracking the previous prime `prev`. Whenever we encounter a prime `v` and `prev != -1`, we compare `v - prev` against the best difference seen so far. Using a strict `<` comparison automatically breaks ties in favor of the pair with the smaller first element.

### Algorithm

1. Allocate a boolean array `isPrime` of size `right + 1`, initialized to `true`, and set `isPrime[0] = isPrime[1] = false`.
2. For each `p` from `2` while `p * p <= right`:
   - If `isPrime[p]` is `true`, mark all multiples `p * p, p * p + p, ...` up to `right` as `false`.
3. Initialize `prev = -1`, `bestDiff = right + 1`, and `ans = [-1, -1]`.
4. Iterate `v` from `left` to `right`:
   - If `isPrime[v]` is `true`:
     - If `prev != -1` and `v - prev < bestDiff`, update `bestDiff = v - prev` and `ans = [prev, v]`.
     - Update `prev = v`.
5. Return `ans`.

::tabs-start

```python
class Solution:
    def closestPrimes(self, left: int, right: int) -> List[int]:
        is_prime = [True] * (right + 1)
        is_prime[0] = is_prime[1] = False
        p = 2
        while p * p <= right:
            if is_prime[p]:
                for v in range(p * p, right + 1, p):
                    is_prime[v] = False
            p += 1

        prev = -1
        best_diff = right + 1
        ans = [-1, -1]
        for v in range(left, right + 1):
            if is_prime[v]:
                if prev != -1 and v - prev < best_diff:
                    best_diff = v - prev
                    ans = [prev, v]
                prev = v
        return ans
```

```java
class Solution {
    public int[] closestPrimes(int left, int right) {
        boolean[] isPrime = new boolean[right + 1];
        Arrays.fill(isPrime, true);
        isPrime[0] = false;
        isPrime[1] = false;
        for (int p = 2; p * p <= right; p++) {
            if (isPrime[p]) {
                for (int v = p * p; v <= right; v += p) {
                    isPrime[v] = false;
                }
            }
        }

        int prev = -1, bestDiff = right + 1;
        int[] ans = {-1, -1};
        for (int v = left; v <= right; v++) {
            if (isPrime[v]) {
                if (prev != -1 && v - prev < bestDiff) {
                    bestDiff = v - prev;
                    ans = new int[] {prev, v};
                }
                prev = v;
            }
        }
        return ans;
    }
}
```

```cpp
class Solution {
public:
    vector<int> closestPrimes(int left, int right) {
        vector<bool> isPrime(right + 1, true);
        isPrime[0] = isPrime[1] = false;
        for (int p = 2; p * p <= right; p++) {
            if (isPrime[p]) {
                for (int v = p * p; v <= right; v += p) {
                    isPrime[v] = false;
                }
            }
        }

        int prev = -1, bestDiff = right + 1;
        vector<int> ans = {-1, -1};
        for (int v = left; v <= right; v++) {
            if (isPrime[v]) {
                if (prev != -1 && v - prev < bestDiff) {
                    bestDiff = v - prev;
                    ans = {prev, v};
                }
                prev = v;
            }
        }
        return ans;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} left
     * @param {number} right
     * @return {number[]}
     */
    closestPrimes(left, right) {
        const isPrime = Array(right + 1).fill(true);
        isPrime[0] = isPrime[1] = false;
        for (let p = 2; p * p <= right; p++) {
            if (isPrime[p]) {
                for (let v = p * p; v <= right; v += p) {
                    isPrime[v] = false;
                }
            }
        }

        let prev = -1,
            bestDiff = right + 1,
            ans = [-1, -1];
        for (let v = left; v <= right; v++) {
            if (isPrime[v]) {
                if (prev !== -1 && v - prev < bestDiff) {
                    bestDiff = v - prev;
                    ans = [prev, v];
                }
                prev = v;
            }
        }
        return ans;
    }
}
```

```csharp
public class Solution {
    public int[] ClosestPrimes(int left, int right) {
        bool[] isPrime = new bool[right + 1];
        Array.Fill(isPrime, true);
        isPrime[0] = false;
        isPrime[1] = false;
        for (int p = 2; p * p <= right; p++) {
            if (isPrime[p]) {
                for (int v = p * p; v <= right; v += p) {
                    isPrime[v] = false;
                }
            }
        }

        int prev = -1, bestDiff = right + 1;
        int[] ans = { -1, -1 };
        for (int v = left; v <= right; v++) {
            if (isPrime[v]) {
                if (prev != -1 && v - prev < bestDiff) {
                    bestDiff = v - prev;
                    ans = new int[] { prev, v };
                }
                prev = v;
            }
        }
        return ans;
    }
}
```

```go
func closestPrimes(left int, right int) []int {
    isPrime := make([]bool, right+1)
    for i := 2; i <= right; i++ {
        isPrime[i] = true
    }
    for p := 2; p*p <= right; p++ {
        if isPrime[p] {
            for v := p * p; v <= right; v += p {
                isPrime[v] = false
            }
        }
    }

    prev, bestDiff := -1, right+1
    ans := []int{-1, -1}
    for v := left; v <= right; v++ {
        if isPrime[v] {
            if prev != -1 && v-prev < bestDiff {
                bestDiff = v - prev
                ans = []int{prev, v}
            }
            prev = v
        }
    }
    return ans
}
```

```kotlin
class Solution {
    fun closestPrimes(left: Int, right: Int): IntArray {
        val isPrime = BooleanArray(right + 1) { true }
        isPrime[0] = false
        isPrime[1] = false
        var p = 2
        while (p * p <= right) {
            if (isPrime[p]) {
                var v = p * p
                while (v <= right) {
                    isPrime[v] = false
                    v += p
                }
            }
            p++
        }

        var prev = -1
        var bestDiff = right + 1
        var ans = intArrayOf(-1, -1)
        for (v in left..right) {
            if (isPrime[v]) {
                if (prev != -1 && v - prev < bestDiff) {
                    bestDiff = v - prev
                    ans = intArrayOf(prev, v)
                }
                prev = v
            }
        }
        return ans
    }
}
```

```swift
class Solution {
    func closestPrimes(_ left: Int, _ right: Int) -> [Int] {
        var isPrime = Array(repeating: true, count: right + 1)
        isPrime[0] = false
        isPrime[1] = false
        var p = 2
        while p * p <= right {
            if isPrime[p] {
                var v = p * p
                while v <= right {
                    isPrime[v] = false
                    v += p
                }
            }
            p += 1
        }

        var prev = -1
        var bestDiff = right + 1
        var ans = [-1, -1]
        for v in left...right {
            if isPrime[v] {
                if prev != -1 && v - prev < bestDiff {
                    bestDiff = v - prev
                    ans = [prev, v]
                }
                prev = v
            }
        }
        return ans
    }
}
```

```rust
impl Solution {
    pub fn closest_primes(left: i32, right: i32) -> Vec<i32> {
        let (left, right) = (left as usize, right as usize);
        let mut is_prime = vec![true; right + 1];
        is_prime[0] = false;
        is_prime[1] = false;
        let mut p = 2;
        while p * p <= right {
            if is_prime[p] {
                for v in (p * p..=right).step_by(p) {
                    is_prime[v] = false;
                }
            }
            p += 1;
        }

        let mut prev: Option<usize> = None;
        let mut best_diff = right + 1;
        let mut ans = vec![-1, -1];
        for v in left..=right {
            if is_prime[v] {
                if let Some(p) = prev {
                    if v - p < best_diff {
                        best_diff = v - p;
                        ans = vec![p as i32, v as i32];
                    }
                }
                prev = Some(v);
            }
        }
        ans
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} left
     * @param {number} right
     * @return {number[]}
     */
    closestPrimes(left: number, right: number): number[] {
        const isPrime: boolean[] = Array(right + 1).fill(true);
        isPrime[0] = isPrime[1] = false;
        for (let p = 2; p * p <= right; p++) {
            if (isPrime[p]) {
                for (let v = p * p; v <= right; v += p) {
                    isPrime[v] = false;
                }
            }
        }

        let prev = -1,
            bestDiff = right + 1,
            ans: number[] = [-1, -1];
        for (let v = left; v <= right; v++) {
            if (isPrime[v]) {
                if (prev !== -1 && v - prev < bestDiff) {
                    bestDiff = v - prev;
                    ans = [prev, v];
                }
                prev = v;
            }
        }
        return ans;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(R \log \log R)$
- Space complexity: $O(R)$

> Where $R$ is `right`.

---

## 2. Segmented Sieve

### Intuition

When `[left, right]` is a narrow interval near a large value (such as `[999900, 1000000]`), sieving all numbers from `0` to `right` wastes both time and memory on `[0, left)`.

Every composite number $\le R$ has at least one prime factor $\le \sqrt{R}$. We first run a tiny sieve up to $\lfloor\sqrt{R}\rfloor$ to collect all base primes, and then use only those primes to mark composite numbers inside a boolean array representing `[left, right]`.

### Algorithm

1. Compute `limit = floor(sqrt(right))` and sieve all base primes up to `limit`.
2. Allocate a boolean array `isPrime` of size `right - left + 1`, initialized to `true`. If `left == 1`, set `isPrime[0] = false`.
3. For each base prime `p`:
   - Compute `start = max(p * p, ((left + p - 1) / p) * p)` (the smallest multiple of `p` that is $\ge \max(p^2, \text{left})$).
   - Mark `isPrime[v - left] = false` for `v = start, start + p, ...` up to `right`.
4. Scan `isPrime` from index `0` to `right - left` to find the consecutive prime pair with the smallest difference.

::tabs-start

```python
class Solution:
    def closestPrimes(self, left: int, right: int) -> List[int]:
        limit = int(right ** 0.5)
        small = [True] * (limit + 1)
        if limit >= 0:
            small[0] = False
        if limit >= 1:
            small[1] = False
        p = 2
        while p * p <= limit:
            if small[p]:
                for v in range(p * p, limit + 1, p):
                    small[v] = False
            p += 1
        base_primes = [i for i in range(2, limit + 1) if small[i]]

        size = right - left + 1
        is_prime = [True] * size
        if left == 1:
            is_prime[0] = False

        for p in base_primes:
            start = max(p * p, ((left + p - 1) // p) * p)
            for v in range(start, right + 1, p):
                is_prime[v - left] = False

        prev = -1
        best_diff = right + 1
        ans = [-1, -1]
        for i in range(size):
            if is_prime[i]:
                val = left + i
                if prev != -1 and val - prev < best_diff:
                    best_diff = val - prev
                    ans = [prev, val]
                prev = val
        return ans
```

```java
class Solution {
    public int[] closestPrimes(int left, int right) {
        int limit = (int) Math.sqrt(right);
        boolean[] small = new boolean[limit + 1];
        Arrays.fill(small, true);
        small[0] = false;
        if (limit >= 1) small[1] = false;
        for (int p = 2; p * p <= limit; p++) {
            if (small[p]) {
                for (int v = p * p; v <= limit; v += p) {
                    small[v] = false;
                }
            }
        }

        List<Integer> basePrimes = new ArrayList<>();
        for (int i = 2; i <= limit; i++) {
            if (small[i]) basePrimes.add(i);
        }

        int size = right - left + 1;
        boolean[] isPrime = new boolean[size];
        Arrays.fill(isPrime, true);
        if (left == 1) isPrime[0] = false;

        for (int p : basePrimes) {
            int start = Math.max(p * p, ((left + p - 1) / p) * p);
            for (int v = start; v <= right; v += p) {
                isPrime[v - left] = false;
            }
        }

        int prev = -1, bestDiff = right + 1;
        int[] ans = {-1, -1};
        for (int i = 0; i < size; i++) {
            if (isPrime[i]) {
                int val = left + i;
                if (prev != -1 && val - prev < bestDiff) {
                    bestDiff = val - prev;
                    ans = new int[] {prev, val};
                }
                prev = val;
            }
        }
        return ans;
    }
}
```

```cpp
class Solution {
public:
    vector<int> closestPrimes(int left, int right) {
        int limit = (int)sqrt(right);
        vector<bool> small(limit + 1, true);
        small[0] = false;
        if (limit >= 1) small[1] = false;
        for (int p = 2; p * p <= limit; p++) {
            if (small[p]) {
                for (int v = p * p; v <= limit; v += p) {
                    small[v] = false;
                }
            }
        }

        vector<int> basePrimes;
        for (int i = 2; i <= limit; i++) {
            if (small[i]) basePrimes.push_back(i);
        }

        int size = right - left + 1;
        vector<bool> isPrime(size, true);
        if (left == 1) isPrime[0] = false;

        for (int p : basePrimes) {
            int start = max(p * p, ((left + p - 1) / p) * p);
            for (int v = start; v <= right; v += p) {
                isPrime[v - left] = false;
            }
        }

        int prev = -1, bestDiff = right + 1;
        vector<int> ans = {-1, -1};
        for (int i = 0; i < size; i++) {
            if (isPrime[i]) {
                int val = left + i;
                if (prev != -1 && val - prev < bestDiff) {
                    bestDiff = val - prev;
                    ans = {prev, val};
                }
                prev = val;
            }
        }
        return ans;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} left
     * @param {number} right
     * @return {number[]}
     */
    closestPrimes(left, right) {
        const limit = Math.floor(Math.sqrt(right));
        const small = Array(limit + 1).fill(true);
        small[0] = false;
        if (limit >= 1) small[1] = false;
        for (let p = 2; p * p <= limit; p++) {
            if (small[p]) {
                for (let v = p * p; v <= limit; v += p) {
                    small[v] = false;
                }
            }
        }

        const basePrimes = [];
        for (let i = 2; i <= limit; i++) {
            if (small[i]) basePrimes.push(i);
        }

        const size = right - left + 1;
        const isPrime = Array(size).fill(true);
        if (left === 1) isPrime[0] = false;

        for (const p of basePrimes) {
            const start = Math.max(p * p, Math.ceil(left / p) * p);
            for (let v = start; v <= right; v += p) {
                isPrime[v - left] = false;
            }
        }

        let prev = -1,
            bestDiff = right + 1,
            ans = [-1, -1];
        for (let i = 0; i < size; i++) {
            if (isPrime[i]) {
                const val = left + i;
                if (prev !== -1 && val - prev < bestDiff) {
                    bestDiff = val - prev;
                    ans = [prev, val];
                }
                prev = val;
            }
        }
        return ans;
    }
}
```

```csharp
public class Solution {
    public int[] ClosestPrimes(int left, int right) {
        int limit = (int)Math.Sqrt(right);
        bool[] small = new bool[limit + 1];
        Array.Fill(small, true);
        small[0] = false;
        if (limit >= 1) small[1] = false;
        for (int p = 2; p * p <= limit; p++) {
            if (small[p]) {
                for (int v = p * p; v <= limit; v += p) {
                    small[v] = false;
                }
            }
        }

        List<int> basePrimes = new List<int>();
        for (int i = 2; i <= limit; i++) {
            if (small[i]) basePrimes.Add(i);
        }

        int size = right - left + 1;
        bool[] isPrime = new bool[size];
        Array.Fill(isPrime, true);
        if (left == 1) isPrime[0] = false;

        foreach (int p in basePrimes) {
            int start = Math.Max(p * p, ((left + p - 1) / p) * p);
            for (int v = start; v <= right; v += p) {
                isPrime[v - left] = false;
            }
        }

        int prev = -1, bestDiff = right + 1;
        int[] ans = { -1, -1 };
        for (int i = 0; i < size; i++) {
            if (isPrime[i]) {
                int val = left + i;
                if (prev != -1 && val - prev < bestDiff) {
                    bestDiff = val - prev;
                    ans = new int[] { prev, val };
                }
                prev = val;
            }
        }
        return ans;
    }
}
```

```go
func closestPrimes(left int, right int) []int {
    limit := 0
    for (limit+1)*(limit+1) <= right {
        limit++
    }
    small := make([]bool, limit+1)
    for i := 2; i <= limit; i++ {
        small[i] = true
    }
    for p := 2; p*p <= limit; p++ {
        if small[p] {
            for v := p * p; v <= limit; v += p {
                small[v] = false
            }
        }
    }

    basePrimes := []int{}
    for i := 2; i <= limit; i++ {
        if small[i] {
            basePrimes = append(basePrimes, i)
        }
    }

    size := right - left + 1
    isPrime := make([]bool, size)
    for i := range isPrime {
        isPrime[i] = true
    }
    if left == 1 {
        isPrime[0] = false
    }

    for _, p := range basePrimes {
        start := ((left + p - 1) / p) * p
        if p*p > start {
            start = p * p
        }
        for v := start; v <= right; v += p {
            isPrime[v-left] = false
        }
    }

    prev, bestDiff := -1, right+1
    ans := []int{-1, -1}
    for i := 0; i < size; i++ {
        if isPrime[i] {
            val := left + i
            if prev != -1 && val-prev < bestDiff {
                bestDiff = val - prev
                ans = []int{prev, val}
            }
            prev = val
        }
    }
    return ans
}
```

```kotlin
class Solution {
    fun closestPrimes(left: Int, right: Int): IntArray {
        val limit = kotlin.math.sqrt(right.toDouble()).toInt()
        val small = BooleanArray(limit + 1) { true }
        small[0] = false
        if (limit >= 1) small[1] = false
        var p = 2
        while (p * p <= limit) {
            if (small[p]) {
                var v = p * p
                while (v <= limit) {
                    small[v] = false
                    v += p
                }
            }
            p++
        }

        val basePrimes = mutableListOf<Int>()
        for (i in 2..limit) {
            if (small[i]) basePrimes.add(i)
        }

        val size = right - left + 1
        val isPrime = BooleanArray(size) { true }
        if (left == 1) isPrime[0] = false

        for (bp in basePrimes) {
            val start = maxOf(bp * bp, ((left + bp - 1) / bp) * bp)
            var v = start
            while (v <= right) {
                isPrime[v - left] = false
                v += bp
            }
        }

        var prev = -1
        var bestDiff = right + 1
        var ans = intArrayOf(-1, -1)
        for (i in 0 until size) {
            if (isPrime[i]) {
                val value = left + i
                if (prev != -1 && value - prev < bestDiff) {
                    bestDiff = value - prev
                    ans = intArrayOf(prev, value)
                }
                prev = value
            }
        }
        return ans
    }
}
```

```swift
class Solution {
    func closestPrimes(_ left: Int, _ right: Int) -> [Int] {
        let limit = Int(Double(right).squareRoot())
        var small = Array(repeating: true, count: limit + 1)
        small[0] = false
        if limit >= 1 { small[1] = false }
        var p = 2
        while p * p <= limit {
            if small[p] {
                var v = p * p
                while v <= limit {
                    small[v] = false
                    v += p
                }
            }
            p += 1
        }

        var basePrimes = [Int]()
        if limit >= 2 {
            for i in 2...limit {
                if small[i] { basePrimes.append(i) }
            }
        }

        let size = right - left + 1
        var isPrime = Array(repeating: true, count: size)
        if left == 1 { isPrime[0] = false }

        for bp in basePrimes {
            let start = max(bp * bp, ((left + bp - 1) / bp) * bp)
            var v = start
            while v <= right {
                isPrime[v - left] = false
                v += bp
            }
        }

        var prev = -1
        var bestDiff = right + 1
        var ans = [-1, -1]
        for i in 0..<size {
            if isPrime[i] {
                let val = left + i
                if prev != -1 && val - prev < bestDiff {
                    bestDiff = val - prev
                    ans = [prev, val]
                }
                prev = val
            }
        }
        return ans
    }
}
```

```rust
impl Solution {
    pub fn closest_primes(left: i32, right: i32) -> Vec<i32> {
        let (left, right) = (left as usize, right as usize);
        let limit = (right as f64).sqrt() as usize;
        let mut small = vec![true; limit + 1];
        small[0] = false;
        if limit >= 1 {
            small[1] = false;
        }
        let mut p = 2;
        while p * p <= limit {
            if small[p] {
                for v in (p * p..=limit).step_by(p) {
                    small[v] = false;
                }
            }
            p += 1;
        }

        let mut base_primes = Vec::new();
        for i in 2..=limit {
            if small[i] {
                base_primes.push(i);
            }
        }

        let size = right - left + 1;
        let mut is_prime = vec![true; size];
        if left == 1 {
            is_prime[0] = false;
        }

        for &bp in &base_primes {
            let start = (bp * bp).max(((left + bp - 1) / bp) * bp);
            for v in (start..=right).step_by(bp) {
                is_prime[v - left] = false;
            }
        }

        let mut prev: Option<usize> = None;
        let mut best_diff = right + 1;
        let mut ans = vec![-1, -1];
        for i in 0..size {
            if is_prime[i] {
                let val = left + i;
                if let Some(p) = prev {
                    if val - p < best_diff {
                        best_diff = val - p;
                        ans = vec![p as i32, val as i32];
                    }
                }
                prev = Some(val);
            }
        }
        ans
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} left
     * @param {number} right
     * @return {number[]}
     */
    closestPrimes(left: number, right: number): number[] {
        const limit = Math.floor(Math.sqrt(right));
        const small: boolean[] = Array(limit + 1).fill(true);
        small[0] = false;
        if (limit >= 1) small[1] = false;
        for (let p = 2; p * p <= limit; p++) {
            if (small[p]) {
                for (let v = p * p; v <= limit; v += p) {
                    small[v] = false;
                }
            }
        }

        const basePrimes: number[] = [];
        for (let i = 2; i <= limit; i++) {
            if (small[i]) basePrimes.push(i);
        }

        const size = right - left + 1;
        const isPrime: boolean[] = Array(size).fill(true);
        if (left === 1) isPrime[0] = false;

        for (const p of basePrimes) {
            const start = Math.max(p * p, Math.ceil(left / p) * p);
            for (let v = start; v <= right; v += p) {
                isPrime[v - left] = false;
            }
        }

        let prev = -1,
            bestDiff = right + 1,
            ans: number[] = [-1, -1];
        for (let i = 0; i < size; i++) {
            if (isPrime[i]) {
                const val = left + i;
                if (prev !== -1 && val - prev < bestDiff) {
                    bestDiff = val - prev;
                    ans = [prev, val];
                }
                prev = val;
            }
        }
        return ans;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(\sqrt{R} \log \log R + (R - L + 1) \log \log R)$
- Space complexity: $O(\sqrt{R} + (R - L + 1))$

> Where $L$ is `left` and $R$ is `right`.

---

## 3. Trial Division with Twin-Prime Early Exit

### Intuition

Notice a strong number-theoretic property of prime pairs: the only pair of primes with difference `1` is `[2, 3]`, and every other prime is odd, so any later prime pair has difference at least `2` (twin primes).

Because we scan left to right, the very first time we see two primes with `val - prev <= 2`, no later pair can achieve a strictly smaller difference (and any later twin prime pair has a larger first element). We can therefore return immediately without allocating any sieve array. For $R \le 10^6$, the maximum gap between consecutive twin primes is at most 1452, so this $O(1)$-space scan finishes almost instantly.

### Algorithm

1. Define a helper `isPrime(n)` using $6k \pm 1$ trial division in $O(\sqrt{n})$ time.
2. Initialize `prev = -1`, `bestDiff = right + 1`, and `ans = [-1, -1]`.
3. Iterate `num` from `max(left, 2)` to `right`:
   - If `isPrime(num)` is `true`:
     - If `prev != -1` and `num - prev < bestDiff`:
       - Update `bestDiff = num - prev` and `ans = [prev, num]`.
       - If `bestDiff <= 2`, return `ans` immediately.
     - Update `prev = num`.
4. Return `ans`.

::tabs-start

```python
class Solution:
    def closestPrimes(self, left: int, right: int) -> List[int]:
        def is_prime(n: int) -> bool:
            if n < 2:
                return False
            if n < 4:
                return True
            if n % 2 == 0 or n % 3 == 0:
                return False
            d = 5
            while d * d <= n:
                if n % d == 0 or n % (d + 2) == 0:
                    return False
                d += 6
            return True

        prev = -1
        best_diff = right + 1
        ans = [-1, -1]
        for num in range(max(left, 2), right + 1):
            if is_prime(num):
                if prev != -1 and num - prev < best_diff:
                    best_diff = num - prev
                    ans = [prev, num]
                    if best_diff <= 2:
                        return ans
                prev = num
        return ans
```

```java
class Solution {
    private boolean isPrime(int n) {
        if (n < 2) return false;
        if (n < 4) return true;
        if (n % 2 == 0 || n % 3 == 0) return false;
        for (int d = 5; d * d <= n; d += 6) {
            if (n % d == 0 || n % (d + 2) == 0) return false;
        }
        return true;
    }

    public int[] closestPrimes(int left, int right) {
        int prev = -1, bestDiff = right + 1;
        int[] ans = {-1, -1};
        for (int num = Math.max(left, 2); num <= right; num++) {
            if (isPrime(num)) {
                if (prev != -1 && num - prev < bestDiff) {
                    bestDiff = num - prev;
                    ans = new int[] {prev, num};
                    if (bestDiff <= 2) return ans;
                }
                prev = num;
            }
        }
        return ans;
    }
}
```

```cpp
class Solution {
private:
    bool isPrime(int n) {
        if (n < 2) return false;
        if (n < 4) return true;
        if (n % 2 == 0 || n % 3 == 0) return false;
        for (int d = 5; d * d <= n; d += 6) {
            if (n % d == 0 || n % (d + 2) == 0) return false;
        }
        return true;
    }

public:
    vector<int> closestPrimes(int left, int right) {
        int prev = -1, bestDiff = right + 1;
        vector<int> ans = {-1, -1};
        for (int num = max(left, 2); num <= right; num++) {
            if (isPrime(num)) {
                if (prev != -1 && num - prev < bestDiff) {
                    bestDiff = num - prev;
                    ans = {prev, num};
                    if (bestDiff <= 2) return ans;
                }
                prev = num;
            }
        }
        return ans;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} left
     * @param {number} right
     * @return {number[]}
     */
    closestPrimes(left, right) {
        const isPrime = (n) => {
            if (n < 2) return false;
            if (n < 4) return true;
            if (n % 2 === 0 || n % 3 === 0) return false;
            for (let d = 5; d * d <= n; d += 6) {
                if (n % d === 0 || n % (d + 2) === 0) return false;
            }
            return true;
        };

        let prev = -1,
            bestDiff = right + 1,
            ans = [-1, -1];
        for (let num = Math.max(left, 2); num <= right; num++) {
            if (isPrime(num)) {
                if (prev !== -1 && num - prev < bestDiff) {
                    bestDiff = num - prev;
                    ans = [prev, num];
                    if (bestDiff <= 2) return ans;
                }
                prev = num;
            }
        }
        return ans;
    }
}
```

```csharp
public class Solution {
    private bool IsPrime(int n) {
        if (n < 2) return false;
        if (n < 4) return true;
        if (n % 2 == 0 || n % 3 == 0) return false;
        for (int d = 5; d * d <= n; d += 6) {
            if (n % d == 0 || n % (d + 2) == 0) return false;
        }
        return true;
    }

    public int[] ClosestPrimes(int left, int right) {
        int prev = -1, bestDiff = right + 1;
        int[] ans = { -1, -1 };
        for (int num = Math.Max(left, 2); num <= right; num++) {
            if (IsPrime(num)) {
                if (prev != -1 && num - prev < bestDiff) {
                    bestDiff = num - prev;
                    ans = new int[] { prev, num };
                    if (bestDiff <= 2) return ans;
                }
                prev = num;
            }
        }
        return ans;
    }
}
```

```go
func closestPrimes(left int, right int) []int {
    isPrime := func(n int) bool {
        if n < 2 {
            return false
        }
        if n < 4 {
            return true
        }
        if n%2 == 0 || n%3 == 0 {
            return false
        }
        for d := 5; d*d <= n; d += 6 {
            if n%d == 0 || n%(d+2) == 0 {
                return false
            }
        }
        return true
    }

    start := left
    if start < 2 {
        start = 2
    }
    prev, bestDiff := -1, right+1
    ans := []int{-1, -1}
    for num := start; num <= right; num++ {
        if isPrime(num) {
            if prev != -1 && num-prev < bestDiff {
                bestDiff = num - prev
                ans = []int{prev, num}
                if bestDiff <= 2 {
                    return ans
                }
            }
            prev = num
        }
    }
    return ans
}
```

```kotlin
class Solution {
    private fun isPrime(n: Int): Boolean {
        if (n < 2) return false
        if (n < 4) return true
        if (n % 2 == 0 || n % 3 == 0) return false
        var d = 5
        while (d * d <= n) {
            if (n % d == 0 || n % (d + 2) == 0) return false
            d += 6
        }
        return true
    }

    fun closestPrimes(left: Int, right: Int): IntArray {
        var prev = -1
        var bestDiff = right + 1
        var ans = intArrayOf(-1, -1)
        for (num in maxOf(left, 2)..right) {
            if (isPrime(num)) {
                if (prev != -1 && num - prev < bestDiff) {
                    bestDiff = num - prev
                    ans = intArrayOf(prev, num)
                    if (bestDiff <= 2) return ans
                }
                prev = num
            }
        }
        return ans
    }
}
```

```swift
class Solution {
    private func isPrime(_ n: Int) -> Bool {
        if n < 2 { return false }
        if n < 4 { return true }
        if n % 2 == 0 || n % 3 == 0 { return false }
        var d = 5
        while d * d <= n {
            if n % d == 0 || n % (d + 2) == 0 { return false }
            d += 6
        }
        return true
    }

    func closestPrimes(_ left: Int, _ right: Int) -> [Int] {
        var prev = -1
        var bestDiff = right + 1
        var ans = [-1, -1]
        let start = max(left, 2)
        if start <= right {
            for num in start...right {
                if isPrime(num) {
                    if prev != -1 && num - prev < bestDiff {
                        bestDiff = num - prev
                        ans = [prev, num]
                        if bestDiff <= 2 { return ans }
                    }
                    prev = num
                }
            }
        }
        return ans
    }
}
```

```rust
impl Solution {
    pub fn closest_primes(left: i32, right: i32) -> Vec<i32> {
        fn is_prime(n: i32) -> bool {
            if n < 2 {
                return false;
            }
            if n < 4 {
                return true;
            }
            if n % 2 == 0 || n % 3 == 0 {
                return false;
            }
            let mut d = 5;
            while d * d <= n {
                if n % d == 0 || n % (d + 2) == 0 {
                    return false;
                }
                d += 6;
            }
            true
        }

        let mut prev = -1;
        let mut best_diff = right + 1;
        let mut ans = vec![-1, -1];
        for num in left.max(2)..=right {
            if is_prime(num) {
                if prev != -1 && num - prev < best_diff {
                    best_diff = num - prev;
                    ans = vec![prev, num];
                    if best_diff <= 2 {
                        return ans;
                    }
                }
                prev = num;
            }
        }
        ans
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} left
     * @param {number} right
     * @return {number[]}
     */
    closestPrimes(left: number, right: number): number[] {
        const isPrime = (n: number): boolean => {
            if (n < 2) return false;
            if (n < 4) return true;
            if (n % 2 === 0 || n % 3 === 0) return false;
            for (let d = 5; d * d <= n; d += 6) {
                if (n % d === 0 || n % (d + 2) === 0) return false;
            }
            return true;
        };

        let prev = -1,
            bestDiff = right + 1,
            ans: number[] = [-1, -1];
        for (let num = Math.max(left, 2); num <= right; num++) {
            if (isPrime(num)) {
                if (prev !== -1 && num - prev < bestDiff) {
                    bestDiff = num - prev;
                    ans = [prev, num];
                    if (bestDiff <= 2) return ans;
                }
                prev = num;
            }
        }
        return ans;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(\min(R - L + 1, G) \cdot \sqrt{R})$
- Space complexity: $O(1)$

> Where $L$ is `left`, $R$ is `right`, and $G$ is the maximum distance before encountering a twin prime pair (at most $1452$ for $R \le 10^6$).

---

## Common Pitfalls

### Treating `1` as a Prime Number

When `left = 1` (e.g., `left = 1, right = 5`), forgetting to mark `1` as non-prime causes `[1, 2]` to be returned instead of `[2, 3]`. Always explicitly exclude `0` and `1`.

### Breaking Ties Incorrectly With `<=`

If multiple prime pairs share the minimum difference (such as `[5, 7]` and `[11, 13]` in `[5, 13]`), using `v - prev <= bestDiff` overwrites the earlier pair with the later one. Always use strict `<` so the pair with the smaller first number is preserved.

### Comparing Non-Adjacent Primes

There is no need for a nested loop comparing all pairs of primes in the range. For any sorted list of primes, the closest pair is guaranteed to be consecutive, so a single linear pass tracking only the previous prime suffices.
