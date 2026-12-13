## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Hash Maps** - Aggregating values by ID in a dictionary provides a general baseline regardless of input ordering
- **Counting Arrays (Direct Addressing)** - Because IDs are bounded between $1$ and $1000$, a fixed-size array can both sum and order entries without sorting
- **Two Pointers (Merge Step)** - Merging two already-sorted lists in a single linear pass achieves $O(n + m)$ time with $O(1)$ extra space

---

## 1. Hash Map

### Intuition

We can treat each `[id, val]` pair as a key-value contribution and accumulate the total value for every ID in a hash map. After scanning both `nums1` and `nums2`, each distinct ID maps to its combined sum. Sorting the collected IDs and emitting `[id, total[id]]` in ascending order produces the final merged array.

### Algorithm

1. Initialize an empty hash map `total`.
2. Iterate through every `[id, val]` in `nums1` and then `nums2`, adding `val` to `total[id]`.
3. Extract all keys from `total` and sort them in ascending order.
4. Build the result list by appending `[id, total[id]]` for each sorted `id`, and return it.

::tabs-start

```python
class Solution:
    def mergeArrays(self, nums1: List[List[int]], nums2: List[List[int]]) -> List[List[int]]:
        total = {}
        for id, val in nums1:
            total[id] = total.get(id, 0) + val
        for id, val in nums2:
            total[id] = total.get(id, 0) + val

        res = []
        for id in sorted(total):
            res.append([id, total[id]])
        return res
```

```java
public class Solution {
    public int[][] mergeArrays(int[][] nums1, int[][] nums2) {
        Map<Integer, Integer> total = new HashMap<>();
        for (int[] row : nums1) {
            total.put(row[0], total.getOrDefault(row[0], 0) + row[1]);
        }
        for (int[] row : nums2) {
            total.put(row[0], total.getOrDefault(row[0], 0) + row[1]);
        }

        List<Integer> ids = new ArrayList<>(total.keySet());
        Collections.sort(ids);
        int[][] res = new int[ids.size()][];
        for (int i = 0; i < ids.size(); i++) {
            int id = ids.get(i);
            res[i] = new int[] {id, total.get(id)};
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<vector<int>> mergeArrays(vector<vector<int>>& nums1, vector<vector<int>>& nums2) {
        unordered_map<int, int> total;
        for (auto& row : nums1) {
            total[row[0]] += row[1];
        }
        for (auto& row : nums2) {
            total[row[0]] += row[1];
        }

        vector<int> ids;
        for (auto& [id, val] : total) {
            ids.push_back(id);
        }
        sort(ids.begin(), ids.end());

        vector<vector<int>> res;
        for (int id : ids) {
            res.push_back({id, total[id]});
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} nums1
     * @param {number[][]} nums2
     * @return {number[][]}
     */
    mergeArrays(nums1, nums2) {
        const total = new Map();
        for (const [id, val] of nums1) {
            total.set(id, (total.get(id) || 0) + val);
        }
        for (const [id, val] of nums2) {
            total.set(id, (total.get(id) || 0) + val);
        }

        const ids = [...total.keys()].sort((a, b) => a - b);
        const res = [];
        for (const id of ids) {
            res.push([id, total.get(id)]);
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int[][] MergeArrays(int[][] nums1, int[][] nums2) {
        var total = new Dictionary<int, int>();
        foreach (var row in nums1) {
            total[row[0]] = total.GetValueOrDefault(row[0], 0) + row[1];
        }
        foreach (var row in nums2) {
            total[row[0]] = total.GetValueOrDefault(row[0], 0) + row[1];
        }

        var ids = new List<int>(total.Keys);
        ids.Sort();
        int[][] res = new int[ids.Count][];
        for (int i = 0; i < ids.Count; i++) {
            res[i] = new int[] { ids[i], total[ids[i]] };
        }
        return res;
    }
}
```

```go
func mergeArrays(nums1 [][]int, nums2 [][]int) [][]int {
    total := make(map[int]int)
    for _, row := range nums1 {
        total[row[0]] += row[1]
    }
    for _, row := range nums2 {
        total[row[0]] += row[1]
    }

    ids := make([]int, 0, len(total))
    for id := range total {
        ids = append(ids, id)
    }
    sort.Ints(ids)

    res := make([][]int, 0, len(ids))
    for _, id := range ids {
        res = append(res, []int{id, total[id]})
    }
    return res
}
```

```kotlin
class Solution {
    fun mergeArrays(nums1: Array<IntArray>, nums2: Array<IntArray>): Array<IntArray> {
        val total = HashMap<Int, Int>()
        for (row in nums1) {
            total[row[0]] = total.getOrDefault(row[0], 0) + row[1]
        }
        for (row in nums2) {
            total[row[0]] = total.getOrDefault(row[0], 0) + row[1]
        }

        val ids = total.keys.sorted()
        return Array(ids.size) { i -> intArrayOf(ids[i], total[ids[i]]!!) }
    }
}
```

```swift
class Solution {
    func mergeArrays(_ nums1: [[Int]], _ nums2: [[Int]]) -> [[Int]] {
        var total = [Int: Int]()
        for row in nums1 {
            total[row[0], default: 0] += row[1]
        }
        for row in nums2 {
            total[row[0], default: 0] += row[1]
        }

        var res = [[Int]]()
        for id in total.keys.sorted() {
            res.append([id, total[id]!])
        }
        return res
    }
}
```

```rust
use std::collections::HashMap;

impl Solution {
    pub fn merge_arrays(nums1: Vec<Vec<i32>>, nums2: Vec<Vec<i32>>) -> Vec<Vec<i32>> {
        let mut total: HashMap<i32, i32> = HashMap::new();
        for row in nums1.iter().chain(nums2.iter()) {
            *total.entry(row[0]).or_insert(0) += row[1];
        }

        let mut ids: Vec<i32> = total.keys().cloned().collect();
        ids.sort();

        let mut res = Vec::new();
        for id in ids {
            res.push(vec![id, total[&id]]);
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} nums1
     * @param {number[][]} nums2
     * @return {number[][]}
     */
    mergeArrays(nums1: number[][], nums2: number[][]): number[][] {
        const total = new Map<number, number>();
        for (const [id, val] of nums1) {
            total.set(id, (total.get(id) || 0) + val);
        }
        for (const [id, val] of nums2) {
            total.set(id, (total.get(id) || 0) + val);
        }

        const ids = [...total.keys()].sort((a, b) => a - b);
        const res: number[][] = [];
        for (const id of ids) {
            res.push([id, total.get(id) as number]);
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O((n + m) \log (n + m))$
- Space complexity: $O(n + m)$

> Where $n$ is the length of the array $nums1$ and $m$ is the length of the array $nums2$.

---

## 2. Array

### Intuition

The problem constraints guarantee that every `id` is an integer between `1` and `1000` and every `value` is positive. Instead of a hash map plus sorting, we can use a fixed-size array `total` of length `1001` indexed directly by `id`. Iterating `id` from `1` to `1000` naturally visits present IDs in strictly increasing order whenever `total[id] > 0`.

### Algorithm

1. Initialize an integer array `total` of size `1001` filled with `0`.
2. For each `[id, val]` in `nums1`, add `val` to `total[id]`; do the same for `nums2`.
3. Initialize an empty result list `res`.
4. Loop `id` from `1` to `1000`:
   - If `total[id] > 0`, append `[id, total[id]]` to `res`.
5. Return `res`.

::tabs-start

```python
class Solution:
    def mergeArrays(self, nums1: List[List[int]], nums2: List[List[int]]) -> List[List[int]]:
        total = [0] * 1001
        for id, val in nums1:
            total[id] += val
        for id, val in nums2:
            total[id] += val

        res = []
        for id in range(1, 1001):
            if total[id] > 0:
                res.append([id, total[id]])
        return res
```

```java
public class Solution {
    public int[][] mergeArrays(int[][] nums1, int[][] nums2) {
        int[] total = new int[1001];
        for (int[] row : nums1) {
            total[row[0]] += row[1];
        }
        for (int[] row : nums2) {
            total[row[0]] += row[1];
        }

        List<int[]> res = new ArrayList<>();
        for (int id = 1; id <= 1000; id++) {
            if (total[id] > 0) {
                res.add(new int[] {id, total[id]});
            }
        }
        return res.toArray(new int[0][]);
    }
}
```

```cpp
class Solution {
public:
    vector<vector<int>> mergeArrays(vector<vector<int>>& nums1, vector<vector<int>>& nums2) {
        vector<int> total(1001, 0);
        for (auto& row : nums1) {
            total[row[0]] += row[1];
        }
        for (auto& row : nums2) {
            total[row[0]] += row[1];
        }

        vector<vector<int>> res;
        for (int id = 1; id <= 1000; id++) {
            if (total[id] > 0) {
                res.push_back({id, total[id]});
            }
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} nums1
     * @param {number[][]} nums2
     * @return {number[][]}
     */
    mergeArrays(nums1, nums2) {
        const total = new Array(1001).fill(0);
        for (const [id, val] of nums1) {
            total[id] += val;
        }
        for (const [id, val] of nums2) {
            total[id] += val;
        }

        const res = [];
        for (let id = 1; id <= 1000; id++) {
            if (total[id] > 0) {
                res.push([id, total[id]]);
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int[][] MergeArrays(int[][] nums1, int[][] nums2) {
        int[] total = new int[1001];
        foreach (var row in nums1) {
            total[row[0]] += row[1];
        }
        foreach (var row in nums2) {
            total[row[0]] += row[1];
        }

        var res = new List<int[]>();
        for (int id = 1; id <= 1000; id++) {
            if (total[id] > 0) {
                res.Add(new int[] { id, total[id] });
            }
        }
        return res.ToArray();
    }
}
```

```go
func mergeArrays(nums1 [][]int, nums2 [][]int) [][]int {
    total := make([]int, 1001)
    for _, row := range nums1 {
        total[row[0]] += row[1]
    }
    for _, row := range nums2 {
        total[row[0]] += row[1]
    }

    res := [][]int{}
    for id := 1; id <= 1000; id++ {
        if total[id] > 0 {
            res = append(res, []int{id, total[id]})
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun mergeArrays(nums1: Array<IntArray>, nums2: Array<IntArray>): Array<IntArray> {
        val total = IntArray(1001)
        for (row in nums1) {
            total[row[0]] += row[1]
        }
        for (row in nums2) {
            total[row[0]] += row[1]
        }

        val res = mutableListOf<IntArray>()
        for (id in 1..1000) {
            if (total[id] > 0) {
                res.add(intArrayOf(id, total[id]))
            }
        }
        return res.toTypedArray()
    }
}
```

```swift
class Solution {
    func mergeArrays(_ nums1: [[Int]], _ nums2: [[Int]]) -> [[Int]] {
        var total = [Int](repeating: 0, count: 1001)
        for row in nums1 {
            total[row[0]] += row[1]
        }
        for row in nums2 {
            total[row[0]] += row[1]
        }

        var res = [[Int]]()
        for id in 1...1000 {
            if total[id] > 0 {
                res.append([id, total[id]])
            }
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn merge_arrays(nums1: Vec<Vec<i32>>, nums2: Vec<Vec<i32>>) -> Vec<Vec<i32>> {
        let mut total = vec![0; 1001];
        for row in nums1.iter().chain(nums2.iter()) {
            total[row[0] as usize] += row[1];
        }

        let mut res = Vec::new();
        for id in 1..=1000 {
            if total[id] > 0 {
                res.push(vec![id as i32, total[id]]);
            }
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} nums1
     * @param {number[][]} nums2
     * @return {number[][]}
     */
    mergeArrays(nums1: number[][], nums2: number[][]): number[][] {
        const total: number[] = new Array(1001).fill(0);
        for (const [id, val] of nums1) {
            total[id] += val;
        }
        for (const [id, val] of nums2) {
            total[id] += val;
        }

        const res: number[][] = [];
        for (let id = 1; id <= 1000; id++) {
            if (total[id] > 0) {
                res.push([id, total[id]]);
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n + m + k)$
- Space complexity: $O(k)$

> Where $n$ is the length of the array $nums1$, $m$ is the length of the array $nums2$, and $k$ is the range of the ids ($k = 1000$).

---

## 3. Two Pointers

### Intuition

Both `nums1` and `nums2` are already sorted by unique IDs in strictly increasing order, just like the two halves in merge sort. Using one pointer for each array, we repeatedly compare the current IDs: if they match, we append the ID with the sum of both values and advance both pointers; otherwise we append the row with the smaller ID and advance only its pointer. Once either array is exhausted, we append any remaining rows from the other array.

### Algorithm

1. Initialize an empty result list `res` and two pointers `i = 0`, `j = 0`.
2. While `i < len(nums1)` and `j < len(nums2)`:
   - If `nums1[i][0] == nums2[j][0]`, append `[nums1[i][0], nums1[i][1] + nums2[j][1]]` to `res` and increment both `i` and `j`.
   - Else if `nums1[i][0] < nums2[j][0]`, append `nums1[i]` to `res` and increment `i`.
   - Else append `nums2[j]` to `res` and increment `j`.
3. Append any remaining rows from `nums1` starting at `i`, then any remaining rows from `nums2` starting at `j`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def mergeArrays(self, nums1: List[List[int]], nums2: List[List[int]]) -> List[List[int]]:
        res = []
        i = j = 0
        while i < len(nums1) and j < len(nums2):
            if nums1[i][0] == nums2[j][0]:
                res.append([nums1[i][0], nums1[i][1] + nums2[j][1]])
                i += 1
                j += 1
            elif nums1[i][0] < nums2[j][0]:
                res.append(nums1[i])
                i += 1
            else:
                res.append(nums2[j])
                j += 1

        while i < len(nums1):
            res.append(nums1[i])
            i += 1
        while j < len(nums2):
            res.append(nums2[j])
            j += 1
        return res
```

```java
public class Solution {
    public int[][] mergeArrays(int[][] nums1, int[][] nums2) {
        List<int[]> res = new ArrayList<>();
        int i = 0, j = 0;
        while (i < nums1.length && j < nums2.length) {
            if (nums1[i][0] == nums2[j][0]) {
                res.add(new int[] {nums1[i][0], nums1[i][1] + nums2[j][1]});
                i++;
                j++;
            } else if (nums1[i][0] < nums2[j][0]) {
                res.add(nums1[i++]);
            } else {
                res.add(nums2[j++]);
            }
        }

        while (i < nums1.length) {
            res.add(nums1[i++]);
        }
        while (j < nums2.length) {
            res.add(nums2[j++]);
        }
        return res.toArray(new int[0][]);
    }
}
```

```cpp
class Solution {
public:
    vector<vector<int>> mergeArrays(vector<vector<int>>& nums1, vector<vector<int>>& nums2) {
        vector<vector<int>> res;
        int i = 0, j = 0;
        while (i < nums1.size() && j < nums2.size()) {
            if (nums1[i][0] == nums2[j][0]) {
                res.push_back({nums1[i][0], nums1[i][1] + nums2[j][1]});
                i++;
                j++;
            } else if (nums1[i][0] < nums2[j][0]) {
                res.push_back(nums1[i++]);
            } else {
                res.push_back(nums2[j++]);
            }
        }

        while (i < nums1.size()) {
            res.push_back(nums1[i++]);
        }
        while (j < nums2.size()) {
            res.push_back(nums2[j++]);
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} nums1
     * @param {number[][]} nums2
     * @return {number[][]}
     */
    mergeArrays(nums1, nums2) {
        const res = [];
        let i = 0,
            j = 0;
        while (i < nums1.length && j < nums2.length) {
            if (nums1[i][0] === nums2[j][0]) {
                res.push([nums1[i][0], nums1[i][1] + nums2[j][1]]);
                i++;
                j++;
            } else if (nums1[i][0] < nums2[j][0]) {
                res.push(nums1[i++]);
            } else {
                res.push(nums2[j++]);
            }
        }

        while (i < nums1.length) {
            res.push(nums1[i++]);
        }
        while (j < nums2.length) {
            res.push(nums2[j++]);
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int[][] MergeArrays(int[][] nums1, int[][] nums2) {
        var res = new List<int[]>();
        int i = 0, j = 0;
        while (i < nums1.Length && j < nums2.Length) {
            if (nums1[i][0] == nums2[j][0]) {
                res.Add(new int[] { nums1[i][0], nums1[i][1] + nums2[j][1] });
                i++;
                j++;
            } else if (nums1[i][0] < nums2[j][0]) {
                res.Add(nums1[i++]);
            } else {
                res.Add(nums2[j++]);
            }
        }

        while (i < nums1.Length) {
            res.Add(nums1[i++]);
        }
        while (j < nums2.Length) {
            res.Add(nums2[j++]);
        }
        return res.ToArray();
    }
}
```

```go
func mergeArrays(nums1 [][]int, nums2 [][]int) [][]int {
    res := [][]int{}
    i, j := 0, 0
    for i < len(nums1) && j < len(nums2) {
        if nums1[i][0] == nums2[j][0] {
            res = append(res, []int{nums1[i][0], nums1[i][1] + nums2[j][1]})
            i++
            j++
        } else if nums1[i][0] < nums2[j][0] {
            res = append(res, nums1[i])
            i++
        } else {
            res = append(res, nums2[j])
            j++
        }
    }

    for i < len(nums1) {
        res = append(res, nums1[i])
        i++
    }
    for j < len(nums2) {
        res = append(res, nums2[j])
        j++
    }
    return res
}
```

```kotlin
class Solution {
    fun mergeArrays(nums1: Array<IntArray>, nums2: Array<IntArray>): Array<IntArray> {
        val res = mutableListOf<IntArray>()
        var i = 0
        var j = 0
        while (i < nums1.size && j < nums2.size) {
            if (nums1[i][0] == nums2[j][0]) {
                res.add(intArrayOf(nums1[i][0], nums1[i][1] + nums2[j][1]))
                i++
                j++
            } else if (nums1[i][0] < nums2[j][0]) {
                res.add(nums1[i++])
            } else {
                res.add(nums2[j++])
            }
        }

        while (i < nums1.size) {
            res.add(nums1[i++])
        }
        while (j < nums2.size) {
            res.add(nums2[j++])
        }
        return res.toTypedArray()
    }
}
```

```swift
class Solution {
    func mergeArrays(_ nums1: [[Int]], _ nums2: [[Int]]) -> [[Int]] {
        var res = [[Int]]()
        var i = 0, j = 0
        while i < nums1.count && j < nums2.count {
            if nums1[i][0] == nums2[j][0] {
                res.append([nums1[i][0], nums1[i][1] + nums2[j][1]])
                i += 1
                j += 1
            } else if nums1[i][0] < nums2[j][0] {
                res.append(nums1[i])
                i += 1
            } else {
                res.append(nums2[j])
                j += 1
            }
        }

        while i < nums1.count {
            res.append(nums1[i])
            i += 1
        }
        while j < nums2.count {
            res.append(nums2[j])
            j += 1
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn merge_arrays(nums1: Vec<Vec<i32>>, nums2: Vec<Vec<i32>>) -> Vec<Vec<i32>> {
        let mut res = Vec::new();
        let (mut i, mut j) = (0, 0);
        while i < nums1.len() && j < nums2.len() {
            if nums1[i][0] == nums2[j][0] {
                res.push(vec![nums1[i][0], nums1[i][1] + nums2[j][1]]);
                i += 1;
                j += 1;
            } else if nums1[i][0] < nums2[j][0] {
                res.push(nums1[i].clone());
                i += 1;
            } else {
                res.push(nums2[j].clone());
                j += 1;
            }
        }

        while i < nums1.len() {
            res.push(nums1[i].clone());
            i += 1;
        }
        while j < nums2.len() {
            res.push(nums2[j].clone());
            j += 1;
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} nums1
     * @param {number[][]} nums2
     * @return {number[][]}
     */
    mergeArrays(nums1: number[][], nums2: number[][]): number[][] {
        const res: number[][] = [];
        let i = 0,
            j = 0;
        while (i < nums1.length && j < nums2.length) {
            if (nums1[i][0] === nums2[j][0]) {
                res.push([nums1[i][0], nums1[i][1] + nums2[j][1]]);
                i++;
                j++;
            } else if (nums1[i][0] < nums2[j][0]) {
                res.push(nums1[i++]);
            } else {
                res.push(nums2[j++]);
            }
        }

        while (i < nums1.length) {
            res.push(nums1[i++]);
        }
        while (j < nums2.length) {
            res.push(nums2[j++]);
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n + m)$
- Space complexity:
    - $O(1)$ extra space.
    - $O(n + m)$ space for the output array.

> Where $n$ is the length of the array $nums1$ and $m$ is the length of the array $nums2$.

---

## Common Pitfalls

### Forgetting to Drain Remaining Elements in Two Pointers

The main merge loop stops as soon as either `i` or `j` reaches the end of its array. If you omit the two cleanup loops afterward, any leftover rows in the longer (or higher-ID) array are dropped from the result.

### Advancing Only One Pointer on Equal IDs

When `nums1[i][0] == nums2[j][0]`, you must increment both `i` and `j` after emitting the summed row. Advancing only one pointer causes the same ID to be visited again and appended a second time.

### Off-by-One Array Size or Unsorted Hash Map Keys

In the array approach, IDs can be as large as `1000`, so allocating size `1000` instead of `1001` causes an out-of-bounds error. In the hash map approach, unordered maps (such as `HashMap`, `unordered_map`, or Go maps) do not guarantee sorted iteration order, so skipping the key sort can return rows out of ascending ID order.
