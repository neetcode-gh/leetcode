## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Merge Sort** - Splitting an array in half, sorting each half and merging the sorted halves in linear time
- **Binary Indexed Tree (Fenwick Tree)** - Maintaining prefix counts with point updates and prefix queries in logarithmic time
- **Coordinate Offsetting** - Shifting negative values so they can be used as array indices

---

## 1. Brute Force

### Intuition

The definition can be applied directly. For every index `i`, look at every element to its right and count how many of them are strictly smaller than `nums[i]`. This is simple and always correct, but it compares almost every pair of elements, which is too slow for the largest inputs.

### Algorithm

1. Create an empty list `res`.
2. For each index `i` from `0` to `n - 1`:
    - Set `cnt = 0`.
    - For each index `j` from `i + 1` to `n - 1`, increment `cnt` if `nums[j] < nums[i]`.
    - Append `cnt` to `res`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def countSmaller(self, nums: List[int]) -> List[int]:
        n = len(nums)
        res = []

        for i in range(n):
            cnt = 0
            for j in range(i + 1, n):
                if nums[j] < nums[i]:
                    cnt += 1
            res.append(cnt)

        return res
```

```java
public class Solution {
    public List<Integer> countSmaller(int[] nums) {
        int n = nums.length;
        List<Integer> res = new ArrayList<>();

        for (int i = 0; i < n; i++) {
            int cnt = 0;
            for (int j = i + 1; j < n; j++) {
                if (nums[j] < nums[i]) {
                    cnt++;
                }
            }
            res.add(cnt);
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<int> countSmaller(vector<int>& nums) {
        int n = nums.size();
        vector<int> res;

        for (int i = 0; i < n; i++) {
            int cnt = 0;
            for (int j = i + 1; j < n; j++) {
                if (nums[j] < nums[i]) {
                    cnt++;
                }
            }
            res.push_back(cnt);
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number[]}
     */
    countSmaller(nums) {
        const n = nums.length;
        const res = [];

        for (let i = 0; i < n; i++) {
            let cnt = 0;
            for (let j = i + 1; j < n; j++) {
                if (nums[j] < nums[i]) {
                    cnt++;
                }
            }
            res.push(cnt);
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public IList<int> CountSmaller(int[] nums) {
        int n = nums.Length;
        List<int> res = new List<int>();

        for (int i = 0; i < n; i++) {
            int cnt = 0;
            for (int j = i + 1; j < n; j++) {
                if (nums[j] < nums[i]) {
                    cnt++;
                }
            }
            res.Add(cnt);
        }

        return res;
    }
}
```

```go
func countSmaller(nums []int) []int {
    n := len(nums)
    res := make([]int, n)

    for i := 0; i < n; i++ {
        cnt := 0
        for j := i + 1; j < n; j++ {
            if nums[j] < nums[i] {
                cnt++
            }
        }
        res[i] = cnt
    }

    return res
}
```

```kotlin
class Solution {
    fun countSmaller(nums: IntArray): List<Int> {
        val n = nums.size
        val res = mutableListOf<Int>()

        for (i in 0 until n) {
            var cnt = 0
            for (j in i + 1 until n) {
                if (nums[j] < nums[i]) {
                    cnt++
                }
            }
            res.add(cnt)
        }

        return res
    }
}
```

```swift
class Solution {
    func countSmaller(_ nums: [Int]) -> [Int] {
        let n = nums.count
        var res = [Int]()

        for i in 0..<n {
            var cnt = 0
            for j in (i + 1)..<n {
                if nums[j] < nums[i] {
                    cnt += 1
                }
            }
            res.append(cnt)
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn count_smaller(nums: Vec<i32>) -> Vec<i32> {
        let n = nums.len();
        let mut res = Vec::with_capacity(n);

        for i in 0..n {
            let mut cnt = 0;
            for j in (i + 1)..n {
                if nums[j] < nums[i] {
                    cnt += 1;
                }
            }
            res.push(cnt);
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number[]}
     */
    countSmaller(nums: number[]): number[] {
        const n = nums.length;
        const res: number[] = [];

        for (let i = 0; i < n; i++) {
            let cnt = 0;
            for (let j = i + 1; j < n; j++) {
                if (nums[j] < nums[i]) {
                    cnt++;
                }
            }
            res.push(cnt);
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^2)$
- Space complexity: $O(n)$ for the output

> Where $n$ is the length of the array `nums`.

---

## 2. Merge Sort

### Intuition

Counting smaller elements to the right is closely related to counting inversions, and merge sort is a natural fit. We sort an array of **indices** by their values, so that we always know which original position each value came from.

During a merge, the left half holds elements that originally appeared before the elements in the right half, and both halves are already sorted. When we pick an element from the left half, every right-half element that has already been placed in the merged output is strictly smaller than it, and all of them were to its right in the original array. So we add that number to the left element's count. When values are equal we take the left element first, which keeps equal values from being counted as smaller.

Elements that are counted against each other across different merges never overlap, so after the full sort every index has accumulated its complete answer.

### Algorithm

1. Create `counts` of size `n` filled with `0`, an index array `idx = [0, 1, ..., n - 1]` and a temporary array `tmp`.
2. Define `sort(l, r)` for the half-open range `[l, r)`:
    - If `r - l <= 1`, return.
    - Let `m = (l + r) / 2` and recursively sort `[l, m)` and `[m, r)`.
    - Merge with pointers `i = l` and `j = m`:
        - Take from the left if the right half is exhausted, or if `nums[idx[i]] <= nums[idx[j]]`. Add `j - m` to `counts[idx[i]]`.
        - Otherwise take from the right half.
    - Copy the merged range from `tmp` back into `idx`.
3. Call `sort(0, n)` and return `counts`.

::tabs-start

```python
class Solution:
    def countSmaller(self, nums: List[int]) -> List[int]:
        n = len(nums)
        counts = [0] * n
        idx = list(range(n))
        tmp = [0] * n

        def sort(l, r):
            if r - l <= 1:
                return
            m = (l + r) // 2
            sort(l, m)
            sort(m, r)

            i, j, k = l, m, l
            while i < m or j < r:
                if j == r or (i < m and nums[idx[i]] <= nums[idx[j]]):
                    counts[idx[i]] += j - m
                    tmp[k] = idx[i]
                    i += 1
                else:
                    tmp[k] = idx[j]
                    j += 1
                k += 1

            idx[l:r] = tmp[l:r]

        sort(0, n)
        return counts
```

```java
public class Solution {
    public List<Integer> countSmaller(int[] nums) {
        int n = nums.length;
        int[] counts = new int[n];
        int[] idx = new int[n];
        int[] tmp = new int[n];
        for (int i = 0; i < n; i++) {
            idx[i] = i;
        }

        sort(nums, idx, tmp, counts, 0, n);

        List<Integer> res = new ArrayList<>();
        for (int c : counts) {
            res.add(c);
        }
        return res;
    }

    private void sort(int[] nums, int[] idx, int[] tmp, int[] counts, int l, int r) {
        if (r - l <= 1) {
            return;
        }
        int m = (l + r) / 2;
        sort(nums, idx, tmp, counts, l, m);
        sort(nums, idx, tmp, counts, m, r);

        int i = l, j = m, k = l;
        while (i < m || j < r) {
            if (j == r || (i < m && nums[idx[i]] <= nums[idx[j]])) {
                counts[idx[i]] += j - m;
                tmp[k++] = idx[i++];
            } else {
                tmp[k++] = idx[j++];
            }
        }

        for (k = l; k < r; k++) {
            idx[k] = tmp[k];
        }
    }
}
```

```cpp
class Solution {
public:
    vector<int> countSmaller(vector<int>& nums) {
        int n = nums.size();
        vector<int> counts(n, 0), idx(n), tmp(n);
        for (int i = 0; i < n; i++) {
            idx[i] = i;
        }

        sort(nums, idx, tmp, counts, 0, n);
        return counts;
    }

private:
    void sort(vector<int>& nums, vector<int>& idx, vector<int>& tmp,
              vector<int>& counts, int l, int r) {
        if (r - l <= 1) {
            return;
        }
        int m = (l + r) / 2;
        sort(nums, idx, tmp, counts, l, m);
        sort(nums, idx, tmp, counts, m, r);

        int i = l, j = m, k = l;
        while (i < m || j < r) {
            if (j == r || (i < m && nums[idx[i]] <= nums[idx[j]])) {
                counts[idx[i]] += j - m;
                tmp[k++] = idx[i++];
            } else {
                tmp[k++] = idx[j++];
            }
        }

        for (k = l; k < r; k++) {
            idx[k] = tmp[k];
        }
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number[]}
     */
    countSmaller(nums) {
        const n = nums.length;
        const counts = new Array(n).fill(0);
        const idx = Array.from({ length: n }, (_, i) => i);
        const tmp = new Array(n).fill(0);

        const sort = (l, r) => {
            if (r - l <= 1) {
                return;
            }
            const m = Math.floor((l + r) / 2);
            sort(l, m);
            sort(m, r);

            let i = l, j = m, k = l;
            while (i < m || j < r) {
                if (j === r || (i < m && nums[idx[i]] <= nums[idx[j]])) {
                    counts[idx[i]] += j - m;
                    tmp[k++] = idx[i++];
                } else {
                    tmp[k++] = idx[j++];
                }
            }

            for (k = l; k < r; k++) {
                idx[k] = tmp[k];
            }
        };

        sort(0, n);
        return counts;
    }
}
```

```csharp
public class Solution {
    public IList<int> CountSmaller(int[] nums) {
        int n = nums.Length;
        int[] counts = new int[n];
        int[] idx = new int[n];
        int[] tmp = new int[n];
        for (int i = 0; i < n; i++) {
            idx[i] = i;
        }

        Sort(nums, idx, tmp, counts, 0, n);
        return new List<int>(counts);
    }

    private void Sort(int[] nums, int[] idx, int[] tmp, int[] counts, int l, int r) {
        if (r - l <= 1) {
            return;
        }
        int m = (l + r) / 2;
        Sort(nums, idx, tmp, counts, l, m);
        Sort(nums, idx, tmp, counts, m, r);

        int i = l, j = m, k = l;
        while (i < m || j < r) {
            if (j == r || (i < m && nums[idx[i]] <= nums[idx[j]])) {
                counts[idx[i]] += j - m;
                tmp[k++] = idx[i++];
            } else {
                tmp[k++] = idx[j++];
            }
        }

        for (k = l; k < r; k++) {
            idx[k] = tmp[k];
        }
    }
}
```

```go
func countSmaller(nums []int) []int {
    n := len(nums)
    counts := make([]int, n)
    idx := make([]int, n)
    tmp := make([]int, n)
    for i := 0; i < n; i++ {
        idx[i] = i
    }

    var sort func(l, r int)
    sort = func(l, r int) {
        if r-l <= 1 {
            return
        }
        m := (l + r) / 2
        sort(l, m)
        sort(m, r)

        i, j, k := l, m, l
        for i < m || j < r {
            if j == r || (i < m && nums[idx[i]] <= nums[idx[j]]) {
                counts[idx[i]] += j - m
                tmp[k] = idx[i]
                i++
            } else {
                tmp[k] = idx[j]
                j++
            }
            k++
        }

        copy(idx[l:r], tmp[l:r])
    }

    sort(0, n)
    return counts
}
```

```kotlin
class Solution {
    fun countSmaller(nums: IntArray): List<Int> {
        val n = nums.size
        val counts = IntArray(n)
        val idx = IntArray(n) { it }
        val tmp = IntArray(n)

        fun sort(l: Int, r: Int) {
            if (r - l <= 1) {
                return
            }
            val m = (l + r) / 2
            sort(l, m)
            sort(m, r)

            var i = l
            var j = m
            var k = l
            while (i < m || j < r) {
                if (j == r || (i < m && nums[idx[i]] <= nums[idx[j]])) {
                    counts[idx[i]] += j - m
                    tmp[k++] = idx[i++]
                } else {
                    tmp[k++] = idx[j++]
                }
            }

            for (p in l until r) {
                idx[p] = tmp[p]
            }
        }

        sort(0, n)
        return counts.toList()
    }
}
```

```swift
class Solution {
    func countSmaller(_ nums: [Int]) -> [Int] {
        let n = nums.count
        var counts = [Int](repeating: 0, count: n)
        var idx = Array(0..<n)
        var tmp = [Int](repeating: 0, count: n)

        func sort(_ l: Int, _ r: Int) {
            if r - l <= 1 {
                return
            }
            let m = (l + r) / 2
            sort(l, m)
            sort(m, r)

            var i = l
            var j = m
            var k = l
            while i < m || j < r {
                if j == r || (i < m && nums[idx[i]] <= nums[idx[j]]) {
                    counts[idx[i]] += j - m
                    tmp[k] = idx[i]
                    i += 1
                } else {
                    tmp[k] = idx[j]
                    j += 1
                }
                k += 1
            }

            for p in l..<r {
                idx[p] = tmp[p]
            }
        }

        sort(0, n)
        return counts
    }
}
```

```rust
impl Solution {
    pub fn count_smaller(nums: Vec<i32>) -> Vec<i32> {
        fn sort(
            nums: &Vec<i32>,
            idx: &mut Vec<usize>,
            tmp: &mut Vec<usize>,
            counts: &mut Vec<i32>,
            l: usize,
            r: usize,
        ) {
            if r - l <= 1 {
                return;
            }
            let m = (l + r) / 2;
            sort(nums, idx, tmp, counts, l, m);
            sort(nums, idx, tmp, counts, m, r);

            let (mut i, mut j, mut k) = (l, m, l);
            while i < m || j < r {
                if j == r || (i < m && nums[idx[i]] <= nums[idx[j]]) {
                    counts[idx[i]] += (j - m) as i32;
                    tmp[k] = idx[i];
                    i += 1;
                } else {
                    tmp[k] = idx[j];
                    j += 1;
                }
                k += 1;
            }

            idx[l..r].copy_from_slice(&tmp[l..r]);
        }

        let n = nums.len();
        let mut counts = vec![0; n];
        let mut idx: Vec<usize> = (0..n).collect();
        let mut tmp = vec![0; n];

        sort(&nums, &mut idx, &mut tmp, &mut counts, 0, n);
        counts
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number[]}
     */
    countSmaller(nums: number[]): number[] {
        const n = nums.length;
        const counts: number[] = new Array(n).fill(0);
        const idx: number[] = Array.from({ length: n }, (_, i) => i);
        const tmp: number[] = new Array(n).fill(0);

        const sort = (l: number, r: number): void => {
            if (r - l <= 1) {
                return;
            }
            const m = Math.floor((l + r) / 2);
            sort(l, m);
            sort(m, r);

            let i = l, j = m, k = l;
            while (i < m || j < r) {
                if (j === r || (i < m && nums[idx[i]] <= nums[idx[j]])) {
                    counts[idx[i]] += j - m;
                    tmp[k++] = idx[i++];
                } else {
                    tmp[k++] = idx[j++];
                }
            }

            for (k = l; k < r; k++) {
                idx[k] = tmp[k];
            }
        };

        sort(0, n);
        return counts;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n)$
- Space complexity: $O(n)$

> Where $n$ is the length of the array `nums`.

---

## 3. Binary Indexed Tree (Fenwick Tree)

### Intuition

If we process the array from right to left, then at the moment we reach index `i`, the structure we have built holds exactly the elements to its right. The answer for `nums[i]` is how many of those stored values are strictly less than `nums[i]`, which is a prefix count over values.

The values are bounded by $-10^4 \le nums[i] \le 10^4$, so we can shift every value by `10001` to get a positive index between `1` and `20001`, and keep a Fenwick tree of size `20002` that stores how many times each shifted value has appeared. A prefix query up to `nums[i] + 10001 - 1` returns the number of smaller values, and then we add `nums[i]` itself with a point update.

### Algorithm

1. Let `offset = 10001` and `size = 20002`. Create a Fenwick tree `tree` of `size + 1` zeros.
2. For `i` from `n - 1` down to `0`:
    - Query: starting at `j = nums[i] + offset - 1`, add `tree[j]` to a running total and move `j -= j & -j` until `j` reaches `0`.
    - Set `counts[i]` to that total.
    - Update: starting at `j = nums[i] + offset`, increment `tree[j]` and move `j += j & -j` while `j <= size`.
3. Return `counts`.

::tabs-start

```python
class Solution:
    def countSmaller(self, nums: List[int]) -> List[int]:
        offset = 10001
        size = 20002
        tree = [0] * (size + 1)
        n = len(nums)
        counts = [0] * n

        for i in range(n - 1, -1, -1):
            total = 0
            j = nums[i] + offset - 1
            while j > 0:
                total += tree[j]
                j -= j & -j
            counts[i] = total

            j = nums[i] + offset
            while j <= size:
                tree[j] += 1
                j += j & -j

        return counts
```

```java
public class Solution {
    public List<Integer> countSmaller(int[] nums) {
        int offset = 10001;
        int size = 20002;
        int[] tree = new int[size + 1];
        int n = nums.length;
        Integer[] counts = new Integer[n];

        for (int i = n - 1; i >= 0; i--) {
            int total = 0;
            for (int j = nums[i] + offset - 1; j > 0; j -= j & -j) {
                total += tree[j];
            }
            counts[i] = total;

            for (int j = nums[i] + offset; j <= size; j += j & -j) {
                tree[j]++;
            }
        }

        return Arrays.asList(counts);
    }
}
```

```cpp
class Solution {
public:
    vector<int> countSmaller(vector<int>& nums) {
        int offset = 10001;
        int size = 20002;
        vector<int> tree(size + 1, 0);
        int n = nums.size();
        vector<int> counts(n);

        for (int i = n - 1; i >= 0; i--) {
            int total = 0;
            for (int j = nums[i] + offset - 1; j > 0; j -= j & -j) {
                total += tree[j];
            }
            counts[i] = total;

            for (int j = nums[i] + offset; j <= size; j += j & -j) {
                tree[j]++;
            }
        }

        return counts;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number[]}
     */
    countSmaller(nums) {
        const offset = 10001;
        const size = 20002;
        const tree = new Array(size + 1).fill(0);
        const n = nums.length;
        const counts = new Array(n).fill(0);

        for (let i = n - 1; i >= 0; i--) {
            let total = 0;
            for (let j = nums[i] + offset - 1; j > 0; j -= j & -j) {
                total += tree[j];
            }
            counts[i] = total;

            for (let j = nums[i] + offset; j <= size; j += j & -j) {
                tree[j]++;
            }
        }

        return counts;
    }
}
```

```csharp
public class Solution {
    public IList<int> CountSmaller(int[] nums) {
        int offset = 10001;
        int size = 20002;
        int[] tree = new int[size + 1];
        int n = nums.Length;
        int[] counts = new int[n];

        for (int i = n - 1; i >= 0; i--) {
            int total = 0;
            for (int j = nums[i] + offset - 1; j > 0; j -= j & -j) {
                total += tree[j];
            }
            counts[i] = total;

            for (int j = nums[i] + offset; j <= size; j += j & -j) {
                tree[j]++;
            }
        }

        return new List<int>(counts);
    }
}
```

```go
func countSmaller(nums []int) []int {
    offset := 10001
    size := 20002
    tree := make([]int, size+1)
    n := len(nums)
    counts := make([]int, n)

    for i := n - 1; i >= 0; i-- {
        total := 0
        for j := nums[i] + offset - 1; j > 0; j -= j & -j {
            total += tree[j]
        }
        counts[i] = total

        for j := nums[i] + offset; j <= size; j += j & -j {
            tree[j]++
        }
    }

    return counts
}
```

```kotlin
class Solution {
    fun countSmaller(nums: IntArray): List<Int> {
        val offset = 10001
        val size = 20002
        val tree = IntArray(size + 1)
        val n = nums.size
        val counts = IntArray(n)

        for (i in n - 1 downTo 0) {
            var total = 0
            var j = nums[i] + offset - 1
            while (j > 0) {
                total += tree[j]
                j -= j and -j
            }
            counts[i] = total

            j = nums[i] + offset
            while (j <= size) {
                tree[j]++
                j += j and -j
            }
        }

        return counts.toList()
    }
}
```

```swift
class Solution {
    func countSmaller(_ nums: [Int]) -> [Int] {
        let offset = 10001
        let size = 20002
        var tree = [Int](repeating: 0, count: size + 1)
        let n = nums.count
        var counts = [Int](repeating: 0, count: n)

        for i in stride(from: n - 1, through: 0, by: -1) {
            var total = 0
            var j = nums[i] + offset - 1
            while j > 0 {
                total += tree[j]
                j -= j & -j
            }
            counts[i] = total

            j = nums[i] + offset
            while j <= size {
                tree[j] += 1
                j += j & -j
            }
        }

        return counts
    }
}
```

```rust
impl Solution {
    pub fn count_smaller(nums: Vec<i32>) -> Vec<i32> {
        let offset: i32 = 10001;
        let size: usize = 20002;
        let mut tree = vec![0; size + 1];
        let n = nums.len();
        let mut counts = vec![0; n];

        for i in (0..n).rev() {
            let mut total = 0;
            let mut j = (nums[i] + offset - 1) as usize;
            while j > 0 {
                total += tree[j];
                j -= j & j.wrapping_neg();
            }
            counts[i] = total;

            j = (nums[i] + offset) as usize;
            while j <= size {
                tree[j] += 1;
                j += j & j.wrapping_neg();
            }
        }

        counts
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number[]}
     */
    countSmaller(nums: number[]): number[] {
        const offset = 10001;
        const size = 20002;
        const tree: number[] = new Array(size + 1).fill(0);
        const n = nums.length;
        const counts: number[] = new Array(n).fill(0);

        for (let i = n - 1; i >= 0; i--) {
            let total = 0;
            for (let j = nums[i] + offset - 1; j > 0; j -= j & -j) {
                total += tree[j];
            }
            counts[i] = total;

            for (let j = nums[i] + offset; j <= size; j += j & -j) {
                tree[j]++;
            }
        }

        return counts;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log m)$
- Space complexity: $O(n + m)$

> Where $n$ is the length of the array `nums` and $m$ is the range of values in `nums` (here, about $2 \cdot 10^4$).

---

## Common Pitfalls

### Counting Equal Values as Smaller

The problem asks for **strictly** smaller elements. In the merge step, an equal element from the right half must not be placed before the left element, and in the Fenwick tree the query must stop at `nums[i] + offset - 1`, not `nums[i] + offset`. Otherwise an input like `[-2,-2,-2]` returns non-zero counts instead of `[0,0,0]`.

### Forgetting to Offset Negative Values

A Fenwick tree is indexed from `1`, and values here can be as low as `-10^4`. Using `nums[i]` directly as an index gives negative or zero indices, which makes the `j & -j` loops run forever or read out of bounds. Always shift by an offset that maps the smallest value to `1` or higher.

### Writing Counts to the Wrong Position in Merge Sort

After merging, the values are in sorted order, so their positions no longer match the original array. Counts must be stored by the original index (`counts[idx[i]]`), not by the current position `i` or `k` in the range. Sorting a plain copy of the values instead of sorting indices loses this information.

### Processing the Array Left to Right

The tree must contain only the elements to the **right** of the current index. Iterating from the front inserts elements that come before `i`, which counts the wrong side of the array.
