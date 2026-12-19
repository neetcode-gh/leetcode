## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Sorting** - Ordering the side lengths so only one triangle inequality needs checking
- **Binary Search** - Finding the first index whose value reaches a target in a sorted array
- **Two Pointers** - Counting many valid pairs at once by moving pointers inward from both ends

---

## 1. Brute Force

### Intuition

The most direct idea is to try every triplet `(i, j, k)` with `i < j < k` and check whether the three lengths form a triangle. Three lengths form a triangle when the sum of every pair is strictly greater than the third, so we check all three inequalities and count the triplets that pass.

This is simple and always correct, but it looks at every triplet, so it is slow for large arrays.

### Algorithm

1. Set `res = 0`.
2. For every triplet of indices `i < j < k`:
    - Let `a`, `b` and `c` be `nums[i]`, `nums[j]` and `nums[k]`.
    - If `a + b > c`, `a + c > b` and `b + c > a`, increment `res`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def triangleNumber(self, nums: List[int]) -> int:
        n = len(nums)
        res = 0

        for i in range(n):
            for j in range(i + 1, n):
                for k in range(j + 1, n):
                    a, b, c = nums[i], nums[j], nums[k]
                    if a + b > c and a + c > b and b + c > a:
                        res += 1

        return res
```

```java
public class Solution {
    public int triangleNumber(int[] nums) {
        int n = nums.length;
        int res = 0;

        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                for (int k = j + 1; k < n; k++) {
                    int a = nums[i], b = nums[j], c = nums[k];
                    if (a + b > c && a + c > b && b + c > a) {
                        res++;
                    }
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
    int triangleNumber(vector<int>& nums) {
        int n = nums.size();
        int res = 0;

        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                for (int k = j + 1; k < n; k++) {
                    int a = nums[i], b = nums[j], c = nums[k];
                    if (a + b > c && a + c > b && b + c > a) {
                        res++;
                    }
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
     * @return {number}
     */
    triangleNumber(nums) {
        const n = nums.length;
        let res = 0;

        for (let i = 0; i < n; i++) {
            for (let j = i + 1; j < n; j++) {
                for (let k = j + 1; k < n; k++) {
                    const a = nums[i],
                        b = nums[j],
                        c = nums[k];
                    if (a + b > c && a + c > b && b + c > a) {
                        res++;
                    }
                }
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int TriangleNumber(int[] nums) {
        int n = nums.Length;
        int res = 0;

        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                for (int k = j + 1; k < n; k++) {
                    int a = nums[i], b = nums[j], c = nums[k];
                    if (a + b > c && a + c > b && b + c > a) {
                        res++;
                    }
                }
            }
        }

        return res;
    }
}
```

```go
func triangleNumber(nums []int) int {
    n := len(nums)
    res := 0

    for i := 0; i < n; i++ {
        for j := i + 1; j < n; j++ {
            for k := j + 1; k < n; k++ {
                a, b, c := nums[i], nums[j], nums[k]
                if a+b > c && a+c > b && b+c > a {
                    res++
                }
            }
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun triangleNumber(nums: IntArray): Int {
        val n = nums.size
        var res = 0

        for (i in 0 until n) {
            for (j in i + 1 until n) {
                for (k in j + 1 until n) {
                    val a = nums[i]
                    val b = nums[j]
                    val c = nums[k]
                    if (a + b > c && a + c > b && b + c > a) {
                        res++
                    }
                }
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func triangleNumber(_ nums: [Int]) -> Int {
        let n = nums.count
        var res = 0

        for i in 0..<n {
            for j in (i + 1)..<n {
                for k in (j + 1)..<n {
                    let a = nums[i], b = nums[j], c = nums[k]
                    if a + b > c && a + c > b && b + c > a {
                        res += 1
                    }
                }
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn triangle_number(nums: Vec<i32>) -> i32 {
        let n = nums.len();
        let mut res = 0;

        for i in 0..n {
            for j in i + 1..n {
                for k in j + 1..n {
                    let (a, b, c) = (nums[i], nums[j], nums[k]);
                    if a + b > c && a + c > b && b + c > a {
                        res += 1;
                    }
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
     * @return {number}
     */
    triangleNumber(nums: number[]): number {
        const n = nums.length;
        let res = 0;

        for (let i = 0; i < n; i++) {
            for (let j = i + 1; j < n; j++) {
                for (let k = j + 1; k < n; k++) {
                    const a = nums[i],
                        b = nums[j],
                        c = nums[k];
                    if (a + b > c && a + c > b && b + c > a) {
                        res++;
                    }
                }
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^3)$
- Space complexity: $O(1)$

> Where $n$ is the length of the array `nums`.

---

## 2. Sorting and Binary Search

### Intuition

Sort the array first. For a triplet with `nums[i] <= nums[j] <= nums[k]`, the only inequality that can fail is `nums[i] + nums[j] > nums[k]`. When it holds, both smaller sides are positive, and the other two inequalities follow because `nums[k]` alone is at least as large as either of them. So one check is enough.

So fix `i < j` and ask: which `k > j` satisfy `nums[k] < nums[i] + nums[j]`? Since the array is sorted, those `k` form a contiguous block that starts at `j + 1`. Binary search finds the first index whose value is at least `nums[i] + nums[j]`, and everything between `j + 1` and that index is valid.

For `[2,2,3,4]` and the pair `(2, 3)` at indices `0` and `2`, the sum is `5`. Index `3` holds `4 < 5`, so one triangle is counted for this pair.

### Algorithm

1. Sort `nums`.
2. Set `res = 0`.
3. For each `i` and each `j > i`:
    - Let `target = nums[i] + nums[j]`.
    - Binary search the range `[j + 1, n)` for the first index `idx` with `nums[idx] >= target`, using `n` if there is none.
    - Add `idx - (j + 1)` to `res`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def triangleNumber(self, nums: List[int]) -> int:
        nums.sort()
        n = len(nums)
        res = 0

        for i in range(n):
            for j in range(i + 1, n):
                target = nums[i] + nums[j]
                l, r = j + 1, n
                while l < r:
                    mid = (l + r) // 2
                    if nums[mid] < target:
                        l = mid + 1
                    else:
                        r = mid
                res += l - (j + 1)

        return res
```

```java
public class Solution {
    public int triangleNumber(int[] nums) {
        Arrays.sort(nums);
        int n = nums.length;
        int res = 0;

        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                int target = nums[i] + nums[j];
                int l = j + 1, r = n;
                while (l < r) {
                    int mid = (l + r) / 2;
                    if (nums[mid] < target) {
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
    int triangleNumber(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        int n = nums.size();
        int res = 0;

        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                int target = nums[i] + nums[j];
                int l = j + 1, r = n;
                while (l < r) {
                    int mid = (l + r) / 2;
                    if (nums[mid] < target) {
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
     * @return {number}
     */
    triangleNumber(nums) {
        nums.sort((a, b) => a - b);
        const n = nums.length;
        let res = 0;

        for (let i = 0; i < n; i++) {
            for (let j = i + 1; j < n; j++) {
                const target = nums[i] + nums[j];
                let l = j + 1,
                    r = n;
                while (l < r) {
                    const mid = Math.floor((l + r) / 2);
                    if (nums[mid] < target) {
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
    public int TriangleNumber(int[] nums) {
        Array.Sort(nums);
        int n = nums.Length;
        int res = 0;

        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                int target = nums[i] + nums[j];
                int l = j + 1, r = n;
                while (l < r) {
                    int mid = (l + r) / 2;
                    if (nums[mid] < target) {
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
func triangleNumber(nums []int) int {
    sort.Ints(nums)
    n := len(nums)
    res := 0

    for i := 0; i < n; i++ {
        for j := i + 1; j < n; j++ {
            target := nums[i] + nums[j]
            l, r := j+1, n
            for l < r {
                mid := (l + r) / 2
                if nums[mid] < target {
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
    fun triangleNumber(nums: IntArray): Int {
        nums.sort()
        val n = nums.size
        var res = 0

        for (i in 0 until n) {
            for (j in i + 1 until n) {
                val target = nums[i] + nums[j]
                var l = j + 1
                var r = n
                while (l < r) {
                    val mid = (l + r) / 2
                    if (nums[mid] < target) {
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
    func triangleNumber(_ nums: [Int]) -> Int {
        let nums = nums.sorted()
        let n = nums.count
        var res = 0

        for i in 0..<n {
            for j in (i + 1)..<n {
                let target = nums[i] + nums[j]
                var l = j + 1
                var r = n
                while l < r {
                    let mid = (l + r) / 2
                    if nums[mid] < target {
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
    pub fn triangle_number(mut nums: Vec<i32>) -> i32 {
        nums.sort();
        let n = nums.len();
        let mut res = 0;

        for i in 0..n {
            for j in i + 1..n {
                let target = nums[i] + nums[j];
                let (mut l, mut r) = (j + 1, n);
                while l < r {
                    let mid = (l + r) / 2;
                    if nums[mid] < target {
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
     * @return {number}
     */
    triangleNumber(nums: number[]): number {
        nums.sort((a, b) => a - b);
        const n = nums.length;
        let res = 0;

        for (let i = 0; i < n; i++) {
            for (let j = i + 1; j < n; j++) {
                const target = nums[i] + nums[j];
                let l = j + 1,
                    r = n;
                while (l < r) {
                    const mid = Math.floor((l + r) / 2);
                    if (nums[mid] < target) {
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

## 3. Sorting and Two Pointers

### Intuition

After sorting, fix the largest side `nums[k]` and look for pairs `l < r < k` with `nums[l] + nums[r] > nums[k]`. Put `l` at the start and `r` just before `k`.

If `nums[l] + nums[r] > nums[k]`, then every index from `l` to `r - 1` also works as the smaller side with `nums[r]`, because those values are at least `nums[l]`. That is `r - l` pairs counted at once, and then we move `r` left to try a smaller second side. If the sum is not big enough, `nums[l]` is too small to work with `nums[r]` or anything smaller, so we move `l` right.

Each `k` takes a single pass of the two pointers, and the pointers never go backward.

### Algorithm

1. Sort `nums` and set `res = 0`.
2. For `k` from `n - 1` down to `2`:
    - Set `l = 0` and `r = k - 1`.
    - While `l < r`:
        - If `nums[l] + nums[r] > nums[k]`, add `r - l` to `res` and decrement `r`.
        - Otherwise, increment `l`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def triangleNumber(self, nums: List[int]) -> int:
        nums.sort()
        res = 0

        for k in range(len(nums) - 1, 1, -1):
            l, r = 0, k - 1
            while l < r:
                if nums[l] + nums[r] > nums[k]:
                    res += r - l
                    r -= 1
                else:
                    l += 1

        return res
```

```java
public class Solution {
    public int triangleNumber(int[] nums) {
        Arrays.sort(nums);
        int res = 0;

        for (int k = nums.length - 1; k >= 2; k--) {
            int l = 0, r = k - 1;
            while (l < r) {
                if (nums[l] + nums[r] > nums[k]) {
                    res += r - l;
                    r--;
                } else {
                    l++;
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
    int triangleNumber(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        int res = 0;

        for (int k = (int)nums.size() - 1; k >= 2; k--) {
            int l = 0, r = k - 1;
            while (l < r) {
                if (nums[l] + nums[r] > nums[k]) {
                    res += r - l;
                    r--;
                } else {
                    l++;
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
     * @return {number}
     */
    triangleNumber(nums) {
        nums.sort((a, b) => a - b);
        let res = 0;

        for (let k = nums.length - 1; k >= 2; k--) {
            let l = 0,
                r = k - 1;
            while (l < r) {
                if (nums[l] + nums[r] > nums[k]) {
                    res += r - l;
                    r--;
                } else {
                    l++;
                }
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int TriangleNumber(int[] nums) {
        Array.Sort(nums);
        int res = 0;

        for (int k = nums.Length - 1; k >= 2; k--) {
            int l = 0, r = k - 1;
            while (l < r) {
                if (nums[l] + nums[r] > nums[k]) {
                    res += r - l;
                    r--;
                } else {
                    l++;
                }
            }
        }

        return res;
    }
}
```

```go
func triangleNumber(nums []int) int {
    sort.Ints(nums)
    res := 0

    for k := len(nums) - 1; k >= 2; k-- {
        l, r := 0, k-1
        for l < r {
            if nums[l]+nums[r] > nums[k] {
                res += r - l
                r--
            } else {
                l++
            }
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun triangleNumber(nums: IntArray): Int {
        nums.sort()
        var res = 0

        for (k in nums.size - 1 downTo 2) {
            var l = 0
            var r = k - 1
            while (l < r) {
                if (nums[l] + nums[r] > nums[k]) {
                    res += r - l
                    r--
                } else {
                    l++
                }
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func triangleNumber(_ nums: [Int]) -> Int {
        let nums = nums.sorted()
        var res = 0

        if nums.count < 3 {
            return 0
        }

        for k in stride(from: nums.count - 1, through: 2, by: -1) {
            var l = 0
            var r = k - 1
            while l < r {
                if nums[l] + nums[r] > nums[k] {
                    res += r - l
                    r -= 1
                } else {
                    l += 1
                }
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn triangle_number(mut nums: Vec<i32>) -> i32 {
        nums.sort();
        let mut res = 0;

        for k in (2..nums.len()).rev() {
            let (mut l, mut r) = (0, k - 1);
            while l < r {
                if nums[l] + nums[r] > nums[k] {
                    res += (r - l) as i32;
                    r -= 1;
                } else {
                    l += 1;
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
     * @return {number}
     */
    triangleNumber(nums: number[]): number {
        nums.sort((a, b) => a - b);
        let res = 0;

        for (let k = nums.length - 1; k >= 2; k--) {
            let l = 0,
                r = k - 1;
            while (l < r) {
                if (nums[l] + nums[r] > nums[k]) {
                    res += r - l;
                    r--;
                } else {
                    l++;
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

### Using Non-Strict Inequality

A degenerate triangle with `a + b == c` is not valid. The sum must be strictly greater than the third side. For `[2,2,3,4]`, the lengths `2`, `2` and `4` add up to exactly `4` on one side, so they are not counted.

### Skipping the Sort Before Using One Inequality

Checking only `nums[i] + nums[j] > nums[k]` is valid only when `nums[k]` is the largest of the three. Without sorting, the other two inequalities can fail. After sorting, they hold automatically, so one check is enough.

### Counting Zero-Length Sides

The values can be `0`. A zero side never forms a triangle, because the other two sides would have to satisfy `b > c` and `c > b` at the same time. The sorted checks already reject this, but the strict comparison is what makes them do so, so do not weaken it to `>=`.
