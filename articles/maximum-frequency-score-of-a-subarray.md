## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Sliding Window** - Maintaining a fixed-size window by adding one element on the right and removing one on the left
- **Hash Maps** - Tracking how often each value occurs in the current window
- **Modular Arithmetic** - Keeping sums and products reduced modulo $10^9 + 7$, and why a larger raw value can have a smaller remainder
- **Fast Exponentiation** - Computing $x^f \bmod p$ in $O(\log f)$ time

---

## 1. Brute Force

### Intuition

The most direct idea is to follow the definition. For every window of exactly `k` elements, count how many times each distinct value appears, raise each value to its frequency modulo $10^9 + 7$, add those up, and keep the best result. The score is compared after the modulo, so we take the maximum of the reduced values.

This rebuilds the frequency table for every window, so it is slow for large inputs, but it makes the scoring rule concrete.

### Algorithm

1. Set `res = 0`.
2. For each start index `i` from `0` to `n - k`:
    - Count the frequency of every value in `nums[i : i + k]`.
    - Compute `score` as the sum of `value^freq` modulo $10^9 + 7$ over the distinct values, using fast exponentiation.
    - Update `res = max(res, score)`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def maxFrequencyScore(self, nums: List[int], k: int) -> int:
        MOD = 10**9 + 7
        res = 0

        for i in range(len(nums) - k + 1):
            freq = Counter(nums[i : i + k])
            score = 0
            for x, f in freq.items():
                score = (score + pow(x, f, MOD)) % MOD
            res = max(res, score)

        return res
```

```java
public class Solution {
    private static final long MOD = 1_000_000_007L;

    public int maxFrequencyScore(int[] nums, int k) {
        long res = 0;

        for (int i = 0; i + k <= nums.length; i++) {
            Map<Integer, Integer> freq = new HashMap<>();
            for (int j = i; j < i + k; j++) {
                freq.merge(nums[j], 1, Integer::sum);
            }
            long score = 0;
            for (Map.Entry<Integer, Integer> e : freq.entrySet()) {
                score = (score + power(e.getKey(), e.getValue())) % MOD;
            }
            res = Math.max(res, score);
        }

        return (int) res;
    }

    private long power(long base, int exp) {
        long result = 1;
        base %= MOD;
        while (exp > 0) {
            if ((exp & 1) == 1) {
                result = result * base % MOD;
            }
            base = base * base % MOD;
            exp >>= 1;
        }
        return result;
    }
}
```

```cpp
class Solution {
public:
    int maxFrequencyScore(vector<int>& nums, int k) {
        long long res = 0;

        for (int i = 0; i + k <= (int)nums.size(); i++) {
            unordered_map<int, int> freq;
            for (int j = i; j < i + k; j++) {
                freq[nums[j]]++;
            }
            long long score = 0;
            for (auto& [x, f] : freq) {
                score = (score + power(x, f)) % MOD;
            }
            res = max(res, score);
        }

        return (int)res;
    }

private:
    static constexpr long long MOD = 1000000007LL;

    long long power(long long base, int exp) {
        long long result = 1;
        base %= MOD;
        while (exp > 0) {
            if (exp & 1) {
                result = result * base % MOD;
            }
            base = base * base % MOD;
            exp >>= 1;
        }
        return result;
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
    maxFrequencyScore(nums, k) {
        const MOD = 1000000007n;

        const power = (base, exp) => {
            let result = 1n;
            let b = BigInt(base) % MOD;
            while (exp > 0) {
                if (exp & 1) {
                    result = (result * b) % MOD;
                }
                b = (b * b) % MOD;
                exp >>= 1;
            }
            return Number(result);
        };

        let res = 0;
        for (let i = 0; i + k <= nums.length; i++) {
            const freq = new Map();
            for (let j = i; j < i + k; j++) {
                freq.set(nums[j], (freq.get(nums[j]) || 0) + 1);
            }
            let score = 0;
            for (const [x, f] of freq) {
                score = (score + power(x, f)) % 1000000007;
            }
            res = Math.max(res, score);
        }

        return res;
    }
}
```

```csharp
public class Solution {
    private const long MOD = 1_000_000_007L;

    public int MaxFrequencyScore(int[] nums, int k) {
        long res = 0;

        for (int i = 0; i + k <= nums.Length; i++) {
            var freq = new Dictionary<int, int>();
            for (int j = i; j < i + k; j++) {
                freq[nums[j]] = freq.GetValueOrDefault(nums[j], 0) + 1;
            }
            long score = 0;
            foreach (var entry in freq) {
                score = (score + Power(entry.Key, entry.Value)) % MOD;
            }
            res = Math.Max(res, score);
        }

        return (int)res;
    }

    private long Power(long b, int exp) {
        long result = 1;
        b %= MOD;
        while (exp > 0) {
            if ((exp & 1) == 1) {
                result = result * b % MOD;
            }
            b = b * b % MOD;
            exp >>= 1;
        }
        return result;
    }
}
```

```go
func maxFrequencyScore(nums []int, k int) int {
    const MOD = 1000000007

    power := func(base, exp int) int {
        result := 1
        base %= MOD
        for exp > 0 {
            if exp&1 == 1 {
                result = result * base % MOD
            }
            base = base * base % MOD
            exp >>= 1
        }
        return result
    }

    res := 0
    for i := 0; i+k <= len(nums); i++ {
        freq := make(map[int]int)
        for j := i; j < i+k; j++ {
            freq[nums[j]]++
        }
        score := 0
        for x, f := range freq {
            score = (score + power(x, f)) % MOD
        }
        res = max(res, score)
    }

    return res
}
```

```kotlin
class Solution {
    private val MOD = 1_000_000_007L

    fun maxFrequencyScore(nums: IntArray, k: Int): Int {
        var res = 0L

        for (i in 0..nums.size - k) {
            val freq = HashMap<Int, Int>()
            for (j in i until i + k) {
                freq[nums[j]] = freq.getOrDefault(nums[j], 0) + 1
            }
            var score = 0L
            for ((x, f) in freq) {
                score = (score + power(x.toLong(), f)) % MOD
            }
            res = maxOf(res, score)
        }

        return res.toInt()
    }

    private fun power(base: Long, exp: Int): Long {
        var result = 1L
        var b = base % MOD
        var e = exp
        while (e > 0) {
            if (e and 1 == 1) {
                result = result * b % MOD
            }
            b = b * b % MOD
            e = e shr 1
        }
        return result
    }
}
```

```swift
class Solution {
    func maxFrequencyScore(_ nums: [Int], _ k: Int) -> Int {
        let MOD = 1_000_000_007

        func power(_ base: Int, _ exp: Int) -> Int {
            var result = 1
            var b = base % MOD
            var e = exp
            while e > 0 {
                if e & 1 == 1 {
                    result = result * b % MOD
                }
                b = b * b % MOD
                e >>= 1
            }
            return result
        }

        var res = 0
        for i in 0...(nums.count - k) {
            var freq = [Int: Int]()
            for j in i..<(i + k) {
                freq[nums[j], default: 0] += 1
            }
            var score = 0
            for (x, f) in freq {
                score = (score + power(x, f)) % MOD
            }
            res = max(res, score)
        }

        return res
    }
}
```

```rust
use std::collections::HashMap;

impl Solution {
    pub fn max_frequency_score(nums: Vec<i32>, k: i32) -> i32 {
        const MOD: i64 = 1_000_000_007;
        let k = k as usize;
        let mut res = 0i64;

        for i in 0..=nums.len() - k {
            let mut freq: HashMap<i32, u32> = HashMap::new();
            for &x in &nums[i..i + k] {
                *freq.entry(x).or_insert(0) += 1;
            }
            let mut score = 0i64;
            for (&x, &f) in &freq {
                score = (score + Self::power(x as i64, f)) % MOD;
            }
            res = res.max(score);
        }

        res as i32
    }

    fn power(base: i64, mut exp: u32) -> i64 {
        const MOD: i64 = 1_000_000_007;
        let mut result = 1i64;
        let mut b = base % MOD;
        while exp > 0 {
            if exp & 1 == 1 {
                result = result * b % MOD;
            }
            b = b * b % MOD;
            exp >>= 1;
        }
        result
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
    maxFrequencyScore(nums: number[], k: number): number {
        const MOD = 1000000007n;

        const power = (base: number, exp: number): number => {
            let result = 1n;
            let b = BigInt(base) % MOD;
            while (exp > 0) {
                if (exp & 1) {
                    result = (result * b) % MOD;
                }
                b = (b * b) % MOD;
                exp >>= 1;
            }
            return Number(result);
        };

        let res = 0;
        for (let i = 0; i + k <= nums.length; i++) {
            const freq = new Map<number, number>();
            for (let j = i; j < i + k; j++) {
                freq.set(nums[j], (freq.get(nums[j]) || 0) + 1);
            }
            let score = 0;
            for (const [x, f] of freq) {
                score = (score + power(x, f)) % 1000000007;
            }
            res = Math.max(res, score);
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot k \cdot \log k)$
- Space complexity: $O(k)$

> Where $n$ is the length of `nums` and $k$ is the window size.

---

## 2. Sliding Window + Fast Exponentiation

### Intuition

Adjacent windows share `k - 1` elements, so there is no reason to rebuild everything. Keep a frequency map for the current window and the current `score`. When one element enters or leaves, only that value's term changes:

- Adding `x` when it currently appears `c` times changes its term from `x^c` to `x^(c+1)` (from nothing, `0`, to `x` when `c = 0`).
- Removing `x` when it appears `c` times changes its term from `x^c` to `x^(c-1)` (to nothing when `c = 1`).

We recompute the two powers with fast exponentiation, so each update costs $O(\log k)$ and no modular inverse is needed. All adjustments are done modulo $10^9 + 7$, adding the modulus back before taking the remainder so the score never goes negative.

### Algorithm

1. Initialize an empty frequency map `cnt`, `score = 0` and `res = 0`.
2. For each index `i` from `0` to `n - 1`:
    - Add `nums[i]`: let `c = cnt[x]`, subtract the old term (`x^c`, or `0` if `c = 0`), add `x^(c + 1)`, then increment `cnt[x]`.
    - If `i >= k`, remove `y = nums[i - k]`: let `c = cnt[y]`, subtract `y^c`, add `y^(c - 1)` (or `0` if `c = 1`), then decrement `cnt[y]`.
    - If `i >= k - 1`, update `res = max(res, score)`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def maxFrequencyScore(self, nums: List[int], k: int) -> int:
        MOD = 10**9 + 7
        cnt = defaultdict(int)
        score = 0
        res = 0

        for i, x in enumerate(nums):
            c = cnt[x]
            old = pow(x, c, MOD) if c else 0
            score = (score - old + pow(x, c + 1, MOD)) % MOD
            cnt[x] += 1

            if i >= k:
                y = nums[i - k]
                c = cnt[y]
                new = pow(y, c - 1, MOD) if c > 1 else 0
                score = (score - pow(y, c, MOD) + new) % MOD
                cnt[y] -= 1

            if i >= k - 1:
                res = max(res, score)

        return res
```

```java
public class Solution {
    private static final long MOD = 1_000_000_007L;

    public int maxFrequencyScore(int[] nums, int k) {
        Map<Integer, Integer> cnt = new HashMap<>();
        long score = 0;
        long res = 0;

        for (int i = 0; i < nums.length; i++) {
            int x = nums[i];
            int c = cnt.getOrDefault(x, 0);
            long old = c > 0 ? power(x, c) : 0;
            score = ((score - old + power(x, c + 1)) % MOD + MOD) % MOD;
            cnt.put(x, c + 1);

            if (i >= k) {
                int y = nums[i - k];
                int d = cnt.get(y);
                long updated = d > 1 ? power(y, d - 1) : 0;
                score = ((score - power(y, d) + updated) % MOD + MOD) % MOD;
                cnt.put(y, d - 1);
            }

            if (i >= k - 1) {
                res = Math.max(res, score);
            }
        }

        return (int) res;
    }

    private long power(long base, int exp) {
        long result = 1;
        base %= MOD;
        while (exp > 0) {
            if ((exp & 1) == 1) {
                result = result * base % MOD;
            }
            base = base * base % MOD;
            exp >>= 1;
        }
        return result;
    }
}
```

```cpp
class Solution {
public:
    int maxFrequencyScore(vector<int>& nums, int k) {
        unordered_map<int, int> cnt;
        long long score = 0, res = 0;

        for (int i = 0; i < (int)nums.size(); i++) {
            int x = nums[i];
            int c = cnt[x];
            long long old = c > 0 ? power(x, c) : 0;
            score = ((score - old + power(x, c + 1)) % MOD + MOD) % MOD;
            cnt[x]++;

            if (i >= k) {
                int y = nums[i - k];
                int d = cnt[y];
                long long updated = d > 1 ? power(y, d - 1) : 0;
                score = ((score - power(y, d) + updated) % MOD + MOD) % MOD;
                cnt[y]--;
            }

            if (i >= k - 1) {
                res = max(res, score);
            }
        }

        return (int)res;
    }

private:
    static constexpr long long MOD = 1000000007LL;

    long long power(long long base, int exp) {
        long long result = 1;
        base %= MOD;
        while (exp > 0) {
            if (exp & 1) {
                result = result * base % MOD;
            }
            base = base * base % MOD;
            exp >>= 1;
        }
        return result;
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
    maxFrequencyScore(nums, k) {
        const MOD = 1000000007;
        const BIG = 1000000007n;

        const power = (base, exp) => {
            let result = 1n;
            let b = BigInt(base) % BIG;
            while (exp > 0) {
                if (exp & 1) {
                    result = (result * b) % BIG;
                }
                b = (b * b) % BIG;
                exp >>= 1;
            }
            return Number(result);
        };

        const cnt = new Map();
        let score = 0;
        let res = 0;

        for (let i = 0; i < nums.length; i++) {
            const x = nums[i];
            const c = cnt.get(x) || 0;
            const old = c > 0 ? power(x, c) : 0;
            score = (((score - old + power(x, c + 1)) % MOD) + MOD) % MOD;
            cnt.set(x, c + 1);

            if (i >= k) {
                const y = nums[i - k];
                const d = cnt.get(y);
                const updated = d > 1 ? power(y, d - 1) : 0;
                score = (((score - power(y, d) + updated) % MOD) + MOD) % MOD;
                cnt.set(y, d - 1);
            }

            if (i >= k - 1) {
                res = Math.max(res, score);
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    private const long MOD = 1_000_000_007L;

    public int MaxFrequencyScore(int[] nums, int k) {
        var cnt = new Dictionary<int, int>();
        long score = 0, res = 0;

        for (int i = 0; i < nums.Length; i++) {
            int x = nums[i];
            int c = cnt.GetValueOrDefault(x, 0);
            long old = c > 0 ? Power(x, c) : 0;
            score = ((score - old + Power(x, c + 1)) % MOD + MOD) % MOD;
            cnt[x] = c + 1;

            if (i >= k) {
                int y = nums[i - k];
                int d = cnt[y];
                long updated = d > 1 ? Power(y, d - 1) : 0;
                score = ((score - Power(y, d) + updated) % MOD + MOD) % MOD;
                cnt[y] = d - 1;
            }

            if (i >= k - 1) {
                res = Math.Max(res, score);
            }
        }

        return (int)res;
    }

    private long Power(long b, int exp) {
        long result = 1;
        b %= MOD;
        while (exp > 0) {
            if ((exp & 1) == 1) {
                result = result * b % MOD;
            }
            b = b * b % MOD;
            exp >>= 1;
        }
        return result;
    }
}
```

```go
func maxFrequencyScore(nums []int, k int) int {
    const MOD = 1000000007

    power := func(base, exp int) int {
        result := 1
        base %= MOD
        for exp > 0 {
            if exp&1 == 1 {
                result = result * base % MOD
            }
            base = base * base % MOD
            exp >>= 1
        }
        return result
    }

    cnt := make(map[int]int)
    score, res := 0, 0

    for i, x := range nums {
        c := cnt[x]
        old := 0
        if c > 0 {
            old = power(x, c)
        }
        score = ((score-old+power(x, c+1))%MOD + MOD) % MOD
        cnt[x]++

        if i >= k {
            y := nums[i-k]
            d := cnt[y]
            updated := 0
            if d > 1 {
                updated = power(y, d-1)
            }
            score = ((score-power(y, d)+updated)%MOD + MOD) % MOD
            cnt[y]--
        }

        if i >= k-1 {
            res = max(res, score)
        }
    }

    return res
}
```

```kotlin
class Solution {
    private val MOD = 1_000_000_007L

    fun maxFrequencyScore(nums: IntArray, k: Int): Int {
        val cnt = HashMap<Int, Int>()
        var score = 0L
        var res = 0L

        for (i in nums.indices) {
            val x = nums[i]
            val c = cnt.getOrDefault(x, 0)
            val old = if (c > 0) power(x.toLong(), c) else 0L
            score = ((score - old + power(x.toLong(), c + 1)) % MOD + MOD) % MOD
            cnt[x] = c + 1

            if (i >= k) {
                val y = nums[i - k]
                val d = cnt[y]!!
                val updated = if (d > 1) power(y.toLong(), d - 1) else 0L
                score = ((score - power(y.toLong(), d) + updated) % MOD + MOD) % MOD
                cnt[y] = d - 1
            }

            if (i >= k - 1) {
                res = maxOf(res, score)
            }
        }

        return res.toInt()
    }

    private fun power(base: Long, exp: Int): Long {
        var result = 1L
        var b = base % MOD
        var e = exp
        while (e > 0) {
            if (e and 1 == 1) {
                result = result * b % MOD
            }
            b = b * b % MOD
            e = e shr 1
        }
        return result
    }
}
```

```swift
class Solution {
    func maxFrequencyScore(_ nums: [Int], _ k: Int) -> Int {
        let MOD = 1_000_000_007

        func power(_ base: Int, _ exp: Int) -> Int {
            var result = 1
            var b = base % MOD
            var e = exp
            while e > 0 {
                if e & 1 == 1 {
                    result = result * b % MOD
                }
                b = b * b % MOD
                e >>= 1
            }
            return result
        }

        var cnt = [Int: Int]()
        var score = 0
        var res = 0

        for i in 0..<nums.count {
            let x = nums[i]
            let c = cnt[x, default: 0]
            let old = c > 0 ? power(x, c) : 0
            score = ((score - old + power(x, c + 1)) % MOD + MOD) % MOD
            cnt[x] = c + 1

            if i >= k {
                let y = nums[i - k]
                let d = cnt[y, default: 0]
                let updated = d > 1 ? power(y, d - 1) : 0
                score = ((score - power(y, d) + updated) % MOD + MOD) % MOD
                cnt[y] = d - 1
            }

            if i >= k - 1 {
                res = max(res, score)
            }
        }

        return res
    }
}
```

```rust
use std::collections::HashMap;

impl Solution {
    pub fn max_frequency_score(nums: Vec<i32>, k: i32) -> i32 {
        const MOD: i64 = 1_000_000_007;
        let k = k as usize;
        let mut cnt: HashMap<i32, u32> = HashMap::new();
        let mut score = 0i64;
        let mut res = 0i64;

        for i in 0..nums.len() {
            let x = nums[i];
            let c = *cnt.get(&x).unwrap_or(&0);
            let old = if c > 0 { Self::power(x as i64, c) } else { 0 };
            score = ((score - old + Self::power(x as i64, c + 1)) % MOD + MOD) % MOD;
            cnt.insert(x, c + 1);

            if i >= k {
                let y = nums[i - k];
                let d = cnt[&y];
                let updated = if d > 1 { Self::power(y as i64, d - 1) } else { 0 };
                score = ((score - Self::power(y as i64, d) + updated) % MOD + MOD) % MOD;
                cnt.insert(y, d - 1);
            }

            if i + 1 >= k {
                res = res.max(score);
            }
        }

        res as i32
    }

    fn power(base: i64, mut exp: u32) -> i64 {
        const MOD: i64 = 1_000_000_007;
        let mut result = 1i64;
        let mut b = base % MOD;
        while exp > 0 {
            if exp & 1 == 1 {
                result = result * b % MOD;
            }
            b = b * b % MOD;
            exp >>= 1;
        }
        result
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
    maxFrequencyScore(nums: number[], k: number): number {
        const MOD = 1000000007;
        const BIG = 1000000007n;

        const power = (base: number, exp: number): number => {
            let result = 1n;
            let b = BigInt(base) % BIG;
            while (exp > 0) {
                if (exp & 1) {
                    result = (result * b) % BIG;
                }
                b = (b * b) % BIG;
                exp >>= 1;
            }
            return Number(result);
        };

        const cnt = new Map<number, number>();
        let score = 0;
        let res = 0;

        for (let i = 0; i < nums.length; i++) {
            const x = nums[i];
            const c = cnt.get(x) || 0;
            const old = c > 0 ? power(x, c) : 0;
            score = (((score - old + power(x, c + 1)) % MOD) + MOD) % MOD;
            cnt.set(x, c + 1);

            if (i >= k) {
                const y = nums[i - k];
                const d = cnt.get(y)!;
                const updated = d > 1 ? power(y, d - 1) : 0;
                score = (((score - power(y, d) + updated) % MOD) + MOD) % MOD;
                cnt.set(y, d - 1);
            }

            if (i >= k - 1) {
                res = Math.max(res, score);
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log k)$
- Space complexity: $O(n)$

> Where $n$ is the length of `nums` and $k$ is the window size. Counts that drop to zero stay in the map, so it can grow to the number of distinct values in `nums`.

---

## 3. Sliding Window + Stacks of Powers

### Intuition

The only reason the previous approach needs fast exponentiation is that a frequency change multiplies or divides a term by `x`, and division modulo a prime is awkward. We can avoid both by remembering every power we pass through.

For each value `x`, keep a stack whose `t`-th entry is `x^t mod p`. Adding another copy of `x` pushes `top * x mod p` (or `x` onto an empty stack), and the score changes by `new top - old top`. Removing a copy pops the stack, and the score changes by `new top - popped value`, where an empty stack counts as `0`. All copies of a value are identical, so it does not matter which one leaves: the top of the stack is always `x^c` for the current count `c`, and popping it exposes `x^(c - 1)`. Every update is $O(1)$.

### Algorithm

1. Keep a map from each value to its stack of powers, plus `score = 0` and `res = 0`.
2. For each index `i` with `x = nums[i]`:
    - Let `prev` be the top of `x`'s stack (`0` if empty) and push `x` if the stack was empty, otherwise `prev * x mod p`.
    - Update `score = (score - prev + newTop) mod p`.
    - If `i >= k`, let `y = nums[i - k]`. Pop the top of `y`'s stack and update `score = (score - popped + newTop) mod p`, using `0` as `newTop` if the stack is now empty.
    - If `i >= k - 1`, update `res = max(res, score)`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def maxFrequencyScore(self, nums: List[int], k: int) -> int:
        MOD = 10**9 + 7
        powers = defaultdict(list)
        score = 0
        res = 0
        for i, x in enumerate(nums):
            stack = powers[x]
            prev = stack[-1] if stack else 0
            stack.append(prev * x % MOD if stack else x)
            score = (score - prev + stack[-1]) % MOD
            if i >= k:
                stack = powers[nums[i - k]]
                top = stack.pop()
                score = (score - top + (stack[-1] if stack else 0)) % MOD
            if i >= k - 1:
                res = max(res, score)
        return res
```

```java
public class Solution {
    public int maxFrequencyScore(int[] nums, int k) {
        final long MOD = 1_000_000_007L;
        Map<Integer, List<Long>> powers = new HashMap<>();
        long score = 0;
        long res = 0;

        for (int i = 0; i < nums.length; i++) {
            int x = nums[i];
            List<Long> stack = powers.computeIfAbsent(x, key -> new ArrayList<>());
            long prev = stack.isEmpty() ? 0 : stack.get(stack.size() - 1);
            long cur = stack.isEmpty() ? x : prev * x % MOD;
            stack.add(cur);
            score = ((score - prev + cur) % MOD + MOD) % MOD;

            if (i >= k) {
                List<Long> old = powers.get(nums[i - k]);
                long top = old.remove(old.size() - 1);
                long below = old.isEmpty() ? 0 : old.get(old.size() - 1);
                score = ((score - top + below) % MOD + MOD) % MOD;
            }

            if (i >= k - 1) {
                res = Math.max(res, score);
            }
        }

        return (int) res;
    }
}
```

```cpp
class Solution {
public:
    int maxFrequencyScore(vector<int>& nums, int k) {
        const long long MOD = 1000000007LL;
        unordered_map<int, vector<long long>> powers;
        long long score = 0, res = 0;

        for (int i = 0; i < (int)nums.size(); i++) {
            int x = nums[i];
            vector<long long>& stack = powers[x];
            long long prev = stack.empty() ? 0 : stack.back();
            long long cur = stack.empty() ? x : prev * x % MOD;
            stack.push_back(cur);
            score = ((score - prev + cur) % MOD + MOD) % MOD;

            if (i >= k) {
                vector<long long>& old = powers[nums[i - k]];
                long long top = old.back();
                old.pop_back();
                long long below = old.empty() ? 0 : old.back();
                score = ((score - top + below) % MOD + MOD) % MOD;
            }

            if (i >= k - 1) {
                res = max(res, score);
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
    maxFrequencyScore(nums, k) {
        const MOD = 1000000007;
        const powers = new Map();
        let score = 0;
        let res = 0;

        for (let i = 0; i < nums.length; i++) {
            const x = nums[i];
            if (!powers.has(x)) {
                powers.set(x, []);
            }
            const stack = powers.get(x);
            const prev = stack.length ? stack[stack.length - 1] : 0;
            const cur = stack.length ? (prev * x) % MOD : x;
            stack.push(cur);
            score = (((score - prev + cur) % MOD) + MOD) % MOD;

            if (i >= k) {
                const old = powers.get(nums[i - k]);
                const top = old.pop();
                const below = old.length ? old[old.length - 1] : 0;
                score = (((score - top + below) % MOD) + MOD) % MOD;
            }

            if (i >= k - 1) {
                res = Math.max(res, score);
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int MaxFrequencyScore(int[] nums, int k) {
        const long MOD = 1_000_000_007L;
        var powers = new Dictionary<int, List<long>>();
        long score = 0, res = 0;

        for (int i = 0; i < nums.Length; i++) {
            int x = nums[i];
            if (!powers.ContainsKey(x)) {
                powers[x] = new List<long>();
            }
            var stack = powers[x];
            long prev = stack.Count == 0 ? 0 : stack[stack.Count - 1];
            long cur = stack.Count == 0 ? x : prev * x % MOD;
            stack.Add(cur);
            score = ((score - prev + cur) % MOD + MOD) % MOD;

            if (i >= k) {
                var old = powers[nums[i - k]];
                long top = old[old.Count - 1];
                old.RemoveAt(old.Count - 1);
                long below = old.Count == 0 ? 0 : old[old.Count - 1];
                score = ((score - top + below) % MOD + MOD) % MOD;
            }

            if (i >= k - 1) {
                res = Math.Max(res, score);
            }
        }

        return (int)res;
    }
}
```

```go
func maxFrequencyScore(nums []int, k int) int {
    const MOD = 1000000007
    powers := make(map[int][]int)
    score, res := 0, 0

    for i, x := range nums {
        stack := powers[x]
        prev, cur := 0, x
        if len(stack) > 0 {
            prev = stack[len(stack)-1]
            cur = prev * x % MOD
        }
        powers[x] = append(stack, cur)
        score = ((score-prev+cur)%MOD + MOD) % MOD

        if i >= k {
            y := nums[i-k]
            old := powers[y]
            top := old[len(old)-1]
            old = old[:len(old)-1]
            powers[y] = old
            below := 0
            if len(old) > 0 {
                below = old[len(old)-1]
            }
            score = ((score-top+below)%MOD + MOD) % MOD
        }

        if i >= k-1 {
            res = max(res, score)
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun maxFrequencyScore(nums: IntArray, k: Int): Int {
        val MOD = 1_000_000_007L
        val powers = HashMap<Int, ArrayList<Long>>()
        var score = 0L
        var res = 0L

        for (i in nums.indices) {
            val x = nums[i]
            val stack = powers.getOrPut(x) { ArrayList() }
            val prev = if (stack.isEmpty()) 0L else stack[stack.size - 1]
            val cur = if (stack.isEmpty()) x.toLong() else prev * x % MOD
            stack.add(cur)
            score = ((score - prev + cur) % MOD + MOD) % MOD

            if (i >= k) {
                val old = powers[nums[i - k]]!!
                val top = old.removeAt(old.size - 1)
                val below = if (old.isEmpty()) 0L else old[old.size - 1]
                score = ((score - top + below) % MOD + MOD) % MOD
            }

            if (i >= k - 1) {
                res = maxOf(res, score)
            }
        }

        return res.toInt()
    }
}
```

```swift
class Solution {
    func maxFrequencyScore(_ nums: [Int], _ k: Int) -> Int {
        let MOD = 1_000_000_007
        var powers = [Int: [Int]]()
        var score = 0
        var res = 0

        for i in 0..<nums.count {
            let x = nums[i]
            let last = powers[x]?.last
            let prev = last ?? 0
            let cur = last.map { $0 * x % MOD } ?? x
            powers[x, default: []].append(cur)
            score = ((score - prev + cur) % MOD + MOD) % MOD

            if i >= k {
                let y = nums[i - k]
                let top = powers[y]!.removeLast()
                let below = powers[y]!.last ?? 0
                score = ((score - top + below) % MOD + MOD) % MOD
            }

            if i >= k - 1 {
                res = max(res, score)
            }
        }

        return res
    }
}
```

```rust
use std::collections::HashMap;

impl Solution {
    pub fn max_frequency_score(nums: Vec<i32>, k: i32) -> i32 {
        const MOD: i64 = 1_000_000_007;
        let k = k as usize;
        let mut powers: HashMap<i32, Vec<i64>> = HashMap::new();
        let mut score = 0i64;
        let mut res = 0i64;

        for i in 0..nums.len() {
            let x = nums[i];
            let stack = powers.entry(x).or_default();
            let prev = stack.last().copied().unwrap_or(0);
            let cur = if stack.is_empty() { x as i64 } else { prev * x as i64 % MOD };
            stack.push(cur);
            score = ((score - prev + cur) % MOD + MOD) % MOD;

            if i >= k {
                let old = powers.get_mut(&nums[i - k]).unwrap();
                let top = old.pop().unwrap();
                let below = old.last().copied().unwrap_or(0);
                score = ((score - top + below) % MOD + MOD) % MOD;
            }

            if i + 1 >= k {
                res = res.max(score);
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
    maxFrequencyScore(nums: number[], k: number): number {
        const MOD = 1000000007;
        const powers = new Map<number, number[]>();
        let score = 0;
        let res = 0;

        for (let i = 0; i < nums.length; i++) {
            const x = nums[i];
            if (!powers.has(x)) {
                powers.set(x, []);
            }
            const stack = powers.get(x)!;
            const prev = stack.length ? stack[stack.length - 1] : 0;
            const cur = stack.length ? (prev * x) % MOD : x;
            stack.push(cur);
            score = (((score - prev + cur) % MOD) + MOD) % MOD;

            if (i >= k) {
                const old = powers.get(nums[i - k])!;
                const top = old.pop()!;
                const below = old.length ? old[old.length - 1] : 0;
                score = (((score - top + below) % MOD) + MOD) % MOD;
            }

            if (i >= k - 1) {
                res = Math.max(res, score);
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the length of `nums`. Each stack holds one entry per copy of its value in the window, so all stacks together hold at most `k` entries after each slide. Adding the next value before removing the outgoing value briefly raises the count to `k + 1`. Emptied stacks stay in the map, so the map can grow to the number of distinct values in `nums`.

---

## Common Pitfalls

### Comparing Scores Before the Modulo

The score is defined after the modulo, so the answer is the largest reduced score, not the reduced value of the largest raw score. In Example 3 the window `[498999, 498999]` has the bigger raw sum but a score of only `258`. Always reduce a window's score first, then compare.

### Letting the Modulo Produce Negative Scores

Removing a term subtracts from `score`, and in languages like Java, C++, Go and JavaScript the `%` operator keeps the sign of the dividend. If `score - old + new` is negative, the result stays negative and later comparisons are wrong. Add the modulus before the final `% MOD`.

### Overflow in Modular Multiplication

Multiplying two values below $10^9 + 7$ can reach about $10^{18}$, which fits in a 64-bit integer but not in a 32-bit one, and not exactly in a JavaScript `Number`. Use `long` (or `BigInt` in JavaScript and TypeScript) for the intermediate products inside fast exponentiation.
