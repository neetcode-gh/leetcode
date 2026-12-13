## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Two Pointers** - Advancing pointers monotonically across sorted segments in linear time
- **Binary Search** - Finding the lower bound of a target value inside a sorted subarray
- **Prefix and Suffix Analysis** - Identifying the longest valid non-decreasing prefix and suffix of an array

---

## 1. Binary Search

### Intuition

After removing one contiguous subarray, the remaining elements consist of a (possibly empty) prefix and a (possibly empty) suffix joined together. For the result to be non-decreasing, three conditions must hold:

1. The kept prefix `arr[0..i]` is non-decreasing.
2. The kept suffix `arr[j..n-1]` is non-decreasing.
3. The boundary satisfies `arr[i] <= arr[j]`.

We can first locate the longest non-decreasing prefix `arr[0..left]` and the longest non-decreasing suffix `arr[right..n-1]`. If the entire array is already sorted (`left == n - 1`), no removal is needed. Otherwise, we can try keeping only the prefix, only the suffix, or each prefix ending at `i` (`0 <= i <= left`) paired with the earliest valid suffix starting index `j` in `[right, n - 1]` found via binary search.

### Algorithm

1. Find `left`, the last index of the longest non-decreasing prefix. If `left == n - 1`, return `0`.
2. Find `right`, the first index of the longest non-decreasing suffix.
3. Initialize `res = min(n - 1 - left, right)` to account for removing the entire suffix after `left` or the entire prefix before `right`.
4. For each index `i` from `0` to `left`:
    - Binary search in `[right, n)` for the smallest index `j` such that `arr[j] >= arr[i]` (or `j = n` if none exists).
    - Update `res = min(res, j - i - 1)`.
5. Return `res`.

::tabs-start

```python
class Solution:
    def findLengthOfShortestSubarray(self, arr: List[int]) -> int:
        n = len(arr)
        left = 0
        while left + 1 < n and arr[left] <= arr[left + 1]:
            left += 1
        if left == n - 1:
            return 0

        right = n - 1
        while right > 0 and arr[right - 1] <= arr[right]:
            right -= 1

        res = min(n - 1 - left, right)
        for i in range(left + 1):
            lo, hi = right, n
            while lo < hi:
                mid = lo + (hi - lo) // 2
                if arr[mid] < arr[i]:
                    lo = mid + 1
                else:
                    hi = mid
            res = min(res, lo - i - 1)
        return res
```

```java
class Solution {
    public int findLengthOfShortestSubarray(int[] arr) {
        int n = arr.length;
        int left = 0;
        while (left + 1 < n && arr[left] <= arr[left + 1]) {
            left++;
        }
        if (left == n - 1) {
            return 0;
        }

        int right = n - 1;
        while (right > 0 && arr[right - 1] <= arr[right]) {
            right--;
        }

        int res = Math.min(n - 1 - left, right);
        for (int i = 0; i <= left; i++) {
            int lo = right, hi = n;
            while (lo < hi) {
                int mid = lo + (hi - lo) / 2;
                if (arr[mid] < arr[i]) {
                    lo = mid + 1;
                } else {
                    hi = mid;
                }
            }
            res = Math.min(res, lo - i - 1);
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    int findLengthOfShortestSubarray(vector<int>& arr) {
        int n = arr.size();
        int left = 0;
        while (left + 1 < n && arr[left] <= arr[left + 1]) {
            left++;
        }
        if (left == n - 1) {
            return 0;
        }

        int right = n - 1;
        while (right > 0 && arr[right - 1] <= arr[right]) {
            right--;
        }

        int res = min(n - 1 - left, right);
        for (int i = 0; i <= left; i++) {
            int lo = right, hi = n;
            while (lo < hi) {
                int mid = lo + (hi - lo) / 2;
                if (arr[mid] < arr[i]) {
                    lo = mid + 1;
                } else {
                    hi = mid;
                }
            }
            res = min(res, lo - i - 1);
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} arr
     * @return {number}
     */
    findLengthOfShortestSubarray(arr) {
        const n = arr.length;
        let left = 0;
        while (left + 1 < n && arr[left] <= arr[left + 1]) {
            left++;
        }
        if (left === n - 1) {
            return 0;
        }

        let right = n - 1;
        while (right > 0 && arr[right - 1] <= arr[right]) {
            right--;
        }

        let res = Math.min(n - 1 - left, right);
        for (let i = 0; i <= left; i++) {
            let lo = right;
            let hi = n;
            while (lo < hi) {
                const mid = lo + Math.floor((hi - lo) / 2);
                if (arr[mid] < arr[i]) {
                    lo = mid + 1;
                } else {
                    hi = mid;
                }
            }
            res = Math.min(res, lo - i - 1);
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int FindLengthOfShortestSubarray(int[] arr) {
        int n = arr.Length;
        int left = 0;
        while (left + 1 < n && arr[left] <= arr[left + 1]) {
            left++;
        }
        if (left == n - 1) {
            return 0;
        }

        int right = n - 1;
        while (right > 0 && arr[right - 1] <= arr[right]) {
            right--;
        }

        int res = Math.Min(n - 1 - left, right);
        for (int i = 0; i <= left; i++) {
            int lo = right, hi = n;
            while (lo < hi) {
                int mid = lo + (hi - lo) / 2;
                if (arr[mid] < arr[i]) {
                    lo = mid + 1;
                } else {
                    hi = mid;
                }
            }
            res = Math.Min(res, lo - i - 1);
        }
        return res;
    }
}
```

```go
func findLengthOfShortestSubarray(arr []int) int {
    n := len(arr)
    left := 0
    for left+1 < n && arr[left] <= arr[left+1] {
        left++
    }
    if left == n-1 {
        return 0
    }

    right := n - 1
    for right > 0 && arr[right-1] <= arr[right] {
        right--
    }

    res := n - 1 - left
    if right < res {
        res = right
    }
    for i := 0; i <= left; i++ {
        lo, hi := right, n
        for lo < hi {
            mid := lo + (hi-lo)/2
            if arr[mid] < arr[i] {
                lo = mid + 1
            } else {
                hi = mid
            }
        }
        if lo-i-1 < res {
            res = lo - i - 1
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun findLengthOfShortestSubarray(arr: IntArray): Int {
        val n = arr.size
        var left = 0
        while (left + 1 < n && arr[left] <= arr[left + 1]) {
            left++
        }
        if (left == n - 1) {
            return 0
        }

        var right = n - 1
        while (right > 0 && arr[right - 1] <= arr[right]) {
            right--
        }

        var res = minOf(n - 1 - left, right)
        for (i in 0..left) {
            var lo = right
            var hi = n
            while (lo < hi) {
                val mid = lo + (hi - lo) / 2
                if (arr[mid] < arr[i]) {
                    lo = mid + 1
                } else {
                    hi = mid
                }
            }
            res = minOf(res, lo - i - 1)
        }
        return res
    }
}
```

```swift
class Solution {
    func findLengthOfShortestSubarray(_ arr: [Int]) -> Int {
        let n = arr.count
        var left = 0
        while left + 1 < n && arr[left] <= arr[left + 1] {
            left += 1
        }
        if left == n - 1 {
            return 0
        }

        var right = n - 1
        while right > 0 && arr[right - 1] <= arr[right] {
            right -= 1
        }

        var res = min(n - 1 - left, right)
        for i in 0...left {
            var lo = right
            var hi = n
            while lo < hi {
                let mid = lo + (hi - lo) / 2
                if arr[mid] < arr[i] {
                    lo = mid + 1
                } else {
                    hi = mid
                }
            }
            res = min(res, lo - i - 1)
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn find_length_of_shortest_subarray(arr: Vec<i32>) -> i32 {
        let n = arr.len();
        let mut left = 0;
        while left + 1 < n && arr[left] <= arr[left + 1] {
            left += 1;
        }
        if left == n - 1 {
            return 0;
        }

        let mut right = n - 1;
        while right > 0 && arr[right - 1] <= arr[right] {
            right -= 1;
        }

        let mut res = (n - 1 - left).min(right);
        for i in 0..=left {
            let (mut lo, mut hi) = (right, n);
            while lo < hi {
                let mid = lo + (hi - lo) / 2;
                if arr[mid] < arr[i] {
                    lo = mid + 1;
                } else {
                    hi = mid;
                }
            }
            res = res.min(lo - i - 1);
        }
        res as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} arr
     * @return {number}
     */
    findLengthOfShortestSubarray(arr: number[]): number {
        const n = arr.length;
        let left = 0;
        while (left + 1 < n && arr[left] <= arr[left + 1]) {
            left++;
        }
        if (left === n - 1) {
            return 0;
        }

        let right = n - 1;
        while (right > 0 && arr[right - 1] <= arr[right]) {
            right--;
        }

        let res = Math.min(n - 1 - left, right);
        for (let i = 0; i <= left; i++) {
            let lo = right;
            let hi = n;
            while (lo < hi) {
                const mid = lo + Math.floor((hi - lo) / 2);
                if (arr[mid] < arr[i]) {
                    lo = mid + 1;
                } else {
                    hi = mid;
                }
            }
            res = Math.min(res, lo - i - 1);
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n)$
- Space complexity: $O(1)$

> Where $n$ is the length of `arr`.

---

## 2. Two Pointers

### Intuition

Because both the valid prefix and the valid suffix are non-decreasing, as we advance `left` through the prefix, `arr[left]` never decreases. Consequently, the earliest valid suffix index `right` with `arr[right] >= arr[left]` never needs to move backward.

Instead of restarting a binary search for each `left`, we can simply advance `right` monotonically from left to right. Each pointer traverses the array at most once, reducing the time complexity to linear.

### Algorithm

1. Initialize `right = n - 1` and decrement `right` while `right > 0` and `arr[right - 1] <= arr[right]` to locate the start of the longest non-decreasing suffix.
2. If `right == 0`, the entire array is already non-decreasing, so return `0`.
3. Initialize `res = right` (the cost of removing the prefix `arr[0..right-1]`).
4. Iterate `left` from `0` to `n - 1`:
    - If `left > 0` and `arr[left - 1] > arr[left]`, stop because `arr[0..left]` is no longer non-decreasing.
    - While `right < n` and `arr[right] < arr[left]`, increment `right`.
    - Update `res = min(res, right - left - 1)`.
5. Return `res`.

::tabs-start

```python
class Solution:
    def findLengthOfShortestSubarray(self, arr: List[int]) -> int:
        n = len(arr)
        right = n - 1
        while right > 0 and arr[right - 1] <= arr[right]:
            right -= 1
        if right == 0:
            return 0

        res = right
        for left in range(n):
            if left > 0 and arr[left - 1] > arr[left]:
                break
            while right < n and arr[right] < arr[left]:
                right += 1
            res = min(res, right - left - 1)
        return res
```

```java
class Solution {
    public int findLengthOfShortestSubarray(int[] arr) {
        int n = arr.length;
        int right = n - 1;
        while (right > 0 && arr[right - 1] <= arr[right]) {
            right--;
        }
        if (right == 0) {
            return 0;
        }

        int res = right;
        for (int left = 0; left < n; left++) {
            if (left > 0 && arr[left - 1] > arr[left]) {
                break;
            }
            while (right < n && arr[right] < arr[left]) {
                right++;
            }
            res = Math.min(res, right - left - 1);
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    int findLengthOfShortestSubarray(vector<int>& arr) {
        int n = arr.size();
        int right = n - 1;
        while (right > 0 && arr[right - 1] <= arr[right]) {
            right--;
        }
        if (right == 0) {
            return 0;
        }

        int res = right;
        for (int left = 0; left < n; left++) {
            if (left > 0 && arr[left - 1] > arr[left]) {
                break;
            }
            while (right < n && arr[right] < arr[left]) {
                right++;
            }
            res = min(res, right - left - 1);
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} arr
     * @return {number}
     */
    findLengthOfShortestSubarray(arr) {
        const n = arr.length;
        let right = n - 1;
        while (right > 0 && arr[right - 1] <= arr[right]) {
            right--;
        }
        if (right === 0) {
            return 0;
        }

        let res = right;
        for (let left = 0; left < n; left++) {
            if (left > 0 && arr[left - 1] > arr[left]) {
                break;
            }
            while (right < n && arr[right] < arr[left]) {
                right++;
            }
            res = Math.min(res, right - left - 1);
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int FindLengthOfShortestSubarray(int[] arr) {
        int n = arr.Length;
        int right = n - 1;
        while (right > 0 && arr[right - 1] <= arr[right]) {
            right--;
        }
        if (right == 0) {
            return 0;
        }

        int res = right;
        for (int left = 0; left < n; left++) {
            if (left > 0 && arr[left - 1] > arr[left]) {
                break;
            }
            while (right < n && arr[right] < arr[left]) {
                right++;
            }
            res = Math.Min(res, right - left - 1);
        }
        return res;
    }
}
```

```go
func findLengthOfShortestSubarray(arr []int) int {
    n := len(arr)
    right := n - 1
    for right > 0 && arr[right-1] <= arr[right] {
        right--
    }
    if right == 0 {
        return 0
    }

    res := right
    for left := 0; left < n; left++ {
        if left > 0 && arr[left-1] > arr[left] {
            break
        }
        for right < n && arr[right] < arr[left] {
            right++
        }
        if right-left-1 < res {
            res = right - left - 1
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun findLengthOfShortestSubarray(arr: IntArray): Int {
        val n = arr.size
        var right = n - 1
        while (right > 0 && arr[right - 1] <= arr[right]) {
            right--
        }
        if (right == 0) {
            return 0
        }

        var res = right
        for (left in 0 until n) {
            if (left > 0 && arr[left - 1] > arr[left]) {
                break
            }
            while (right < n && arr[right] < arr[left]) {
                right++
            }
            res = minOf(res, right - left - 1)
        }
        return res
    }
}
```

```swift
class Solution {
    func findLengthOfShortestSubarray(_ arr: [Int]) -> Int {
        let n = arr.count
        var right = n - 1
        while right > 0 && arr[right - 1] <= arr[right] {
            right -= 1
        }
        if right == 0 {
            return 0
        }

        var res = right
        for left in 0..<n {
            if left > 0 && arr[left - 1] > arr[left] {
                break
            }
            while right < n && arr[right] < arr[left] {
                right += 1
            }
            res = min(res, right - left - 1)
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn find_length_of_shortest_subarray(arr: Vec<i32>) -> i32 {
        let n = arr.len();
        let mut right = n - 1;
        while right > 0 && arr[right - 1] <= arr[right] {
            right -= 1;
        }
        if right == 0 {
            return 0;
        }

        let mut res = right;
        for left in 0..n {
            if left > 0 && arr[left - 1] > arr[left] {
                break;
            }
            while right < n && arr[right] < arr[left] {
                right += 1;
            }
            res = res.min(right - left - 1);
        }
        res as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} arr
     * @return {number}
     */
    findLengthOfShortestSubarray(arr: number[]): number {
        const n = arr.length;
        let right = n - 1;
        while (right > 0 && arr[right - 1] <= arr[right]) {
            right--;
        }
        if (right === 0) {
            return 0;
        }

        let res = right;
        for (let left = 0; left < n; left++) {
            if (left > 0 && arr[left - 1] > arr[left]) {
                break;
            }
            while (right < n && arr[right] < arr[left]) {
                right++;
            }
            res = Math.min(res, right - left - 1);
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

> Where $n$ is the length of `arr`.

---

## Common Pitfalls

### Forgetting the Already-Sorted Base Case

If `arr` is already non-decreasing, `right` reaches `0` (and `left` reaches `n - 1`). Without an early `return 0`, the formula `right - left - 1` can evaluate to `-1`, returning an invalid negative removal length.

### Using Strict `<` Instead of Non-Decreasing `<=`

Equal adjacent values are allowed in a non-decreasing array (e.g., `[1, 1, 1]` needs `0` removals). Using `<` instead of `<=` when scanning the prefix/suffix or using `<=` instead of `<` when advancing `right` rejects equal elements at the boundary and overcounts the number of elements to remove.

### Omitting the Case Where the Entire Prefix Is Removed

If the optimal solution removes the prefix `arr[0..right-1]` and keeps only the suffix (for instance, `[8, 2, 2, 3]` where removing `[8]` leaves `[2, 2, 3]`), the loop over `left >= 0` always keeps at least `arr[0]`. Initializing `res = right` before the loop ensures removing the entire prefix is always considered.
