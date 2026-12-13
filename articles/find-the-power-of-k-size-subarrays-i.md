## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Fixed-Size Sliding Window** - Evaluating every contiguous subarray of length `k`
- **Prefix Sums** - Querying the number of valid adjacent transitions within any range in $O(1)$ time
- **Consecutive Sequence Tracking** - Maintaining the length of the current increasing run in a single pass

---

## 1. Brute Force

### Intuition

Because `nums.length` is at most `500`, we can directly check each of the `n - k + 1` subarrays of length `k`. A subarray `nums[i..i + k - 1]` is sorted and consecutive if and only if every element after the first equals its predecessor plus `1`. When that holds, the subarray's largest element is simply its last element `nums[i + k - 1]`; otherwise, its power is `-1`.

### Algorithm

1. Let `n` be the length of `nums`, and allocate a result array `res` of length `n - k + 1`.
2. For each starting index `i` from `0` to `n - k`:
   - Set `isConsecutive = true`.
   - For `j` from `i + 1` to `i + k - 1`:
     - If `nums[j] != nums[j - 1] + 1`, set `isConsecutive = false` and break.
   - Set `res[i] = nums[i + k - 1]` if `isConsecutive` is `true`, otherwise `-1`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def resultsArray(self, nums: List[int], k: int) -> List[int]:
        n = len(nums)
        res = [-1] * (n - k + 1)

        for i in range(n - k + 1):
            is_consecutive = True
            for j in range(i + 1, i + k):
                if nums[j] != nums[j - 1] + 1:
                    is_consecutive = False
                    break
            if is_consecutive:
                res[i] = nums[i + k - 1]

        return res
```

```java
public class Solution {
    public int[] resultsArray(int[] nums, int k) {
        int n = nums.length;
        int[] res = new int[n - k + 1];

        for (int i = 0; i <= n - k; i++) {
            boolean isConsecutive = true;
            for (int j = i + 1; j < i + k; j++) {
                if (nums[j] != nums[j - 1] + 1) {
                    isConsecutive = false;
                    break;
                }
            }
            res[i] = isConsecutive ? nums[i + k - 1] : -1;
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<int> resultsArray(vector<int>& nums, int k) {
        int n = nums.size();
        vector<int> res(n - k + 1, -1);

        for (int i = 0; i <= n - k; i++) {
            bool isConsecutive = true;
            for (int j = i + 1; j < i + k; j++) {
                if (nums[j] != nums[j - 1] + 1) {
                    isConsecutive = false;
                    break;
                }
            }
            if (isConsecutive) {
                res[i] = nums[i + k - 1];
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
     * @return {number[]}
     */
    resultsArray(nums, k) {
        const n = nums.length;
        const res = new Array(n - k + 1).fill(-1);

        for (let i = 0; i <= n - k; i++) {
            let isConsecutive = true;
            for (let j = i + 1; j < i + k; j++) {
                if (nums[j] !== nums[j - 1] + 1) {
                    isConsecutive = false;
                    break;
                }
            }
            if (isConsecutive) {
                res[i] = nums[i + k - 1];
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int[] ResultsArray(int[] nums, int k) {
        int n = nums.Length;
        int[] res = new int[n - k + 1];

        for (int i = 0; i <= n - k; i++) {
            bool isConsecutive = true;
            for (int j = i + 1; j < i + k; j++) {
                if (nums[j] != nums[j - 1] + 1) {
                    isConsecutive = false;
                    break;
                }
            }
            res[i] = isConsecutive ? nums[i + k - 1] : -1;
        }

        return res;
    }
}
```

```go
func resultsArray(nums []int, k int) []int {
    n := len(nums)
    res := make([]int, n-k+1)

    for i := 0; i <= n-k; i++ {
        isConsecutive := true
        for j := i + 1; j < i+k; j++ {
            if nums[j] != nums[j-1]+1 {
                isConsecutive = false
                break
            }
        }
        if isConsecutive {
            res[i] = nums[i+k-1]
        } else {
            res[i] = -1
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun resultsArray(nums: IntArray, k: Int): IntArray {
        val n = nums.size
        val res = IntArray(n - k + 1) { -1 }

        for (i in 0..n - k) {
            var isConsecutive = true
            for (j in i + 1 until i + k) {
                if (nums[j] != nums[j - 1] + 1) {
                    isConsecutive = false
                    break
                }
            }
            if (isConsecutive) {
                res[i] = nums[i + k - 1]
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func resultsArray(_ nums: [Int], _ k: Int) -> [Int] {
        let n = nums.count
        var res = Array(repeating: -1, count: n - k + 1)

        for i in 0...(n - k) {
            var isConsecutive = true
            for j in (i + 1)..<(i + k) {
                if nums[j] != nums[j - 1] + 1 {
                    isConsecutive = false
                    break
                }
            }
            if isConsecutive {
                res[i] = nums[i + k - 1]
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn results_array(nums: Vec<i32>, k: i32) -> Vec<i32> {
        let n = nums.len();
        let k = k as usize;
        let mut res = vec![-1; n - k + 1];

        for i in 0..=(n - k) {
            let mut is_consecutive = true;
            for j in (i + 1)..(i + k) {
                if nums[j] != nums[j - 1] + 1 {
                    is_consecutive = false;
                    break;
                }
            }
            if is_consecutive {
                res[i] = nums[i + k - 1];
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
     * @return {number[]}
     */
    resultsArray(nums: number[], k: number): number[] {
        const n = nums.length;
        const res: number[] = new Array(n - k + 1).fill(-1);

        for (let i = 0; i <= n - k; i++) {
            let isConsecutive = true;
            for (let j = i + 1; j < i + k; j++) {
                if (nums[j] !== nums[j - 1] + 1) {
                    isConsecutive = false;
                    break;
                }
            }
            if (isConsecutive) {
                res[i] = nums[i + k - 1];
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot k)$
- Space complexity: $O(1)$ extra space, $O(n - k + 1)$ for the output array

> Where $n$ is the length of `nums` and $k$ is the subarray size.

---

## 2. Prefix Sum

### Intuition

Checking each window from scratch repeats adjacent comparisons between overlapping windows. Instead, we can record whether each transition `(i - 1, i)` increases by `1` in a prefix sum array `prefix`, where `prefix[i]` counts how many consecutive-increasing transitions occur in `nums[0..i]`.

A subarray `nums[i..i + k - 1]` has `k - 1` adjacent pairs, so it is consecutive and sorted if and only if `prefix[i + k - 1] - prefix[i] == k - 1`. This checks each window in $O(1)$ time, including the `k == 1` edge case where `prefix[i] - prefix[i] == 0 == k - 1`.

### Algorithm

1. Let `n` be the length of `nums`. Create an integer array `prefix` of size `n` with `prefix[0] = 0`.
2. For `i` from `1` to `n - 1`:
   - Set `prefix[i] = prefix[i - 1] + (1 if nums[i] == nums[i - 1] + 1 else 0)`.
3. Allocate `res` of length `n - k + 1`.
4. For `i` from `0` to `n - k`:
   - If `prefix[i + k - 1] - prefix[i] == k - 1`, set `res[i] = nums[i + k - 1]`; otherwise set `res[i] = -1`.
5. Return `res`.

::tabs-start

```python
class Solution:
    def resultsArray(self, nums: List[int], k: int) -> List[int]:
        n = len(nums)
        prefix = [0] * n
        for i in range(1, n):
            prefix[i] = prefix[i - 1] + (1 if nums[i] == nums[i - 1] + 1 else 0)

        res = [-1] * (n - k + 1)
        for i in range(n - k + 1):
            if prefix[i + k - 1] - prefix[i] == k - 1:
                res[i] = nums[i + k - 1]

        return res
```

```java
public class Solution {
    public int[] resultsArray(int[] nums, int k) {
        int n = nums.length;
        int[] prefix = new int[n];
        for (int i = 1; i < n; i++) {
            prefix[i] = prefix[i - 1] + (nums[i] == nums[i - 1] + 1 ? 1 : 0);
        }

        int[] res = new int[n - k + 1];
        for (int i = 0; i <= n - k; i++) {
            res[i] = (prefix[i + k - 1] - prefix[i] == k - 1) ? nums[i + k - 1] : -1;
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<int> resultsArray(vector<int>& nums, int k) {
        int n = nums.size();
        vector<int> prefix(n, 0);
        for (int i = 1; i < n; i++) {
            prefix[i] = prefix[i - 1] + (nums[i] == nums[i - 1] + 1 ? 1 : 0);
        }

        vector<int> res(n - k + 1, -1);
        for (int i = 0; i <= n - k; i++) {
            if (prefix[i + k - 1] - prefix[i] == k - 1) {
                res[i] = nums[i + k - 1];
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
     * @return {number[]}
     */
    resultsArray(nums, k) {
        const n = nums.length;
        const prefix = new Array(n).fill(0);
        for (let i = 1; i < n; i++) {
            prefix[i] = prefix[i - 1] + (nums[i] === nums[i - 1] + 1 ? 1 : 0);
        }

        const res = new Array(n - k + 1).fill(-1);
        for (let i = 0; i <= n - k; i++) {
            if (prefix[i + k - 1] - prefix[i] === k - 1) {
                res[i] = nums[i + k - 1];
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int[] ResultsArray(int[] nums, int k) {
        int n = nums.Length;
        int[] prefix = new int[n];
        for (int i = 1; i < n; i++) {
            prefix[i] = prefix[i - 1] + (nums[i] == nums[i - 1] + 1 ? 1 : 0);
        }

        int[] res = new int[n - k + 1];
        for (int i = 0; i <= n - k; i++) {
            res[i] = (prefix[i + k - 1] - prefix[i] == k - 1) ? nums[i + k - 1] : -1;
        }

        return res;
    }
}
```

```go
func resultsArray(nums []int, k int) []int {
    n := len(nums)
    prefix := make([]int, n)
    for i := 1; i < n; i++ {
        prefix[i] = prefix[i-1]
        if nums[i] == nums[i-1]+1 {
            prefix[i]++
        }
    }

    res := make([]int, n-k+1)
    for i := 0; i <= n-k; i++ {
        if prefix[i+k-1]-prefix[i] == k-1 {
            res[i] = nums[i+k-1]
        } else {
            res[i] = -1
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun resultsArray(nums: IntArray, k: Int): IntArray {
        val n = nums.size
        val prefix = IntArray(n)
        for (i in 1 until n) {
            prefix[i] = prefix[i - 1] + if (nums[i] == nums[i - 1] + 1) 1 else 0
        }

        val res = IntArray(n - k + 1) { -1 }
        for (i in 0..n - k) {
            if (prefix[i + k - 1] - prefix[i] == k - 1) {
                res[i] = nums[i + k - 1]
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func resultsArray(_ nums: [Int], _ k: Int) -> [Int] {
        let n = nums.count
        var prefix = Array(repeating: 0, count: n)
        for i in 1..<n {
            prefix[i] = prefix[i - 1] + (nums[i] == nums[i - 1] + 1 ? 1 : 0)
        }

        var res = Array(repeating: -1, count: n - k + 1)
        for i in 0...(n - k) {
            if prefix[i + k - 1] - prefix[i] == k - 1 {
                res[i] = nums[i + k - 1]
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn results_array(nums: Vec<i32>, k: i32) -> Vec<i32> {
        let n = nums.len();
        let k = k as usize;
        let mut prefix = vec![0usize; n];
        for i in 1..n {
            prefix[i] = prefix[i - 1] + usize::from(nums[i] == nums[i - 1] + 1);
        }

        let mut res = vec![-1; n - k + 1];
        for i in 0..=(n - k) {
            if prefix[i + k - 1] - prefix[i] == k - 1 {
                res[i] = nums[i + k - 1];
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
     * @return {number[]}
     */
    resultsArray(nums: number[], k: number): number[] {
        const n = nums.length;
        const prefix: number[] = new Array(n).fill(0);
        for (let i = 1; i < n; i++) {
            prefix[i] = prefix[i - 1] + (nums[i] === nums[i - 1] + 1 ? 1 : 0);
        }

        const res: number[] = new Array(n - k + 1).fill(-1);
        for (let i = 0; i <= n - k; i++) {
            if (prefix[i + k - 1] - prefix[i] === k - 1) {
                res[i] = nums[i + k - 1];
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

## 3. Sliding Window

### Intuition

Instead of storing an entire prefix array, we only need a single counter `consecCount` tracking the length of the current consecutive-increasing run ending at index `r`. Whenever `nums[r] == nums[r - 1] + 1`, the run grows by `1`; otherwise, it resets to `1`.

Once `r >= k - 1`, the `k`-length window `[r - k + 1, r]` is valid if and only if `consecCount >= k`. If so, its power is `nums[r]`; otherwise, it is `-1`. This achieves $O(n)$ time with $O(1)$ extra space.

### Algorithm

1. Let `n` be the length of `nums`, allocate `res` of length `n - k + 1`, and initialize `consecCount = 0`.
2. Iterate `r` from `0` to `n - 1`:
   - If `r > 0` and `nums[r] == nums[r - 1] + 1`, increment `consecCount`; otherwise set `consecCount = 1`.
   - If `r >= k - 1`:
     - Set `res[r - k + 1] = nums[r]` if `consecCount >= k`, else `-1`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def resultsArray(self, nums: List[int], k: int) -> List[int]:
        n = len(nums)
        res = [-1] * (n - k + 1)
        consec_count = 0

        for r in range(n):
            if r > 0 and nums[r] == nums[r - 1] + 1:
                consec_count += 1
            else:
                consec_count = 1
            if r >= k - 1 and consec_count >= k:
                res[r - k + 1] = nums[r]

        return res
```

```java
public class Solution {
    public int[] resultsArray(int[] nums, int k) {
        int n = nums.length;
        int[] res = new int[n - k + 1];
        int consecCount = 0;

        for (int r = 0; r < n; r++) {
            if (r > 0 && nums[r] == nums[r - 1] + 1) {
                consecCount++;
            } else {
                consecCount = 1;
            }
            if (r >= k - 1) {
                res[r - k + 1] = consecCount >= k ? nums[r] : -1;
            }
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<int> resultsArray(vector<int>& nums, int k) {
        int n = nums.size();
        vector<int> res(n - k + 1, -1);
        int consecCount = 0;

        for (int r = 0; r < n; r++) {
            if (r > 0 && nums[r] == nums[r - 1] + 1) {
                consecCount++;
            } else {
                consecCount = 1;
            }
            if (r >= k - 1 && consecCount >= k) {
                res[r - k + 1] = nums[r];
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
     * @return {number[]}
     */
    resultsArray(nums, k) {
        const n = nums.length;
        const res = new Array(n - k + 1).fill(-1);
        let consecCount = 0;

        for (let r = 0; r < n; r++) {
            if (r > 0 && nums[r] === nums[r - 1] + 1) {
                consecCount++;
            } else {
                consecCount = 1;
            }
            if (r >= k - 1 && consecCount >= k) {
                res[r - k + 1] = nums[r];
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int[] ResultsArray(int[] nums, int k) {
        int n = nums.Length;
        int[] res = new int[n - k + 1];
        int consecCount = 0;

        for (int r = 0; r < n; r++) {
            if (r > 0 && nums[r] == nums[r - 1] + 1) {
                consecCount++;
            } else {
                consecCount = 1;
            }
            if (r >= k - 1) {
                res[r - k + 1] = consecCount >= k ? nums[r] : -1;
            }
        }

        return res;
    }
}
```

```go
func resultsArray(nums []int, k int) []int {
    n := len(nums)
    res := make([]int, n-k+1)
    consecCount := 0

    for r := 0; r < n; r++ {
        if r > 0 && nums[r] == nums[r-1]+1 {
            consecCount++
        } else {
            consecCount = 1
        }
        if r >= k-1 {
            if consecCount >= k {
                res[r-k+1] = nums[r]
            } else {
                res[r-k+1] = -1
            }
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun resultsArray(nums: IntArray, k: Int): IntArray {
        val n = nums.size
        val res = IntArray(n - k + 1) { -1 }
        var consecCount = 0

        for (r in 0 until n) {
            if (r > 0 && nums[r] == nums[r - 1] + 1) {
                consecCount++
            } else {
                consecCount = 1
            }
            if (r >= k - 1 && consecCount >= k) {
                res[r - k + 1] = nums[r]
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func resultsArray(_ nums: [Int], _ k: Int) -> [Int] {
        let n = nums.count
        var res = Array(repeating: -1, count: n - k + 1)
        var consecCount = 0

        for r in 0..<n {
            if r > 0 && nums[r] == nums[r - 1] + 1 {
                consecCount += 1
            } else {
                consecCount = 1
            }
            if r >= k - 1 && consecCount >= k {
                res[r - k + 1] = nums[r]
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn results_array(nums: Vec<i32>, k: i32) -> Vec<i32> {
        let n = nums.len();
        let k = k as usize;
        let mut res = vec![-1; n - k + 1];
        let mut consec_count = 0;

        for r in 0..n {
            if r > 0 && nums[r] == nums[r - 1] + 1 {
                consec_count += 1;
            } else {
                consec_count = 1;
            }
            if r + 1 >= k && consec_count >= k {
                res[r + 1 - k] = nums[r];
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
     * @return {number[]}
     */
    resultsArray(nums: number[], k: number): number[] {
        const n = nums.length;
        const res: number[] = new Array(n - k + 1).fill(-1);
        let consecCount = 0;

        for (let r = 0; r < n; r++) {
            if (r > 0 && nums[r] === nums[r - 1] + 1) {
                consecCount++;
            } else {
                consecCount = 1;
            }
            if (r >= k - 1 && consecCount >= k) {
                res[r - k + 1] = nums[r];
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$ extra space, $O(n - k + 1)$ for the output array

> Where $n$ is the length of `nums` and $k$ is the subarray size.

---

## Common Pitfalls

### Mishandling the `k = 1` Edge Case

When `k = 1`, every single-element subarray is trivially consecutive and sorted, so its power is the element itself. If a loop starts at `r = 1` instead of `r = 0` or skips checking `consecCount >= k` on index `0`, the first window `[nums[0]]` will be missed or filled with `-1`.

### Checking Strictly Increasing Instead of Consecutive Increasing

Verifying `nums[r] > nums[r - 1]` instead of `nums[r] == nums[r - 1] + 1` wrongly accepts subarrays like `[1, 3, 5]` that are sorted but have gaps between adjacent values. Every adjacent step must increase by exactly `1`.
