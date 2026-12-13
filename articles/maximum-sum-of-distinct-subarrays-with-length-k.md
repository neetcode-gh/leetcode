## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Sliding Window** - Maintaining a contiguous subarray while updating state in constant time as endpoints move
- **Hash Maps & Hash Sets** - Tracking element frequencies or membership to detect duplicates quickly
- **Integer Overflow Handling** - Using 64-bit integers when summing up to $10^5$ elements of size $10^5$

---

## 1. Sliding Window (Hash Map)

### Intuition

A valid subarray must satisfy two conditions at the same time: its length must be exactly `k`, and all `k` elements inside it must be distinct.
Rather than recomputing the sum and checking uniqueness from scratch for every starting index, we can slide a fixed-size window of length `k` across `nums`.
As the right pointer `r` advances, we add `nums[r]` to the running sum and increment its frequency in a hash map.
Once the window grows past size `k`, we remove `nums[l]` from the sum and decrement its frequency, deleting the key when its count drops to `0`.
Whenever the window reaches size `k`, all elements inside are distinct if and only if the hash map contains exactly `k` keys.

### Algorithm

1. Initialize a hash map `count` to store element frequencies inside the window, a running sum `curSum = 0`, a left pointer `l = 0`, and `res = 0`.
2. Iterate `r` from `0` to `n - 1`:
    - Add `nums[r]` to `curSum` and increment `count[nums[r]]`.
    - If `r - l + 1 > k`, subtract `nums[l]` from `curSum`, decrement `count[nums[l]]` (removing it from `count` if its frequency becomes `0`), and increment `l`.
    - If `r - l + 1 == k` and the number of keys in `count` equals `k`, update `res = max(res, curSum)`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def maximumSubarraySum(self, nums: List[int], k: int) -> int:
        count = defaultdict(int)
        curSum = 0
        res = 0
        l = 0

        for r in range(len(nums)):
            curSum += nums[r]
            count[nums[r]] += 1

            if r - l + 1 > k:
                count[nums[l]] -= 1
                if count[nums[l]] == 0:
                    del count[nums[l]]
                curSum -= nums[l]
                l += 1

            if r - l + 1 == k and len(count) == k:
                res = max(res, curSum)

        return res
```

```java
public class Solution {
    public long maximumSubarraySum(int[] nums, int k) {
        Map<Integer, Integer> count = new HashMap<>();
        long curSum = 0, res = 0;
        int l = 0;

        for (int r = 0; r < nums.length; r++) {
            curSum += nums[r];
            count.put(nums[r], count.getOrDefault(nums[r], 0) + 1);

            if (r - l + 1 > k) {
                int leftVal = nums[l];
                count.put(leftVal, count.get(leftVal) - 1);
                if (count.get(leftVal) == 0) {
                    count.remove(leftVal);
                }
                curSum -= leftVal;
                l++;
            }

            if (r - l + 1 == k && count.size() == k) {
                res = Math.max(res, curSum);
            }
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    long long maximumSubarraySum(vector<int>& nums, int k) {
        unordered_map<int, int> count;
        long long curSum = 0, res = 0;
        int l = 0;

        for (int r = 0; r < (int)nums.size(); r++) {
            curSum += nums[r];
            count[nums[r]]++;

            if (r - l + 1 > k) {
                int leftVal = nums[l];
                if (--count[leftVal] == 0) {
                    count.erase(leftVal);
                }
                curSum -= leftVal;
                l++;
            }

            if (r - l + 1 == k && (int)count.size() == k) {
                res = max(res, curSum);
            }
        }

        return res;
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
        const count = new Map();
        let curSum = 0;
        let res = 0;
        let l = 0;

        for (let r = 0; r < nums.length; r++) {
            curSum += nums[r];
            count.set(nums[r], (count.get(nums[r]) || 0) + 1);

            if (r - l + 1 > k) {
                const leftVal = nums[l];
                const nextCount = count.get(leftVal) - 1;
                if (nextCount === 0) {
                    count.delete(leftVal);
                } else {
                    count.set(leftVal, nextCount);
                }
                curSum -= leftVal;
                l++;
            }

            if (r - l + 1 === k && count.size === k) {
                res = Math.max(res, curSum);
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public long MaximumSubarraySum(int[] nums, int k) {
        var count = new Dictionary<int, int>();
        long curSum = 0, res = 0;
        int l = 0;

        for (int r = 0; r < nums.Length; r++) {
            curSum += nums[r];
            count.TryGetValue(nums[r], out int freq);
            count[nums[r]] = freq + 1;

            if (r - l + 1 > k) {
                int leftVal = nums[l];
                count[leftVal]--;
                if (count[leftVal] == 0) {
                    count.Remove(leftVal);
                }
                curSum -= leftVal;
                l++;
            }

            if (r - l + 1 == k && count.Count == k) {
                res = Math.Max(res, curSum);
            }
        }

        return res;
    }
}
```

```go
func maximumSubarraySum(nums []int, k int) int64 {
    count := make(map[int]int)
    var curSum, res int64
    l := 0

    for r := 0; r < len(nums); r++ {
        curSum += int64(nums[r])
        count[nums[r]]++

        if r-l+1 > k {
            leftVal := nums[l]
            count[leftVal]--
            if count[leftVal] == 0 {
                delete(count, leftVal)
            }
            curSum -= int64(leftVal)
            l++
        }

        if r-l+1 == k && len(count) == k {
            if curSum > res {
                res = curSum
            }
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun maximumSubarraySum(nums: IntArray, k: Int): Long {
        val count = HashMap<Int, Int>()
        var curSum = 0L
        var res = 0L
        var l = 0

        for (r in nums.indices) {
            curSum += nums[r]
            count[nums[r]] = (count[nums[r]] ?: 0) + 1

            if (r - l + 1 > k) {
                val leftVal = nums[l]
                val nextCount = count[leftVal]!! - 1
                if (nextCount == 0) {
                    count.remove(leftVal)
                } else {
                    count[leftVal] = nextCount
                }
                curSum -= leftVal
                l++
            }

            if (r - l + 1 == k && count.size == k) {
                res = maxOf(res, curSum)
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func maximumSubarraySum(_ nums: [Int], _ k: Int) -> Int {
        var count = [Int: Int]()
        var curSum = 0
        var res = 0
        var l = 0

        for r in 0..<nums.count {
            curSum += nums[r]
            count[nums[r], default: 0] += 1

            if r - l + 1 > k {
                let leftVal = nums[l]
                let nextCount = count[leftVal]! - 1
                if nextCount == 0 {
                    count.removeValue(forKey: leftVal)
                } else {
                    count[leftVal] = nextCount
                }
                curSum -= leftVal
                l += 1
            }

            if r - l + 1 == k && count.count == k {
                res = max(res, curSum)
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn maximum_subarray_sum(nums: Vec<i32>, k: i32) -> i64 {
        let k = k as usize;
        let mut count: HashMap<i32, usize> = HashMap::new();
        let mut cur_sum: i64 = 0;
        let mut res: i64 = 0;
        let mut l: usize = 0;

        for r in 0..nums.len() {
            cur_sum += nums[r] as i64;
            *count.entry(nums[r]).or_insert(0) += 1;

            if r + 1 - l > k {
                let left_val = nums[l];
                if let Some(c) = count.get_mut(&left_val) {
                    *c -= 1;
                    if *c == 0 {
                        count.remove(&left_val);
                    }
                }
                cur_sum -= left_val as i64;
                l += 1;
            }

            if r + 1 - l == k && count.len() == k {
                res = res.max(cur_sum);
            }
        }

        res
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
        const count = new Map<number, number>();
        let curSum = 0;
        let res = 0;
        let l = 0;

        for (let r = 0; r < nums.length; r++) {
            curSum += nums[r];
            count.set(nums[r], (count.get(nums[r]) ?? 0) + 1);

            if (r - l + 1 > k) {
                const leftVal = nums[l];
                const nextCount = count.get(leftVal)! - 1;
                if (nextCount === 0) {
                    count.delete(leftVal);
                } else {
                    count.set(leftVal, nextCount);
                }
                curSum -= leftVal;
                l++;
            }

            if (r - l + 1 === k && count.size === k) {
                res = Math.max(res, curSum);
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(k)$

> Where $n$ is the length of `nums` and $k$ is the target subarray length.

---

## 2. Sliding Window (Hash Set)

### Intuition

Instead of allowing duplicates inside the window and checking their counts later, we can maintain a variable-sized window `[l, r]` that is **always** duplicate-free.
Before adding `nums[r]` to our hash set `seen`, we shrink the window from the left until `nums[r]` is no longer in `seen` and the window size stays within `k`.
Because the invariant guarantees every element in `[l, r]` is unique, any moment the window reaches length `k` automatically represents a valid candidate subarray.

### Algorithm

1. Initialize a hash set `seen`, running sum `curSum = 0`, result `res = 0`, and left pointer `l = 0`.
2. Iterate `r` from `0` to `n - 1`:
    - While `nums[r]` is in `seen` or `r - l + 1 > k`, remove `nums[l]` from `seen`, subtract `nums[l]` from `curSum`, and increment `l`.
    - Insert `nums[r]` into `seen` and add `nums[r]` to `curSum`.
    - If `r - l + 1 == k`, update `res = max(res, curSum)`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def maximumSubarraySum(self, nums: List[int], k: int) -> int:
        seen = set()
        curSum = 0
        res = 0
        l = 0

        for r in range(len(nums)):
            while nums[r] in seen or r - l + 1 > k:
                seen.remove(nums[l])
                curSum -= nums[l]
                l += 1

            seen.add(nums[r])
            curSum += nums[r]

            if r - l + 1 == k:
                res = max(res, curSum)

        return res
```

```java
public class Solution {
    public long maximumSubarraySum(int[] nums, int k) {
        Set<Integer> seen = new HashSet<>();
        long curSum = 0, res = 0;
        int l = 0;

        for (int r = 0; r < nums.length; r++) {
            while (seen.contains(nums[r]) || r - l + 1 > k) {
                seen.remove(nums[l]);
                curSum -= nums[l];
                l++;
            }

            seen.add(nums[r]);
            curSum += nums[r];

            if (r - l + 1 == k) {
                res = Math.max(res, curSum);
            }
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    long long maximumSubarraySum(vector<int>& nums, int k) {
        unordered_set<int> seen;
        long long curSum = 0, res = 0;
        int l = 0;

        for (int r = 0; r < (int)nums.size(); r++) {
            while (seen.count(nums[r]) || r - l + 1 > k) {
                seen.erase(nums[l]);
                curSum -= nums[l];
                l++;
            }

            seen.insert(nums[r]);
            curSum += nums[r];

            if (r - l + 1 == k) {
                res = max(res, curSum);
            }
        }

        return res;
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
        const seen = new Set();
        let curSum = 0;
        let res = 0;
        let l = 0;

        for (let r = 0; r < nums.length; r++) {
            while (seen.has(nums[r]) || r - l + 1 > k) {
                seen.delete(nums[l]);
                curSum -= nums[l];
                l++;
            }

            seen.add(nums[r]);
            curSum += nums[r];

            if (r - l + 1 === k) {
                res = Math.max(res, curSum);
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public long MaximumSubarraySum(int[] nums, int k) {
        var seen = new HashSet<int>();
        long curSum = 0, res = 0;
        int l = 0;

        for (int r = 0; r < nums.Length; r++) {
            while (seen.Contains(nums[r]) || r - l + 1 > k) {
                seen.Remove(nums[l]);
                curSum -= nums[l];
                l++;
            }

            seen.Add(nums[r]);
            curSum += nums[r];

            if (r - l + 1 == k) {
                res = Math.Max(res, curSum);
            }
        }

        return res;
    }
}
```

```go
func maximumSubarraySum(nums []int, k int) int64 {
    seen := make(map[int]bool)
    var curSum, res int64
    l := 0

    for r := 0; r < len(nums); r++ {
        for seen[nums[r]] || r-l+1 > k {
            delete(seen, nums[l])
            curSum -= int64(nums[l])
            l++
        }

        seen[nums[r]] = true
        curSum += int64(nums[r])

        if r-l+1 == k {
            if curSum > res {
                res = curSum
            }
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun maximumSubarraySum(nums: IntArray, k: Int): Long {
        val seen = HashSet<Int>()
        var curSum = 0L
        var res = 0L
        var l = 0

        for (r in nums.indices) {
            while (nums[r] in seen || r - l + 1 > k) {
                seen.remove(nums[l])
                curSum -= nums[l]
                l++
            }

            seen.add(nums[r])
            curSum += nums[r]

            if (r - l + 1 == k) {
                res = maxOf(res, curSum)
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func maximumSubarraySum(_ nums: [Int], _ k: Int) -> Int {
        var seen = Set<Int>()
        var curSum = 0
        var res = 0
        var l = 0

        for r in 0..<nums.count {
            while seen.contains(nums[r]) || r - l + 1 > k {
                seen.remove(nums[l])
                curSum -= nums[l]
                l += 1
            }

            seen.insert(nums[r])
            curSum += nums[r]

            if r - l + 1 == k {
                res = max(res, curSum)
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn maximum_subarray_sum(nums: Vec<i32>, k: i32) -> i64 {
        let k = k as usize;
        let mut seen: HashSet<i32> = HashSet::new();
        let mut cur_sum: i64 = 0;
        let mut res: i64 = 0;
        let mut l: usize = 0;

        for r in 0..nums.len() {
            while seen.contains(&nums[r]) || r + 1 - l > k {
                seen.remove(&nums[l]);
                cur_sum -= nums[l] as i64;
                l += 1;
            }

            seen.insert(nums[r]);
            cur_sum += nums[r] as i64;

            if r + 1 - l == k {
                res = res.max(cur_sum);
            }
        }

        res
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
        const seen = new Set<number>();
        let curSum = 0;
        let res = 0;
        let l = 0;

        for (let r = 0; r < nums.length; r++) {
            while (seen.has(nums[r]) || r - l + 1 > k) {
                seen.delete(nums[l]);
                curSum -= nums[l];
                l++;
            }

            seen.add(nums[r]);
            curSum += nums[r];

            if (r - l + 1 === k) {
                res = Math.max(res, curSum);
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(k)$

> Where $n$ is the length of `nums` and $k$ is the target subarray length.

---

## 3. Sliding Window (Frequency Array)

### Intuition

Because the constraints guarantee $1 \le \text{nums}[i] \le 10^5$, we can replace the hash map with a direct-indexed frequency array `counts` of size `maxVal + 1`.
We also maintain an integer `distinct` that increments when an element's count changes from `0` to `1` and decrements when an element's count drops back to `0`.
This eliminates hashing overhead and gives better cache locality while keeping the same fixed-size sliding window logic.

### Algorithm

1. Find the maximum value `maxVal` in `nums`, and allocate an integer array `counts` of length `maxVal + 1` initialized to `0`.
2. Initialize `distinct = 0`, `curSum = 0`, and `res = 0`.
3. Iterate `i` from `0` to `n - 1`:
    - Add `nums[i]` to `curSum`. If `counts[nums[i]] == 0`, increment `distinct`. Increment `counts[nums[i]]`.
    - If `i >= k`, let `old = nums[i - k]`. Subtract `old` from `curSum`, decrement `counts[old]`, and if `counts[old] == 0`, decrement `distinct`.
    - If `i >= k - 1` and `distinct == k`, update `res = max(res, curSum)`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def maximumSubarraySum(self, nums: List[int], k: int) -> int:
        maxVal = max(nums)
        counts = [0] * (maxVal + 1)
        distinct = 0
        curSum = 0
        res = 0

        for i, x in enumerate(nums):
            curSum += x
            if counts[x] == 0:
                distinct += 1
            counts[x] += 1

            if i >= k:
                old = nums[i - k]
                curSum -= old
                counts[old] -= 1
                if counts[old] == 0:
                    distinct -= 1

            if i >= k - 1 and distinct == k:
                res = max(res, curSum)

        return res
```

```java
public class Solution {
    public long maximumSubarraySum(int[] nums, int k) {
        int maxVal = 0;
        for (int x : nums) {
            maxVal = Math.max(maxVal, x);
        }

        int[] counts = new int[maxVal + 1];
        int distinct = 0;
        long curSum = 0, res = 0;

        for (int i = 0; i < nums.length; i++) {
            curSum += nums[i];
            if (counts[nums[i]]++ == 0) {
                distinct++;
            }

            if (i >= k) {
                int old = nums[i - k];
                curSum -= old;
                if (--counts[old] == 0) {
                    distinct--;
                }
            }

            if (i >= k - 1 && distinct == k) {
                res = Math.max(res, curSum);
            }
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    long long maximumSubarraySum(vector<int>& nums, int k) {
        int maxVal = 0;
        for (int x : nums) {
            maxVal = max(maxVal, x);
        }

        vector<int> counts(maxVal + 1, 0);
        int distinct = 0;
        long long curSum = 0, res = 0;

        for (int i = 0; i < (int)nums.size(); i++) {
            curSum += nums[i];
            if (counts[nums[i]]++ == 0) {
                distinct++;
            }

            if (i >= k) {
                int old = nums[i - k];
                curSum -= old;
                if (--counts[old] == 0) {
                    distinct--;
                }
            }

            if (i >= k - 1 && distinct == k) {
                res = max(res, curSum);
            }
        }

        return res;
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
        let maxVal = 0;
        for (const x of nums) {
            if (x > maxVal) maxVal = x;
        }

        const counts = new Int32Array(maxVal + 1);
        let distinct = 0;
        let curSum = 0;
        let res = 0;

        for (let i = 0; i < nums.length; i++) {
            curSum += nums[i];
            if (counts[nums[i]]++ === 0) {
                distinct++;
            }

            if (i >= k) {
                const old = nums[i - k];
                curSum -= old;
                if (--counts[old] === 0) {
                    distinct--;
                }
            }

            if (i >= k - 1 && distinct === k) {
                res = Math.max(res, curSum);
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public long MaximumSubarraySum(int[] nums, int k) {
        int maxVal = 0;
        foreach (int x in nums) {
            if (x > maxVal) {
                maxVal = x;
            }
        }

        int[] counts = new int[maxVal + 1];
        int distinct = 0;
        long curSum = 0, res = 0;

        for (int i = 0; i < nums.Length; i++) {
            curSum += nums[i];
            if (counts[nums[i]]++ == 0) {
                distinct++;
            }

            if (i >= k) {
                int old = nums[i - k];
                curSum -= old;
                if (--counts[old] == 0) {
                    distinct--;
                }
            }

            if (i >= k - 1 && distinct == k) {
                res = Math.Max(res, curSum);
            }
        }

        return res;
    }
}
```

```go
func maximumSubarraySum(nums []int, k int) int64 {
    maxVal := 0
    for _, x := range nums {
        if x > maxVal {
            maxVal = x
        }
    }

    counts := make([]int, maxVal+1)
    distinct := 0
    var curSum, res int64

    for i, x := range nums {
        curSum += int64(x)
        if counts[x] == 0 {
            distinct++
        }
        counts[x]++

        if i >= k {
            old := nums[i-k]
            curSum -= int64(old)
            counts[old]--
            if counts[old] == 0 {
                distinct--
            }
        }

        if i >= k-1 && distinct == k {
            if curSum > res {
                res = curSum
            }
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun maximumSubarraySum(nums: IntArray, k: Int): Long {
        var maxVal = 0
        for (x in nums) {
            if (x > maxVal) maxVal = x
        }

        val counts = IntArray(maxVal + 1)
        var distinct = 0
        var curSum = 0L
        var res = 0L

        for (i in nums.indices) {
            curSum += nums[i]
            if (counts[nums[i]]++ == 0) {
                distinct++
            }

            if (i >= k) {
                val old = nums[i - k]
                curSum -= old
                if (--counts[old] == 0) {
                    distinct--
                }
            }

            if (i >= k - 1 && distinct == k) {
                res = maxOf(res, curSum)
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func maximumSubarraySum(_ nums: [Int], _ k: Int) -> Int {
        var maxVal = 0
        for x in nums {
            if x > maxVal { maxVal = x }
        }

        var counts = Array(repeating: 0, count: maxVal + 1)
        var distinct = 0
        var curSum = 0
        var res = 0

        for (i, x) in nums.enumerated() {
            curSum += x
            if counts[x] == 0 {
                distinct += 1
            }
            counts[x] += 1

            if i >= k {
                let old = nums[i - k]
                curSum -= old
                counts[old] -= 1
                if counts[old] == 0 {
                    distinct -= 1
                }
            }

            if i >= k - 1 && distinct == k {
                res = max(res, curSum)
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn maximum_subarray_sum(nums: Vec<i32>, k: i32) -> i64 {
        let k = k as usize;
        let max_val = *nums.iter().max().unwrap_or(&0) as usize;
        let mut counts = vec![0usize; max_val + 1];
        let mut distinct = 0usize;
        let mut cur_sum: i64 = 0;
        let mut res: i64 = 0;

        for (i, &x) in nums.iter().enumerate() {
            let xu = x as usize;
            cur_sum += x as i64;
            if counts[xu] == 0 {
                distinct += 1;
            }
            counts[xu] += 1;

            if i >= k {
                let old = nums[i - k] as usize;
                cur_sum -= old as i64;
                counts[old] -= 1;
                if counts[old] == 0 {
                    distinct -= 1;
                }
            }

            if i + 1 >= k && distinct == k {
                res = res.max(cur_sum);
            }
        }

        res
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
        let maxVal = 0;
        for (const x of nums) {
            if (x > maxVal) maxVal = x;
        }

        const counts = new Int32Array(maxVal + 1);
        let distinct = 0;
        let curSum = 0;
        let res = 0;

        for (let i = 0; i < nums.length; i++) {
            curSum += nums[i];
            if (counts[nums[i]]++ === 0) {
                distinct++;
            }

            if (i >= k) {
                const old = nums[i - k];
                curSum -= old;
                if (--counts[old] === 0) {
                    distinct--;
                }
            }

            if (i >= k - 1 && distinct === k) {
                res = Math.max(res, curSum);
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n + m)$
- Space complexity: $O(m)$

> Where $n$ is the length of `nums` and $m$ is the maximum value in `nums`.

---

## Common Pitfalls

### Integer Overflow in Running Sum

With up to $10^5$ elements each up to $10^5$, the subarray sum can reach $10^{10}$, which overflows a 32-bit signed integer. Always accumulate `curSum` and `res` in a 64-bit integer type (`long`, `long long`, `int64`, `i64`, or `Long`).

### Forgetting to Remove Zero-Count Keys from the Hash Map

In the hash map approach, decrementing a frequency to `0` without deleting the key inflates the map's reported size. Make sure to delete keys whose count reaches `0` (or track a separate `distinct` counter) so `count.size == k` accurately reflects distinct elements in the current window.
