## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Prefix Sums** - Computing any contiguous subarray sum in $O(1)$ time using precomputed cumulative sums
- **Hash Sets & Hash Maps** - Performing $O(1)$ average-time lookups to match left and right partition sums
- **Meet-in-the-Middle Partitioning** - Fixing a middle boundary to split a three-index search into two independent scans

---

## 1. Prefix Sums + Hash Set (Middle Cut)

### Intuition

Choosing all three split indices `(i, j, k)` directly takes $O(n^3)$ time, which is too slow for $n \le 2000$. The key observation is that once we fix the **middle cut** `j`, the array breaks into two completely independent halves:

- The left half `nums[0 .. j - 1]` must be split by some `i` (`1 <= i <= j - 2`) into two equal-sum parts: `prefix[i]` and `prefix[j] - prefix[i + 1]`.
- The right half `nums[j + 1 .. n - 1]` must be split by some `k` (`j + 2 <= k <= n - 2`) into two equal-sum parts: `prefix[k] - prefix[j + 1]` and `prefix[n] - prefix[k + 1]`.

Using a prefix sum array `prefix` (with 64-bit integers to avoid overflow), we can collect every valid left-half sum for a fixed `j` into a hash set in $O(n)$ time, and then check whether any right-half split `k` produces a matching sum in $O(n)$ time.

### Algorithm

1. If `n < 7`, return `false` immediately because at least four non-empty parts and three removed elements are required.
2. Build a 64-bit prefix sum array `prefix` of length `n + 1`, where `prefix[m]` is the sum of `nums[0 .. m - 1]`.
3. For each middle index `j` from `3` to `n - 4`:
   - Initialize an empty hash set `seen`.
   - For each `i` from `1` to `j - 2`:
     - If `prefix[i] == prefix[j] - prefix[i + 1]`, insert `prefix[i]` into `seen`.
   - If `seen` is empty, continue to the next `j`.
   - For each `k` from `j + 2` to `n - 2`:
     - Let `rightSum = prefix[k] - prefix[j + 1]`.
     - If `rightSum == prefix[n] - prefix[k + 1]` and `rightSum` is in `seen`, return `true`.
4. If no valid `(i, j, k)` is found, return `false`.

::tabs-start

```python
class Solution:
    def splitArray(self, nums: List[int]) -> bool:
        n = len(nums)
        if n < 7:
            return False

        prefix = [0] * (n + 1)
        for i in range(n):
            prefix[i + 1] = prefix[i] + nums[i]

        for j in range(3, n - 3):
            seen = set()
            for i in range(1, j - 1):
                if prefix[i] == prefix[j] - prefix[i + 1]:
                    seen.add(prefix[i])
            if not seen:
                continue
            for k in range(j + 2, n - 1):
                right_sum = prefix[k] - prefix[j + 1]
                if right_sum == prefix[n] - prefix[k + 1] and right_sum in seen:
                    return True

        return False
```

```java
class Solution {
    public boolean splitArray(int[] nums) {
        int n = nums.length;
        if (n < 7) return false;

        long[] prefix = new long[n + 1];
        for (int i = 0; i < n; i++) {
            prefix[i + 1] = prefix[i] + nums[i];
        }

        for (int j = 3; j < n - 3; j++) {
            Set<Long> seen = new HashSet<>();
            for (int i = 1; i < j - 1; i++) {
                if (prefix[i] == prefix[j] - prefix[i + 1]) {
                    seen.add(prefix[i]);
                }
            }
            if (seen.isEmpty()) continue;
            for (int k = j + 2; k < n - 1; k++) {
                long rightSum = prefix[k] - prefix[j + 1];
                if (rightSum == prefix[n] - prefix[k + 1] && seen.contains(rightSum)) {
                    return true;
                }
            }
        }

        return false;
    }
}
```

```cpp
class Solution {
public:
    bool splitArray(vector<int>& nums) {
        int n = nums.size();
        if (n < 7) return false;

        vector<long long> prefix(n + 1, 0);
        for (int i = 0; i < n; i++) {
            prefix[i + 1] = prefix[i] + nums[i];
        }

        for (int j = 3; j < n - 3; j++) {
            unordered_set<long long> seen;
            for (int i = 1; i < j - 1; i++) {
                if (prefix[i] == prefix[j] - prefix[i + 1]) {
                    seen.insert(prefix[i]);
                }
            }
            if (seen.empty()) continue;
            for (int k = j + 2; k < n - 1; k++) {
                long long rightSum = prefix[k] - prefix[j + 1];
                if (rightSum == prefix[n] - prefix[k + 1] && seen.count(rightSum)) {
                    return true;
                }
            }
        }

        return false;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @return {boolean}
     */
    splitArray(nums) {
        const n = nums.length;
        if (n < 7) return false;

        const prefix = new Array(n + 1).fill(0);
        for (let i = 0; i < n; i++) {
            prefix[i + 1] = prefix[i] + nums[i];
        }

        for (let j = 3; j < n - 3; j++) {
            const seen = new Set();
            for (let i = 1; i < j - 1; i++) {
                if (prefix[i] === prefix[j] - prefix[i + 1]) {
                    seen.add(prefix[i]);
                }
            }
            if (seen.size === 0) continue;
            for (let k = j + 2; k < n - 1; k++) {
                const rightSum = prefix[k] - prefix[j + 1];
                if (rightSum === prefix[n] - prefix[k + 1] && seen.has(rightSum)) {
                    return true;
                }
            }
        }

        return false;
    }
}
```

```csharp
public class Solution {
    public bool SplitArray(int[] nums) {
        int n = nums.Length;
        if (n < 7) return false;

        long[] prefix = new long[n + 1];
        for (int i = 0; i < n; i++) {
            prefix[i + 1] = prefix[i] + nums[i];
        }

        for (int j = 3; j < n - 3; j++) {
            var seen = new HashSet<long>();
            for (int i = 1; i < j - 1; i++) {
                if (prefix[i] == prefix[j] - prefix[i + 1]) {
                    seen.Add(prefix[i]);
                }
            }
            if (seen.Count == 0) continue;
            for (int k = j + 2; k < n - 1; k++) {
                long rightSum = prefix[k] - prefix[j + 1];
                if (rightSum == prefix[n] - prefix[k + 1] && seen.Contains(rightSum)) {
                    return true;
                }
            }
        }

        return false;
    }
}
```

```go
func splitArray(nums []int) bool {
    n := len(nums)
    if n < 7 {
        return false
    }

    prefix := make([]int64, n+1)
    for i, v := range nums {
        prefix[i+1] = prefix[i] + int64(v)
    }

    for j := 3; j < n-3; j++ {
        seen := make(map[int64]bool)
        for i := 1; i < j-1; i++ {
            if prefix[i] == prefix[j]-prefix[i+1] {
                seen[prefix[i]] = true
            }
        }
        if len(seen) == 0 {
            continue
        }
        for k := j + 2; k < n-1; k++ {
            rightSum := prefix[k] - prefix[j+1]
            if rightSum == prefix[n]-prefix[k+1] && seen[rightSum] {
                return true
            }
        }
    }

    return false
}
```

```kotlin
class Solution {
    fun splitArray(nums: IntArray): Boolean {
        val n = nums.size
        if (n < 7) return false

        val prefix = LongArray(n + 1)
        for (i in 0 until n) {
            prefix[i + 1] = prefix[i] + nums[i]
        }

        for (j in 3 until n - 3) {
            val seen = HashSet<Long>()
            for (i in 1 until j - 1) {
                if (prefix[i] == prefix[j] - prefix[i + 1]) {
                    seen.add(prefix[i])
                }
            }
            if (seen.isEmpty()) continue
            for (k in j + 2 until n - 1) {
                val rightSum = prefix[k] - prefix[j + 1]
                if (rightSum == prefix[n] - prefix[k + 1] && seen.contains(rightSum)) {
                    return true
                }
            }
        }

        return false
    }
}
```

```swift
class Solution {
    func splitArray(_ nums: [Int]) -> Bool {
        let n = nums.count
        if n < 7 { return false }

        var prefix = Array(repeating: Int64(0), count: n + 1)
        for i in 0..<n {
            prefix[i + 1] = prefix[i] + Int64(nums[i])
        }

        for j in 3..<(n - 3) {
            var seen = Set<Int64>()
            for i in 1..<(j - 1) {
                if prefix[i] == prefix[j] - prefix[i + 1] {
                    seen.insert(prefix[i])
                }
            }
            if seen.isEmpty { continue }
            for k in (j + 2)..<(n - 1) {
                let rightSum = prefix[k] - prefix[j + 1]
                if rightSum == prefix[n] - prefix[k + 1] && seen.contains(rightSum) {
                    return true
                }
            }
        }

        return false
    }
}
```

```rust
use std::collections::HashSet;

impl Solution {
    pub fn split_array(nums: Vec<i32>) -> bool {
        let n = nums.len();
        if n < 7 {
            return false;
        }

        let mut prefix = vec![0i64; n + 1];
        for i in 0..n {
            prefix[i + 1] = prefix[i] + nums[i] as i64;
        }

        for j in 3..n - 3 {
            let mut seen = HashSet::new();
            for i in 1..j - 1 {
                if prefix[i] == prefix[j] - prefix[i + 1] {
                    seen.insert(prefix[i]);
                }
            }
            if seen.is_empty() {
                continue;
            }
            for k in j + 2..n - 1 {
                let right_sum = prefix[k] - prefix[j + 1];
                if right_sum == prefix[n] - prefix[k + 1] && seen.contains(&right_sum) {
                    return true;
                }
            }
        }

        false
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @return {boolean}
     */
    splitArray(nums: number[]): boolean {
        const n = nums.length;
        if (n < 7) return false;

        const prefix: number[] = new Array(n + 1).fill(0);
        for (let i = 0; i < n; i++) {
            prefix[i + 1] = prefix[i] + nums[i];
        }

        for (let j = 3; j < n - 3; j++) {
            const seen = new Set<number>();
            for (let i = 1; i < j - 1; i++) {
                if (prefix[i] === prefix[j] - prefix[i + 1]) {
                    seen.add(prefix[i]);
                }
            }
            if (seen.size === 0) continue;
            for (let k = j + 2; k < n - 1; k++) {
                const rightSum = prefix[k] - prefix[j + 1];
                if (rightSum === prefix[n] - prefix[k + 1] && seen.has(rightSum)) {
                    return true;
                }
            }
        }

        return false;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^2)$
- Space complexity: $O(n)$

> Where $n$ is the length of `nums`. For each of the $O(n)$ middle positions `j`, we scan `i` and `k` linearly.

---

## 2. Prefix Sums + Decoupled Hash Maps

### Intuition

We can rewrite the left and right equality conditions so that `i`, `j`, and `k` are completely decoupled:

- On the left side, `prefix[i] == prefix[j] - prefix[i + 1]` is equivalent to `prefix[j] == prefix[i] + prefix[i + 1]`, with part sum `s = prefix[i]`.
- On the right side, `s = prefix[n] - prefix[k + 1]` and `prefix[k] - prefix[j + 1] == s` is equivalent to `prefix[j + 1] == prefix[k] - s`.

Notice that each index `k` uniquely determines the pair `(prefix[k] - s, s)`. If we precompute `rightMaxK[(reqPrefixJ1, s)] = max k` across all `k` from `5` to `n - 2`, then for any `j` and target sum `s`, a valid `k >= j + 2` exists if and only if `rightMaxK[(prefix[j + 1], s)] >= j + 2`. As we sweep `j` from left to right, we insert `i = j - 2` into `leftBuckets[prefix[i] + prefix[i + 1]]` and only check the distinct target sums `s` that actually match `prefix[j]`. On typical inputs this skips almost all non-matching indices and runs in near-linear time.

### Algorithm

1. If `n < 7`, return `false`. Build the 64-bit `prefix` array of size `n + 1`.
2. Build `rightMaxK`: for `k` from `5` to `n - 2`, compute `s = prefix[n] - prefix[k + 1]` and `reqJ1 = prefix[k] - s`, and record `rightMaxK[reqJ1][s] = k` (overwriting keeps the largest `k`).
3. Initialize `leftBuckets` mapping `reqJ -> set of target sums s`.
4. Sweep `j` from `3` to `n - 4`:
   - Add `i = j - 2`: insert `prefix[i]` into `leftBuckets[prefix[i] + prefix[i + 1]]`.
   - If `prefix[j]` exists in `leftBuckets` and `prefix[j + 1]` exists in `rightMaxK`:
     - For each `s` in `leftBuckets[prefix[j]]`:
       - If `rightMaxK[prefix[j + 1]][s] >= j + 2`, return `true`.
5. Return `false`.

::tabs-start

```python
class Solution:
    def splitArray(self, nums: List[int]) -> bool:
        n = len(nums)
        if n < 7:
            return False

        prefix = [0] * (n + 1)
        for i in range(n):
            prefix[i + 1] = prefix[i] + nums[i]

        right_max_k = {}
        for k in range(5, n - 1):
            s = prefix[n] - prefix[k + 1]
            req_j1 = prefix[k] - s
            if req_j1 not in right_max_k:
                right_max_k[req_j1] = {}
            right_max_k[req_j1][s] = k

        left_buckets = {}
        for j in range(3, n - 3):
            i = j - 2
            req_j = prefix[i] + prefix[i + 1]
            if req_j not in left_buckets:
                left_buckets[req_j] = set()
            left_buckets[req_j].add(prefix[i])

            if prefix[j] in left_buckets and prefix[j + 1] in right_max_k:
                right_map = right_max_k[prefix[j + 1]]
                for s in left_buckets[prefix[j]]:
                    if s in right_map and right_map[s] >= j + 2:
                        return True

        return False
```

```java
class Solution {
    public boolean splitArray(int[] nums) {
        int n = nums.length;
        if (n < 7) return false;

        long[] prefix = new long[n + 1];
        for (int i = 0; i < n; i++) {
            prefix[i + 1] = prefix[i] + nums[i];
        }

        Map<Long, Map<Long, Integer>> rightMaxK = new HashMap<>();
        for (int k = 5; k < n - 1; k++) {
            long s = prefix[n] - prefix[k + 1];
            long reqJ1 = prefix[k] - s;
            rightMaxK.computeIfAbsent(reqJ1, x -> new HashMap<>()).put(s, k);
        }

        Map<Long, Set<Long>> leftBuckets = new HashMap<>();
        for (int j = 3; j < n - 3; j++) {
            int i = j - 2;
            long reqJ = prefix[i] + prefix[i + 1];
            leftBuckets.computeIfAbsent(reqJ, x -> new HashSet<>()).add(prefix[i]);

            Set<Long> candidates = leftBuckets.get(prefix[j]);
            Map<Long, Integer> rightMap = rightMaxK.get(prefix[j + 1]);
            if (candidates != null && rightMap != null) {
                for (long s : candidates) {
                    Integer maxK = rightMap.get(s);
                    if (maxK != null && maxK >= j + 2) {
                        return true;
                    }
                }
            }
        }

        return false;
    }
}
```

```cpp
class Solution {
public:
    bool splitArray(vector<int>& nums) {
        int n = nums.size();
        if (n < 7) return false;

        vector<long long> prefix(n + 1, 0);
        for (int i = 0; i < n; i++) {
            prefix[i + 1] = prefix[i] + nums[i];
        }

        unordered_map<long long, unordered_map<long long, int>> rightMaxK;
        for (int k = 5; k < n - 1; k++) {
            long long s = prefix[n] - prefix[k + 1];
            long long reqJ1 = prefix[k] - s;
            rightMaxK[reqJ1][s] = k;
        }

        unordered_map<long long, unordered_set<long long>> leftBuckets;
        for (int j = 3; j < n - 3; j++) {
            int i = j - 2;
            leftBuckets[prefix[i] + prefix[i + 1]].insert(prefix[i]);

            auto leftIt = leftBuckets.find(prefix[j]);
            auto rightIt = rightMaxK.find(prefix[j + 1]);
            if (leftIt != leftBuckets.end() && rightIt != rightMaxK.end()) {
                for (long long s : leftIt->second) {
                    auto kIt = rightIt->second.find(s);
                    if (kIt != rightIt->second.end() && kIt->second >= j + 2) {
                        return true;
                    }
                }
            }
        }

        return false;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @return {boolean}
     */
    splitArray(nums) {
        const n = nums.length;
        if (n < 7) return false;

        const prefix = new Array(n + 1).fill(0);
        for (let i = 0; i < n; i++) {
            prefix[i + 1] = prefix[i] + nums[i];
        }

        const rightMaxK = new Map();
        for (let k = 5; k < n - 1; k++) {
            const s = prefix[n] - prefix[k + 1];
            const reqJ1 = prefix[k] - s;
            if (!rightMaxK.has(reqJ1)) {
                rightMaxK.set(reqJ1, new Map());
            }
            rightMaxK.get(reqJ1).set(s, k);
        }

        const leftBuckets = new Map();
        for (let j = 3; j < n - 3; j++) {
            const i = j - 2;
            const reqJ = prefix[i] + prefix[i + 1];
            if (!leftBuckets.has(reqJ)) {
                leftBuckets.set(reqJ, new Set());
            }
            leftBuckets.get(reqJ).add(prefix[i]);

            const candidates = leftBuckets.get(prefix[j]);
            const rightMap = rightMaxK.get(prefix[j + 1]);
            if (candidates && rightMap) {
                for (const s of candidates) {
                    if (rightMap.has(s) && rightMap.get(s) >= j + 2) {
                        return true;
                    }
                }
            }
        }

        return false;
    }
}
```

```csharp
public class Solution {
    public bool SplitArray(int[] nums) {
        int n = nums.Length;
        if (n < 7) return false;

        long[] prefix = new long[n + 1];
        for (int i = 0; i < n; i++) {
            prefix[i + 1] = prefix[i] + nums[i];
        }

        var rightMaxK = new Dictionary<long, Dictionary<long, int>>();
        for (int k = 5; k < n - 1; k++) {
            long s = prefix[n] - prefix[k + 1];
            long reqJ1 = prefix[k] - s;
            if (!rightMaxK.ContainsKey(reqJ1)) {
                rightMaxK[reqJ1] = new Dictionary<long, int>();
            }
            rightMaxK[reqJ1][s] = k;
        }

        var leftBuckets = new Dictionary<long, HashSet<long>>();
        for (int j = 3; j < n - 3; j++) {
            int i = j - 2;
            long reqJ = prefix[i] + prefix[i + 1];
            if (!leftBuckets.ContainsKey(reqJ)) {
                leftBuckets[reqJ] = new HashSet<long>();
            }
            leftBuckets[reqJ].Add(prefix[i]);

            if (leftBuckets.TryGetValue(prefix[j], out var candidates) &&
                rightMaxK.TryGetValue(prefix[j + 1], out var rightMap)) {
                foreach (long s in candidates) {
                    if (rightMap.TryGetValue(s, out int maxK) && maxK >= j + 2) {
                        return true;
                    }
                }
            }
        }

        return false;
    }
}
```

```go
func splitArray(nums []int) bool {
    n := len(nums)
    if n < 7 {
        return false
    }

    prefix := make([]int64, n+1)
    for i, v := range nums {
        prefix[i+1] = prefix[i] + int64(v)
    }

    rightMaxK := make(map[[2]int64]int)
    for k := 5; k < n-1; k++ {
        s := prefix[n] - prefix[k+1]
        reqJ1 := prefix[k] - s
        rightMaxK[[2]int64{reqJ1, s}] = k
    }

    leftBuckets := make(map[int64]map[int64]bool)
    for j := 3; j < n-3; j++ {
        i := j - 2
        reqJ := prefix[i] + prefix[i+1]
        if leftBuckets[reqJ] == nil {
            leftBuckets[reqJ] = make(map[int64]bool)
        }
        leftBuckets[reqJ][prefix[i]] = true

        if candidates, ok := leftBuckets[prefix[j]]; ok {
            for s := range candidates {
                if maxK, exists := rightMaxK[[2]int64{prefix[j+1], s}]; exists && maxK >= j+2 {
                    return true
                }
            }
        }
    }

    return false
}
```

```kotlin
class Solution {
    fun splitArray(nums: IntArray): Boolean {
        val n = nums.size
        if (n < 7) return false

        val prefix = LongArray(n + 1)
        for (i in 0 until n) {
            prefix[i + 1] = prefix[i] + nums[i]
        }

        val rightMaxK = HashMap<Long, HashMap<Long, Int>>()
        for (k in 5 until n - 1) {
            val s = prefix[n] - prefix[k + 1]
            val reqJ1 = prefix[k] - s
            rightMaxK.getOrPut(reqJ1) { HashMap() }[s] = k
        }

        val leftBuckets = HashMap<Long, HashSet<Long>>()
        for (j in 3 until n - 3) {
            val i = j - 2
            val reqJ = prefix[i] + prefix[i + 1]
            leftBuckets.getOrPut(reqJ) { HashSet() }.add(prefix[i])

            val candidates = leftBuckets[prefix[j]]
            val rightMap = rightMaxK[prefix[j + 1]]
            if (candidates != null && rightMap != null) {
                for (s in candidates) {
                    val maxK = rightMap[s]
                    if (maxK != null && maxK >= j + 2) {
                        return true
                    }
                }
            }
        }

        return false
    }
}
```

```swift
class Solution {
    func splitArray(_ nums: [Int]) -> Bool {
        let n = nums.count
        if n < 7 { return false }

        var prefix = Array(repeating: Int64(0), count: n + 1)
        for i in 0..<n {
            prefix[i + 1] = prefix[i] + Int64(nums[i])
        }

        var rightMaxK: [Int64: [Int64: Int]] = [:]
        for k in 5..<(n - 1) {
            let s = prefix[n] - prefix[k + 1]
            let reqJ1 = prefix[k] - s
            rightMaxK[reqJ1, default: [:]][s] = k
        }

        var leftBuckets: [Int64: Set<Int64>] = [:]
        for j in 3..<(n - 3) {
            let i = j - 2
            let reqJ = prefix[i] + prefix[i + 1]
            leftBuckets[reqJ, default: []].insert(prefix[i])

            if let candidates = leftBuckets[prefix[j]], let rightMap = rightMaxK[prefix[j + 1]] {
                for s in candidates {
                    if let maxK = rightMap[s], maxK >= j + 2 {
                        return true
                    }
                }
            }
        }

        return false
    }
}
```

```rust
use std::collections::{HashMap, HashSet};

impl Solution {
    pub fn split_array(nums: Vec<i32>) -> bool {
        let n = nums.len();
        if n < 7 {
            return false;
        }

        let mut prefix = vec![0i64; n + 1];
        for i in 0..n {
            prefix[i + 1] = prefix[i] + nums[i] as i64;
        }

        let mut right_max_k: HashMap<(i64, i64), usize> = HashMap::new();
        for k in 5..n - 1 {
            let s = prefix[n] - prefix[k + 1];
            let req_j1 = prefix[k] - s;
            right_max_k.insert((req_j1, s), k);
        }

        let mut left_buckets: HashMap<i64, HashSet<i64>> = HashMap::new();
        for j in 3..n - 3 {
            let i = j - 2;
            let req_j = prefix[i] + prefix[i + 1];
            left_buckets.entry(req_j).or_default().insert(prefix[i]);

            if let Some(candidates) = left_buckets.get(&prefix[j]) {
                for &s in candidates {
                    if let Some(&max_k) = right_max_k.get(&(prefix[j + 1], s)) {
                        if max_k >= j + 2 {
                            return true;
                        }
                    }
                }
            }
        }

        false
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @return {boolean}
     */
    splitArray(nums: number[]): boolean {
        const n = nums.length;
        if (n < 7) return false;

        const prefix: number[] = new Array(n + 1).fill(0);
        for (let i = 0; i < n; i++) {
            prefix[i + 1] = prefix[i] + nums[i];
        }

        const rightMaxK = new Map<number, Map<number, number>>();
        for (let k = 5; k < n - 1; k++) {
            const s = prefix[n] - prefix[k + 1];
            const reqJ1 = prefix[k] - s;
            if (!rightMaxK.has(reqJ1)) {
                rightMaxK.set(reqJ1, new Map());
            }
            rightMaxK.get(reqJ1)!.set(s, k);
        }

        const leftBuckets = new Map<number, Set<number>>();
        for (let j = 3; j < n - 3; j++) {
            const i = j - 2;
            const reqJ = prefix[i] + prefix[i + 1];
            if (!leftBuckets.has(reqJ)) {
                leftBuckets.set(reqJ, new Set());
            }
            leftBuckets.get(reqJ)!.add(prefix[i]);

            const candidates = leftBuckets.get(prefix[j]);
            const rightMap = rightMaxK.get(prefix[j + 1]);
            if (candidates && rightMap) {
                for (const s of candidates) {
                    const maxK = rightMap.get(s);
                    if (maxK !== undefined && maxK >= j + 2) {
                        return true;
                    }
                }
            }
        }

        return false;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^2)$ worst-case ($O(n)$ on typical inputs)
- Space complexity: $O(n)$

> Where $n$ is the length of `nums`. Both `rightMaxK` and `leftBuckets` store at most $n$ entries in total, and each `j` only inspects candidate sums whose `prefix[i] + prefix[i + 1]` matches `prefix[j]`.

---

## Common Pitfalls

### Off-by-One Errors in Split Index Bounds

Each of the four parts must be non-empty and separated by a removed element, so the valid index ranges are `1 <= i <= j - 2`, `3 <= j <= n - 4`, and `j + 2 <= k <= n - 2`. Allowing `i == j - 1` or `k == j + 1` leaves an empty middle part, and forgetting to guard `n < 7` can cause unsigned integer underflow in languages like Rust.

### Including the Removed Elements in Part Sums

The elements `nums[i]`, `nums[j]`, and `nums[k]` are discarded and must not contribute to any of the four sums. With a 1-indexed prefix sum array (`prefix[m] = sum(nums[0 .. m - 1])`), the four sums are `prefix[i]`, `prefix[j] - prefix[i + 1]`, `prefix[k] - prefix[j + 1]`, and `prefix[n] - prefix[k + 1]`.

### 32-Bit Integer Overflow When Computing Sums

With `n <= 2000` and `|nums[i]| <= 10^6`, prefix sums can reach `2 * 10^9`, and intermediate expressions such as `prefix[i] + prefix[i + 1]` or `prefix[k] - s` can exceed the 32-bit signed integer limit. Always use 64-bit integers (`long`, `long long`, `int64`, `i64`) for prefix sums and differences.
