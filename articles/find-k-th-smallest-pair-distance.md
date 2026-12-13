## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Binary Search on Answer** - Searching over the range of possible pair distances using a monotonic counting predicate
- **Sorting** - Ordering the array so pair distances become non-negative differences `nums[j] - nums[i]` for `j > i`
- **Sliding Window (Two Pointers)** - Counting valid pairs in linear time across a sorted array

---

## 1. Binary Search + Binary Search

### Intuition

Sorting `nums` does not change the multiset of pairwise distances `|nums[i] - nums[j]|`, and every distance falls in `[0, nums[n - 1] - nums[0]]`. Because the number of pairs with distance at most `mid` is monotonically non-decreasing as `mid` increases, we can binary search for the smallest distance `mid` whose pair count is at least `k`. To count pairs for a given `mid`, we can fix each left index `i` and run an inner binary search (upper bound) to find the farthest index `j > i` satisfying `nums[j] <= nums[i] + mid`.

### Algorithm

1. Sort `nums` in non-decreasing order.
2. Initialize `low = 0` and `high = nums[n - 1] - nums[0]`.
3. While `low < high`:
    - Compute `mid = low + (high - low) // 2`.
    - Initialize `count = 0`.
    - For each index `i` from `0` to `n - 1`:
        - Binary search in `[i + 1, n)` for the first index `r` where `nums[r] > nums[i] + mid`.
        - Add `r - i - 1` to `count`, breaking early if `count >= k`.
    - If `count >= k`, set `high = mid`; otherwise set `low = mid + 1`.
4. Return `low`.

::tabs-start

```python
class Solution:
    def smallestDistancePair(self, nums: List[int], k: int) -> int:
        nums.sort()
        n = len(nums)
        low, high = 0, nums[-1] - nums[0]

        while low < high:
            mid = low + (high - low) // 2
            count = 0
            for i in range(n):
                target = nums[i] + mid
                l, r = i + 1, n
                while l < r:
                    m = l + (r - l) // 2
                    if nums[m] <= target:
                        l = m + 1
                    else:
                        r = m
                count += l - i - 1
                if count >= k:
                    break

            if count >= k:
                high = mid
            else:
                low = mid + 1

        return low
```

```java
class Solution {
    public int smallestDistancePair(int[] nums, int k) {
        Arrays.sort(nums);
        int n = nums.length;
        int low = 0, high = nums[n - 1] - nums[0];

        while (low < high) {
            int mid = low + (high - low) / 2;
            int count = 0;
            for (int i = 0; i < n; i++) {
                int target = nums[i] + mid;
                int l = i + 1, r = n;
                while (l < r) {
                    int m = l + (r - l) / 2;
                    if (nums[m] <= target) {
                        l = m + 1;
                    } else {
                        r = m;
                    }
                }
                count += l - i - 1;
                if (count >= k) {
                    break;
                }
            }

            if (count >= k) {
                high = mid;
            } else {
                low = mid + 1;
            }
        }

        return low;
    }
}
```

```cpp
class Solution {
public:
    int smallestDistancePair(vector<int>& nums, int k) {
        sort(nums.begin(), nums.end());
        int n = nums.size();
        int low = 0, high = nums[n - 1] - nums[0];

        while (low < high) {
            int mid = low + (high - low) / 2;
            int count = 0;
            for (int i = 0; i < n; i++) {
                int target = nums[i] + mid;
                int l = i + 1, r = n;
                while (l < r) {
                    int m = l + (r - l) / 2;
                    if (nums[m] <= target) {
                        l = m + 1;
                    } else {
                        r = m;
                    }
                }
                count += l - i - 1;
                if (count >= k) {
                    break;
                }
            }

            if (count >= k) {
                high = mid;
            } else {
                low = mid + 1;
            }
        }

        return low;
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
    smallestDistancePair(nums, k) {
        nums.sort((a, b) => a - b);
        const n = nums.length;
        let low = 0,
            high = nums[n - 1] - nums[0];

        while (low < high) {
            const mid = low + Math.floor((high - low) / 2);
            let count = 0;
            for (let i = 0; i < n; i++) {
                const target = nums[i] + mid;
                let l = i + 1,
                    r = n;
                while (l < r) {
                    const m = l + Math.floor((r - l) / 2);
                    if (nums[m] <= target) {
                        l = m + 1;
                    } else {
                        r = m;
                    }
                }
                count += l - i - 1;
                if (count >= k) {
                    break;
                }
            }

            if (count >= k) {
                high = mid;
            } else {
                low = mid + 1;
            }
        }

        return low;
    }
}
```

```csharp
public class Solution {
    public int SmallestDistancePair(int[] nums, int k) {
        Array.Sort(nums);
        int n = nums.Length;
        int low = 0, high = nums[n - 1] - nums[0];

        while (low < high) {
            int mid = low + (high - low) / 2;
            int count = 0;
            for (int i = 0; i < n; i++) {
                int target = nums[i] + mid;
                int l = i + 1, r = n;
                while (l < r) {
                    int m = l + (r - l) / 2;
                    if (nums[m] <= target) {
                        l = m + 1;
                    } else {
                        r = m;
                    }
                }
                count += l - i - 1;
                if (count >= k) {
                    break;
                }
            }

            if (count >= k) {
                high = mid;
            } else {
                low = mid + 1;
            }
        }

        return low;
    }
}
```

```go
func smallestDistancePair(nums []int, k int) int {
    sort.Ints(nums)
    n := len(nums)
    low, high := 0, nums[n-1]-nums[0]

    for low < high {
        mid := low + (high-low)/2
        count := 0
        for i := 0; i < n; i++ {
            target := nums[i] + mid
            l, r := i+1, n
            for l < r {
                m := l + (r-l)/2
                if nums[m] <= target {
                    l = m + 1
                } else {
                    r = m
                }
            }
            count += l - i - 1
            if count >= k {
                break
            }
        }

        if count >= k {
            high = mid
        } else {
            low = mid + 1
        }
    }

    return low
}
```

```kotlin
class Solution {
    fun smallestDistancePair(nums: IntArray, k: Int): Int {
        nums.sort()
        val n = nums.size
        var low = 0
        var high = nums[n - 1] - nums[0]

        while (low < high) {
            val mid = low + (high - low) / 2
            var count = 0
            for (i in 0 until n) {
                val target = nums[i] + mid
                var l = i + 1
                var r = n
                while (l < r) {
                    val m = l + (r - l) / 2
                    if (nums[m] <= target) {
                        l = m + 1
                    } else {
                        r = m
                    }
                }
                count += l - i - 1
                if (count >= k) {
                    break
                }
            }

            if (count >= k) {
                high = mid
            } else {
                low = mid + 1
            }
        }

        return low
    }
}
```

```swift
class Solution {
    func smallestDistancePair(_ nums: [Int], _ k: Int) -> Int {
        let nums = nums.sorted()
        let n = nums.count
        var low = 0
        var high = nums[n - 1] - nums[0]

        while low < high {
            let mid = low + (high - low) / 2
            var count = 0
            for i in 0..<n {
                let target = nums[i] + mid
                var l = i + 1
                var r = n
                while l < r {
                    let m = l + (r - l) / 2
                    if nums[m] <= target {
                        l = m + 1
                    } else {
                        r = m
                    }
                }
                count += l - i - 1
                if count >= k {
                    break
                }
            }

            if count >= k {
                high = mid
            } else {
                low = mid + 1
            }
        }

        return low
    }
}
```

```rust
impl Solution {
    pub fn smallest_distance_pair(nums: Vec<i32>, k: i32) -> i32 {
        let mut nums = nums;
        nums.sort_unstable();
        let n = nums.len();
        let (mut low, mut high) = (0, nums[n - 1] - nums[0]);

        while low < high {
            let mid = low + (high - low) / 2;
            let mut count = 0usize;
            for i in 0..n {
                let target = nums[i] + mid;
                let (mut l, mut r) = (i + 1, n);
                while l < r {
                    let m = l + (r - l) / 2;
                    if nums[m] <= target {
                        l = m + 1;
                    } else {
                        r = m;
                    }
                }
                count += l - i - 1;
                if count >= k as usize {
                    break;
                }
            }

            if count >= k as usize {
                high = mid;
            } else {
                low = mid + 1;
            }
        }

        low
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
    smallestDistancePair(nums: number[], k: number): number {
        nums.sort((a, b) => a - b);
        const n = nums.length;
        let low = 0,
            high = nums[n - 1] - nums[0];

        while (low < high) {
            const mid = low + Math.floor((high - low) / 2);
            let count = 0;
            for (let i = 0; i < n; i++) {
                const target = nums[i] + mid;
                let l = i + 1,
                    r = n;
                while (l < r) {
                    const m = l + Math.floor((r - l) / 2);
                    if (nums[m] <= target) {
                        l = m + 1;
                    } else {
                        r = m;
                    }
                }
                count += l - i - 1;
                if (count >= k) {
                    break;
                }
            }

            if (count >= k) {
                high = mid;
            } else {
                low = mid + 1;
            }
        }

        return low;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n \log M)$
- Space complexity: $O(1)$ or $O(n)$ depending on the sorting algorithm.

> Where $n$ is the length of `nums` and $M = \max(\text{nums}) - \min(\text{nums})$.

---

## 2. Binary Search + Sliding Window

### Intuition

When counting pairs with distance at most `mid` in a sorted array, we do not need an inner binary search for each element. As `right` moves from left to right, the smallest index `left` satisfying `nums[right] - nums[left] <= mid` only moves forward. Every index in `[left, right - 1]` forms a valid pair with `right`, contributing `right - left` pairs, so the entire count completes in $O(n)$ time per binary search iteration.

### Algorithm

1. Sort `nums` in non-decreasing order.
2. Initialize `low = 0` and `high = nums[n - 1] - nums[0]`.
3. While `low < high`:
    - Compute `mid = low + (high - low) // 2`.
    - Initialize `left = 0` and `count = 0`.
    - For `right` from `0` to `n - 1`:
        - While `nums[right] - nums[left] > mid`, increment `left`.
        - Add `right - left` to `count`.
    - If `count >= k`, set `high = mid`; otherwise set `low = mid + 1`.
4. Return `low`.

::tabs-start

```python
class Solution:
    def smallestDistancePair(self, nums: List[int], k: int) -> int:
        nums.sort()
        low, high = 0, nums[-1] - nums[0]

        while low < high:
            mid = low + (high - low) // 2
            left = 0
            count = 0
            for right in range(len(nums)):
                while nums[right] - nums[left] > mid:
                    left += 1
                count += right - left

            if count >= k:
                high = mid
            else:
                low = mid + 1

        return low
```

```java
class Solution {
    public int smallestDistancePair(int[] nums, int k) {
        Arrays.sort(nums);
        int n = nums.length;
        int low = 0, high = nums[n - 1] - nums[0];

        while (low < high) {
            int mid = low + (high - low) / 2;
            int left = 0, count = 0;
            for (int right = 0; right < n; right++) {
                while (nums[right] - nums[left] > mid) {
                    left++;
                }
                count += right - left;
            }

            if (count >= k) {
                high = mid;
            } else {
                low = mid + 1;
            }
        }

        return low;
    }
}
```

```cpp
class Solution {
public:
    int smallestDistancePair(vector<int>& nums, int k) {
        sort(nums.begin(), nums.end());
        int n = nums.size();
        int low = 0, high = nums[n - 1] - nums[0];

        while (low < high) {
            int mid = low + (high - low) / 2;
            int left = 0, count = 0;
            for (int right = 0; right < n; right++) {
                while (nums[right] - nums[left] > mid) {
                    left++;
                }
                count += right - left;
            }

            if (count >= k) {
                high = mid;
            } else {
                low = mid + 1;
            }
        }

        return low;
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
    smallestDistancePair(nums, k) {
        nums.sort((a, b) => a - b);
        const n = nums.length;
        let low = 0,
            high = nums[n - 1] - nums[0];

        while (low < high) {
            const mid = low + Math.floor((high - low) / 2);
            let left = 0,
                count = 0;
            for (let right = 0; right < n; right++) {
                while (nums[right] - nums[left] > mid) {
                    left++;
                }
                count += right - left;
            }

            if (count >= k) {
                high = mid;
            } else {
                low = mid + 1;
            }
        }

        return low;
    }
}
```

```csharp
public class Solution {
    public int SmallestDistancePair(int[] nums, int k) {
        Array.Sort(nums);
        int n = nums.Length;
        int low = 0, high = nums[n - 1] - nums[0];

        while (low < high) {
            int mid = low + (high - low) / 2;
            int left = 0, count = 0;
            for (int right = 0; right < n; right++) {
                while (nums[right] - nums[left] > mid) {
                    left++;
                }
                count += right - left;
            }

            if (count >= k) {
                high = mid;
            } else {
                low = mid + 1;
            }
        }

        return low;
    }
}
```

```go
func smallestDistancePair(nums []int, k int) int {
    sort.Ints(nums)
    n := len(nums)
    low, high := 0, nums[n-1]-nums[0]

    for low < high {
        mid := low + (high-low)/2
        left, count := 0, 0
        for right := 0; right < n; right++ {
            for nums[right]-nums[left] > mid {
                left++
            }
            count += right - left
        }

        if count >= k {
            high = mid
        } else {
            low = mid + 1
        }
    }

    return low
}
```

```kotlin
class Solution {
    fun smallestDistancePair(nums: IntArray, k: Int): Int {
        nums.sort()
        val n = nums.size
        var low = 0
        var high = nums[n - 1] - nums[0]

        while (low < high) {
            val mid = low + (high - low) / 2
            var left = 0
            var count = 0
            for (right in 0 until n) {
                while (nums[right] - nums[left] > mid) {
                    left++
                }
                count += right - left
            }

            if (count >= k) {
                high = mid
            } else {
                low = mid + 1
            }
        }

        return low
    }
}
```

```swift
class Solution {
    func smallestDistancePair(_ nums: [Int], _ k: Int) -> Int {
        let nums = nums.sorted()
        let n = nums.count
        var low = 0
        var high = nums[n - 1] - nums[0]

        while low < high {
            let mid = low + (high - low) / 2
            var left = 0
            var count = 0
            for right in 0..<n {
                while nums[right] - nums[left] > mid {
                    left += 1
                }
                count += right - left
            }

            if count >= k {
                high = mid
            } else {
                low = mid + 1
            }
        }

        return low
    }
}
```

```rust
impl Solution {
    pub fn smallest_distance_pair(nums: Vec<i32>, k: i32) -> i32 {
        let mut nums = nums;
        nums.sort_unstable();
        let n = nums.len();
        let (mut low, mut high) = (0, nums[n - 1] - nums[0]);

        while low < high {
            let mid = low + (high - low) / 2;
            let (mut left, mut count) = (0, 0);
            for right in 0..n {
                while nums[right] - nums[left] > mid {
                    left += 1;
                }
                count += right - left;
            }

            if count >= k as usize {
                high = mid;
            } else {
                low = mid + 1;
            }
        }

        low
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
    smallestDistancePair(nums: number[], k: number): number {
        nums.sort((a, b) => a - b);
        const n = nums.length;
        let low = 0,
            high = nums[n - 1] - nums[0];

        while (low < high) {
            const mid = low + Math.floor((high - low) / 2);
            let left = 0,
                count = 0;
            for (let right = 0; right < n; right++) {
                while (nums[right] - nums[left] > mid) {
                    left++;
                }
                count += right - left;
            }

            if (count >= k) {
                high = mid;
            } else {
                low = mid + 1;
            }
        }

        return low;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n + n \log M)$
- Space complexity: $O(1)$ or $O(n)$ depending on the sorting algorithm.

> Where $n$ is the length of `nums` and $M = \max(\text{nums}) - \min(\text{nums})$.

---

## Common Pitfalls

### Generating All Pairwise Distances Explicitly

With up to $10{,}000$ elements, there are nearly $5 \times 10^7$ pairs, so enumerating all pairs or pushing them into a heap exceeds both time and memory limits. Binary searching over the distance range `[0, max(nums) - min(nums)]` avoids materializing the pairs altogether.

### Stopping Binary Search Early When `count == k`

Finding a candidate distance `mid` with exactly `k` pairs of distance at most `mid` does not guarantee that `mid` itself is an actual distance between two elements in `nums` (there may be no pair with distance exactly `mid`). Always continue shrinking `high = mid` until `low == high`, because the smallest `mid` with `count >= k` is guaranteed to equal an actual pair distance in `nums`.
