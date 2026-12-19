## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Simulation** - Following the rules of the distribution exactly, step by step
- **Coordinate Compression** - Mapping large values to small consecutive ranks so they can index an array
- **Fenwick Tree (Binary Indexed Tree)** - Maintaining prefix counts with point updates in $O(\log n)$

---

## 1. Brute Force (Direct Simulation)

### Intuition

Follow the rules exactly. Keep `arr1` and `arr2`, place `nums[0]` in `arr1` and `nums[1]` in `arr2`, then for every later element scan both arrays to count the values strictly greater than it. The larger count decides the array. If the counts tie, the shorter array wins, and a tie in length goes to `arr1`.

This is simple and correct, but each element costs a scan of everything placed so far, which is too slow for $10^5$ elements.

### Algorithm

1. Put `nums[0]` into `arr1` and `nums[1]` into `arr2`.
2. For each `x = nums[i]` with `i >= 2`:
    - Count `greater1`, the elements of `arr1` that are greater than `x`, and `greater2`, the same for `arr2`.
    - If `greater1 > greater2`, append `x` to `arr1`.
    - If `greater1 < greater2`, append `x` to `arr2`.
    - Otherwise append `x` to `arr2` if it is shorter than `arr1`, else to `arr1`.
3. Return `arr1` followed by `arr2`.

::tabs-start

```python
class Solution:
    def resultArray(self, nums: List[int]) -> List[int]:
        arr1 = [nums[0]]
        arr2 = [nums[1]]

        for x in nums[2:]:
            greater1 = sum(1 for v in arr1 if v > x)
            greater2 = sum(1 for v in arr2 if v > x)
            if greater1 > greater2:
                arr1.append(x)
            elif greater1 < greater2:
                arr2.append(x)
            elif len(arr2) < len(arr1):
                arr2.append(x)
            else:
                arr1.append(x)

        return arr1 + arr2
```

```java
public class Solution {
    public int[] resultArray(int[] nums) {
        List<Integer> arr1 = new ArrayList<>();
        List<Integer> arr2 = new ArrayList<>();
        arr1.add(nums[0]);
        arr2.add(nums[1]);

        for (int i = 2; i < nums.length; i++) {
            int x = nums[i];
            int greater1 = 0, greater2 = 0;
            for (int v : arr1) {
                if (v > x) greater1++;
            }
            for (int v : arr2) {
                if (v > x) greater2++;
            }
            if (greater1 > greater2) {
                arr1.add(x);
            } else if (greater1 < greater2) {
                arr2.add(x);
            } else if (arr2.size() < arr1.size()) {
                arr2.add(x);
            } else {
                arr1.add(x);
            }
        }

        int[] res = new int[nums.length];
        int p = 0;
        for (int v : arr1) res[p++] = v;
        for (int v : arr2) res[p++] = v;
        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<int> resultArray(vector<int>& nums) {
        vector<int> arr1 = {nums[0]};
        vector<int> arr2 = {nums[1]};

        for (int i = 2; i < (int)nums.size(); i++) {
            int x = nums[i];
            int greater1 = 0, greater2 = 0;
            for (int v : arr1) {
                if (v > x) greater1++;
            }
            for (int v : arr2) {
                if (v > x) greater2++;
            }
            if (greater1 > greater2) {
                arr1.push_back(x);
            } else if (greater1 < greater2) {
                arr2.push_back(x);
            } else if (arr2.size() < arr1.size()) {
                arr2.push_back(x);
            } else {
                arr1.push_back(x);
            }
        }

        arr1.insert(arr1.end(), arr2.begin(), arr2.end());
        return arr1;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number[]}
     */
    resultArray(nums) {
        const arr1 = [nums[0]];
        const arr2 = [nums[1]];

        for (let i = 2; i < nums.length; i++) {
            const x = nums[i];
            let greater1 = 0, greater2 = 0;
            for (const v of arr1) {
                if (v > x) greater1++;
            }
            for (const v of arr2) {
                if (v > x) greater2++;
            }
            if (greater1 > greater2) {
                arr1.push(x);
            } else if (greater1 < greater2) {
                arr2.push(x);
            } else if (arr2.length < arr1.length) {
                arr2.push(x);
            } else {
                arr1.push(x);
            }
        }

        return [...arr1, ...arr2];
    }
}
```

```csharp
public class Solution {
    public int[] ResultArray(int[] nums) {
        var arr1 = new List<int> { nums[0] };
        var arr2 = new List<int> { nums[1] };

        for (int i = 2; i < nums.Length; i++) {
            int x = nums[i];
            int greater1 = 0, greater2 = 0;
            foreach (int v in arr1) {
                if (v > x) greater1++;
            }
            foreach (int v in arr2) {
                if (v > x) greater2++;
            }
            if (greater1 > greater2) {
                arr1.Add(x);
            } else if (greater1 < greater2) {
                arr2.Add(x);
            } else if (arr2.Count < arr1.Count) {
                arr2.Add(x);
            } else {
                arr1.Add(x);
            }
        }

        arr1.AddRange(arr2);
        return arr1.ToArray();
    }
}
```

```go
func resultArray(nums []int) []int {
    arr1 := []int{nums[0]}
    arr2 := []int{nums[1]}

    for i := 2; i < len(nums); i++ {
        x := nums[i]
        greater1, greater2 := 0, 0
        for _, v := range arr1 {
            if v > x {
                greater1++
            }
        }
        for _, v := range arr2 {
            if v > x {
                greater2++
            }
        }
        if greater1 > greater2 {
            arr1 = append(arr1, x)
        } else if greater1 < greater2 {
            arr2 = append(arr2, x)
        } else if len(arr2) < len(arr1) {
            arr2 = append(arr2, x)
        } else {
            arr1 = append(arr1, x)
        }
    }

    return append(arr1, arr2...)
}
```

```kotlin
class Solution {
    fun resultArray(nums: IntArray): IntArray {
        val arr1 = mutableListOf(nums[0])
        val arr2 = mutableListOf(nums[1])

        for (i in 2 until nums.size) {
            val x = nums[i]
            val greater1 = arr1.count { it > x }
            val greater2 = arr2.count { it > x }
            if (greater1 > greater2) {
                arr1.add(x)
            } else if (greater1 < greater2) {
                arr2.add(x)
            } else if (arr2.size < arr1.size) {
                arr2.add(x)
            } else {
                arr1.add(x)
            }
        }

        return (arr1 + arr2).toIntArray()
    }
}
```

```swift
class Solution {
    func resultArray(_ nums: [Int]) -> [Int] {
        var arr1 = [nums[0]]
        var arr2 = [nums[1]]

        for i in 2..<nums.count {
            let x = nums[i]
            let greater1 = arr1.filter { $0 > x }.count
            let greater2 = arr2.filter { $0 > x }.count
            if greater1 > greater2 {
                arr1.append(x)
            } else if greater1 < greater2 {
                arr2.append(x)
            } else if arr2.count < arr1.count {
                arr2.append(x)
            } else {
                arr1.append(x)
            }
        }

        return arr1 + arr2
    }
}
```

```rust
impl Solution {
    pub fn result_array(nums: Vec<i32>) -> Vec<i32> {
        let mut arr1 = vec![nums[0]];
        let mut arr2 = vec![nums[1]];

        for &x in &nums[2..] {
            let greater1 = arr1.iter().filter(|&&v| v > x).count();
            let greater2 = arr2.iter().filter(|&&v| v > x).count();
            if greater1 > greater2 {
                arr1.push(x);
            } else if greater1 < greater2 {
                arr2.push(x);
            } else if arr2.len() < arr1.len() {
                arr2.push(x);
            } else {
                arr1.push(x);
            }
        }

        arr1.extend(arr2);
        arr1
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number[]}
     */
    resultArray(nums: number[]): number[] {
        const arr1: number[] = [nums[0]];
        const arr2: number[] = [nums[1]];

        for (let i = 2; i < nums.length; i++) {
            const x = nums[i];
            let greater1 = 0, greater2 = 0;
            for (const v of arr1) {
                if (v > x) greater1++;
            }
            for (const v of arr2) {
                if (v > x) greater2++;
            }
            if (greater1 > greater2) {
                arr1.push(x);
            } else if (greater1 < greater2) {
                arr2.push(x);
            } else if (arr2.length < arr1.length) {
                arr2.push(x);
            } else {
                arr1.push(x);
            }
        }

        return [...arr1, ...arr2];
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^2)$
- Space complexity: $O(n)$

> Where $n$ is the length of `nums`.

---

## 2. Fenwick Trees (Coordinate Compression)

### Intuition

The slow part is counting how many elements of an array are greater than `x`. That equals the array's size minus the number of its elements that are at most `x`, and "how many elements are at most `x`" is a prefix count over values, which a Fenwick tree maintains with point updates.

The values go up to $10^9$, so first compress them: sort the distinct values and replace each one with its rank from `1` to `m`. Keep one Fenwick tree per array. After placing a value in an array, add `1` at its rank in that array's tree. For a new element with rank `r`, `greater1 = size1 - prefix(tree1, r)` and `greater2 = size2 - prefix(tree2, r)`, each in $O(\log m)$. Then apply the same decision rule as the simulation. Equal values count as not greater because the prefix includes rank `r`.

On the first example, `nums = [2,1,3,3]`: `arr1 = [2]` and `arr2 = [1]`. For the first `3` both counts are `0` and the lengths match, so it joins `arr1`. For the second `3` both counts are still `0`, and `arr2` is shorter, so it joins `arr2`, giving `[2,3,1,3]`.

### Algorithm

1. Sort the distinct values of `nums` to build a rank for each value (`1` to `m`).
2. Create two Fenwick trees of size `m + 1` and two size counters.
3. For each index `i` with rank `r`:
    - If `i < 2`, the target is array `i`.
    - Otherwise compute `greater1 = size1 - prefix(tree1, r)` and `greater2 = size2 - prefix(tree2, r)`, then choose the array with the larger count, breaking ties by the shorter array and then by `arr1`.
    - Record the target, increase its size, and add `1` at rank `r` in its tree.
4. Output the elements assigned to `arr1` in their original order, then those assigned to `arr2`.

::tabs-start

```python
class Solution:
    def resultArray(self, nums: List[int]) -> List[int]:
        values = sorted(set(nums))
        rank = {v: i + 1 for i, v in enumerate(values)}
        m = len(values)
        trees = [[0] * (m + 1), [0] * (m + 1)]
        arrs = [[], []]

        def count_at_most(tree, i):
            total = 0
            while i > 0:
                total += tree[i]
                i -= i & -i
            return total

        for i, x in enumerate(nums):
            r = rank[x]
            k = i
            if i >= 2:
                greater1 = len(arrs[0]) - count_at_most(trees[0], r)
                greater2 = len(arrs[1]) - count_at_most(trees[1], r)
                if greater1 > greater2:
                    k = 0
                elif greater1 < greater2:
                    k = 1
                else:
                    k = 1 if len(arrs[1]) < len(arrs[0]) else 0
            arrs[k].append(x)
            while r <= m:
                trees[k][r] += 1
                r += r & -r

        return arrs[0] + arrs[1]
```

```java
public class Solution {
    public int[] resultArray(int[] nums) {
        int n = nums.length;
        int[] sorted = nums.clone();
        Arrays.sort(sorted);
        int m = 0;
        for (int i = 0; i < n; i++) {
            if (i == 0 || sorted[i] != sorted[i - 1]) {
                sorted[m++] = sorted[i];
            }
        }

        int[][] trees = new int[2][m + 1];
        int[] size = new int[2];
        int[] side = new int[n];

        for (int i = 0; i < n; i++) {
            int r = Arrays.binarySearch(sorted, 0, m, nums[i]) + 1;
            int k = i;
            if (i >= 2) {
                int greater1 = size[0] - countAtMost(trees[0], r);
                int greater2 = size[1] - countAtMost(trees[1], r);
                if (greater1 > greater2) {
                    k = 0;
                } else if (greater1 < greater2) {
                    k = 1;
                } else {
                    k = size[1] < size[0] ? 1 : 0;
                }
            }
            side[i] = k;
            size[k]++;
            for (int j = r; j <= m; j += j & -j) {
                trees[k][j]++;
            }
        }

        int[] res = new int[n];
        int p = 0;
        for (int k = 0; k < 2; k++) {
            for (int i = 0; i < n; i++) {
                if (side[i] == k) {
                    res[p++] = nums[i];
                }
            }
        }
        return res;
    }

    private int countAtMost(int[] tree, int i) {
        int total = 0;
        for (; i > 0; i -= i & -i) {
            total += tree[i];
        }
        return total;
    }
}
```

```cpp
class Solution {
public:
    vector<int> resultArray(vector<int>& nums) {
        int n = nums.size();
        vector<int> values = nums;
        sort(values.begin(), values.end());
        values.erase(unique(values.begin(), values.end()), values.end());
        int m = values.size();

        vector<vector<int>> trees(2, vector<int>(m + 1, 0));
        int size[2] = {0, 0};
        vector<int> side(n);

        for (int i = 0; i < n; i++) {
            int r = lower_bound(values.begin(), values.end(), nums[i]) - values.begin() + 1;
            int k = i;
            if (i >= 2) {
                int greater1 = size[0] - countAtMost(trees[0], r);
                int greater2 = size[1] - countAtMost(trees[1], r);
                if (greater1 > greater2) {
                    k = 0;
                } else if (greater1 < greater2) {
                    k = 1;
                } else {
                    k = size[1] < size[0] ? 1 : 0;
                }
            }
            side[i] = k;
            size[k]++;
            for (int j = r; j <= m; j += j & -j) {
                trees[k][j]++;
            }
        }

        vector<int> res;
        for (int k = 0; k < 2; k++) {
            for (int i = 0; i < n; i++) {
                if (side[i] == k) {
                    res.push_back(nums[i]);
                }
            }
        }
        return res;
    }

private:
    int countAtMost(vector<int>& tree, int i) {
        int total = 0;
        for (; i > 0; i -= i & -i) {
            total += tree[i];
        }
        return total;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number[]}
     */
    resultArray(nums) {
        const n = nums.length;
        const values = [...new Set(nums)].sort((a, b) => a - b);
        const rank = new Map(values.map((v, i) => [v, i + 1]));
        const m = values.length;
        const trees = [new Array(m + 1).fill(0), new Array(m + 1).fill(0)];
        const size = [0, 0];
        const side = new Array(n).fill(0);

        const countAtMost = (tree, i) => {
            let total = 0;
            for (; i > 0; i -= i & -i) {
                total += tree[i];
            }
            return total;
        };

        for (let i = 0; i < n; i++) {
            const r = rank.get(nums[i]);
            let k = i;
            if (i >= 2) {
                const greater1 = size[0] - countAtMost(trees[0], r);
                const greater2 = size[1] - countAtMost(trees[1], r);
                if (greater1 > greater2) {
                    k = 0;
                } else if (greater1 < greater2) {
                    k = 1;
                } else {
                    k = size[1] < size[0] ? 1 : 0;
                }
            }
            side[i] = k;
            size[k]++;
            for (let j = r; j <= m; j += j & -j) {
                trees[k][j]++;
            }
        }

        const res = [];
        for (let k = 0; k < 2; k++) {
            for (let i = 0; i < n; i++) {
                if (side[i] === k) {
                    res.push(nums[i]);
                }
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int[] ResultArray(int[] nums) {
        int n = nums.Length;
        int[] values = nums.Distinct().OrderBy(v => v).ToArray();
        int m = values.Length;
        int[][] trees = { new int[m + 1], new int[m + 1] };
        int[] size = new int[2];
        int[] side = new int[n];

        for (int i = 0; i < n; i++) {
            int r = Array.BinarySearch(values, nums[i]) + 1;
            int k = i;
            if (i >= 2) {
                int greater1 = size[0] - CountAtMost(trees[0], r);
                int greater2 = size[1] - CountAtMost(trees[1], r);
                if (greater1 > greater2) {
                    k = 0;
                } else if (greater1 < greater2) {
                    k = 1;
                } else {
                    k = size[1] < size[0] ? 1 : 0;
                }
            }
            side[i] = k;
            size[k]++;
            for (int j = r; j <= m; j += j & -j) {
                trees[k][j]++;
            }
        }

        int[] res = new int[n];
        int p = 0;
        for (int k = 0; k < 2; k++) {
            for (int i = 0; i < n; i++) {
                if (side[i] == k) {
                    res[p++] = nums[i];
                }
            }
        }
        return res;
    }

    private int CountAtMost(int[] tree, int i) {
        int total = 0;
        for (; i > 0; i -= i & -i) {
            total += tree[i];
        }
        return total;
    }
}
```

```go
func resultArray(nums []int) []int {
    n := len(nums)
    values := make([]int, n)
    copy(values, nums)
    sort.Ints(values)
    m := 0
    for i := 0; i < n; i++ {
        if i == 0 || values[i] != values[i-1] {
            values[m] = values[i]
            m++
        }
    }
    values = values[:m]

    countAtMost := func(tree []int, i int) int {
        total := 0
        for ; i > 0; i -= i & -i {
            total += tree[i]
        }
        return total
    }

    trees := [2][]int{make([]int, m+1), make([]int, m+1)}
    size := [2]int{}
    side := make([]int, n)

    for i := 0; i < n; i++ {
        r := sort.SearchInts(values, nums[i]) + 1
        k := i
        if i >= 2 {
            greater1 := size[0] - countAtMost(trees[0], r)
            greater2 := size[1] - countAtMost(trees[1], r)
            if greater1 > greater2 {
                k = 0
            } else if greater1 < greater2 {
                k = 1
            } else if size[1] < size[0] {
                k = 1
            } else {
                k = 0
            }
        }
        side[i] = k
        size[k]++
        for j := r; j <= m; j += j & -j {
            trees[k][j]++
        }
    }

    res := make([]int, 0, n)
    for k := 0; k < 2; k++ {
        for i := 0; i < n; i++ {
            if side[i] == k {
                res = append(res, nums[i])
            }
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun resultArray(nums: IntArray): IntArray {
        val n = nums.size
        val values = nums.distinct().sorted().toIntArray()
        val m = values.size
        val trees = arrayOf(IntArray(m + 1), IntArray(m + 1))
        val size = IntArray(2)
        val side = IntArray(n)

        fun countAtMost(tree: IntArray, start: Int): Int {
            var i = start
            var total = 0
            while (i > 0) {
                total += tree[i]
                i -= i and -i
            }
            return total
        }

        for (i in 0 until n) {
            val r = values.binarySearch(nums[i]) + 1
            var k = i
            if (i >= 2) {
                val greater1 = size[0] - countAtMost(trees[0], r)
                val greater2 = size[1] - countAtMost(trees[1], r)
                k = if (greater1 > greater2) {
                    0
                } else if (greater1 < greater2) {
                    1
                } else if (size[1] < size[0]) {
                    1
                } else {
                    0
                }
            }
            side[i] = k
            size[k]++
            var j = r
            while (j <= m) {
                trees[k][j]++
                j += j and -j
            }
        }

        val res = IntArray(n)
        var p = 0
        for (k in 0..1) {
            for (i in 0 until n) {
                if (side[i] == k) {
                    res[p++] = nums[i]
                }
            }
        }
        return res
    }
}
```

```swift
class Solution {
    func resultArray(_ nums: [Int]) -> [Int] {
        let n = nums.count
        let values = Array(Set(nums)).sorted()
        var rank = [Int: Int]()
        for (i, v) in values.enumerated() {
            rank[v] = i + 1
        }
        let m = values.count
        var trees = [[Int]](repeating: [Int](repeating: 0, count: m + 1), count: 2)
        var size = [0, 0]
        var side = [Int](repeating: 0, count: n)

        func countAtMost(_ tree: [Int], _ start: Int) -> Int {
            var i = start
            var total = 0
            while i > 0 {
                total += tree[i]
                i -= i & -i
            }
            return total
        }

        for i in 0..<n {
            let r = rank[nums[i]]!
            var k = i
            if i >= 2 {
                let greater1 = size[0] - countAtMost(trees[0], r)
                let greater2 = size[1] - countAtMost(trees[1], r)
                if greater1 > greater2 {
                    k = 0
                } else if greater1 < greater2 {
                    k = 1
                } else {
                    k = size[1] < size[0] ? 1 : 0
                }
            }
            side[i] = k
            size[k] += 1
            var j = r
            while j <= m {
                trees[k][j] += 1
                j += j & -j
            }
        }

        var res = [Int]()
        for k in 0..<2 {
            for i in 0..<n where side[i] == k {
                res.append(nums[i])
            }
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn result_array(nums: Vec<i32>) -> Vec<i32> {
        let n = nums.len();
        let mut values = nums.clone();
        values.sort_unstable();
        values.dedup();
        let m = values.len();
        let mut trees = vec![vec![0i32; m + 1]; 2];
        let mut size = [0i32; 2];
        let mut side = vec![0usize; n];

        let count_at_most = |tree: &Vec<i32>, mut i: usize| -> i32 {
            let mut total = 0;
            while i > 0 {
                total += tree[i];
                i -= i & i.wrapping_neg();
            }
            total
        };

        for i in 0..n {
            let r = values.binary_search(&nums[i]).unwrap() + 1;
            let mut k = i;
            if i >= 2 {
                let greater1 = size[0] - count_at_most(&trees[0], r);
                let greater2 = size[1] - count_at_most(&trees[1], r);
                k = if greater1 > greater2 {
                    0
                } else if greater1 < greater2 {
                    1
                } else if size[1] < size[0] {
                    1
                } else {
                    0
                };
            }
            side[i] = k;
            size[k] += 1;
            let mut j = r;
            while j <= m {
                trees[k][j] += 1;
                j += j & j.wrapping_neg();
            }
        }

        let mut res = Vec::with_capacity(n);
        for k in 0..2 {
            for i in 0..n {
                if side[i] == k {
                    res.push(nums[i]);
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
     * @return {number[]}
     */
    resultArray(nums: number[]): number[] {
        const n = nums.length;
        const values = [...new Set(nums)].sort((a, b) => a - b);
        const rank = new Map<number, number>(values.map((v, i) => [v, i + 1]));
        const m = values.length;
        const trees: number[][] = [new Array(m + 1).fill(0), new Array(m + 1).fill(0)];
        const size = [0, 0];
        const side: number[] = new Array(n).fill(0);

        const countAtMost = (tree: number[], i: number): number => {
            let total = 0;
            for (; i > 0; i -= i & -i) {
                total += tree[i];
            }
            return total;
        };

        for (let i = 0; i < n; i++) {
            const r = rank.get(nums[i])!;
            let k = i;
            if (i >= 2) {
                const greater1 = size[0] - countAtMost(trees[0], r);
                const greater2 = size[1] - countAtMost(trees[1], r);
                if (greater1 > greater2) {
                    k = 0;
                } else if (greater1 < greater2) {
                    k = 1;
                } else {
                    k = size[1] < size[0] ? 1 : 0;
                }
            }
            side[i] = k;
            size[k]++;
            for (let j = r; j <= m; j += j & -j) {
                trees[k][j]++;
            }
        }

        const res: number[] = [];
        for (let k = 0; k < 2; k++) {
            for (let i = 0; i < n; i++) {
                if (side[i] === k) {
                    res.push(nums[i]);
                }
            }
        }
        return res;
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

### Counting Equal Values as Greater

`greaterCount` is strictly greater, so values equal to `x` must not be counted. With a Fenwick tree this means computing `size - prefix(rank)` where the prefix includes the rank of `x` itself. Using `rank - 1` would count duplicates as greater and send them to the wrong array.

### Breaking Ties in the Wrong Order

When the two greater-counts match, the element goes to the array with fewer elements, and only if the lengths are also equal does it go to `arr1`. Checking `arr1` first, or comparing lengths with the wrong direction, produces a different split. In Example 1, `[2,1,3,3]`, the correct result is `[2,3,1,3]`, but sending ties to `arr1` first gives `[2,3,3,1]`.

### Forgetting to Compress Values

Values reach $10^9$, so indexing a Fenwick tree directly by value would need an array of that size. Map each value to its rank among the distinct values first, so each tree has at most `n + 1` entries.

### Placing the First Two Elements by the Rule

The first two elements are placed unconditionally: `nums[0]` into `arr1` and `nums[1]` into `arr2`. Applying the count rule to them is wrong because the arrays are empty or tiny at that point. Handle them as a special case before the rule starts.
