## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Longest Increasing Subsequence (LIS)** - Computing the length of the longest strictly increasing subsequence in $O(n^2)$ with DP and $O(n \log n)$ with binary search
- **Dynamic Programming (1D)** - Storing optimal subsequence lengths at each index from both left-to-right and right-to-left passes
- **Binary Search** - Finding the lower bound insertion position in a sorted array

---

## 1. Dynamic Programming (LIS and LDS)

### Intuition

Minimizing the number of elements removed to form a mountain array is equivalent to maximizing the length of a mountain subsequence inside `nums`. A valid mountain subsequence consists of a peak element at some index `i`, a strictly increasing subsequence ending at `i` (with length greater than `1`), and a strictly decreasing subsequence starting at `i` (with length greater than `1`).

If we compute `lis[i]` (the longest strictly increasing subsequence ending at `i`) and `lds[i]` (the longest strictly decreasing subsequence starting at `i`) for every index `i`, then any index with `lis[i] > 1` and `lds[i] > 1` can serve as a peak of a mountain of length `lis[i] + lds[i] - 1` (subtracting `1` so the peak itself is not counted twice). Subtracting the maximum mountain length from `n` gives the minimum number of removals.

### Algorithm

1. Initialize two arrays `lis` and `lds` of length `n` filled with `1`.
2. Fill `lis` from left to right: for each `i` from `0` to `n - 1` and each `j` from `0` to `i - 1`, if `nums[j] < nums[i]`, set `lis[i] = max(lis[i], lis[j] + 1)`.
3. Fill `lds` from right to left: for each `i` from `n - 1` down to `0` and each `j` from `i + 1` to `n - 1`, if `nums[j] < nums[i]`, set `lds[i] = max(lds[i], lds[j] + 1)`.
4. Find the maximum value of `lis[i] + lds[i] - 1` across all indices `i` where `lis[i] > 1` and `lds[i] > 1`.
5. Return `n - maxMountain`.

::tabs-start

```python
class Solution:
    def minimumMountainRemovals(self, nums: List[int]) -> int:
        n = len(nums)
        lis = [1] * n
        lds = [1] * n

        for i in range(n):
            for j in range(i):
                if nums[j] < nums[i]:
                    lis[i] = max(lis[i], lis[j] + 1)

        for i in range(n - 1, -1, -1):
            for j in range(i + 1, n):
                if nums[j] < nums[i]:
                    lds[i] = max(lds[i], lds[j] + 1)

        max_mountain = 0
        for i in range(n):
            if lis[i] > 1 and lds[i] > 1:
                max_mountain = max(max_mountain, lis[i] + lds[i] - 1)

        return n - max_mountain
```

```java
class Solution {
    public int minimumMountainRemovals(int[] nums) {
        int n = nums.length;
        int[] lis = new int[n];
        int[] lds = new int[n];
        Arrays.fill(lis, 1);
        Arrays.fill(lds, 1);

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < i; j++) {
                if (nums[j] < nums[i]) {
                    lis[i] = Math.max(lis[i], lis[j] + 1);
                }
            }
        }

        for (int i = n - 1; i >= 0; i--) {
            for (int j = i + 1; j < n; j++) {
                if (nums[j] < nums[i]) {
                    lds[i] = Math.max(lds[i], lds[j] + 1);
                }
            }
        }

        int maxMountain = 0;
        for (int i = 0; i < n; i++) {
            if (lis[i] > 1 && lds[i] > 1) {
                maxMountain = Math.max(maxMountain, lis[i] + lds[i] - 1);
            }
        }

        return n - maxMountain;
    }
}
```

```cpp
class Solution {
public:
    int minimumMountainRemovals(vector<int>& nums) {
        int n = nums.size();
        vector<int> lis(n, 1), lds(n, 1);

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < i; j++) {
                if (nums[j] < nums[i]) {
                    lis[i] = max(lis[i], lis[j] + 1);
                }
            }
        }

        for (int i = n - 1; i >= 0; i--) {
            for (int j = i + 1; j < n; j++) {
                if (nums[j] < nums[i]) {
                    lds[i] = max(lds[i], lds[j] + 1);
                }
            }
        }

        int maxMountain = 0;
        for (int i = 0; i < n; i++) {
            if (lis[i] > 1 && lds[i] > 1) {
                maxMountain = max(maxMountain, lis[i] + lds[i] - 1);
            }
        }

        return n - maxMountain;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    minimumMountainRemovals(nums) {
        const n = nums.length;
        const lis = new Array(n).fill(1);
        const lds = new Array(n).fill(1);

        for (let i = 0; i < n; i++) {
            for (let j = 0; j < i; j++) {
                if (nums[j] < nums[i]) {
                    lis[i] = Math.max(lis[i], lis[j] + 1);
                }
            }
        }

        for (let i = n - 1; i >= 0; i--) {
            for (let j = i + 1; j < n; j++) {
                if (nums[j] < nums[i]) {
                    lds[i] = Math.max(lds[i], lds[j] + 1);
                }
            }
        }

        let maxMountain = 0;
        for (let i = 0; i < n; i++) {
            if (lis[i] > 1 && lds[i] > 1) {
                maxMountain = Math.max(maxMountain, lis[i] + lds[i] - 1);
            }
        }

        return n - maxMountain;
    }
}
```

```csharp
public class Solution {
    public int MinimumMountainRemovals(int[] nums) {
        int n = nums.Length;
        int[] lis = new int[n];
        int[] lds = new int[n];
        Array.Fill(lis, 1);
        Array.Fill(lds, 1);

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < i; j++) {
                if (nums[j] < nums[i]) {
                    lis[i] = Math.Max(lis[i], lis[j] + 1);
                }
            }
        }

        for (int i = n - 1; i >= 0; i--) {
            for (int j = i + 1; j < n; j++) {
                if (nums[j] < nums[i]) {
                    lds[i] = Math.Max(lds[i], lds[j] + 1);
                }
            }
        }

        int maxMountain = 0;
        for (int i = 0; i < n; i++) {
            if (lis[i] > 1 && lds[i] > 1) {
                maxMountain = Math.Max(maxMountain, lis[i] + lds[i] - 1);
            }
        }

        return n - maxMountain;
    }
}
```

```go
func minimumMountainRemovals(nums []int) int {
    n := len(nums)
    lis := make([]int, n)
    lds := make([]int, n)
    for i := 0; i < n; i++ {
        lis[i] = 1
        lds[i] = 1
    }

    for i := 0; i < n; i++ {
        for j := 0; j < i; j++ {
            if nums[j] < nums[i] && lis[j]+1 > lis[i] {
                lis[i] = lis[j] + 1
            }
        }
    }

    for i := n - 1; i >= 0; i-- {
        for j := i + 1; j < n; j++ {
            if nums[j] < nums[i] && lds[j]+1 > lds[i] {
                lds[i] = lds[j] + 1
            }
        }
    }

    maxMountain := 0
    for i := 0; i < n; i++ {
        if lis[i] > 1 && lds[i] > 1 && lis[i]+lds[i]-1 > maxMountain {
            maxMountain = lis[i] + lds[i] - 1
        }
    }

    return n - maxMountain
}
```

```kotlin
class Solution {
    fun minimumMountainRemovals(nums: IntArray): Int {
        val n = nums.size
        val lis = IntArray(n) { 1 }
        val lds = IntArray(n) { 1 }

        for (i in 0 until n) {
            for (j in 0 until i) {
                if (nums[j] < nums[i]) {
                    lis[i] = maxOf(lis[i], lis[j] + 1)
                }
            }
        }

        for (i in n - 1 downTo 0) {
            for (j in i + 1 until n) {
                if (nums[j] < nums[i]) {
                    lds[i] = maxOf(lds[i], lds[j] + 1)
                }
            }
        }

        var maxMountain = 0
        for (i in 0 until n) {
            if (lis[i] > 1 && lds[i] > 1) {
                maxMountain = maxOf(maxMountain, lis[i] + lds[i] - 1)
            }
        }

        return n - maxMountain
    }
}
```

```swift
class Solution {
    func minimumMountainRemovals(_ nums: [Int]) -> Int {
        let n = nums.count
        var lis = Array(repeating: 1, count: n)
        var lds = Array(repeating: 1, count: n)

        for i in 0..<n {
            for j in 0..<i {
                if nums[j] < nums[i] {
                    lis[i] = max(lis[i], lis[j] + 1)
                }
            }
        }

        for i in stride(from: n - 1, through: 0, by: -1) {
            for j in (i + 1)..<n {
                if nums[j] < nums[i] {
                    lds[i] = max(lds[i], lds[j] + 1)
                }
            }
        }

        var maxMountain = 0
        for i in 0..<n {
            if lis[i] > 1 && lds[i] > 1 {
                maxMountain = max(maxMountain, lis[i] + lds[i] - 1)
            }
        }

        return n - maxMountain
    }
}
```

```rust
impl Solution {
    pub fn minimum_mountain_removals(nums: Vec<i32>) -> i32 {
        let n = nums.len();
        let mut lis = vec![1; n];
        let mut lds = vec![1; n];

        for i in 0..n {
            for j in 0..i {
                if nums[j] < nums[i] {
                    lis[i] = lis[i].max(lis[j] + 1);
                }
            }
        }

        for i in (0..n).rev() {
            for j in (i + 1)..n {
                if nums[j] < nums[i] {
                    lds[i] = lds[i].max(lds[j] + 1);
                }
            }
        }

        let mut max_mountain = 0;
        for i in 0..n {
            if lis[i] > 1 && lds[i] > 1 {
                max_mountain = max_mountain.max(lis[i] + lds[i] - 1);
            }
        }

        n as i32 - max_mountain
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    minimumMountainRemovals(nums: number[]): number {
        const n = nums.length;
        const lis: number[] = new Array(n).fill(1);
        const lds: number[] = new Array(n).fill(1);

        for (let i = 0; i < n; i++) {
            for (let j = 0; j < i; j++) {
                if (nums[j] < nums[i]) {
                    lis[i] = Math.max(lis[i], lis[j] + 1);
                }
            }
        }

        for (let i = n - 1; i >= 0; i--) {
            for (let j = i + 1; j < n; j++) {
                if (nums[j] < nums[i]) {
                    lds[i] = Math.max(lds[i], lds[j] + 1);
                }
            }
        }

        let maxMountain = 0;
        for (let i = 0; i < n; i++) {
            if (lis[i] > 1 && lds[i] > 1) {
                maxMountain = Math.max(maxMountain, lis[i] + lds[i] - 1);
            }
        }

        return n - maxMountain;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^2)$
- Space complexity: $O(n)$

> Where $n$ is the length of `nums`.

---

## 2. Binary Search (Patience Sorting)

### Intuition

Instead of computing `lis[i]` and `lds[i]` in $O(n^2)$ time by scanning all previous indices, we can use patience sorting with binary search to compute both arrays in $O(n \log n)$ time. We maintain a sorted array `tails` where `tails[k]` stores the smallest possible ending value of a strictly increasing subsequence of length `k + 1`.

For each `nums[i]`, binary searching for the first index `pos` where `tails[pos] >= nums[i]` tells us both where `nums[i]` updates `tails` and the exact length of the longest strictly increasing subsequence ending at `i`, which is `pos + 1`. Running the exact same pass from right to left computes `lds[i]`, because a strictly decreasing subsequence starting at `i` is a strictly increasing subsequence ending at `i` in the reversed array.

### Algorithm

1. Initialize `lis` of length `n` and an empty `tails` list.
2. For each `i` from `0` to `n - 1`:
   - Binary search `tails` for the smallest index `pos` such that `tails[pos] >= nums[i]`.
   - If `pos == len(tails)`, append `nums[i]` to `tails`; otherwise set `tails[pos] = nums[i]`.
   - Record `lis[i] = pos + 1`.
3. Clear `tails`, initialize `lds` of length `n`, and repeat the same binary search loop for `i` from `n - 1` down to `0` to fill `lds[i]`.
4. Scan all indices `i` with `lis[i] > 1` and `lds[i] > 1` to find the maximum `lis[i] + lds[i] - 1`.
5. Return `n - maxMountain`.

::tabs-start

```python
class Solution:
    def minimumMountainRemovals(self, nums: List[int]) -> int:
        n = len(nums)

        def lower_bound(arr: List[int], target: int) -> int:
            lo, hi = 0, len(arr)
            while lo < hi:
                mid = (lo + hi) // 2
                if arr[mid] < target:
                    lo = mid + 1
                else:
                    hi = mid
            return lo

        lis = [0] * n
        tails = []
        for i in range(n):
            pos = lower_bound(tails, nums[i])
            if pos == len(tails):
                tails.append(nums[i])
            else:
                tails[pos] = nums[i]
            lis[i] = pos + 1

        lds = [0] * n
        tails = []
        for i in range(n - 1, -1, -1):
            pos = lower_bound(tails, nums[i])
            if pos == len(tails):
                tails.append(nums[i])
            else:
                tails[pos] = nums[i]
            lds[i] = pos + 1

        max_mountain = 0
        for i in range(n):
            if lis[i] > 1 and lds[i] > 1:
                max_mountain = max(max_mountain, lis[i] + lds[i] - 1)

        return n - max_mountain
```

```java
class Solution {
    public int minimumMountainRemovals(int[] nums) {
        int n = nums.length;
        int[] lis = new int[n];
        int[] lds = new int[n];
        int[] tails = new int[n];

        int size = 0;
        for (int i = 0; i < n; i++) {
            int pos = lowerBound(tails, size, nums[i]);
            tails[pos] = nums[i];
            if (pos == size) {
                size++;
            }
            lis[i] = pos + 1;
        }

        size = 0;
        for (int i = n - 1; i >= 0; i--) {
            int pos = lowerBound(tails, size, nums[i]);
            tails[pos] = nums[i];
            if (pos == size) {
                size++;
            }
            lds[i] = pos + 1;
        }

        int maxMountain = 0;
        for (int i = 0; i < n; i++) {
            if (lis[i] > 1 && lds[i] > 1) {
                maxMountain = Math.max(maxMountain, lis[i] + lds[i] - 1);
            }
        }

        return n - maxMountain;
    }

    private int lowerBound(int[] tails, int size, int target) {
        int lo = 0, hi = size;
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (tails[mid] < target) {
                lo = mid + 1;
            } else {
                hi = mid;
            }
        }
        return lo;
    }
}
```

```cpp
class Solution {
public:
    int minimumMountainRemovals(vector<int>& nums) {
        int n = nums.size();
        vector<int> lis(n), lds(n), tails;

        for (int i = 0; i < n; i++) {
            auto it = lower_bound(tails.begin(), tails.end(), nums[i]);
            int pos = it - tails.begin();
            if (it == tails.end()) {
                tails.push_back(nums[i]);
            } else {
                *it = nums[i];
            }
            lis[i] = pos + 1;
        }

        tails.clear();
        for (int i = n - 1; i >= 0; i--) {
            auto it = lower_bound(tails.begin(), tails.end(), nums[i]);
            int pos = it - tails.begin();
            if (it == tails.end()) {
                tails.push_back(nums[i]);
            } else {
                *it = nums[i];
            }
            lds[i] = pos + 1;
        }

        int maxMountain = 0;
        for (int i = 0; i < n; i++) {
            if (lis[i] > 1 && lds[i] > 1) {
                maxMountain = max(maxMountain, lis[i] + lds[i] - 1);
            }
        }

        return n - maxMountain;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    minimumMountainRemovals(nums) {
        const n = nums.length;

        const lowerBound = (arr, target) => {
            let lo = 0,
                hi = arr.length;
            while (lo < hi) {
                const mid = (lo + hi) >> 1;
                if (arr[mid] < target) {
                    lo = mid + 1;
                } else {
                    hi = mid;
                }
            }
            return lo;
        };

        const lis = new Array(n).fill(0);
        let tails = [];
        for (let i = 0; i < n; i++) {
            const pos = lowerBound(tails, nums[i]);
            if (pos === tails.length) {
                tails.push(nums[i]);
            } else {
                tails[pos] = nums[i];
            }
            lis[i] = pos + 1;
        }

        const lds = new Array(n).fill(0);
        tails = [];
        for (let i = n - 1; i >= 0; i--) {
            const pos = lowerBound(tails, nums[i]);
            if (pos === tails.length) {
                tails.push(nums[i]);
            } else {
                tails[pos] = nums[i];
            }
            lds[i] = pos + 1;
        }

        let maxMountain = 0;
        for (let i = 0; i < n; i++) {
            if (lis[i] > 1 && lds[i] > 1) {
                maxMountain = Math.max(maxMountain, lis[i] + lds[i] - 1);
            }
        }

        return n - maxMountain;
    }
}
```

```csharp
public class Solution {
    public int MinimumMountainRemovals(int[] nums) {
        int n = nums.Length;
        int[] lis = new int[n];
        int[] lds = new int[n];
        int[] tails = new int[n];

        int size = 0;
        for (int i = 0; i < n; i++) {
            int pos = LowerBound(tails, size, nums[i]);
            tails[pos] = nums[i];
            if (pos == size) {
                size++;
            }
            lis[i] = pos + 1;
        }

        size = 0;
        for (int i = n - 1; i >= 0; i--) {
            int pos = LowerBound(tails, size, nums[i]);
            tails[pos] = nums[i];
            if (pos == size) {
                size++;
            }
            lds[i] = pos + 1;
        }

        int maxMountain = 0;
        for (int i = 0; i < n; i++) {
            if (lis[i] > 1 && lds[i] > 1) {
                maxMountain = Math.Max(maxMountain, lis[i] + lds[i] - 1);
            }
        }

        return n - maxMountain;
    }

    private int LowerBound(int[] tails, int size, int target) {
        int lo = 0, hi = size;
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (tails[mid] < target) {
                lo = mid + 1;
            } else {
                hi = mid;
            }
        }
        return lo;
    }
}
```

```go
func minimumMountainRemovals(nums []int) int {
    n := len(nums)
    lis := make([]int, n)
    lds := make([]int, n)

    lowerBound := func(arr []int, target int) int {
        lo, hi := 0, len(arr)
        for lo < hi {
            mid := lo + (hi-lo)/2
            if arr[mid] < target {
                lo = mid + 1
            } else {
                hi = mid
            }
        }
        return lo
    }

    tails := []int{}
    for i := 0; i < n; i++ {
        pos := lowerBound(tails, nums[i])
        if pos == len(tails) {
            tails = append(tails, nums[i])
        } else {
            tails[pos] = nums[i]
        }
        lis[i] = pos + 1
    }

    tails = tails[:0]
    for i := n - 1; i >= 0; i-- {
        pos := lowerBound(tails, nums[i])
        if pos == len(tails) {
            tails = append(tails, nums[i])
        } else {
            tails[pos] = nums[i]
        }
        lds[i] = pos + 1
    }

    maxMountain := 0
    for i := 0; i < n; i++ {
        if lis[i] > 1 && lds[i] > 1 && lis[i]+lds[i]-1 > maxMountain {
            maxMountain = lis[i] + lds[i] - 1
        }
    }

    return n - maxMountain
}
```

```kotlin
class Solution {
    fun minimumMountainRemovals(nums: IntArray): Int {
        val n = nums.size
        val lis = IntArray(n)
        val lds = IntArray(n)
        val tails = IntArray(n)

        var size = 0
        for (i in 0 until n) {
            val pos = lowerBound(tails, size, nums[i])
            tails[pos] = nums[i]
            if (pos == size) size++
            lis[i] = pos + 1
        }

        size = 0
        for (i in n - 1 downTo 0) {
            val pos = lowerBound(tails, size, nums[i])
            tails[pos] = nums[i]
            if (pos == size) size++
            lds[i] = pos + 1
        }

        var maxMountain = 0
        for (i in 0 until n) {
            if (lis[i] > 1 && lds[i] > 1) {
                maxMountain = maxOf(maxMountain, lis[i] + lds[i] - 1)
            }
        }

        return n - maxMountain
    }

    private fun lowerBound(tails: IntArray, size: Int, target: Int): Int {
        var lo = 0
        var hi = size
        while (lo < hi) {
            val mid = lo + (hi - lo) / 2
            if (tails[mid] < target) {
                lo = mid + 1
            } else {
                hi = mid
            }
        }
        return lo
    }
}
```

```swift
class Solution {
    func minimumMountainRemovals(_ nums: [Int]) -> Int {
        let n = nums.count
        var lis = Array(repeating: 0, count: n)
        var lds = Array(repeating: 0, count: n)
        var tails: [Int] = []

        func lowerBound(_ arr: [Int], _ target: Int) -> Int {
            var lo = 0
            var hi = arr.count
            while lo < hi {
                let mid = lo + (hi - lo) / 2
                if arr[mid] < target {
                    lo = mid + 1
                } else {
                    hi = mid
                }
            }
            return lo
        }

        for i in 0..<n {
            let pos = lowerBound(tails, nums[i])
            if pos == tails.count {
                tails.append(nums[i])
            } else {
                tails[pos] = nums[i]
            }
            lis[i] = pos + 1
        }

        tails.removeAll()
        for i in stride(from: n - 1, through: 0, by: -1) {
            let pos = lowerBound(tails, nums[i])
            if pos == tails.count {
                tails.append(nums[i])
            } else {
                tails[pos] = nums[i]
            }
            lds[i] = pos + 1
        }

        var maxMountain = 0
        for i in 0..<n {
            if lis[i] > 1 && lds[i] > 1 {
                maxMountain = max(maxMountain, lis[i] + lds[i] - 1)
            }
        }

        return n - maxMountain
    }
}
```

```rust
impl Solution {
    pub fn minimum_mountain_removals(nums: Vec<i32>) -> i32 {
        let n = nums.len();
        let mut lis = vec![0; n];
        let mut lds = vec![0; n];
        let mut tails: Vec<i32> = Vec::with_capacity(n);

        for i in 0..n {
            let pos = Self::lower_bound(&tails, nums[i]);
            if pos == tails.len() {
                tails.push(nums[i]);
            } else {
                tails[pos] = nums[i];
            }
            lis[i] = pos + 1;
        }

        tails.clear();
        for i in (0..n).rev() {
            let pos = Self::lower_bound(&tails, nums[i]);
            if pos == tails.len() {
                tails.push(nums[i]);
            } else {
                tails[pos] = nums[i];
            }
            lds[i] = pos + 1;
        }

        let mut max_mountain = 0;
        for i in 0..n {
            if lis[i] > 1 && lds[i] > 1 {
                max_mountain = max_mountain.max(lis[i] + lds[i] - 1);
            }
        }

        (n - max_mountain) as i32
    }

    fn lower_bound(tails: &[i32], target: i32) -> usize {
        let (mut lo, mut hi) = (0, tails.len());
        while lo < hi {
            let mid = lo + (hi - lo) / 2;
            if tails[mid] < target {
                lo = mid + 1;
            } else {
                hi = mid;
            }
        }
        lo
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    minimumMountainRemovals(nums: number[]): number {
        const n = nums.length;

        const lowerBound = (arr: number[], target: number): number => {
            let lo = 0;
            let hi = arr.length;
            while (lo < hi) {
                const mid = (lo + hi) >> 1;
                if (arr[mid] < target) {
                    lo = mid + 1;
                } else {
                    hi = mid;
                }
            }
            return lo;
        };

        const lis: number[] = new Array(n).fill(0);
        let tails: number[] = [];
        for (let i = 0; i < n; i++) {
            const pos = lowerBound(tails, nums[i]);
            if (pos === tails.length) {
                tails.push(nums[i]);
            } else {
                tails[pos] = nums[i];
            }
            lis[i] = pos + 1;
        }

        const lds: number[] = new Array(n).fill(0);
        tails = [];
        for (let i = n - 1; i >= 0; i--) {
            const pos = lowerBound(tails, nums[i]);
            if (pos === tails.length) {
                tails.push(nums[i]);
            } else {
                tails[pos] = nums[i];
            }
            lds[i] = pos + 1;
        }

        let maxMountain = 0;
        for (let i = 0; i < n; i++) {
            if (lis[i] > 1 && lds[i] > 1) {
                maxMountain = Math.max(maxMountain, lis[i] + lds[i] - 1);
            }
        }

        return n - maxMountain;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n)$
- Space complexity: $O(n)$

> Where $n$ is the length of `nums`.

---

## Common Pitfalls

### Allowing a Peak at an Endpoint of the Mountain

A valid mountain peak must have at least one strictly smaller element to its left and at least one strictly smaller element to its right. Checking only `max(lis[i] + lds[i] - 1)` without requiring `lis[i] > 1 && lds[i] > 1` mistakenly accepts purely increasing or purely decreasing subsequences as valid mountains.

### Using Non-Strict Comparisons

Adjacent elements in a mountain array cannot be equal. Using `<=` in the DP transition or upper bound (`tails[mid] <= target`) in binary search allows duplicate values into the increasing or decreasing slopes, which violates the strict monotonicity requirement.
