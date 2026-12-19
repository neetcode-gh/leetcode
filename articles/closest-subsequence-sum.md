## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Recursion / Backtracking** - Enumerating every include-or-skip choice for the elements
- **Sorting** - Putting subset sums in order so they can be searched efficiently
- **Two Pointers** - Sweeping two sorted lists from opposite ends to find a pair whose sum is closest to a target

---

## 1. Brute Force (Recursion)

### Intuition

Every element is either in the subsequence or not, so there are $2^n$ subsequences. We can walk through the array, branch on each element, and when we run out of elements compare the running sum with `goal`.

The empty subsequence has sum `0`, so `abs(goal)` is a valid starting answer. This is simple and correct, but with `n` up to `40` the $2^{40}$ branches are far too many.

### Algorithm

1. Set `res = abs(goal)`, the answer for the empty subsequence.
2. Define `dfs(i, total)`:
    - If `i == n`, update `res = min(res, abs(total - goal))` and return.
    - Otherwise call `dfs(i + 1, total)` to skip `nums[i]`, then `dfs(i + 1, total + nums[i])` to take it.
3. Call `dfs(0, 0)` and return `res`.

::tabs-start

```python
class Solution:
    def minAbsDifference(self, nums: List[int], goal: int) -> int:
        n = len(nums)
        res = abs(goal)

        def dfs(i, total):
            nonlocal res
            if i == n:
                res = min(res, abs(total - goal))
                return
            dfs(i + 1, total)
            dfs(i + 1, total + nums[i])

        dfs(0, 0)
        return res
```

```java
public class Solution {
    private int res;

    public int minAbsDifference(int[] nums, int goal) {
        res = Math.abs(goal);
        dfs(nums, goal, 0, 0);
        return res;
    }

    private void dfs(int[] nums, int goal, int i, int total) {
        if (i == nums.length) {
            res = Math.min(res, Math.abs(total - goal));
            return;
        }
        dfs(nums, goal, i + 1, total);
        dfs(nums, goal, i + 1, total + nums[i]);
    }
}
```

```cpp
class Solution {
public:
    int minAbsDifference(vector<int>& nums, int goal) {
        int res = abs(goal);
        dfs(nums, goal, 0, 0, res);
        return res;
    }

private:
    void dfs(vector<int>& nums, int goal, int i, int total, int& res) {
        if (i == (int) nums.size()) {
            res = min(res, abs(total - goal));
            return;
        }
        dfs(nums, goal, i + 1, total, res);
        dfs(nums, goal, i + 1, total + nums[i], res);
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number} goal
     * @return {number}
     */
    minAbsDifference(nums, goal) {
        const n = nums.length;
        let res = Math.abs(goal);

        const dfs = (i, total) => {
            if (i === n) {
                res = Math.min(res, Math.abs(total - goal));
                return;
            }
            dfs(i + 1, total);
            dfs(i + 1, total + nums[i]);
        };

        dfs(0, 0);
        return res;
    }
}
```

```csharp
public class Solution {
    private int res;

    public int MinAbsDifference(int[] nums, int goal) {
        res = Math.Abs(goal);
        Dfs(nums, goal, 0, 0);
        return res;
    }

    private void Dfs(int[] nums, int goal, int i, int total) {
        if (i == nums.Length) {
            res = Math.Min(res, Math.Abs(total - goal));
            return;
        }
        Dfs(nums, goal, i + 1, total);
        Dfs(nums, goal, i + 1, total + nums[i]);
    }
}
```

```go
func minAbsDifference(nums []int, goal int) int {
    res := goal
    if res < 0 {
        res = -res
    }

    var dfs func(i, total int)
    dfs = func(i, total int) {
        if i == len(nums) {
            diff := total - goal
            if diff < 0 {
                diff = -diff
            }
            res = min(res, diff)
            return
        }
        dfs(i+1, total)
        dfs(i+1, total+nums[i])
    }

    dfs(0, 0)
    return res
}
```

```kotlin
class Solution {
    private var res = 0

    fun minAbsDifference(nums: IntArray, goal: Int): Int {
        res = Math.abs(goal)
        dfs(nums, goal, 0, 0)
        return res
    }

    private fun dfs(nums: IntArray, goal: Int, i: Int, total: Int) {
        if (i == nums.size) {
            res = minOf(res, Math.abs(total - goal))
            return
        }
        dfs(nums, goal, i + 1, total)
        dfs(nums, goal, i + 1, total + nums[i])
    }
}
```

```swift
class Solution {
    func minAbsDifference(_ nums: [Int], _ goal: Int) -> Int {
        var res = abs(goal)

        func dfs(_ i: Int, _ total: Int) {
            if i == nums.count {
                res = min(res, abs(total - goal))
                return
            }
            dfs(i + 1, total)
            dfs(i + 1, total + nums[i])
        }

        dfs(0, 0)
        return res
    }
}
```

```rust
impl Solution {
    pub fn min_abs_difference(nums: Vec<i32>, goal: i32) -> i32 {
        let mut res = goal.abs();
        Self::dfs(&nums, goal, 0, 0, &mut res);
        res
    }

    fn dfs(nums: &[i32], goal: i32, i: usize, total: i32, res: &mut i32) {
        if i == nums.len() {
            *res = (*res).min((total - goal).abs());
            return;
        }
        Self::dfs(nums, goal, i + 1, total, res);
        Self::dfs(nums, goal, i + 1, total + nums[i], res);
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number} goal
     * @return {number}
     */
    minAbsDifference(nums: number[], goal: number): number {
        const n = nums.length;
        let res = Math.abs(goal);

        const dfs = (i: number, total: number): void => {
            if (i === n) {
                res = Math.min(res, Math.abs(total - goal));
                return;
            }
            dfs(i + 1, total);
            dfs(i + 1, total + nums[i]);
        };

        dfs(0, 0);
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(2^n)$
- Space complexity: $O(n)$

> Where $n$ is the length of `nums`.

---

## 2. Meet in the Middle (Sorting + Two Pointers)

### Intuition

$2^{40}$ is too large, but $2^{20}$ is only about a million. Split `nums` into a left half and a right half, and list every subset sum of each half. Any subsequence is a subset of the left half plus a subset of the right half, so its sum is `left_sum + right_sum`.

Now we need a pair `(left_sum, right_sum)` whose total is as close to `goal` as possible. Sort both lists, put one pointer `i` at the smallest left sum and one pointer `j` at the largest right sum, and look at `diff = left[i] + right[j] - goal`:

- If `diff == 0`, the sum is exactly `goal` and the answer is `0`.
- If `diff < 0`, the sum is too small. With `j` as large as it can be, the only way to grow is to move `i` right.
- If `diff > 0`, the sum is too big, so move `j` left.

Each step discards a value that cannot do better with any remaining partner, and we record `abs(diff)` along the way.

### Algorithm

1. Split `nums` at `half = n / 2`.
2. Build the sorted list of subset sums for each half. Start with `[0]`, and for every element, append a copy of the current sums shifted by that element. Then sort.
3. Set `best = abs(goal)` (empty subsequence), `i = 0` and `j = len(right) - 1`.
4. While `i < len(left)` and `j >= 0`:
    - Compute `diff = left[i] + right[j] - goal`.
    - If `diff == 0`, return `0`.
    - Update `best = min(best, abs(diff))`.
    - If `diff < 0`, move `i` forward; otherwise move `j` backward.
5. Return `best`.

::tabs-start

```python
class Solution:
    def minAbsDifference(self, nums: List[int], goal: int) -> int:
        def subset_sums(values):
            sums = [0]
            for x in values:
                sums += [s + x for s in sums]
            sums.sort()
            return sums

        half = len(nums) // 2
        left = subset_sums(nums[:half])
        right = subset_sums(nums[half:])
        best = abs(goal)
        i, j = 0, len(right) - 1

        while i < len(left) and j >= 0:
            diff = left[i] + right[j] - goal
            if diff == 0:
                return 0
            best = min(best, abs(diff))
            if diff < 0:
                i += 1
            else:
                j -= 1

        return best
```

```java
public class Solution {
    public int minAbsDifference(int[] nums, int goal) {
        int half = nums.length / 2;
        int[] left = subsetSums(nums, 0, half);
        int[] right = subsetSums(nums, half, nums.length);
        int best = Math.abs(goal);
        int i = 0;
        int j = right.length - 1;

        while (i < left.length && j >= 0) {
            int diff = left[i] + right[j] - goal;
            if (diff == 0) {
                return 0;
            }
            best = Math.min(best, Math.abs(diff));
            if (diff < 0) {
                i++;
            } else {
                j--;
            }
        }

        return best;
    }

    private int[] subsetSums(int[] nums, int from, int to) {
        int[] sums = new int[1 << (to - from)];
        int size = 1;
        for (int k = from; k < to; k++) {
            for (int t = 0; t < size; t++) {
                sums[size + t] = sums[t] + nums[k];
            }
            size *= 2;
        }
        Arrays.sort(sums);
        return sums;
    }
}
```

```cpp
class Solution {
public:
    int minAbsDifference(vector<int>& nums, int goal) {
        int half = nums.size() / 2;
        vector<int> left = subsetSums(nums, 0, half);
        vector<int> right = subsetSums(nums, half, nums.size());
        int best = abs(goal);
        int i = 0;
        int j = right.size() - 1;

        while (i < (int) left.size() && j >= 0) {
            int diff = left[i] + right[j] - goal;
            if (diff == 0) {
                return 0;
            }
            best = min(best, abs(diff));
            if (diff < 0) {
                i++;
            } else {
                j--;
            }
        }

        return best;
    }

private:
    vector<int> subsetSums(const vector<int>& nums, int from, int to) {
        vector<int> sums = {0};
        for (int k = from; k < to; k++) {
            int size = sums.size();
            for (int t = 0; t < size; t++) {
                sums.push_back(sums[t] + nums[k]);
            }
        }
        sort(sums.begin(), sums.end());
        return sums;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number} goal
     * @return {number}
     */
    minAbsDifference(nums, goal) {
        const subsetSums = (from, to) => {
            const sums = new Int32Array(1 << (to - from));
            let size = 1;
            for (let k = from; k < to; k++) {
                for (let t = 0; t < size; t++) {
                    sums[size + t] = sums[t] + nums[k];
                }
                size *= 2;
            }
            return sums.sort();
        };

        const half = Math.floor(nums.length / 2);
        const left = subsetSums(0, half);
        const right = subsetSums(half, nums.length);
        let best = Math.abs(goal);
        let i = 0;
        let j = right.length - 1;

        while (i < left.length && j >= 0) {
            const diff = left[i] + right[j] - goal;
            if (diff === 0) {
                return 0;
            }
            best = Math.min(best, Math.abs(diff));
            if (diff < 0) {
                i++;
            } else {
                j--;
            }
        }

        return best;
    }
}
```

```csharp
public class Solution {
    public int MinAbsDifference(int[] nums, int goal) {
        int half = nums.Length / 2;
        int[] left = SubsetSums(nums, 0, half);
        int[] right = SubsetSums(nums, half, nums.Length);
        int best = Math.Abs(goal);
        int i = 0;
        int j = right.Length - 1;

        while (i < left.Length && j >= 0) {
            int diff = left[i] + right[j] - goal;
            if (diff == 0) {
                return 0;
            }
            best = Math.Min(best, Math.Abs(diff));
            if (diff < 0) {
                i++;
            } else {
                j--;
            }
        }

        return best;
    }

    private int[] SubsetSums(int[] nums, int from, int to) {
        int[] sums = new int[1 << (to - from)];
        int size = 1;
        for (int k = from; k < to; k++) {
            for (int t = 0; t < size; t++) {
                sums[size + t] = sums[t] + nums[k];
            }
            size *= 2;
        }
        Array.Sort(sums);
        return sums;
    }
}
```

```go
func minAbsDifference(nums []int, goal int) int {
    half := len(nums) / 2
    left := subsetSums(nums[:half])
    right := subsetSums(nums[half:])
    best := goal
    if best < 0 {
        best = -best
    }
    i, j := 0, len(right)-1

    for i < len(left) && j >= 0 {
        diff := left[i] + right[j] - goal
        if diff == 0 {
            return 0
        }
        if diff < 0 {
            best = min(best, -diff)
            i++
        } else {
            best = min(best, diff)
            j--
        }
    }

    return best
}

func subsetSums(values []int) []int {
    sums := []int{0}
    for _, x := range values {
        size := len(sums)
        for t := 0; t < size; t++ {
            sums = append(sums, sums[t]+x)
        }
    }
    sort.Ints(sums)
    return sums
}
```

```kotlin
class Solution {
    fun minAbsDifference(nums: IntArray, goal: Int): Int {
        val half = nums.size / 2
        val left = subsetSums(nums, 0, half)
        val right = subsetSums(nums, half, nums.size)
        var best = Math.abs(goal)
        var i = 0
        var j = right.size - 1

        while (i < left.size && j >= 0) {
            val diff = left[i] + right[j] - goal
            if (diff == 0) {
                return 0
            }
            best = minOf(best, Math.abs(diff))
            if (diff < 0) {
                i++
            } else {
                j--
            }
        }

        return best
    }

    private fun subsetSums(nums: IntArray, from: Int, to: Int): IntArray {
        val sums = IntArray(1 shl (to - from))
        var size = 1
        for (k in from until to) {
            for (t in 0 until size) {
                sums[size + t] = sums[t] + nums[k]
            }
            size *= 2
        }
        sums.sort()
        return sums
    }
}
```

```swift
class Solution {
    func minAbsDifference(_ nums: [Int], _ goal: Int) -> Int {
        func subsetSums(_ values: ArraySlice<Int>) -> [Int] {
            var sums = [0]
            for x in values {
                let size = sums.count
                for t in 0..<size {
                    sums.append(sums[t] + x)
                }
            }
            sums.sort()
            return sums
        }

        let half = nums.count / 2
        let left = subsetSums(nums[..<half])
        let right = subsetSums(nums[half...])
        var best = abs(goal)
        var i = 0
        var j = right.count - 1

        while i < left.count && j >= 0 {
            let diff = left[i] + right[j] - goal
            if diff == 0 {
                return 0
            }
            best = min(best, abs(diff))
            if diff < 0 {
                i += 1
            } else {
                j -= 1
            }
        }

        return best
    }
}
```

```rust
impl Solution {
    pub fn min_abs_difference(nums: Vec<i32>, goal: i32) -> i32 {
        let half = nums.len() / 2;
        let left = Self::subset_sums(&nums[..half]);
        let right = Self::subset_sums(&nums[half..]);
        let mut best = goal.abs();
        let (mut i, mut j) = (0, right.len());

        while i < left.len() && j > 0 {
            let diff = left[i] + right[j - 1] - goal;
            if diff == 0 {
                return 0;
            }
            best = best.min(diff.abs());
            if diff < 0 {
                i += 1;
            } else {
                j -= 1;
            }
        }

        best
    }

    fn subset_sums(values: &[i32]) -> Vec<i32> {
        let mut sums = vec![0];
        for &x in values {
            let size = sums.len();
            for t in 0..size {
                sums.push(sums[t] + x);
            }
        }
        sums.sort();
        sums
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number} goal
     * @return {number}
     */
    minAbsDifference(nums: number[], goal: number): number {
        const subsetSums = (from: number, to: number): Int32Array => {
            const sums = new Int32Array(1 << (to - from));
            let size = 1;
            for (let k = from; k < to; k++) {
                for (let t = 0; t < size; t++) {
                    sums[size + t] = sums[t] + nums[k];
                }
                size *= 2;
            }
            return sums.sort();
        };

        const half = Math.floor(nums.length / 2);
        const left = subsetSums(0, half);
        const right = subsetSums(half, nums.length);
        let best = Math.abs(goal);
        let i = 0;
        let j = right.length - 1;

        while (i < left.length && j >= 0) {
            const diff = left[i] + right[j] - goal;
            if (diff === 0) {
                return 0;
            }
            best = Math.min(best, Math.abs(diff));
            if (diff < 0) {
                i++;
            } else {
                j--;
            }
        }

        return best;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot 2^{n/2})$
- Space complexity: $O(2^{n/2})$

> Where $n$ is the length of `nums`. Each half has $2^{n/2}$ subset sums, sorting them costs $O(n \cdot 2^{n/2})$, and the two-pointer sweep is linear in their sizes.

---

## Common Pitfalls

### Forgetting the Empty Subsequence

The empty subsequence has sum `0`, which can be the closest one, as in `nums = [5,9]`, `goal = 1`. Start with `best = abs(goal)`, or make sure each half's list of sums includes `0`.

### Moving the Wrong Pointer

Because `left` is sorted ascending and `right` is scanned from its largest value down, a negative `diff` can only be fixed by moving `i` right, and a positive `diff` by moving `j` left. Moving the other pointer skips pairs that might still be the best.

### Assuming All Numbers Are Positive

`nums` can contain negative values, so you cannot stop building sums once they pass `goal`, and you cannot prune a branch because the running sum is already too big. The sort-and-sweep approach works regardless of sign.
