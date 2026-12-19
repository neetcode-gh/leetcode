## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Prefix Sum** - Computing any subarray sum as the difference of two prefix sums in $O(1)$
- **Hash Map** - Looking up the smallest earlier prefix sum for a required value in $O(1)$
- **Integer Overflow** - Sums can reach about $10^{14}$, so they need a 64-bit type

---

## 1. Brute Force

### Intuition

A subarray `nums[i..j]` is good when `|nums[i] - nums[j]| == k`. The simplest idea is to try every pair of endpoints `(i, j)` with `i < j`, test that condition, and compute the sum of the subarray when it holds. To get each sum in $O(1)$, we first build a prefix sum array where `prefix[x]` is the sum of the first `x` elements, so the sum of `nums[i..j]` is `prefix[j + 1] - prefix[i]`.

Since a good subarray might not exist, we track whether we found any, and return `0` if not.

### Algorithm

1. Build `prefix` of size `n + 1` with `prefix[0] = 0` and `prefix[x + 1] = prefix[x] + nums[x]`.
2. Initialize `res` to the smallest possible value (meaning "nothing found yet").
3. For every `i` from `0` to `n - 1` and every `j` from `i + 1` to `n - 1`:
    - If `|nums[i] - nums[j]| == k`, update `res = max(res, prefix[j + 1] - prefix[i])`.
4. Return `0` if `res` was never updated, otherwise return `res`.

::tabs-start

```python
class Solution:
    def maximumSubarraySum(self, nums: List[int], k: int) -> int:
        n = len(nums)
        prefix = [0] * (n + 1)
        for i in range(n):
            prefix[i + 1] = prefix[i] + nums[i]

        res = None
        for i in range(n):
            for j in range(i + 1, n):
                if abs(nums[i] - nums[j]) == k:
                    cur = prefix[j + 1] - prefix[i]
                    if res is None or cur > res:
                        res = cur

        return 0 if res is None else res
```

```java
public class Solution {
    public long maximumSubarraySum(int[] nums, int k) {
        int n = nums.length;
        long[] prefix = new long[n + 1];
        for (int i = 0; i < n; i++) {
            prefix[i + 1] = prefix[i] + nums[i];
        }

        long res = Long.MIN_VALUE;
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                if (Math.abs((long) nums[i] - nums[j]) == k) {
                    res = Math.max(res, prefix[j + 1] - prefix[i]);
                }
            }
        }

        return res == Long.MIN_VALUE ? 0 : res;
    }
}
```

```cpp
class Solution {
public:
    long long maximumSubarraySum(vector<int>& nums, int k) {
        int n = nums.size();
        vector<long long> prefix(n + 1, 0);
        for (int i = 0; i < n; i++) {
            prefix[i + 1] = prefix[i] + nums[i];
        }

        long long res = LLONG_MIN;
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                if (abs((long long)nums[i] - nums[j]) == k) {
                    res = max(res, prefix[j + 1] - prefix[i]);
                }
            }
        }

        return res == LLONG_MIN ? 0 : res;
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
    maximumSubarraySum(nums, k) {
        const n = nums.length;
        const prefix = new Array(n + 1).fill(0);
        for (let i = 0; i < n; i++) {
            prefix[i + 1] = prefix[i] + nums[i];
        }

        let res = -Infinity;
        for (let i = 0; i < n; i++) {
            for (let j = i + 1; j < n; j++) {
                if (Math.abs(nums[i] - nums[j]) === k) {
                    res = Math.max(res, prefix[j + 1] - prefix[i]);
                }
            }
        }

        return res === -Infinity ? 0 : res;
    }
}
```

```csharp
public class Solution {
    public long MaximumSubarraySum(int[] nums, int k) {
        int n = nums.Length;
        long[] prefix = new long[n + 1];
        for (int i = 0; i < n; i++) {
            prefix[i + 1] = prefix[i] + nums[i];
        }

        long res = long.MinValue;
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                if (Math.Abs((long)nums[i] - nums[j]) == k) {
                    res = Math.Max(res, prefix[j + 1] - prefix[i]);
                }
            }
        }

        return res == long.MinValue ? 0 : res;
    }
}
```

```go
func maximumSubarraySum(nums []int, k int) int64 {
    n := len(nums)
    prefix := make([]int64, n+1)
    for i := 0; i < n; i++ {
        prefix[i+1] = prefix[i] + int64(nums[i])
    }

    var res int64
    found := false
    for i := 0; i < n; i++ {
        for j := i + 1; j < n; j++ {
            diff := nums[i] - nums[j]
            if diff < 0 {
                diff = -diff
            }
            if diff == k {
                cur := prefix[j+1] - prefix[i]
                if !found || cur > res {
                    res = cur
                    found = true
                }
            }
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun maximumSubarraySum(nums: IntArray, k: Int): Long {
        val n = nums.size
        val prefix = LongArray(n + 1)
        for (i in 0 until n) {
            prefix[i + 1] = prefix[i] + nums[i]
        }

        var res = Long.MIN_VALUE
        for (i in 0 until n) {
            for (j in i + 1 until n) {
                if (Math.abs(nums[i].toLong() - nums[j]) == k.toLong()) {
                    res = maxOf(res, prefix[j + 1] - prefix[i])
                }
            }
        }

        return if (res == Long.MIN_VALUE) 0L else res
    }
}
```

```swift
class Solution {
    func maximumSubarraySum(_ nums: [Int], _ k: Int) -> Int {
        let n = nums.count
        var prefix = [Int](repeating: 0, count: n + 1)
        for i in 0..<n {
            prefix[i + 1] = prefix[i] + nums[i]
        }

        var res = Int.min
        for i in 0..<n {
            for j in (i + 1)..<n {
                if abs(nums[i] - nums[j]) == k {
                    res = max(res, prefix[j + 1] - prefix[i])
                }
            }
        }

        return res == Int.min ? 0 : res
    }
}
```

```rust
impl Solution {
    pub fn maximum_subarray_sum(nums: Vec<i32>, k: i32) -> i64 {
        let n = nums.len();
        let mut prefix = vec![0i64; n + 1];
        for i in 0..n {
            prefix[i + 1] = prefix[i] + nums[i] as i64;
        }

        let mut res = i64::MIN;
        for i in 0..n {
            for j in (i + 1)..n {
                if (nums[i] as i64 - nums[j] as i64).abs() == k as i64 {
                    res = res.max(prefix[j + 1] - prefix[i]);
                }
            }
        }

        if res == i64::MIN { 0 } else { res }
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
    maximumSubarraySum(nums: number[], k: number): number {
        const n = nums.length;
        const prefix: number[] = new Array(n + 1).fill(0);
        for (let i = 0; i < n; i++) {
            prefix[i + 1] = prefix[i] + nums[i];
        }

        let res = -Infinity;
        for (let i = 0; i < n; i++) {
            for (let j = i + 1; j < n; j++) {
                if (Math.abs(nums[i] - nums[j]) === k) {
                    res = Math.max(res, prefix[j + 1] - prefix[i]);
                }
            }
        }

        return res === -Infinity ? 0 : res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^2)$
- Space complexity: $O(n)$

> Where $n$ is the length of `nums`.

---

## 2. Hash Map (Best Earlier Prefix Sum per Value)

### Intuition

Fix the right end `j`. A good subarray ending at `j` must start at an index `i < j` whose value is either `nums[j] + k` or `nums[j] - k`. The sum is `prefix[j + 1] - prefix[i]`, and `prefix[j + 1]` is fixed, so for each of those two target values we want the earlier index with the **smallest** `prefix[i]`.

So while scanning left to right we keep a hash map from a value `v` to the smallest `prefix[i]` over all indices `i` seen so far with `nums[i] == v`. For each `j`, we look up `nums[j] + k` and `nums[j] - k` in the map and try both candidates. Because the prefix sums can be negative, the smallest prefix for a value is not necessarily the earliest or the latest occurrence, which is why we store the minimum rather than an index.

### Algorithm

1. Initialize an empty map `best` (value to the smallest prefix sum before an occurrence of that value), `prefix = 0`, and `res` to the smallest possible value.
2. For each index `j`:
    - Store `best[nums[j]] = min(best[nums[j]], prefix)` where `prefix` is the sum of `nums[0..j-1]`.
    - Add `nums[j]` to `prefix`, so it is now the sum of `nums[0..j]`.
    - For each target in `nums[j] + k` and `nums[j] - k`, if it is in `best`, update `res = max(res, prefix - best[target])`.
3. Return `0` if nothing was found, otherwise `res`.

Since `k >= 1`, a target never equals `nums[j]` itself, so the subarray always has at least two elements.

::tabs-start

```python
class Solution:
    def maximumSubarraySum(self, nums: List[int], k: int) -> int:
        best = {}
        prefix = 0
        res = None

        for x in nums:
            if x not in best or prefix < best[x]:
                best[x] = prefix
            prefix += x

            for target in (x + k, x - k):
                if target in best:
                    cur = prefix - best[target]
                    if res is None or cur > res:
                        res = cur

        return 0 if res is None else res
```

```java
public class Solution {
    public long maximumSubarraySum(int[] nums, int k) {
        Map<Integer, Long> best = new HashMap<>();
        long prefix = 0;
        long res = Long.MIN_VALUE;

        for (int x : nums) {
            best.merge(x, prefix, Math::min);
            prefix += x;

            long up = (long) x + k;
            long down = (long) x - k;
            if (up <= Integer.MAX_VALUE && best.containsKey((int) up)) {
                res = Math.max(res, prefix - best.get((int) up));
            }
            if (down >= Integer.MIN_VALUE && best.containsKey((int) down)) {
                res = Math.max(res, prefix - best.get((int) down));
            }
        }

        return res == Long.MIN_VALUE ? 0 : res;
    }
}
```

```cpp
class Solution {
public:
    long long maximumSubarraySum(vector<int>& nums, int k) {
        unordered_map<long long, long long> best;
        long long prefix = 0;
        long long res = LLONG_MIN;

        for (int x : nums) {
            auto it = best.find(x);
            if (it == best.end() || prefix < it->second) {
                best[x] = prefix;
            }
            prefix += x;

            for (long long target : {(long long)x + k, (long long)x - k}) {
                auto found = best.find(target);
                if (found != best.end()) {
                    res = max(res, prefix - found->second);
                }
            }
        }

        return res == LLONG_MIN ? 0 : res;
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
    maximumSubarraySum(nums, k) {
        const best = new Map();
        let prefix = 0;
        let res = -Infinity;

        for (const x of nums) {
            if (!best.has(x) || prefix < best.get(x)) {
                best.set(x, prefix);
            }
            prefix += x;

            for (const target of [x + k, x - k]) {
                if (best.has(target)) {
                    res = Math.max(res, prefix - best.get(target));
                }
            }
        }

        return res === -Infinity ? 0 : res;
    }
}
```

```csharp
public class Solution {
    public long MaximumSubarraySum(int[] nums, int k) {
        var best = new Dictionary<long, long>();
        long prefix = 0;
        long res = long.MinValue;

        foreach (int x in nums) {
            if (!best.ContainsKey(x) || prefix < best[x]) {
                best[x] = prefix;
            }
            prefix += x;

            foreach (long target in new long[] { (long)x + k, (long)x - k }) {
                if (best.TryGetValue(target, out long smallest)) {
                    res = Math.Max(res, prefix - smallest);
                }
            }
        }

        return res == long.MinValue ? 0 : res;
    }
}
```

```go
func maximumSubarraySum(nums []int, k int) int64 {
    best := make(map[int]int64)
    var prefix int64
    var res int64
    found := false

    for _, x := range nums {
        if cur, ok := best[x]; !ok || prefix < cur {
            best[x] = prefix
        }
        prefix += int64(x)

        for _, target := range []int{x + k, x - k} {
            if smallest, ok := best[target]; ok {
                cand := prefix - smallest
                if !found || cand > res {
                    res = cand
                    found = true
                }
            }
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun maximumSubarraySum(nums: IntArray, k: Int): Long {
        val best = HashMap<Long, Long>()
        var prefix = 0L
        var res = Long.MIN_VALUE

        for (x in nums) {
            val cur = best[x.toLong()]
            if (cur == null || prefix < cur) {
                best[x.toLong()] = prefix
            }
            prefix += x

            for (target in longArrayOf(x.toLong() + k, x.toLong() - k)) {
                val smallest = best[target]
                if (smallest != null) {
                    res = maxOf(res, prefix - smallest)
                }
            }
        }

        return if (res == Long.MIN_VALUE) 0L else res
    }
}
```

```swift
class Solution {
    func maximumSubarraySum(_ nums: [Int], _ k: Int) -> Int {
        var best = [Int: Int]()
        var prefix = 0
        var res = Int.min

        for x in nums {
            if let cur = best[x] {
                best[x] = min(cur, prefix)
            } else {
                best[x] = prefix
            }
            prefix += x

            for target in [x + k, x - k] {
                if let smallest = best[target] {
                    res = max(res, prefix - smallest)
                }
            }
        }

        return res == Int.min ? 0 : res
    }
}
```

```rust
use std::collections::HashMap;

impl Solution {
    pub fn maximum_subarray_sum(nums: Vec<i32>, k: i32) -> i64 {
        let mut best: HashMap<i64, i64> = HashMap::new();
        let mut prefix: i64 = 0;
        let mut res = i64::MIN;

        for &x in &nums {
            let x = x as i64;
            let entry = best.entry(x).or_insert(prefix);
            if prefix < *entry {
                *entry = prefix;
            }
            prefix += x;

            for target in [x + k as i64, x - k as i64] {
                if let Some(&smallest) = best.get(&target) {
                    res = res.max(prefix - smallest);
                }
            }
        }

        if res == i64::MIN { 0 } else { res }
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
    maximumSubarraySum(nums: number[], k: number): number {
        const best = new Map<number, number>();
        let prefix = 0;
        let res = -Infinity;

        for (const x of nums) {
            const cur = best.get(x);
            if (cur === undefined || prefix < cur) {
                best.set(x, prefix);
            }
            prefix += x;

            for (const target of [x + k, x - k]) {
                const smallest = best.get(target);
                if (smallest !== undefined) {
                    res = Math.max(res, prefix - smallest);
                }
            }
        }

        return res === -Infinity ? 0 : res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the length of `nums`.

---

## Common Pitfalls

### Keeping the Earliest Index Instead of the Smallest Prefix Sum

With negative numbers, the earliest occurrence of a value does not always give the largest subarray sum. The sum is `prefix[j + 1] - prefix[i]`, so we need the occurrence with the smallest `prefix[i]`. Store the minimum prefix sum per value, not the first (or last) index.

### Returning a Negative Sentinel When No Good Subarray Exists

If you start `res` at a very small number and forget to convert it when nothing is found, you return garbage instead of `0`. Also, do not start `res` at `0`: a good subarray can have a negative sum (see the example `[-1,-2,-3,-4]` with `k = 2`, answer `-6`), and starting at `0` would hide it.

### Overflowing 32-Bit Integers

A sum of up to $10^5$ values of magnitude $10^9$ reaches about $10^{14}$. Use a 64-bit type for the prefix sums and the answer in languages with fixed-width integers. The targets `nums[j] - k` and `nums[j] + k` stay within $\pm 2 \cdot 10^9$ and fit in a 32-bit integer.
