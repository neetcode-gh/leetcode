## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Arrays** - Indexing, and measuring a subarray by its endpoints
- **Hash Maps** - Counting occurrences of each value, or grouping the indices where each value appears
- **Sliding Window** - Growing a window on the right and shrinking it from the left while a condition holds

---

## 1. Brute Force

### Intuition

Deleting at most `k` elements and then taking an equal subarray is the same as choosing a window of the original array and deleting everything in it that is not the window's most common value. If a window has length `len` and its most common value appears `f` times, the cost is `len - f` deletions, and what is left is an equal subarray of length `f`. So a window is usable exactly when `len - f <= k`, and it yields `f`.

The simplest way to search is to try every left end and extend to the right, tracking value counts, until the window becomes too expensive.

### Algorithm

1. Set `res = 0`.
2. For each left index `l` from `0` to `n - 1`:
    - Start with an empty count map and `maxFreq = 0`.
    - For each right index `r` from `l` to `n - 1`, increment the count of `nums[r]` and update `maxFreq`.
    - If `(r - l + 1) - maxFreq > k`, stop extending, since longer windows only cost more.
    - Otherwise update `res = max(res, maxFreq)`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def longestEqualSubarray(self, nums: List[int], k: int) -> int:
        n = len(nums)
        res = 0

        for l in range(n):
            count = defaultdict(int)
            max_freq = 0
            for r in range(l, n):
                count[nums[r]] += 1
                max_freq = max(max_freq, count[nums[r]])
                if (r - l + 1) - max_freq > k:
                    break
                res = max(res, max_freq)

        return res
```

```java
public class Solution {
    public int longestEqualSubarray(List<Integer> nums, int k) {
        int n = nums.size();
        int res = 0;

        for (int l = 0; l < n; l++) {
            Map<Integer, Integer> count = new HashMap<>();
            int maxFreq = 0;
            for (int r = l; r < n; r++) {
                int c = count.merge(nums.get(r), 1, Integer::sum);
                maxFreq = Math.max(maxFreq, c);
                if ((r - l + 1) - maxFreq > k) {
                    break;
                }
                res = Math.max(res, maxFreq);
            }
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int longestEqualSubarray(vector<int>& nums, int k) {
        int n = nums.size();
        int res = 0;

        for (int l = 0; l < n; l++) {
            unordered_map<int, int> count;
            int maxFreq = 0;
            for (int r = l; r < n; r++) {
                maxFreq = max(maxFreq, ++count[nums[r]]);
                if ((r - l + 1) - maxFreq > k) {
                    break;
                }
                res = max(res, maxFreq);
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
    longestEqualSubarray(nums, k) {
        const n = nums.length;
        let res = 0;

        for (let l = 0; l < n; l++) {
            const count = new Map();
            let maxFreq = 0;
            for (let r = l; r < n; r++) {
                const c = (count.get(nums[r]) || 0) + 1;
                count.set(nums[r], c);
                maxFreq = Math.max(maxFreq, c);
                if (r - l + 1 - maxFreq > k) {
                    break;
                }
                res = Math.max(res, maxFreq);
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int LongestEqualSubarray(IList<int> nums, int k) {
        int n = nums.Count;
        int res = 0;

        for (int l = 0; l < n; l++) {
            var count = new Dictionary<int, int>();
            int maxFreq = 0;
            for (int r = l; r < n; r++) {
                int c = count.GetValueOrDefault(nums[r], 0) + 1;
                count[nums[r]] = c;
                maxFreq = Math.Max(maxFreq, c);
                if ((r - l + 1) - maxFreq > k) {
                    break;
                }
                res = Math.Max(res, maxFreq);
            }
        }

        return res;
    }
}
```

```go
func longestEqualSubarray(nums []int, k int) int {
    n := len(nums)
    res := 0

    for l := 0; l < n; l++ {
        count := make(map[int]int)
        maxFreq := 0
        for r := l; r < n; r++ {
            count[nums[r]]++
            maxFreq = max(maxFreq, count[nums[r]])
            if (r-l+1)-maxFreq > k {
                break
            }
            res = max(res, maxFreq)
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun longestEqualSubarray(nums: List<Int>, k: Int): Int {
        val n = nums.size
        var res = 0

        for (l in 0 until n) {
            val count = HashMap<Int, Int>()
            var maxFreq = 0
            for (r in l until n) {
                val c = count.getOrDefault(nums[r], 0) + 1
                count[nums[r]] = c
                maxFreq = maxOf(maxFreq, c)
                if ((r - l + 1) - maxFreq > k) {
                    break
                }
                res = maxOf(res, maxFreq)
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func longestEqualSubarray(_ nums: [Int], _ k: Int) -> Int {
        let n = nums.count
        var res = 0

        for l in 0..<n {
            var count = [Int: Int]()
            var maxFreq = 0
            for r in l..<n {
                count[nums[r], default: 0] += 1
                maxFreq = max(maxFreq, count[nums[r]]!)
                if (r - l + 1) - maxFreq > k {
                    break
                }
                res = max(res, maxFreq)
            }
        }

        return res
    }
}
```

```rust
use std::collections::HashMap;

impl Solution {
    pub fn longest_equal_subarray(nums: Vec<i32>, k: i32) -> i32 {
        let n = nums.len();
        let mut res = 0;

        for l in 0..n {
            let mut count: HashMap<i32, i32> = HashMap::new();
            let mut max_freq = 0;
            for r in l..n {
                let c = count.entry(nums[r]).or_insert(0);
                *c += 1;
                max_freq = max_freq.max(*c);
                if (r - l + 1) as i32 - max_freq > k {
                    break;
                }
                res = res.max(max_freq);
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
    longestEqualSubarray(nums: number[], k: number): number {
        const n = nums.length;
        let res = 0;

        for (let l = 0; l < n; l++) {
            const count = new Map<number, number>();
            let maxFreq = 0;
            for (let r = l; r < n; r++) {
                const c = (count.get(nums[r]) || 0) + 1;
                count.set(nums[r], c);
                maxFreq = Math.max(maxFreq, c);
                if (r - l + 1 - maxFreq > k) {
                    break;
                }
                res = Math.max(res, maxFreq);
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^2)$
- Space complexity: $O(n)$

> Where $n$ is the length of `nums`.

---

## 2. Sliding Window (Non-Shrinking)

### Intuition

Using the same condition as before, a window `[l, r]` is valid when `(r - l + 1) - maxFreq <= k`, where `maxFreq` is the highest count of any value in the window. Rather than restarting from every `l`, we keep one window moving to the right and let it only ever **stay the same size or grow**.

For each new `r`, add `nums[r]` and update `maxFreq`. If the window is now too costly, slide it by moving `l` forward exactly once. We never shrink it further. This works because the answer can only improve when `maxFreq` improves, and `maxFreq` is only ever raised by a new element at `r`. A stale `maxFreq` (larger than the true maximum of the current window) can only keep the window at its previous size and cannot make the answer wrong. So the final `maxFreq` is the answer.

Values lie in `1..n`, so a plain array can hold the counts.

### Algorithm

1. Create `count` of size `n + 1`, and set `l = 0`, `maxFreq = 0`.
2. For each `r` from `0` to `n - 1`:
    - Increment `count[nums[r]]` and update `maxFreq = max(maxFreq, count[nums[r]])`.
    - If `(r - l + 1) - maxFreq > k`:
        - Decrement `count[nums[l]]` and increment `l`.
3. Return `maxFreq`.

::tabs-start

```python
class Solution:
    def longestEqualSubarray(self, nums: List[int], k: int) -> int:
        count = [0] * (len(nums) + 1)
        l = 0
        max_freq = 0

        for r in range(len(nums)):
            count[nums[r]] += 1
            max_freq = max(max_freq, count[nums[r]])
            if (r - l + 1) - max_freq > k:
                count[nums[l]] -= 1
                l += 1

        return max_freq
```

```java
public class Solution {
    public int longestEqualSubarray(List<Integer> nums, int k) {
        int n = nums.size();
        int[] count = new int[n + 1];
        int l = 0, maxFreq = 0;

        for (int r = 0; r < n; r++) {
            count[nums.get(r)]++;
            maxFreq = Math.max(maxFreq, count[nums.get(r)]);
            if ((r - l + 1) - maxFreq > k) {
                count[nums.get(l)]--;
                l++;
            }
        }

        return maxFreq;
    }
}
```

```cpp
class Solution {
public:
    int longestEqualSubarray(vector<int>& nums, int k) {
        int n = nums.size();
        vector<int> count(n + 1, 0);
        int l = 0, maxFreq = 0;

        for (int r = 0; r < n; r++) {
            maxFreq = max(maxFreq, ++count[nums[r]]);
            if ((r - l + 1) - maxFreq > k) {
                count[nums[l]]--;
                l++;
            }
        }

        return maxFreq;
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
    longestEqualSubarray(nums, k) {
        const n = nums.length;
        const count = new Array(n + 1).fill(0);
        let l = 0, maxFreq = 0;

        for (let r = 0; r < n; r++) {
            count[nums[r]]++;
            maxFreq = Math.max(maxFreq, count[nums[r]]);
            if (r - l + 1 - maxFreq > k) {
                count[nums[l]]--;
                l++;
            }
        }

        return maxFreq;
    }
}
```

```csharp
public class Solution {
    public int LongestEqualSubarray(IList<int> nums, int k) {
        int n = nums.Count;
        int[] count = new int[n + 1];
        int l = 0, maxFreq = 0;

        for (int r = 0; r < n; r++) {
            count[nums[r]]++;
            maxFreq = Math.Max(maxFreq, count[nums[r]]);
            if ((r - l + 1) - maxFreq > k) {
                count[nums[l]]--;
                l++;
            }
        }

        return maxFreq;
    }
}
```

```go
func longestEqualSubarray(nums []int, k int) int {
    n := len(nums)
    count := make([]int, n+1)
    l, maxFreq := 0, 0

    for r := 0; r < n; r++ {
        count[nums[r]]++
        maxFreq = max(maxFreq, count[nums[r]])
        if (r-l+1)-maxFreq > k {
            count[nums[l]]--
            l++
        }
    }

    return maxFreq
}
```

```kotlin
class Solution {
    fun longestEqualSubarray(nums: List<Int>, k: Int): Int {
        val n = nums.size
        val count = IntArray(n + 1)
        var l = 0
        var maxFreq = 0

        for (r in 0 until n) {
            count[nums[r]]++
            maxFreq = maxOf(maxFreq, count[nums[r]])
            if ((r - l + 1) - maxFreq > k) {
                count[nums[l]]--
                l++
            }
        }

        return maxFreq
    }
}
```

```swift
class Solution {
    func longestEqualSubarray(_ nums: [Int], _ k: Int) -> Int {
        let n = nums.count
        var count = [Int](repeating: 0, count: n + 1)
        var l = 0
        var maxFreq = 0

        for r in 0..<n {
            count[nums[r]] += 1
            maxFreq = max(maxFreq, count[nums[r]])
            if (r - l + 1) - maxFreq > k {
                count[nums[l]] -= 1
                l += 1
            }
        }

        return maxFreq
    }
}
```

```rust
impl Solution {
    pub fn longest_equal_subarray(nums: Vec<i32>, k: i32) -> i32 {
        let n = nums.len();
        let mut count = vec![0i32; n + 1];
        let mut l = 0;
        let mut max_freq = 0;

        for r in 0..n {
            count[nums[r] as usize] += 1;
            max_freq = max_freq.max(count[nums[r] as usize]);
            if (r - l + 1) as i32 - max_freq > k {
                count[nums[l] as usize] -= 1;
                l += 1;
            }
        }

        max_freq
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
    longestEqualSubarray(nums: number[], k: number): number {
        const n = nums.length;
        const count: number[] = new Array(n + 1).fill(0);
        let l = 0, maxFreq = 0;

        for (let r = 0; r < n; r++) {
            count[nums[r]]++;
            maxFreq = Math.max(maxFreq, count[nums[r]]);
            if (r - l + 1 - maxFreq > k) {
                count[nums[l]]--;
                l++;
            }
        }

        return maxFreq;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the length of `nums`.

---

## 3. Two Pointers on Positions of Each Value

### Intuition

Fix a value `x` and write down the sorted indices where it occurs: `pos[0] < pos[1] < ...`. To keep the occurrences `pos[l..r]` and make them one contiguous block, every other element between `pos[l]` and `pos[r]` must be deleted. There are `pos[r] - pos[l] + 1` elements in that span, `r - l + 1` of which are `x`, so the number of deletions is

`pos[r] - pos[l] - (r - l)`.

This cost never decreases when `r` grows or `l` shrinks, so for each value a two-pointer scan works: advance `r`, and while the cost exceeds `k` advance `l`. The best equal subarray for `x` has length `r - l + 1`, and the answer is the maximum over all values.

### Algorithm

1. Build `positions`, mapping each value to the list of its indices in increasing order.
2. Set `res = 0`. For each list `pos`:
    - Set `l = 0`.
    - For each `r` from `0` to `len(pos) - 1`:
        - While `pos[r] - pos[l] - (r - l) > k`, increment `l`.
        - Update `res = max(res, r - l + 1)`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def longestEqualSubarray(self, nums: List[int], k: int) -> int:
        positions = defaultdict(list)
        for i, x in enumerate(nums):
            positions[x].append(i)

        res = 0
        for pos in positions.values():
            l = 0
            for r in range(len(pos)):
                while pos[r] - pos[l] - (r - l) > k:
                    l += 1
                res = max(res, r - l + 1)
        return res
```

```java
public class Solution {
    public int longestEqualSubarray(List<Integer> nums, int k) {
        Map<Integer, List<Integer>> positions = new HashMap<>();
        for (int i = 0; i < nums.size(); i++) {
            positions.computeIfAbsent(nums.get(i), key -> new ArrayList<>()).add(i);
        }

        int res = 0;
        for (List<Integer> pos : positions.values()) {
            int l = 0;
            for (int r = 0; r < pos.size(); r++) {
                while (pos.get(r) - pos.get(l) - (r - l) > k) {
                    l++;
                }
                res = Math.max(res, r - l + 1);
            }
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    int longestEqualSubarray(vector<int>& nums, int k) {
        unordered_map<int, vector<int>> positions;
        for (int i = 0; i < (int)nums.size(); i++) {
            positions[nums[i]].push_back(i);
        }

        int res = 0;
        for (auto& [x, pos] : positions) {
            int l = 0;
            for (int r = 0; r < (int)pos.size(); r++) {
                while (pos[r] - pos[l] - (r - l) > k) {
                    l++;
                }
                res = max(res, r - l + 1);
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
    longestEqualSubarray(nums, k) {
        const positions = new Map();
        for (let i = 0; i < nums.length; i++) {
            if (!positions.has(nums[i])) {
                positions.set(nums[i], []);
            }
            positions.get(nums[i]).push(i);
        }

        let res = 0;
        for (const pos of positions.values()) {
            let l = 0;
            for (let r = 0; r < pos.length; r++) {
                while (pos[r] - pos[l] - (r - l) > k) {
                    l++;
                }
                res = Math.max(res, r - l + 1);
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int LongestEqualSubarray(IList<int> nums, int k) {
        var positions = new Dictionary<int, List<int>>();
        for (int i = 0; i < nums.Count; i++) {
            if (!positions.ContainsKey(nums[i])) {
                positions[nums[i]] = new List<int>();
            }
            positions[nums[i]].Add(i);
        }

        int res = 0;
        foreach (var pos in positions.Values) {
            int l = 0;
            for (int r = 0; r < pos.Count; r++) {
                while (pos[r] - pos[l] - (r - l) > k) {
                    l++;
                }
                res = Math.Max(res, r - l + 1);
            }
        }
        return res;
    }
}
```

```go
func longestEqualSubarray(nums []int, k int) int {
    positions := make(map[int][]int)
    for i, x := range nums {
        positions[x] = append(positions[x], i)
    }

    res := 0
    for _, pos := range positions {
        l := 0
        for r := 0; r < len(pos); r++ {
            for pos[r]-pos[l]-(r-l) > k {
                l++
            }
            res = max(res, r-l+1)
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun longestEqualSubarray(nums: List<Int>, k: Int): Int {
        val positions = HashMap<Int, ArrayList<Int>>()
        for (i in nums.indices) {
            positions.getOrPut(nums[i]) { ArrayList() }.add(i)
        }

        var res = 0
        for (pos in positions.values) {
            var l = 0
            for (r in pos.indices) {
                while (pos[r] - pos[l] - (r - l) > k) {
                    l++
                }
                res = maxOf(res, r - l + 1)
            }
        }
        return res
    }
}
```

```swift
class Solution {
    func longestEqualSubarray(_ nums: [Int], _ k: Int) -> Int {
        var positions = [Int: [Int]]()
        for (i, x) in nums.enumerated() {
            positions[x, default: []].append(i)
        }

        var res = 0
        for pos in positions.values {
            var l = 0
            for r in 0..<pos.count {
                while pos[r] - pos[l] - (r - l) > k {
                    l += 1
                }
                res = max(res, r - l + 1)
            }
        }
        return res
    }
}
```

```rust
use std::collections::HashMap;

impl Solution {
    pub fn longest_equal_subarray(nums: Vec<i32>, k: i32) -> i32 {
        let mut positions: HashMap<i32, Vec<i32>> = HashMap::new();
        for (i, &x) in nums.iter().enumerate() {
            positions.entry(x).or_default().push(i as i32);
        }

        let mut res = 0;
        for pos in positions.values() {
            let mut l = 0;
            for r in 0..pos.len() {
                while pos[r] - pos[l] - (r - l) as i32 > k {
                    l += 1;
                }
                res = res.max((r - l + 1) as i32);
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
    longestEqualSubarray(nums: number[], k: number): number {
        const positions = new Map<number, number[]>();
        for (let i = 0; i < nums.length; i++) {
            if (!positions.has(nums[i])) {
                positions.set(nums[i], []);
            }
            positions.get(nums[i])!.push(i);
        }

        let res = 0;
        for (const pos of positions.values()) {
            let l = 0;
            for (let r = 0; r < pos.length; r++) {
                while (pos[r] - pos[l] - (r - l) > k) {
                    l++;
                }
                res = Math.max(res, r - l + 1);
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

> Where $n$ is the length of `nums`.

---

## Common Pitfalls

### Counting the Elements Between Occurrences Incorrectly

When keeping `pos[l..r]`, the deletions are the elements strictly between the chosen occurrences that are not `x`, which is `pos[r] - pos[l] + 1 - (r - l + 1)`, i.e. `pos[r] - pos[l] - (r - l)`. Using `pos[r] - pos[l]` alone counts the kept `x`s as deletions and shrinks the answer.

### Treating the Window Size as the Answer

In the window approach the equal subarray after deletions has length `maxFreq`, not the window length `r - l + 1`. The window also contains the elements that were deleted. Return the largest frequency reached, not the largest window.

### Forgetting That Different Values Do Not Interact

Deleting elements to build a run of `x` never helps a different value's run, because each run is judged on its own. Mixing counts of different values into one cost, instead of using the frequency of a single value, overestimates how much can be kept.
