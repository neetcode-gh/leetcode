## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Algebraic Reformulation** - Rearranging an inequality so that each side depends on only one index
- **Merge Sort** - Counting pairs across two sorted halves while merging
- **Fenwick Tree (Binary Indexed Tree)** - Supporting point updates and prefix-count queries in $O(\log n)$

---

## 1. Brute Force

### Intuition

Check every pair `(i, j)` with `i < j` and count the ones that satisfy `nums1[i] - nums1[j] <= nums2[i] - nums2[j] + diff`. This is direct and correct, but with `n` up to $10^5$ there are about $5 \cdot 10^9$ pairs, which is too slow.

### Algorithm

1. Initialize `res = 0`.
2. For each `i` from `0` to `n - 2`:
    - For each `j` from `i + 1` to `n - 1`:
        - If `nums1[i] - nums1[j] <= nums2[i] - nums2[j] + diff`, increment `res`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def numberOfPairs(self, nums1: List[int], nums2: List[int], diff: int) -> int:
        n = len(nums1)
        res = 0

        for i in range(n):
            for j in range(i + 1, n):
                if nums1[i] - nums1[j] <= nums2[i] - nums2[j] + diff:
                    res += 1

        return res
```

```java
public class Solution {
    public long numberOfPairs(int[] nums1, int[] nums2, int diff) {
        int n = nums1.length;
        long res = 0;

        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                if (nums1[i] - nums1[j] <= nums2[i] - nums2[j] + diff) {
                    res++;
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
    long long numberOfPairs(vector<int>& nums1, vector<int>& nums2, int diff) {
        int n = nums1.size();
        long long res = 0;

        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                if (nums1[i] - nums1[j] <= nums2[i] - nums2[j] + diff) {
                    res++;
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
     * @param {number[]} nums1
     * @param {number[]} nums2
     * @param {number} diff
     * @return {number}
     */
    numberOfPairs(nums1, nums2, diff) {
        const n = nums1.length;
        let res = 0;

        for (let i = 0; i < n; i++) {
            for (let j = i + 1; j < n; j++) {
                if (nums1[i] - nums1[j] <= nums2[i] - nums2[j] + diff) {
                    res++;
                }
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public long NumberOfPairs(int[] nums1, int[] nums2, int diff) {
        int n = nums1.Length;
        long res = 0;

        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                if (nums1[i] - nums1[j] <= nums2[i] - nums2[j] + diff) {
                    res++;
                }
            }
        }

        return res;
    }
}
```

```go
func numberOfPairs(nums1 []int, nums2 []int, diff int) int64 {
    n := len(nums1)
    var res int64 = 0

    for i := 0; i < n; i++ {
        for j := i + 1; j < n; j++ {
            if nums1[i]-nums1[j] <= nums2[i]-nums2[j]+diff {
                res++
            }
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun numberOfPairs(nums1: IntArray, nums2: IntArray, diff: Int): Long {
        val n = nums1.size
        var res = 0L

        for (i in 0 until n) {
            for (j in i + 1 until n) {
                if (nums1[i] - nums1[j] <= nums2[i] - nums2[j] + diff) {
                    res++
                }
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func numberOfPairs(_ nums1: [Int], _ nums2: [Int], _ diff: Int) -> Int {
        let n = nums1.count
        var res = 0

        for i in 0..<n {
            for j in (i + 1)..<n {
                if nums1[i] - nums1[j] <= nums2[i] - nums2[j] + diff {
                    res += 1
                }
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn number_of_pairs(nums1: Vec<i32>, nums2: Vec<i32>, diff: i32) -> i64 {
        let n = nums1.len();
        let mut res: i64 = 0;

        for i in 0..n {
            for j in i + 1..n {
                if nums1[i] - nums1[j] <= nums2[i] - nums2[j] + diff {
                    res += 1;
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
     * @param {number[]} nums1
     * @param {number[]} nums2
     * @param {number} diff
     * @return {number}
     */
    numberOfPairs(nums1: number[], nums2: number[], diff: number): number {
        const n = nums1.length;
        let res = 0;

        for (let i = 0; i < n; i++) {
            for (let j = i + 1; j < n; j++) {
                if (nums1[i] - nums1[j] <= nums2[i] - nums2[j] + diff) {
                    res++;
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
- Space complexity: $O(1)$

> Where $n$ is the length of the input arrays.

---

## 2. Merge Sort (Count While Merging)

### Intuition

Move the terms of the inequality so that each side depends on a single index. The condition `nums1[i] - nums1[j] <= nums2[i] - nums2[j] + diff` is the same as

`(nums1[i] - nums2[i]) <= (nums1[j] - nums2[j]) + diff`.

Let `d[k] = nums1[k] - nums2[k]`. The task becomes counting pairs `i < j` with `d[i] <= d[j] + diff`, which is an inversion-style count on a single array.

Run merge sort on `d`. After both halves are sorted, every index in the left half is still before every index in the right half in the original order, so each left/right pair is a valid `i < j` candidate. For each `j` in the right half taken in increasing order, the threshold `d[j] + diff` only grows, so a single pointer `i` over the sorted left half moves forward and counts how many left values are at most the threshold. Then merge the halves as usual so the parent level sees a sorted range.

### Algorithm

1. Build `d[k] = nums1[k] - nums2[k]`.
2. Recursively sort the range `[lo, hi)` and return the number of valid pairs inside it:
    - If the range has at most one element, return `0`.
    - Split at `mid`, and set `res` to the pair counts of both halves.
    - Keep a pointer `i = lo`. For each `j` from `mid` to `hi - 1`, advance `i` while `i < mid` and `d[i] <= d[j] + diff`, then add `i - lo` to `res`.
    - Merge the two sorted halves into one sorted range.
3. Return the count for `[0, n)`.

::tabs-start

```python
class Solution:
    def numberOfPairs(self, nums1: List[int], nums2: List[int], diff: int) -> int:
        n = len(nums1)
        d = [nums1[i] - nums2[i] for i in range(n)]
        tmp = [0] * n

        def sort_count(lo, hi):
            if hi - lo <= 1:
                return 0

            mid = (lo + hi) // 2
            res = sort_count(lo, mid) + sort_count(mid, hi)

            i = lo
            for j in range(mid, hi):
                while i < mid and d[i] <= d[j] + diff:
                    i += 1
                res += i - lo

            i, j, k = lo, mid, lo
            while i < mid and j < hi:
                if d[i] <= d[j]:
                    tmp[k] = d[i]
                    i += 1
                else:
                    tmp[k] = d[j]
                    j += 1
                k += 1
            while i < mid:
                tmp[k] = d[i]
                i += 1
                k += 1
            while j < hi:
                tmp[k] = d[j]
                j += 1
                k += 1
            d[lo:hi] = tmp[lo:hi]

            return res

        return sort_count(0, n)
```

```java
public class Solution {
    private int[] d;
    private int[] tmp;
    private int diff;

    public long numberOfPairs(int[] nums1, int[] nums2, int diff) {
        int n = nums1.length;
        this.diff = diff;
        d = new int[n];
        tmp = new int[n];
        for (int i = 0; i < n; i++) {
            d[i] = nums1[i] - nums2[i];
        }
        return sortCount(0, n);
    }

    private long sortCount(int lo, int hi) {
        if (hi - lo <= 1) {
            return 0;
        }

        int mid = lo + (hi - lo) / 2;
        long res = sortCount(lo, mid) + sortCount(mid, hi);

        int i = lo;
        for (int j = mid; j < hi; j++) {
            while (i < mid && d[i] <= d[j] + diff) {
                i++;
            }
            res += i - lo;
        }

        i = lo;
        int j = mid, k = lo;
        while (i < mid && j < hi) {
            if (d[i] <= d[j]) {
                tmp[k++] = d[i++];
            } else {
                tmp[k++] = d[j++];
            }
        }
        while (i < mid) {
            tmp[k++] = d[i++];
        }
        while (j < hi) {
            tmp[k++] = d[j++];
        }
        System.arraycopy(tmp, lo, d, lo, hi - lo);

        return res;
    }
}
```

```cpp
class Solution {
public:
    long long numberOfPairs(vector<int>& nums1, vector<int>& nums2, int diff) {
        int n = nums1.size();
        d.resize(n);
        tmp.resize(n);
        this->diff = diff;
        for (int i = 0; i < n; i++) {
            d[i] = nums1[i] - nums2[i];
        }
        return sortCount(0, n);
    }

private:
    vector<int> d, tmp;
    int diff;

    long long sortCount(int lo, int hi) {
        if (hi - lo <= 1) {
            return 0;
        }

        int mid = lo + (hi - lo) / 2;
        long long res = sortCount(lo, mid) + sortCount(mid, hi);

        int i = lo;
        for (int j = mid; j < hi; j++) {
            while (i < mid && d[i] <= d[j] + diff) {
                i++;
            }
            res += i - lo;
        }

        i = lo;
        int j = mid, k = lo;
        while (i < mid && j < hi) {
            if (d[i] <= d[j]) {
                tmp[k++] = d[i++];
            } else {
                tmp[k++] = d[j++];
            }
        }
        while (i < mid) {
            tmp[k++] = d[i++];
        }
        while (j < hi) {
            tmp[k++] = d[j++];
        }
        copy(tmp.begin() + lo, tmp.begin() + hi, d.begin() + lo);

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums1
     * @param {number[]} nums2
     * @param {number} diff
     * @return {number}
     */
    numberOfPairs(nums1, nums2, diff) {
        const n = nums1.length;
        const d = nums1.map((x, i) => x - nums2[i]);
        const tmp = new Array(n).fill(0);

        const sortCount = (lo, hi) => {
            if (hi - lo <= 1) {
                return 0;
            }

            const mid = Math.floor((lo + hi) / 2);
            let res = sortCount(lo, mid) + sortCount(mid, hi);

            let i = lo;
            for (let j = mid; j < hi; j++) {
                while (i < mid && d[i] <= d[j] + diff) {
                    i++;
                }
                res += i - lo;
            }

            i = lo;
            let j = mid, k = lo;
            while (i < mid && j < hi) {
                if (d[i] <= d[j]) {
                    tmp[k++] = d[i++];
                } else {
                    tmp[k++] = d[j++];
                }
            }
            while (i < mid) {
                tmp[k++] = d[i++];
            }
            while (j < hi) {
                tmp[k++] = d[j++];
            }
            for (let t = lo; t < hi; t++) {
                d[t] = tmp[t];
            }

            return res;
        };

        return sortCount(0, n);
    }
}
```

```csharp
public class Solution {
    private int[] d;
    private int[] tmp;
    private int diff;

    public long NumberOfPairs(int[] nums1, int[] nums2, int diff) {
        int n = nums1.Length;
        this.diff = diff;
        d = new int[n];
        tmp = new int[n];
        for (int i = 0; i < n; i++) {
            d[i] = nums1[i] - nums2[i];
        }
        return SortCount(0, n);
    }

    private long SortCount(int lo, int hi) {
        if (hi - lo <= 1) {
            return 0;
        }

        int mid = lo + (hi - lo) / 2;
        long res = SortCount(lo, mid) + SortCount(mid, hi);

        int i = lo;
        for (int j = mid; j < hi; j++) {
            while (i < mid && d[i] <= d[j] + diff) {
                i++;
            }
            res += i - lo;
        }

        i = lo;
        int p = mid, k = lo;
        while (i < mid && p < hi) {
            if (d[i] <= d[p]) {
                tmp[k++] = d[i++];
            } else {
                tmp[k++] = d[p++];
            }
        }
        while (i < mid) {
            tmp[k++] = d[i++];
        }
        while (p < hi) {
            tmp[k++] = d[p++];
        }
        Array.Copy(tmp, lo, d, lo, hi - lo);

        return res;
    }
}
```

```go
func numberOfPairs(nums1 []int, nums2 []int, diff int) int64 {
    n := len(nums1)
    d := make([]int, n)
    for i := 0; i < n; i++ {
        d[i] = nums1[i] - nums2[i]
    }
    tmp := make([]int, n)
    return sortCount(d, tmp, 0, n, diff)
}

func sortCount(d, tmp []int, lo, hi, diff int) int64 {
    if hi-lo <= 1 {
        return 0
    }

    mid := lo + (hi-lo)/2
    res := sortCount(d, tmp, lo, mid, diff) + sortCount(d, tmp, mid, hi, diff)

    i := lo
    for j := mid; j < hi; j++ {
        for i < mid && d[i] <= d[j]+diff {
            i++
        }
        res += int64(i - lo)
    }

    i = lo
    j, k := mid, lo
    for i < mid && j < hi {
        if d[i] <= d[j] {
            tmp[k] = d[i]
            i++
        } else {
            tmp[k] = d[j]
            j++
        }
        k++
    }
    for i < mid {
        tmp[k] = d[i]
        i++
        k++
    }
    for j < hi {
        tmp[k] = d[j]
        j++
        k++
    }
    copy(d[lo:hi], tmp[lo:hi])

    return res
}
```

```kotlin
class Solution {
    fun numberOfPairs(nums1: IntArray, nums2: IntArray, diff: Int): Long {
        val n = nums1.size
        val d = IntArray(n) { nums1[it] - nums2[it] }
        val tmp = IntArray(n)

        fun sortCount(lo: Int, hi: Int): Long {
            if (hi - lo <= 1) {
                return 0L
            }

            val mid = lo + (hi - lo) / 2
            var res = sortCount(lo, mid) + sortCount(mid, hi)

            var i = lo
            for (j in mid until hi) {
                while (i < mid && d[i] <= d[j] + diff) {
                    i++
                }
                res += i - lo
            }

            i = lo
            var j = mid
            var k = lo
            while (i < mid && j < hi) {
                if (d[i] <= d[j]) {
                    tmp[k++] = d[i++]
                } else {
                    tmp[k++] = d[j++]
                }
            }
            while (i < mid) {
                tmp[k++] = d[i++]
            }
            while (j < hi) {
                tmp[k++] = d[j++]
            }
            for (t in lo until hi) {
                d[t] = tmp[t]
            }

            return res
        }

        return sortCount(0, n)
    }
}
```

```swift
class Solution {
    func numberOfPairs(_ nums1: [Int], _ nums2: [Int], _ diff: Int) -> Int {
        let n = nums1.count
        var d = (0..<n).map { nums1[$0] - nums2[$0] }
        var tmp = [Int](repeating: 0, count: n)

        func sortCount(_ lo: Int, _ hi: Int) -> Int {
            if hi - lo <= 1 {
                return 0
            }

            let mid = lo + (hi - lo) / 2
            var res = sortCount(lo, mid) + sortCount(mid, hi)

            var i = lo
            for j in mid..<hi {
                while i < mid && d[i] <= d[j] + diff {
                    i += 1
                }
                res += i - lo
            }

            i = lo
            var j = mid
            var k = lo
            while i < mid && j < hi {
                if d[i] <= d[j] {
                    tmp[k] = d[i]
                    i += 1
                } else {
                    tmp[k] = d[j]
                    j += 1
                }
                k += 1
            }
            while i < mid {
                tmp[k] = d[i]
                i += 1
                k += 1
            }
            while j < hi {
                tmp[k] = d[j]
                j += 1
                k += 1
            }
            for t in lo..<hi {
                d[t] = tmp[t]
            }

            return res
        }

        return sortCount(0, n)
    }
}
```

```rust
impl Solution {
    pub fn number_of_pairs(nums1: Vec<i32>, nums2: Vec<i32>, diff: i32) -> i64 {
        let n = nums1.len();
        let mut d: Vec<i32> = (0..n).map(|i| nums1[i] - nums2[i]).collect();
        let mut tmp = vec![0; n];
        Self::sort_count(&mut d, &mut tmp, 0, n, diff)
    }

    fn sort_count(d: &mut Vec<i32>, tmp: &mut Vec<i32>, lo: usize, hi: usize, diff: i32) -> i64 {
        if hi - lo <= 1 {
            return 0;
        }

        let mid = lo + (hi - lo) / 2;
        let mut res = Self::sort_count(d, tmp, lo, mid, diff) + Self::sort_count(d, tmp, mid, hi, diff);

        let mut i = lo;
        for j in mid..hi {
            while i < mid && d[i] <= d[j] + diff {
                i += 1;
            }
            res += (i - lo) as i64;
        }

        let (mut i, mut j, mut k) = (lo, mid, lo);
        while i < mid && j < hi {
            if d[i] <= d[j] {
                tmp[k] = d[i];
                i += 1;
            } else {
                tmp[k] = d[j];
                j += 1;
            }
            k += 1;
        }
        while i < mid {
            tmp[k] = d[i];
            i += 1;
            k += 1;
        }
        while j < hi {
            tmp[k] = d[j];
            j += 1;
            k += 1;
        }
        d[lo..hi].copy_from_slice(&tmp[lo..hi]);

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums1
     * @param {number[]} nums2
     * @param {number} diff
     * @return {number}
     */
    numberOfPairs(nums1: number[], nums2: number[], diff: number): number {
        const n = nums1.length;
        const d: number[] = nums1.map((x, i) => x - nums2[i]);
        const tmp: number[] = new Array(n).fill(0);

        const sortCount = (lo: number, hi: number): number => {
            if (hi - lo <= 1) {
                return 0;
            }

            const mid = Math.floor((lo + hi) / 2);
            let res = sortCount(lo, mid) + sortCount(mid, hi);

            let i = lo;
            for (let j = mid; j < hi; j++) {
                while (i < mid && d[i] <= d[j] + diff) {
                    i++;
                }
                res += i - lo;
            }

            i = lo;
            let j = mid, k = lo;
            while (i < mid && j < hi) {
                if (d[i] <= d[j]) {
                    tmp[k++] = d[i++];
                } else {
                    tmp[k++] = d[j++];
                }
            }
            while (i < mid) {
                tmp[k++] = d[i++];
            }
            while (j < hi) {
                tmp[k++] = d[j++];
            }
            for (let t = lo; t < hi; t++) {
                d[t] = tmp[t];
            }

            return res;
        };

        return sortCount(0, n);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n)$
- Space complexity: $O(n)$

> Where $n$ is the length of the input arrays.

---

## 3. Fenwick Tree (Binary Indexed Tree)

### Intuition

With `d[k] = nums1[k] - nums2[k]`, scan `j` from left to right and, for each `j`, count earlier indices `i` with `d[i] <= d[j] + diff`. This is a prefix count over values, which a Fenwick tree answers in $O(\log V)$, where `V` is the size of the value range.

Each `d` value lies in `[-20000, 20000]` because every input is between `-10^4` and `10^4`. Shift each value by `20001` so it maps to an index from `1` to `40001` (Fenwick trees are 1-indexed). For each `j`:

1. Query the prefix count up to `d[j] + diff` (clamped to the top of the tree). If that index is below `1`, nothing qualifies and the loop simply does not run.
2. Add the query result to `res`.
3. Insert `d[j]` into the tree so later indices can count it.

Querying before inserting guarantees that only indices `i < j` are counted.

### Algorithm

1. Create a Fenwick tree of size `40001`, and set `offset = 20001` and `res = 0`.
2. For each index `j`:
    - Compute `a = nums1[j] - nums2[j]`.
    - Query the prefix sum at index `min(a + diff + offset, size)` and add it to `res`.
    - Update the tree by adding `1` at index `a + offset`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def numberOfPairs(self, nums1: List[int], nums2: List[int], diff: int) -> int:
        offset = 20001
        size = 40001
        tree = [0] * (size + 1)
        res = 0

        for x, y in zip(nums1, nums2):
            a = x - y
            i = min(a + diff + offset, size)
            while i > 0:
                res += tree[i]
                i -= i & -i
            i = a + offset
            while i <= size:
                tree[i] += 1
                i += i & -i

        return res
```

```java
public class Solution {
    public long numberOfPairs(int[] nums1, int[] nums2, int diff) {
        int offset = 20001;
        int size = 40001;
        int[] tree = new int[size + 1];
        long res = 0;

        for (int j = 0; j < nums1.length; j++) {
            int a = nums1[j] - nums2[j];
            int i = Math.min(a + diff + offset, size);
            while (i > 0) {
                res += tree[i];
                i -= i & -i;
            }
            i = a + offset;
            while (i <= size) {
                tree[i]++;
                i += i & -i;
            }
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    long long numberOfPairs(vector<int>& nums1, vector<int>& nums2, int diff) {
        int offset = 20001;
        int size = 40001;
        vector<int> tree(size + 1, 0);
        long long res = 0;

        for (int j = 0; j < (int)nums1.size(); j++) {
            int a = nums1[j] - nums2[j];
            int i = min(a + diff + offset, size);
            while (i > 0) {
                res += tree[i];
                i -= i & -i;
            }
            i = a + offset;
            while (i <= size) {
                tree[i]++;
                i += i & -i;
            }
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums1
     * @param {number[]} nums2
     * @param {number} diff
     * @return {number}
     */
    numberOfPairs(nums1, nums2, diff) {
        const offset = 20001;
        const size = 40001;
        const tree = new Array(size + 1).fill(0);
        let res = 0;

        for (let j = 0; j < nums1.length; j++) {
            const a = nums1[j] - nums2[j];
            let i = Math.min(a + diff + offset, size);
            while (i > 0) {
                res += tree[i];
                i -= i & -i;
            }
            i = a + offset;
            while (i <= size) {
                tree[i]++;
                i += i & -i;
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public long NumberOfPairs(int[] nums1, int[] nums2, int diff) {
        int offset = 20001;
        int size = 40001;
        int[] tree = new int[size + 1];
        long res = 0;

        for (int j = 0; j < nums1.Length; j++) {
            int a = nums1[j] - nums2[j];
            int i = Math.Min(a + diff + offset, size);
            while (i > 0) {
                res += tree[i];
                i -= i & -i;
            }
            i = a + offset;
            while (i <= size) {
                tree[i]++;
                i += i & -i;
            }
        }

        return res;
    }
}
```

```go
func numberOfPairs(nums1 []int, nums2 []int, diff int) int64 {
    offset := 20001
    size := 40001
    tree := make([]int, size+1)
    var res int64 = 0

    for j := 0; j < len(nums1); j++ {
        a := nums1[j] - nums2[j]
        i := a + diff + offset
        if i > size {
            i = size
        }
        for i > 0 {
            res += int64(tree[i])
            i -= i & -i
        }
        i = a + offset
        for i <= size {
            tree[i]++
            i += i & -i
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun numberOfPairs(nums1: IntArray, nums2: IntArray, diff: Int): Long {
        val offset = 20001
        val size = 40001
        val tree = IntArray(size + 1)
        var res = 0L

        for (j in nums1.indices) {
            val a = nums1[j] - nums2[j]
            var i = minOf(a + diff + offset, size)
            while (i > 0) {
                res += tree[i]
                i -= i and -i
            }
            i = a + offset
            while (i <= size) {
                tree[i]++
                i += i and -i
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func numberOfPairs(_ nums1: [Int], _ nums2: [Int], _ diff: Int) -> Int {
        let offset = 20001
        let size = 40001
        var tree = [Int](repeating: 0, count: size + 1)
        var res = 0

        for j in 0..<nums1.count {
            let a = nums1[j] - nums2[j]
            var i = min(a + diff + offset, size)
            while i > 0 {
                res += tree[i]
                i -= i & -i
            }
            i = a + offset
            while i <= size {
                tree[i] += 1
                i += i & -i
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn number_of_pairs(nums1: Vec<i32>, nums2: Vec<i32>, diff: i32) -> i64 {
        let offset: i32 = 20001;
        let size: i32 = 40001;
        let mut tree = vec![0i32; (size + 1) as usize];
        let mut res: i64 = 0;

        for j in 0..nums1.len() {
            let a = nums1[j] - nums2[j];
            let mut i = (a + diff + offset).min(size);
            while i > 0 {
                res += tree[i as usize] as i64;
                i -= i & -i;
            }
            i = a + offset;
            while i <= size {
                tree[i as usize] += 1;
                i += i & -i;
            }
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums1
     * @param {number[]} nums2
     * @param {number} diff
     * @return {number}
     */
    numberOfPairs(nums1: number[], nums2: number[], diff: number): number {
        const offset = 20001;
        const size = 40001;
        const tree: number[] = new Array(size + 1).fill(0);
        let res = 0;

        for (let j = 0; j < nums1.length; j++) {
            const a = nums1[j] - nums2[j];
            let i = Math.min(a + diff + offset, size);
            while (i > 0) {
                res += tree[i];
                i -= i & -i;
            }
            i = a + offset;
            while (i <= size) {
                tree[i]++;
                i += i & -i;
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log V)$
- Space complexity: $O(V)$

> Where $n$ is the length of the input arrays and $V$ is the size of the range of `nums1[i] - nums2[i]` (here at most $40001$).

---

## Common Pitfalls

### Not Rearranging the Inequality

Trying to compare four values `nums1[i]`, `nums1[j]`, `nums2[i]`, `nums2[j]` for every pair blocks any speedup. Regroup the terms into `nums1[i] - nums2[i] <= nums1[j] - nums2[j] + diff` so each side depends on one index, and the problem becomes counting earlier values below a threshold.

### Counting Pairs With `i >= j`

Both the merge sort and the Fenwick tree must only count an index `i` that comes before `j`. In the Fenwick tree this means querying before inserting the current element. In the merge sort it means counting between the two halves before merging them.

### Overflowing the Count

The answer can be close to $n(n - 1) / 2$, which is about $5 \cdot 10^9$ and does not fit in a 32-bit integer. Use a 64-bit type for the result (and for the running total in the loops), even though the function's inputs are small.

### Negative or Out-of-Range Fenwick Indices

The value `a + diff` can be below the smallest stored value or above the largest one. Shift every value by an offset so indices start at `1`, skip the query when the shifted index is `0` or negative, and clamp it to the tree size when it is too large.
