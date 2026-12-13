## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Sorting** - Reordering an array so elements can be searched or scanned monotonically
- **Binary Search** - Finding a boundary index in a sorted subarray in logarithmic time
- **Two Pointers** - Shrinking a search window from both ends to count valid pairs in linear time

---

## 1. Sorting + Binary Search

### Intuition

Notice that the condition `nums[i] + nums[j] + nums[k] < target` depends only on the values of the three chosen elements, not on their original order in `nums`. Any set of three distinct indices has a unique ascending ordering `(i, j, k)`, so sorting `nums` does not change the count of valid triplets.

Once `nums` is sorted, if we fix the first two elements `nums[i]` and `nums[j]` (`i < j`), we need to count how many indices `k > j` satisfy `nums[k] < target - nums[i] - nums[j]`. Because the subarray `nums[j + 1 .. n - 1]` is sorted, all valid `k` form a contiguous prefix starting at `j + 1`, so we can find its boundary with binary search.

### Algorithm

1. Sort `nums` in non-decreasing order. Let `n` be its length and initialize `res = 0`.
2. Iterate `i` from `0` to `n - 3`:
   - Iterate `j` from `i + 1` to `n - 2`:
     - Set `limit = target - nums[i] - nums[j]`.
     - Binary search in `[j + 1, n)` for the first index `l` where `nums[l] >= limit`.
     - All indices in `[j + 1, l - 1]` satisfy the inequality, so add `l - (j + 1)` to `res`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def threeSumSmaller(self, nums: List[int], target: int) -> int:
        nums.sort()
        n = len(nums)
        res = 0

        for i in range(n - 2):
            for j in range(i + 1, n - 1):
                limit = target - nums[i] - nums[j]
                l, r = j + 1, n
                while l < r:
                    mid = l + (r - l) // 2
                    if nums[mid] < limit:
                        l = mid + 1
                    else:
                        r = mid
                res += l - (j + 1)

        return res
```

```java
public class Solution {
    public int threeSumSmaller(int[] nums, int target) {
        Arrays.sort(nums);
        int n = nums.length;
        int res = 0;

        for (int i = 0; i < n - 2; i++) {
            for (int j = i + 1; j < n - 1; j++) {
                int limit = target - nums[i] - nums[j];
                int l = j + 1, r = n;
                while (l < r) {
                    int mid = l + (r - l) / 2;
                    if (nums[mid] < limit) {
                        l = mid + 1;
                    } else {
                        r = mid;
                    }
                }
                res += l - (j + 1);
            }
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int threeSumSmaller(vector<int>& nums, int target) {
        sort(nums.begin(), nums.end());
        int n = nums.size();
        int res = 0;

        for (int i = 0; i < n - 2; i++) {
            for (int j = i + 1; j < n - 1; j++) {
                int limit = target - nums[i] - nums[j];
                int l = j + 1, r = n;
                while (l < r) {
                    int mid = l + (r - l) / 2;
                    if (nums[mid] < limit) {
                        l = mid + 1;
                    } else {
                        r = mid;
                    }
                }
                res += l - (j + 1);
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
     * @param {number} target
     * @return {number}
     */
    threeSumSmaller(nums, target) {
        nums.sort((a, b) => a - b);
        const n = nums.length;
        let res = 0;

        for (let i = 0; i < n - 2; i++) {
            for (let j = i + 1; j < n - 1; j++) {
                const limit = target - nums[i] - nums[j];
                let l = j + 1;
                let r = n;
                while (l < r) {
                    const mid = l + Math.floor((r - l) / 2);
                    if (nums[mid] < limit) {
                        l = mid + 1;
                    } else {
                        r = mid;
                    }
                }
                res += l - (j + 1);
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int ThreeSumSmaller(int[] nums, int target) {
        Array.Sort(nums);
        int n = nums.Length;
        int res = 0;

        for (int i = 0; i < n - 2; i++) {
            for (int j = i + 1; j < n - 1; j++) {
                int limit = target - nums[i] - nums[j];
                int l = j + 1, r = n;
                while (l < r) {
                    int mid = l + (r - l) / 2;
                    if (nums[mid] < limit) {
                        l = mid + 1;
                    } else {
                        r = mid;
                    }
                }
                res += l - (j + 1);
            }
        }

        return res;
    }
}
```

```go
func threeSumSmaller(nums []int, target int) int {
    sort.Ints(nums)
    n := len(nums)
    res := 0

    for i := 0; i < n-2; i++ {
        for j := i + 1; j < n-1; j++ {
            limit := target - nums[i] - nums[j]
            l, r := j+1, n
            for l < r {
                mid := l + (r-l)/2
                if nums[mid] < limit {
                    l = mid + 1
                } else {
                    r = mid
                }
            }
            res += l - (j + 1)
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun threeSumSmaller(nums: IntArray, target: Int): Int {
        nums.sort()
        val n = nums.size
        var res = 0

        for (i in 0 until n - 2) {
            for (j in i + 1 until n - 1) {
                val limit = target - nums[i] - nums[j]
                var l = j + 1
                var r = n
                while (l < r) {
                    val mid = l + (r - l) / 2
                    if (nums[mid] < limit) {
                        l = mid + 1
                    } else {
                        r = mid
                    }
                }
                res += l - (j + 1)
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func threeSumSmaller(_ nums: [Int], _ target: Int) -> Int {
        var nums = nums
        nums.sort()
        let n = nums.count
        if n < 3 {
            return 0
        }
        var res = 0

        for i in 0..<(n - 2) {
            for j in (i + 1)..<(n - 1) {
                let limit = target - nums[i] - nums[j]
                var l = j + 1
                var r = n
                while l < r {
                    let mid = l + (r - l) / 2
                    if nums[mid] < limit {
                        l = mid + 1
                    } else {
                        r = mid
                    }
                }
                res += l - (j + 1)
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn three_sum_smaller(nums: Vec<i32>, target: i32) -> i32 {
        let mut nums = nums;
        nums.sort_unstable();
        let n = nums.len();
        if n < 3 {
            return 0;
        }
        let mut res = 0;

        for i in 0..n - 2 {
            for j in i + 1..n - 1 {
                let limit = target - nums[i] - nums[j];
                let (mut l, mut r) = (j + 1, n);
                while l < r {
                    let mid = l + (r - l) / 2;
                    if nums[mid] < limit {
                        l = mid + 1;
                    } else {
                        r = mid;
                    }
                }
                res += (l - (j + 1)) as i32;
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
     * @param {number} target
     * @return {number}
     */
    threeSumSmaller(nums: number[], target: number): number {
        nums.sort((a, b) => a - b);
        const n = nums.length;
        let res = 0;

        for (let i = 0; i < n - 2; i++) {
            for (let j = i + 1; j < n - 1; j++) {
                const limit = target - nums[i] - nums[j];
                let l = j + 1;
                let r = n;
                while (l < r) {
                    const mid = l + Math.floor((r - l) / 2);
                    if (nums[mid] < limit) {
                        l = mid + 1;
                    } else {
                        r = mid;
                    }
                }
                res += l - (j + 1);
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^2 \log n)$
- Space complexity: $O(1)$ or $O(n)$ depending on the sorting algorithm.

> Where $n$ is the length of the array `nums`.

---

## 2. Sorting + Two Pointers

### Intuition

After sorting `nums` and fixing the first index `i`, we only need to count pairs `(left, right)` in `nums[i + 1 .. n - 1]` with `nums[left] + nums[right] < target - nums[i]`. Instead of searching for `right` separately for every `left`, we can place two pointers at the ends of the subarray (`left = i + 1` and `right = n - 1`).

If `nums[left] + nums[right] < target - nums[i]`, then every index `k` between `left + 1` and `right` also forms a valid pair with `left` because `nums[k] <= nums[right]`. That lets us add all `right - left` pairs at once and advance `left`; otherwise, the sum is too large, so we decrement `right`.

### Algorithm

1. Sort `nums` in non-decreasing order. Let `n` be its length and initialize `res = 0`.
2. For each `i` from `0` to `n - 3`:
   - Set `left = i + 1`, `right = n - 1`, and `limit = target - nums[i]`.
   - While `left < right`:
     - If `nums[left] + nums[right] < limit`:
       - Add `right - left` to `res`.
       - Increment `left`.
     - Else:
       - Decrement `right`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def threeSumSmaller(self, nums: List[int], target: int) -> int:
        nums.sort()
        n = len(nums)
        res = 0

        for i in range(n - 2):
            left, right = i + 1, n - 1
            limit = target - nums[i]
            while left < right:
                if nums[left] + nums[right] < limit:
                    res += right - left
                    left += 1
                else:
                    right -= 1

        return res
```

```java
public class Solution {
    public int threeSumSmaller(int[] nums, int target) {
        Arrays.sort(nums);
        int n = nums.length;
        int res = 0;

        for (int i = 0; i < n - 2; i++) {
            int left = i + 1, right = n - 1;
            int limit = target - nums[i];
            while (left < right) {
                if (nums[left] + nums[right] < limit) {
                    res += right - left;
                    left++;
                } else {
                    right--;
                }
            }
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int threeSumSmaller(vector<int>& nums, int target) {
        sort(nums.begin(), nums.end());
        int n = nums.size();
        int res = 0;

        for (int i = 0; i < n - 2; i++) {
            int left = i + 1, right = n - 1;
            int limit = target - nums[i];
            while (left < right) {
                if (nums[left] + nums[right] < limit) {
                    res += right - left;
                    left++;
                } else {
                    right--;
                }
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
     * @param {number} target
     * @return {number}
     */
    threeSumSmaller(nums, target) {
        nums.sort((a, b) => a - b);
        const n = nums.length;
        let res = 0;

        for (let i = 0; i < n - 2; i++) {
            let left = i + 1;
            let right = n - 1;
            const limit = target - nums[i];
            while (left < right) {
                if (nums[left] + nums[right] < limit) {
                    res += right - left;
                    left++;
                } else {
                    right--;
                }
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int ThreeSumSmaller(int[] nums, int target) {
        Array.Sort(nums);
        int n = nums.Length;
        int res = 0;

        for (int i = 0; i < n - 2; i++) {
            int left = i + 1, right = n - 1;
            int limit = target - nums[i];
            while (left < right) {
                if (nums[left] + nums[right] < limit) {
                    res += right - left;
                    left++;
                } else {
                    right--;
                }
            }
        }

        return res;
    }
}
```

```go
func threeSumSmaller(nums []int, target int) int {
    sort.Ints(nums)
    n := len(nums)
    res := 0

    for i := 0; i < n-2; i++ {
        left, right := i+1, n-1
        limit := target - nums[i]
        for left < right {
            if nums[left]+nums[right] < limit {
                res += right - left
                left++
            } else {
                right--
            }
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun threeSumSmaller(nums: IntArray, target: Int): Int {
        nums.sort()
        val n = nums.size
        var res = 0

        for (i in 0 until n - 2) {
            var left = i + 1
            var right = n - 1
            val limit = target - nums[i]
            while (left < right) {
                if (nums[left] + nums[right] < limit) {
                    res += right - left
                    left++
                } else {
                    right--
                }
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func threeSumSmaller(_ nums: [Int], _ target: Int) -> Int {
        var nums = nums
        nums.sort()
        let n = nums.count
        if n < 3 {
            return 0
        }
        var res = 0

        for i in 0..<(n - 2) {
            var left = i + 1
            var right = n - 1
            let limit = target - nums[i]
            while left < right {
                if nums[left] + nums[right] < limit {
                    res += right - left
                    left += 1
                } else {
                    right -= 1
                }
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn three_sum_smaller(nums: Vec<i32>, target: i32) -> i32 {
        let mut nums = nums;
        nums.sort_unstable();
        let n = nums.len();
        if n < 3 {
            return 0;
        }
        let mut res = 0;

        for i in 0..n - 2 {
            let (mut left, mut right) = (i + 1, n - 1);
            let limit = target - nums[i];
            while left < right {
                if nums[left] + nums[right] < limit {
                    res += (right - left) as i32;
                    left += 1;
                } else {
                    right -= 1;
                }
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
     * @param {number} target
     * @return {number}
     */
    threeSumSmaller(nums: number[], target: number): number {
        nums.sort((a, b) => a - b);
        const n = nums.length;
        let res = 0;

        for (let i = 0; i < n - 2; i++) {
            let left = i + 1;
            let right = n - 1;
            const limit = target - nums[i];
            while (left < right) {
                if (nums[left] + nums[right] < limit) {
                    res += right - left;
                    left++;
                } else {
                    right--;
                }
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^2)$
- Space complexity: $O(1)$ or $O(n)$ depending on the sorting algorithm.

> Where $n$ is the length of the array `nums`.

---

## Common Pitfalls

### Skipping Duplicate Values Like in Standard 3Sum

Unlike standard 3Sum (which asks for unique value triplets), this problem counts distinct **index** triplets `(i, j, k)`. Skipping duplicate values or advancing `left`/`right` past equal elements will undercount valid triplets when `nums` contains repeated numbers.

### Unsigned Integer Underflow When `nums.length < 3`

The constraints allow `nums` to have 0, 1, or 2 elements. In languages like C++ and Rust, writing `nums.size() - 2` or `nums.len() - 2` on an unsigned length underflows when `n < 2`; always store `n` as a signed integer or guard with `if n < 3 { return 0; }`.

### Incrementing `res` by `1` Instead of `right - left`

When `nums[left] + nums[right] < target - nums[i]` in the two-pointer loop, incrementing `left` without adding all `right - left` pairs misses every intermediate index `k` between `left + 1` and `right - 1`. Each of those `right - left` choices of the third element also satisfies the strict inequality.
