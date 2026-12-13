## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Greedy Algorithms** - Making locally optimal choices that preserve maximum flexibility for future elements
- **Prime Numbers & Trial Division** - Checking primality in $O(\sqrt{n})$ time
- **Sieve of Eratosthenes** - Precomputing all prime numbers up to a bound $M$ in $O(M \log \log M)$ time
- **Binary Search** - Finding the largest element strictly less than a target in a sorted list

---

## 1. Greedy + Trial Division

### Intuition

To make `nums` strictly increasing while processing elements from left to right, each element should be made as **small as possible** while still remaining strictly greater than the finalized previous element `prev` (starting with `prev = 0`). Reducing `nums[i]` as much as legally allowed gives all later elements the widest possible room to stay strictly increasing.

For a given `x = nums[i]`, we need a prime `p` such that `x - p > prev`, which is equivalent to `p < x - prev`. Since `prev >= 0`, any such prime automatically satisfies `p < x`. If `x <= prev`, no valid subtraction can make `x` strictly greater than `prev`, so we immediately return `false`. Otherwise, we greedily pick the largest prime strictly less than `x - prev` (or `0` if none exists) by scanning downward from `x - prev - 1` and checking primality via trial division.

### Algorithm

1. Define a helper `isPrime(n)` that checks divisibility up to $\sqrt{n}$.
2. Initialize `prev = 0` to track the previous element after its optimal subtraction.
3. For each `x` in `nums`:
   - Compute `gap = x - prev`. If `gap <= 0`, return `false`.
   - Search `p` downward from `gap - 1` to `2` for the first prime number.
   - If such a prime `p` is found, set `prev = x - p`; otherwise leave `x` unchanged and set `prev = x`.
4. Return `true` if every element succeeds.

::tabs-start

```python
class Solution:
    def primeSubOperation(self, nums: List[int]) -> bool:
        def is_prime(n: int) -> bool:
            if n < 2:
                return False
            d = 2
            while d * d <= n:
                if n % d == 0:
                    return False
                d += 1
            return True

        prev = 0
        for x in nums:
            gap = x - prev
            if gap <= 0:
                return False
            best_prime = 0
            for p in range(gap - 1, 1, -1):
                if is_prime(p):
                    best_prime = p
                    break
            prev = x - best_prime
        return True
```

```java
class Solution {
    private boolean isPrime(int n) {
        if (n < 2) return false;
        for (int d = 2; d * d <= n; d++) {
            if (n % d == 0) return false;
        }
        return true;
    }

    public boolean primeSubOperation(int[] nums) {
        int prev = 0;
        for (int x : nums) {
            int gap = x - prev;
            if (gap <= 0) return false;
            int bestPrime = 0;
            for (int p = gap - 1; p >= 2; p--) {
                if (isPrime(p)) {
                    bestPrime = p;
                    break;
                }
            }
            prev = x - bestPrime;
        }
        return true;
    }
}
```

```cpp
class Solution {
private:
    bool isPrime(int n) {
        if (n < 2) return false;
        for (int d = 2; d * d <= n; d++) {
            if (n % d == 0) return false;
        }
        return true;
    }

public:
    bool primeSubOperation(vector<int>& nums) {
        int prev = 0;
        for (int x : nums) {
            int gap = x - prev;
            if (gap <= 0) return false;
            int bestPrime = 0;
            for (int p = gap - 1; p >= 2; p--) {
                if (isPrime(p)) {
                    bestPrime = p;
                    break;
                }
            }
            prev = x - bestPrime;
        }
        return true;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @return {boolean}
     */
    primeSubOperation(nums) {
        const isPrime = (n) => {
            if (n < 2) return false;
            for (let d = 2; d * d <= n; d++) {
                if (n % d === 0) return false;
            }
            return true;
        };

        let prev = 0;
        for (const x of nums) {
            const gap = x - prev;
            if (gap <= 0) return false;
            let bestPrime = 0;
            for (let p = gap - 1; p >= 2; p--) {
                if (isPrime(p)) {
                    bestPrime = p;
                    break;
                }
            }
            prev = x - bestPrime;
        }
        return true;
    }
}
```

```csharp
public class Solution {
    private bool IsPrime(int n) {
        if (n < 2) return false;
        for (int d = 2; d * d <= n; d++) {
            if (n % d == 0) return false;
        }
        return true;
    }

    public bool PrimeSubOperation(int[] nums) {
        int prev = 0;
        foreach (int x in nums) {
            int gap = x - prev;
            if (gap <= 0) return false;
            int bestPrime = 0;
            for (int p = gap - 1; p >= 2; p--) {
                if (IsPrime(p)) {
                    bestPrime = p;
                    break;
                }
            }
            prev = x - bestPrime;
        }
        return true;
    }
}
```

```go
func primeSubOperation(nums []int) bool {
    isPrime := func(n int) bool {
        if n < 2 {
            return false
        }
        for d := 2; d*d <= n; d++ {
            if n%d == 0 {
                return false
            }
        }
        return true
    }

    prev := 0
    for _, x := range nums {
        gap := x - prev
        if gap <= 0 {
            return false
        }
        bestPrime := 0
        for p := gap - 1; p >= 2; p-- {
            if isPrime(p) {
                bestPrime = p
                break
            }
        }
        prev = x - bestPrime
    }
    return true
}
```

```kotlin
class Solution {
    private fun isPrime(n: Int): Boolean {
        if (n < 2) return false
        var d = 2
        while (d * d <= n) {
            if (n % d == 0) return false
            d++
        }
        return true
    }

    fun primeSubOperation(nums: IntArray): Boolean {
        var prev = 0
        for (x in nums) {
            val gap = x - prev
            if (gap <= 0) return false
            var bestPrime = 0
            for (p in gap - 1 downTo 2) {
                if (isPrime(p)) {
                    bestPrime = p
                    break
                }
            }
            prev = x - bestPrime
        }
        return true
    }
}
```

```swift
class Solution {
    private func isPrime(_ n: Int) -> Bool {
        if n < 2 { return false }
        var d = 2
        while d * d <= n {
            if n % d == 0 { return false }
            d += 1
        }
        return true
    }

    func primeSubOperation(_ nums: [Int]) -> Bool {
        var prev = 0
        for x in nums {
            let gap = x - prev
            if gap <= 0 { return false }
            var bestPrime = 0
            if gap - 1 >= 2 {
                for p in stride(from: gap - 1, through: 2, by: -1) {
                    if isPrime(p) {
                        bestPrime = p
                        break
                    }
                }
            }
            prev = x - bestPrime
        }
        return true
    }
}
```

```rust
impl Solution {
    pub fn prime_sub_operation(nums: Vec<i32>) -> bool {
        fn is_prime(n: i32) -> bool {
            if n < 2 {
                return false;
            }
            let mut d = 2;
            while d * d <= n {
                if n % d == 0 {
                    return false;
                }
                d += 1;
            }
            true
        }

        let mut prev = 0;
        for x in nums {
            let gap = x - prev;
            if gap <= 0 {
                return false;
            }
            let mut best_prime = 0;
            for p in (2..gap).rev() {
                if is_prime(p) {
                    best_prime = p;
                    break;
                }
            }
            prev = x - best_prime;
        }
        true
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @return {boolean}
     */
    primeSubOperation(nums: number[]): boolean {
        const isPrime = (n: number): boolean => {
            if (n < 2) return false;
            for (let d = 2; d * d <= n; d++) {
                if (n % d === 0) return false;
            }
            return true;
        };

        let prev = 0;
        for (const x of nums) {
            const gap = x - prev;
            if (gap <= 0) return false;
            let bestPrime = 0;
            for (let p = gap - 1; p >= 2; p--) {
                if (isPrime(p)) {
                    bestPrime = p;
                    break;
                }
            }
            prev = x - bestPrime;
        }
        return true;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot M \sqrt{M})$ in the worst case (much faster in practice because primes occur densely, within small gaps)
- Space complexity: $O(1)$

> Where $n$ is the length of `nums` and $M$ is the maximum value in `nums`.

---

## 2. Sieve of Eratosthenes + Binary Search

### Intuition

Instead of testing primality repeatedly for each element, we can precompute all prime numbers up to `maxVal = max(nums)` once using the Sieve of Eratosthenes and store them in a sorted list `primes`.

Then, for each element `x` in `nums`, we need the largest prime strictly less than `gap = x - prev`. Since `primes` is sorted, a binary search finds the first index `lo` where `primes[lo] >= gap`. If `lo > 0`, then `primes[lo - 1]` is the largest prime strictly smaller than `gap`.

### Algorithm

1. Find `maxVal`, the maximum value in `nums`.
2. Run the Sieve of Eratosthenes up to `maxVal` and collect all primes into a sorted array `primes`.
3. Initialize `prev = 0`.
4. For each `x` in `nums`:
   - Compute `gap = x - prev`. If `gap <= 0`, return `false`.
   - Binary search `primes` for the smallest index `lo` with `primes[lo] >= gap`.
   - If `lo > 0`, set `prev = x - primes[lo - 1]`; otherwise set `prev = x`.
5. Return `true`.

::tabs-start

```python
class Solution:
    def primeSubOperation(self, nums: List[int]) -> bool:
        max_val = max(nums)
        is_prime = [True] * (max_val + 1)
        is_prime[0] = is_prime[1] = False
        p = 2
        while p * p <= max_val:
            if is_prime[p]:
                for j in range(p * p, max_val + 1, p):
                    is_prime[j] = False
            p += 1

        primes = [i for i in range(2, max_val + 1) if is_prime[i]]

        prev = 0
        for x in nums:
            gap = x - prev
            if gap <= 0:
                return False
            lo, hi = 0, len(primes)
            while lo < hi:
                mid = (lo + hi) // 2
                if primes[mid] < gap:
                    lo = mid + 1
                else:
                    hi = mid
            prev = x - primes[lo - 1] if lo > 0 else x
        return True
```

```java
class Solution {
    public boolean primeSubOperation(int[] nums) {
        int maxVal = 0;
        for (int x : nums) {
            if (x > maxVal) maxVal = x;
        }

        boolean[] isPrime = new boolean[maxVal + 1];
        Arrays.fill(isPrime, true);
        isPrime[0] = false;
        isPrime[1] = false;
        for (int p = 2; p * p <= maxVal; p++) {
            if (isPrime[p]) {
                for (int j = p * p; j <= maxVal; j += p) {
                    isPrime[j] = false;
                }
            }
        }

        List<Integer> primes = new ArrayList<>();
        for (int i = 2; i <= maxVal; i++) {
            if (isPrime[i]) primes.add(i);
        }

        int prev = 0;
        for (int x : nums) {
            int gap = x - prev;
            if (gap <= 0) return false;
            int lo = 0, hi = primes.size();
            while (lo < hi) {
                int mid = lo + (hi - lo) / 2;
                if (primes.get(mid) < gap) {
                    lo = mid + 1;
                } else {
                    hi = mid;
                }
            }
            prev = lo > 0 ? x - primes.get(lo - 1) : x;
        }
        return true;
    }
}
```

```cpp
class Solution {
public:
    bool primeSubOperation(vector<int>& nums) {
        int maxVal = *max_element(nums.begin(), nums.end());
        vector<bool> isPrime(maxVal + 1, true);
        isPrime[0] = isPrime[1] = false;
        for (int p = 2; p * p <= maxVal; p++) {
            if (isPrime[p]) {
                for (int j = p * p; j <= maxVal; j += p) {
                    isPrime[j] = false;
                }
            }
        }

        vector<int> primes;
        for (int i = 2; i <= maxVal; i++) {
            if (isPrime[i]) primes.push_back(i);
        }

        int prev = 0;
        for (int x : nums) {
            int gap = x - prev;
            if (gap <= 0) return false;
            auto it = lower_bound(primes.begin(), primes.end(), gap);
            prev = (it != primes.begin()) ? x - *(it - 1) : x;
        }
        return true;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @return {boolean}
     */
    primeSubOperation(nums) {
        let maxVal = 0;
        for (const x of nums) {
            if (x > maxVal) maxVal = x;
        }

        const isPrime = Array(maxVal + 1).fill(true);
        isPrime[0] = isPrime[1] = false;
        for (let p = 2; p * p <= maxVal; p++) {
            if (isPrime[p]) {
                for (let j = p * p; j <= maxVal; j += p) {
                    isPrime[j] = false;
                }
            }
        }

        const primes = [];
        for (let i = 2; i <= maxVal; i++) {
            if (isPrime[i]) primes.push(i);
        }

        let prev = 0;
        for (const x of nums) {
            const gap = x - prev;
            if (gap <= 0) return false;
            let lo = 0,
                hi = primes.length;
            while (lo < hi) {
                const mid = (lo + hi) >> 1;
                if (primes[mid] < gap) {
                    lo = mid + 1;
                } else {
                    hi = mid;
                }
            }
            prev = lo > 0 ? x - primes[lo - 1] : x;
        }
        return true;
    }
}
```

```csharp
public class Solution {
    public bool PrimeSubOperation(int[] nums) {
        int maxVal = 0;
        foreach (int x in nums) {
            if (x > maxVal) maxVal = x;
        }

        bool[] isPrime = new bool[maxVal + 1];
        Array.Fill(isPrime, true);
        isPrime[0] = false;
        isPrime[1] = false;
        for (int p = 2; p * p <= maxVal; p++) {
            if (isPrime[p]) {
                for (int j = p * p; j <= maxVal; j += p) {
                    isPrime[j] = false;
                }
            }
        }

        List<int> primes = new List<int>();
        for (int i = 2; i <= maxVal; i++) {
            if (isPrime[i]) primes.Add(i);
        }

        int prev = 0;
        foreach (int x in nums) {
            int gap = x - prev;
            if (gap <= 0) return false;
            int lo = 0, hi = primes.Count;
            while (lo < hi) {
                int mid = lo + (hi - lo) / 2;
                if (primes[mid] < gap) {
                    lo = mid + 1;
                } else {
                    hi = mid;
                }
            }
            prev = lo > 0 ? x - primes[lo - 1] : x;
        }
        return true;
    }
}
```

```go
func primeSubOperation(nums []int) bool {
    maxVal := 0
    for _, x := range nums {
        if x > maxVal {
            maxVal = x
        }
    }

    isPrime := make([]bool, maxVal+1)
    for i := 2; i <= maxVal; i++ {
        isPrime[i] = true
    }
    for p := 2; p*p <= maxVal; p++ {
        if isPrime[p] {
            for j := p * p; j <= maxVal; j += p {
                isPrime[j] = false
            }
        }
    }

    primes := []int{}
    for i := 2; i <= maxVal; i++ {
        if isPrime[i] {
            primes = append(primes, i)
        }
    }

    prev := 0
    for _, x := range nums {
        gap := x - prev
        if gap <= 0 {
            return false
        }
        lo, hi := 0, len(primes)
        for lo < hi {
            mid := lo + (hi-lo)/2
            if primes[mid] < gap {
                lo = mid + 1
            } else {
                hi = mid
            }
        }
        if lo > 0 {
            prev = x - primes[lo-1]
        } else {
            prev = x
        }
    }
    return true
}
```

```kotlin
class Solution {
    fun primeSubOperation(nums: IntArray): Boolean {
        var maxVal = 0
        for (x in nums) {
            if (x > maxVal) maxVal = x
        }

        val isPrime = BooleanArray(maxVal + 1) { true }
        isPrime[0] = false
        isPrime[1] = false
        var p = 2
        while (p * p <= maxVal) {
            if (isPrime[p]) {
                var j = p * p
                while (j <= maxVal) {
                    isPrime[j] = false
                    j += p
                }
            }
            p++
        }

        val primes = mutableListOf<Int>()
        for (i in 2..maxVal) {
            if (isPrime[i]) primes.add(i)
        }

        var prev = 0
        for (x in nums) {
            val gap = x - prev
            if (gap <= 0) return false
            var lo = 0
            var hi = primes.size
            while (lo < hi) {
                val mid = lo + (hi - lo) / 2
                if (primes[mid] < gap) {
                    lo = mid + 1
                } else {
                    hi = mid
                }
            }
            prev = if (lo > 0) x - primes[lo - 1] else x
        }
        return true
    }
}
```

```swift
class Solution {
    func primeSubOperation(_ nums: [Int]) -> Bool {
        let maxVal = nums.max() ?? 0
        var isPrime = Array(repeating: true, count: maxVal + 1)
        isPrime[0] = false
        isPrime[1] = false
        var p = 2
        while p * p <= maxVal {
            if isPrime[p] {
                var j = p * p
                while j <= maxVal {
                    isPrime[j] = false
                    j += p
                }
            }
            p += 1
        }

        var primes = [Int]()
        if maxVal >= 2 {
            for i in 2...maxVal {
                if isPrime[i] { primes.append(i) }
            }
        }

        var prev = 0
        for x in nums {
            let gap = x - prev
            if gap <= 0 { return false }
            var lo = 0
            var hi = primes.count
            while lo < hi {
                let mid = lo + (hi - lo) / 2
                if primes[mid] < gap {
                    lo = mid + 1
                } else {
                    hi = mid
                }
            }
            prev = lo > 0 ? x - primes[lo - 1] : x
        }
        return true
    }
}
```

```rust
impl Solution {
    pub fn prime_sub_operation(nums: Vec<i32>) -> bool {
        let max_val = *nums.iter().max().unwrap() as usize;
        let mut is_prime = vec![true; max_val + 1];
        is_prime[0] = false;
        is_prime[1] = false;
        let mut p = 2;
        while p * p <= max_val {
            if is_prime[p] {
                for j in (p * p..=max_val).step_by(p) {
                    is_prime[j] = false;
                }
            }
            p += 1;
        }

        let mut primes = Vec::new();
        for i in 2..=max_val {
            if is_prime[i] {
                primes.push(i as i32);
            }
        }

        let mut prev = 0;
        for x in nums {
            let gap = x - prev;
            if gap <= 0 {
                return false;
            }
            let (mut lo, mut hi) = (0, primes.len());
            while lo < hi {
                let mid = lo + (hi - lo) / 2;
                if primes[mid] < gap {
                    lo = mid + 1;
                } else {
                    hi = mid;
                }
            }
            prev = if lo > 0 { x - primes[lo - 1] } else { x };
        }
        true
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @return {boolean}
     */
    primeSubOperation(nums: number[]): boolean {
        let maxVal = 0;
        for (const x of nums) {
            if (x > maxVal) maxVal = x;
        }

        const isPrime: boolean[] = Array(maxVal + 1).fill(true);
        isPrime[0] = isPrime[1] = false;
        for (let p = 2; p * p <= maxVal; p++) {
            if (isPrime[p]) {
                for (let j = p * p; j <= maxVal; j += p) {
                    isPrime[j] = false;
                }
            }
        }

        const primes: number[] = [];
        for (let i = 2; i <= maxVal; i++) {
            if (isPrime[i]) primes.push(i);
        }

        let prev = 0;
        for (const x of nums) {
            const gap = x - prev;
            if (gap <= 0) return false;
            let lo = 0,
                hi = primes.length;
            while (lo < hi) {
                const mid = (lo + hi) >> 1;
                if (primes[mid] < gap) {
                    lo = mid + 1;
                } else {
                    hi = mid;
                }
            }
            prev = lo > 0 ? x - primes[lo - 1] : x;
        }
        return true;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(M \log \log M + n \log M)$
- Space complexity: $O(M)$

> Where $n$ is the length of `nums` and $M$ is the maximum value in `nums`.

---

## 3. Sieve of Eratosthenes + Prefix Max Prime

### Intuition

We can eliminate even the binary search per element by building a direct lookup array `largestPrime` of size `maxVal + 1`, where `largestPrime[v]` stores the largest prime $\le v$ (or `0` when $v < 2$).

With this table in place, finding the largest prime strictly less than `gap = x - prev` is a single $O(1)$ lookup: `largestPrime[gap - 1]`. Subtracting that value from `x` updates `prev` immediately.

### Algorithm

1. Find `maxVal`, the maximum value in `nums`.
2. Run the Sieve of Eratosthenes up to `maxVal` to mark all primes in `isPrime`.
3. Build `largestPrime` where `largestPrime[v] = v` if `isPrime[v]` is `true`, and `largestPrime[v - 1]` otherwise.
4. Initialize `prev = 0`.
5. For each `x` in `nums`:
   - Compute `gap = x - prev`. If `gap <= 0`, return `false`.
   - Update `prev = x - largestPrime[gap - 1]`.
6. Return `true`.

::tabs-start

```python
class Solution:
    def primeSubOperation(self, nums: List[int]) -> bool:
        max_val = max(nums)
        is_prime = [True] * (max_val + 1)
        is_prime[0] = is_prime[1] = False
        p = 2
        while p * p <= max_val:
            if is_prime[p]:
                for j in range(p * p, max_val + 1, p):
                    is_prime[j] = False
            p += 1

        largest_prime = [0] * (max_val + 1)
        for v in range(2, max_val + 1):
            largest_prime[v] = v if is_prime[v] else largest_prime[v - 1]

        prev = 0
        for x in nums:
            gap = x - prev
            if gap <= 0:
                return False
            prev = x - largest_prime[gap - 1]
        return True
```

```java
class Solution {
    public boolean primeSubOperation(int[] nums) {
        int maxVal = 0;
        for (int x : nums) {
            if (x > maxVal) maxVal = x;
        }

        boolean[] isPrime = new boolean[maxVal + 1];
        Arrays.fill(isPrime, true);
        isPrime[0] = false;
        isPrime[1] = false;
        for (int p = 2; p * p <= maxVal; p++) {
            if (isPrime[p]) {
                for (int j = p * p; j <= maxVal; j += p) {
                    isPrime[j] = false;
                }
            }
        }

        int[] largestPrime = new int[maxVal + 1];
        for (int v = 2; v <= maxVal; v++) {
            largestPrime[v] = isPrime[v] ? v : largestPrime[v - 1];
        }

        int prev = 0;
        for (int x : nums) {
            int gap = x - prev;
            if (gap <= 0) return false;
            prev = x - largestPrime[gap - 1];
        }
        return true;
    }
}
```

```cpp
class Solution {
public:
    bool primeSubOperation(vector<int>& nums) {
        int maxVal = *max_element(nums.begin(), nums.end());
        vector<bool> isPrime(maxVal + 1, true);
        isPrime[0] = isPrime[1] = false;
        for (int p = 2; p * p <= maxVal; p++) {
            if (isPrime[p]) {
                for (int j = p * p; j <= maxVal; j += p) {
                    isPrime[j] = false;
                }
            }
        }

        vector<int> largestPrime(maxVal + 1, 0);
        for (int v = 2; v <= maxVal; v++) {
            largestPrime[v] = isPrime[v] ? v : largestPrime[v - 1];
        }

        int prev = 0;
        for (int x : nums) {
            int gap = x - prev;
            if (gap <= 0) return false;
            prev = x - largestPrime[gap - 1];
        }
        return true;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @return {boolean}
     */
    primeSubOperation(nums) {
        let maxVal = 0;
        for (const x of nums) {
            if (x > maxVal) maxVal = x;
        }

        const isPrime = Array(maxVal + 1).fill(true);
        isPrime[0] = isPrime[1] = false;
        for (let p = 2; p * p <= maxVal; p++) {
            if (isPrime[p]) {
                for (let j = p * p; j <= maxVal; j += p) {
                    isPrime[j] = false;
                }
            }
        }

        const largestPrime = Array(maxVal + 1).fill(0);
        for (let v = 2; v <= maxVal; v++) {
            largestPrime[v] = isPrime[v] ? v : largestPrime[v - 1];
        }

        let prev = 0;
        for (const x of nums) {
            const gap = x - prev;
            if (gap <= 0) return false;
            prev = x - largestPrime[gap - 1];
        }
        return true;
    }
}
```

```csharp
public class Solution {
    public bool PrimeSubOperation(int[] nums) {
        int maxVal = 0;
        foreach (int x in nums) {
            if (x > maxVal) maxVal = x;
        }

        bool[] isPrime = new bool[maxVal + 1];
        Array.Fill(isPrime, true);
        isPrime[0] = false;
        isPrime[1] = false;
        for (int p = 2; p * p <= maxVal; p++) {
            if (isPrime[p]) {
                for (int j = p * p; j <= maxVal; j += p) {
                    isPrime[j] = false;
                }
            }
        }

        int[] largestPrime = new int[maxVal + 1];
        for (int v = 2; v <= maxVal; v++) {
            largestPrime[v] = isPrime[v] ? v : largestPrime[v - 1];
        }

        int prev = 0;
        foreach (int x in nums) {
            int gap = x - prev;
            if (gap <= 0) return false;
            prev = x - largestPrime[gap - 1];
        }
        return true;
    }
}
```

```go
func primeSubOperation(nums []int) bool {
    maxVal := 0
    for _, x := range nums {
        if x > maxVal {
            maxVal = x
        }
    }

    isPrime := make([]bool, maxVal+1)
    for i := 2; i <= maxVal; i++ {
        isPrime[i] = true
    }
    for p := 2; p*p <= maxVal; p++ {
        if isPrime[p] {
            for j := p * p; j <= maxVal; j += p {
                isPrime[j] = false
            }
        }
    }

    largestPrime := make([]int, maxVal+1)
    for v := 2; v <= maxVal; v++ {
        if isPrime[v] {
            largestPrime[v] = v
        } else {
            largestPrime[v] = largestPrime[v-1]
        }
    }

    prev := 0
    for _, x := range nums {
        gap := x - prev
        if gap <= 0 {
            return false
        }
        prev = x - largestPrime[gap-1]
    }
    return true
}
```

```kotlin
class Solution {
    fun primeSubOperation(nums: IntArray): Boolean {
        var maxVal = 0
        for (x in nums) {
            if (x > maxVal) maxVal = x
        }

        val isPrime = BooleanArray(maxVal + 1) { true }
        isPrime[0] = false
        isPrime[1] = false
        var p = 2
        while (p * p <= maxVal) {
            if (isPrime[p]) {
                var j = p * p
                while (j <= maxVal) {
                    isPrime[j] = false
                    j += p
                }
            }
            p++
        }

        val largestPrime = IntArray(maxVal + 1)
        for (v in 2..maxVal) {
            largestPrime[v] = if (isPrime[v]) v else largestPrime[v - 1]
        }

        var prev = 0
        for (x in nums) {
            val gap = x - prev
            if (gap <= 0) return false
            prev = x - largestPrime[gap - 1]
        }
        return true
    }
}
```

```swift
class Solution {
    func primeSubOperation(_ nums: [Int]) -> Bool {
        let maxVal = nums.max() ?? 0
        var isPrime = Array(repeating: true, count: maxVal + 1)
        isPrime[0] = false
        isPrime[1] = false
        var p = 2
        while p * p <= maxVal {
            if isPrime[p] {
                var j = p * p
                while j <= maxVal {
                    isPrime[j] = false
                    j += p
                }
            }
            p += 1
        }

        var largestPrime = Array(repeating: 0, count: maxVal + 1)
        if maxVal >= 2 {
            for v in 2...maxVal {
                largestPrime[v] = isPrime[v] ? v : largestPrime[v - 1]
            }
        }

        var prev = 0
        for x in nums {
            let gap = x - prev
            if gap <= 0 { return false }
            prev = x - largestPrime[gap - 1]
        }
        return true
    }
}
```

```rust
impl Solution {
    pub fn prime_sub_operation(nums: Vec<i32>) -> bool {
        let max_val = *nums.iter().max().unwrap() as usize;
        let mut is_prime = vec![true; max_val + 1];
        is_prime[0] = false;
        is_prime[1] = false;
        let mut p = 2;
        while p * p <= max_val {
            if is_prime[p] {
                for j in (p * p..=max_val).step_by(p) {
                    is_prime[j] = false;
                }
            }
            p += 1;
        }

        let mut largest_prime = vec![0; max_val + 1];
        for v in 2..=max_val {
            largest_prime[v] = if is_prime[v] {
                v as i32
            } else {
                largest_prime[v - 1]
            };
        }

        let mut prev = 0;
        for x in nums {
            let gap = x - prev;
            if gap <= 0 {
                return false;
            }
            prev = x - largest_prime[(gap - 1) as usize];
        }
        true
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @return {boolean}
     */
    primeSubOperation(nums: number[]): boolean {
        let maxVal = 0;
        for (const x of nums) {
            if (x > maxVal) maxVal = x;
        }

        const isPrime: boolean[] = Array(maxVal + 1).fill(true);
        isPrime[0] = isPrime[1] = false;
        for (let p = 2; p * p <= maxVal; p++) {
            if (isPrime[p]) {
                for (let j = p * p; j <= maxVal; j += p) {
                    isPrime[j] = false;
                }
            }
        }

        const largestPrime: number[] = Array(maxVal + 1).fill(0);
        for (let v = 2; v <= maxVal; v++) {
            largestPrime[v] = isPrime[v] ? v : largestPrime[v - 1];
        }

        let prev = 0;
        for (const x of nums) {
            const gap = x - prev;
            if (gap <= 0) return false;
            prev = x - largestPrime[gap - 1];
        }
        return true;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(M \log \log M + n)$
- Space complexity: $O(M)$

> Where $n$ is the length of `nums` and $M$ is the maximum value in `nums`.

---

## Common Pitfalls

### Allowing `p == x - prev` Instead of `p < x - prev`

Subtracting a prime equal to `x - prev` sets the new value to `prev`, which violates the **strictly increasing** requirement (and when `prev == 0`, subtracting `p == x` violates the rule that `p` must be strictly smaller than `x`). Always look up `largestPrime[gap - 1]` (or search strictly below `gap`).

### Forgetting That Leaving an Element Unchanged Is Allowed

When `gap` is `1` or `2`, no prime is strictly smaller than `gap`, so no subtraction can occur—but that does **not** mean the array fails. As long as `x > prev`, leaving `x` unchanged is completely valid; only when `x <= prev` should you return `false`.

### Skipping Subtraction on Elements Already Greater Than `prev`

A common mistake is only subtracting from `nums[i]` when `nums[i] <= nums[i - 1]`. Reducing earlier elements (like turning `[3, 3]` into `[1, 3]`) is often required so that later elements have room to remain strictly increasing.
