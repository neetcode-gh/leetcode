## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Arrays & Subarrays** - A subarray of length `m + 1` starts at index `i` and covers `nums[i..i + m]`
- **Comparing Neighbors** - Turning each pair of adjacent elements into `1`, `0` or `-1` depending on whether it rises, stays level or falls
- **String Matching (KMP)** - Finding all occurrences of a pattern in a sequence in linear time using the prefix function

---

## 1. Brute Force

### Intuition

A subarray of length `m + 1` matches the pattern when each of its `m` neighboring pairs agrees with the matching entry of `pattern`. Since `n` is at most `100`, we can check every possible start index directly.

For a start index `i`, compare `nums[i + k + 1]` with `nums[i + k]` for every `k` from `0` to `m - 1`. If one comparison disagrees with `pattern[k]`, the subarray does not match and we stop checking it. If all `m` comparisons agree, we count it.

### Algorithm

1. Set `res = 0`.
2. For each start index `i` from `0` to `n - m - 1`:
    - Assume the subarray matches.
    - For each `k` from `0` to `m - 1`, compute the sign of `nums[i + k + 1] - nums[i + k]` (`1` for a rise, `0` for equal, `-1` for a fall). If it differs from `pattern[k]`, the subarray does not match, so stop.
    - If it matched, increase `res` by `1`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def countMatchingSubarrays(self, nums: List[int], pattern: List[int]) -> int:
        n, m = len(nums), len(pattern)
        res = 0

        for i in range(n - m):
            match = True
            for k in range(m):
                if nums[i + k + 1] > nums[i + k]:
                    sign = 1
                elif nums[i + k + 1] < nums[i + k]:
                    sign = -1
                else:
                    sign = 0
                if sign != pattern[k]:
                    match = False
                    break
            if match:
                res += 1

        return res
```

```java
public class Solution {
    public int countMatchingSubarrays(int[] nums, int[] pattern) {
        int n = nums.length, m = pattern.length;
        int res = 0;

        for (int i = 0; i < n - m; i++) {
            boolean match = true;
            for (int k = 0; k < m; k++) {
                int sign = nums[i + k + 1] > nums[i + k] ? 1
                         : nums[i + k + 1] < nums[i + k] ? -1 : 0;
                if (sign != pattern[k]) {
                    match = false;
                    break;
                }
            }
            if (match) {
                res++;
            }
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int countMatchingSubarrays(vector<int>& nums, vector<int>& pattern) {
        int n = nums.size(), m = pattern.size();
        int res = 0;

        for (int i = 0; i < n - m; i++) {
            bool match = true;
            for (int k = 0; k < m; k++) {
                int sign = nums[i + k + 1] > nums[i + k] ? 1
                         : nums[i + k + 1] < nums[i + k] ? -1 : 0;
                if (sign != pattern[k]) {
                    match = false;
                    break;
                }
            }
            if (match) {
                res++;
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
     * @param {number[]} pattern
     * @return {number}
     */
    countMatchingSubarrays(nums, pattern) {
        const n = nums.length, m = pattern.length;
        let res = 0;

        for (let i = 0; i < n - m; i++) {
            let match = true;
            for (let k = 0; k < m; k++) {
                const sign = nums[i + k + 1] > nums[i + k] ? 1
                           : nums[i + k + 1] < nums[i + k] ? -1 : 0;
                if (sign !== pattern[k]) {
                    match = false;
                    break;
                }
            }
            if (match) {
                res++;
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int CountMatchingSubarrays(int[] nums, int[] pattern) {
        int n = nums.Length, m = pattern.Length;
        int res = 0;

        for (int i = 0; i < n - m; i++) {
            bool match = true;
            for (int k = 0; k < m; k++) {
                int sign = nums[i + k + 1] > nums[i + k] ? 1
                         : nums[i + k + 1] < nums[i + k] ? -1 : 0;
                if (sign != pattern[k]) {
                    match = false;
                    break;
                }
            }
            if (match) {
                res++;
            }
        }

        return res;
    }
}
```

```go
func countMatchingSubarrays(nums []int, pattern []int) int {
    n, m := len(nums), len(pattern)
    res := 0

    for i := 0; i < n-m; i++ {
        match := true
        for k := 0; k < m; k++ {
            sign := 0
            if nums[i+k+1] > nums[i+k] {
                sign = 1
            } else if nums[i+k+1] < nums[i+k] {
                sign = -1
            }
            if sign != pattern[k] {
                match = false
                break
            }
        }
        if match {
            res++
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun countMatchingSubarrays(nums: IntArray, pattern: IntArray): Int {
        val n = nums.size
        val m = pattern.size
        var res = 0

        for (i in 0 until n - m) {
            var match = true
            for (k in 0 until m) {
                val sign = if (nums[i + k + 1] > nums[i + k]) 1
                           else if (nums[i + k + 1] < nums[i + k]) -1
                           else 0
                if (sign != pattern[k]) {
                    match = false
                    break
                }
            }
            if (match) {
                res++
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func countMatchingSubarrays(_ nums: [Int], _ pattern: [Int]) -> Int {
        let n = nums.count, m = pattern.count
        var res = 0

        for i in 0..<(n - m) {
            var match = true
            for k in 0..<m {
                let sign = nums[i + k + 1] > nums[i + k] ? 1
                         : nums[i + k + 1] < nums[i + k] ? -1 : 0
                if sign != pattern[k] {
                    match = false
                    break
                }
            }
            if match {
                res += 1
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn count_matching_subarrays(nums: Vec<i32>, pattern: Vec<i32>) -> i32 {
        let n = nums.len();
        let m = pattern.len();
        let mut res = 0;

        for i in 0..n - m {
            let mut matched = true;
            for k in 0..m {
                let sign = if nums[i + k + 1] > nums[i + k] {
                    1
                } else if nums[i + k + 1] < nums[i + k] {
                    -1
                } else {
                    0
                };
                if sign != pattern[k] {
                    matched = false;
                    break;
                }
            }
            if matched {
                res += 1;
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
     * @param {number[]} pattern
     * @return {number}
     */
    countMatchingSubarrays(nums: number[], pattern: number[]): number {
        const n = nums.length, m = pattern.length;
        let res = 0;

        for (let i = 0; i < n - m; i++) {
            let match = true;
            for (let k = 0; k < m; k++) {
                const sign = nums[i + k + 1] > nums[i + k] ? 1
                           : nums[i + k + 1] < nums[i + k] ? -1 : 0;
                if (sign !== pattern[k]) {
                    match = false;
                    break;
                }
            }
            if (match) {
                res++;
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot m)$
- Space complexity: $O(1)$

> Where $n$ is the length of `nums` and $m$ is the length of `pattern`.

---

## 2. KMP on the Difference Sequence

### Intuition

Replace `nums` by the sequence of its neighbor comparisons: `diff[j]` is `1`, `0` or `-1` depending on whether `nums[j + 1]` is greater than, equal to or less than `nums[j]`. A subarray matches `pattern` exactly when `pattern` appears as a contiguous block inside `diff`, so the task becomes counting occurrences of one sequence inside another.

KMP counts all occurrences in linear time. We join `pattern`, a separator value `2` that never appears in either sequence, and `diff` into one array, and compute its prefix function. The value at a position is the length of the longest proper prefix of the array that also ends at that position. Because of the separator, that length can never exceed `m`, and a value of exactly `m` means the whole pattern ends at this position inside `diff`. Each such position is one match.

### Algorithm

1. Build `s` as `pattern`, followed by the separator `2`, followed by the sign of each neighboring difference in `nums`.
2. Create an array `pi` of the same length as `s`, filled with `0`, and set `res = 0`.
3. For each index `i` from `1` to `len(s) - 1`:
    - Set `k = pi[i - 1]`.
    - While `k > 0` and `s[i] != s[k]`, set `k = pi[k - 1]`.
    - If `s[i] == s[k]`, increase `k` by `1`.
    - Set `pi[i] = k`, and if `k == m`, increase `res` by `1`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def countMatchingSubarrays(self, nums: List[int], pattern: List[int]) -> int:
        m = len(pattern)
        s = pattern + [2]
        for i in range(len(nums) - 1):
            if nums[i + 1] > nums[i]:
                s.append(1)
            elif nums[i + 1] < nums[i]:
                s.append(-1)
            else:
                s.append(0)

        pi = [0] * len(s)
        res = 0

        for i in range(1, len(s)):
            k = pi[i - 1]
            while k > 0 and s[i] != s[k]:
                k = pi[k - 1]
            if s[i] == s[k]:
                k += 1
            pi[i] = k
            if k == m:
                res += 1

        return res
```

```java
public class Solution {
    public int countMatchingSubarrays(int[] nums, int[] pattern) {
        int n = nums.length, m = pattern.length;
        int[] s = new int[m + n];
        for (int i = 0; i < m; i++) {
            s[i] = pattern[i];
        }
        s[m] = 2;
        for (int i = 0; i < n - 1; i++) {
            s[m + 1 + i] = nums[i + 1] > nums[i] ? 1
                         : nums[i + 1] < nums[i] ? -1 : 0;
        }

        int[] pi = new int[s.length];
        int res = 0;

        for (int i = 1; i < s.length; i++) {
            int k = pi[i - 1];
            while (k > 0 && s[i] != s[k]) {
                k = pi[k - 1];
            }
            if (s[i] == s[k]) {
                k++;
            }
            pi[i] = k;
            if (k == m) {
                res++;
            }
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int countMatchingSubarrays(vector<int>& nums, vector<int>& pattern) {
        int n = nums.size(), m = pattern.size();
        vector<int> s(pattern.begin(), pattern.end());
        s.push_back(2);
        for (int i = 0; i + 1 < n; i++) {
            s.push_back(nums[i + 1] > nums[i] ? 1
                      : nums[i + 1] < nums[i] ? -1 : 0);
        }

        vector<int> pi(s.size(), 0);
        int res = 0;

        for (int i = 1; i < (int)s.size(); i++) {
            int k = pi[i - 1];
            while (k > 0 && s[i] != s[k]) {
                k = pi[k - 1];
            }
            if (s[i] == s[k]) {
                k++;
            }
            pi[i] = k;
            if (k == m) {
                res++;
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
     * @param {number[]} pattern
     * @return {number}
     */
    countMatchingSubarrays(nums, pattern) {
        const n = nums.length, m = pattern.length;
        const s = [...pattern, 2];
        for (let i = 0; i < n - 1; i++) {
            s.push(nums[i + 1] > nums[i] ? 1
                 : nums[i + 1] < nums[i] ? -1 : 0);
        }

        const pi = new Array(s.length).fill(0);
        let res = 0;

        for (let i = 1; i < s.length; i++) {
            let k = pi[i - 1];
            while (k > 0 && s[i] !== s[k]) {
                k = pi[k - 1];
            }
            if (s[i] === s[k]) {
                k++;
            }
            pi[i] = k;
            if (k === m) {
                res++;
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int CountMatchingSubarrays(int[] nums, int[] pattern) {
        int n = nums.Length, m = pattern.Length;
        int[] s = new int[m + n];
        for (int i = 0; i < m; i++) {
            s[i] = pattern[i];
        }
        s[m] = 2;
        for (int i = 0; i < n - 1; i++) {
            s[m + 1 + i] = nums[i + 1] > nums[i] ? 1
                         : nums[i + 1] < nums[i] ? -1 : 0;
        }

        int[] pi = new int[s.Length];
        int res = 0;

        for (int i = 1; i < s.Length; i++) {
            int k = pi[i - 1];
            while (k > 0 && s[i] != s[k]) {
                k = pi[k - 1];
            }
            if (s[i] == s[k]) {
                k++;
            }
            pi[i] = k;
            if (k == m) {
                res++;
            }
        }

        return res;
    }
}
```

```go
func countMatchingSubarrays(nums []int, pattern []int) int {
    n, m := len(nums), len(pattern)
    s := make([]int, 0, m+n)
    s = append(s, pattern...)
    s = append(s, 2)
    for i := 0; i+1 < n; i++ {
        if nums[i+1] > nums[i] {
            s = append(s, 1)
        } else if nums[i+1] < nums[i] {
            s = append(s, -1)
        } else {
            s = append(s, 0)
        }
    }

    pi := make([]int, len(s))
    res := 0

    for i := 1; i < len(s); i++ {
        k := pi[i-1]
        for k > 0 && s[i] != s[k] {
            k = pi[k-1]
        }
        if s[i] == s[k] {
            k++
        }
        pi[i] = k
        if k == m {
            res++
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun countMatchingSubarrays(nums: IntArray, pattern: IntArray): Int {
        val n = nums.size
        val m = pattern.size
        val s = IntArray(m + n)
        for (i in 0 until m) {
            s[i] = pattern[i]
        }
        s[m] = 2
        for (i in 0 until n - 1) {
            s[m + 1 + i] = if (nums[i + 1] > nums[i]) 1
                           else if (nums[i + 1] < nums[i]) -1
                           else 0
        }

        val pi = IntArray(s.size)
        var res = 0

        for (i in 1 until s.size) {
            var k = pi[i - 1]
            while (k > 0 && s[i] != s[k]) {
                k = pi[k - 1]
            }
            if (s[i] == s[k]) {
                k++
            }
            pi[i] = k
            if (k == m) {
                res++
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func countMatchingSubarrays(_ nums: [Int], _ pattern: [Int]) -> Int {
        let n = nums.count, m = pattern.count
        var s = pattern
        s.append(2)
        for i in 0..<(n - 1) {
            s.append(nums[i + 1] > nums[i] ? 1
                   : nums[i + 1] < nums[i] ? -1 : 0)
        }

        var pi = [Int](repeating: 0, count: s.count)
        var res = 0

        for i in 1..<s.count {
            var k = pi[i - 1]
            while k > 0 && s[i] != s[k] {
                k = pi[k - 1]
            }
            if s[i] == s[k] {
                k += 1
            }
            pi[i] = k
            if k == m {
                res += 1
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn count_matching_subarrays(nums: Vec<i32>, pattern: Vec<i32>) -> i32 {
        let n = nums.len();
        let m = pattern.len();
        let mut s = pattern.clone();
        s.push(2);
        for i in 0..n - 1 {
            s.push(if nums[i + 1] > nums[i] {
                1
            } else if nums[i + 1] < nums[i] {
                -1
            } else {
                0
            });
        }

        let mut pi = vec![0usize; s.len()];
        let mut res = 0;

        for i in 1..s.len() {
            let mut k = pi[i - 1];
            while k > 0 && s[i] != s[k] {
                k = pi[k - 1];
            }
            if s[i] == s[k] {
                k += 1;
            }
            pi[i] = k;
            if k == m {
                res += 1;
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
     * @param {number[]} pattern
     * @return {number}
     */
    countMatchingSubarrays(nums: number[], pattern: number[]): number {
        const n = nums.length, m = pattern.length;
        const s: number[] = [...pattern, 2];
        for (let i = 0; i < n - 1; i++) {
            s.push(nums[i + 1] > nums[i] ? 1
                 : nums[i + 1] < nums[i] ? -1 : 0);
        }

        const pi: number[] = new Array(s.length).fill(0);
        let res = 0;

        for (let i = 1; i < s.length; i++) {
            let k = pi[i - 1];
            while (k > 0 && s[i] !== s[k]) {
                k = pi[k - 1];
            }
            if (s[i] === s[k]) {
                k++;
            }
            pi[i] = k;
            if (k === m) {
                res++;
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n + m)$
- Space complexity: $O(n + m)$

> Where $n$ is the length of `nums` and $m$ is the length of `pattern`.

---

## Common Pitfalls

### Off-by-One in the Number of Start Indices

A match uses `m + 1` elements of `nums`, so the last valid start index is `n - m - 1`. Looping to `n - m` (inclusive) reads past the end of the array, and looping one short misses the last subarray. In the brute force, `range(n - m)` covers exactly the starts `0` to `n - m - 1`.

### Comparing the Wrong Pair of Elements

`pattern[k]` describes the step from `nums[i + k]` to `nums[i + k + 1]`, not a comparison between `nums[i]` and `nums[i + k]`. For `nums = [1,3,2,4,3,5]` and `pattern = [1,-1]`, the subarray `[3,2,4]` fails because its first step falls, not because its last element is larger than its first.

### Forgetting the Separator in KMP

Without a value that is not `-1`, `0` or `1` between the pattern and the differences, the prefix function can run across the boundary and report prefix lengths longer than `m`, so `k == m` would be missed or counted wrongly. The separator `2` keeps every prefix match inside the pattern part.
