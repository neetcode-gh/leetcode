## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Sorted Arrays** - Exploiting strictly increasing order to search efficiently and match elements without reordering
- **Binary Search** - Checking whether a candidate value exists in a sorted array in logarithmic time
- **Two Pointers** - Computing the intersection of two sorted arrays in a single linear pass
- **Hash Maps & Frequency Counting** - Tracking how many arrays contain each value using a dictionary or fixed-size counting array

---

## 1. Binary Search

### Intuition

Because every inner array is sorted in strictly increasing order, all elements within each array are distinct and appear in ascending order. Any element present in every array must appear in `arrays[0]`, and collecting those shared elements in the order they appear in `arrays[0]` automatically yields the longest common subsequence. Instead of linearly scanning the remaining arrays for each candidate, we can use binary search on each sorted array to test membership in $O(\log m)$ time.

### Algorithm

1. Define a helper `contains(arr, target)` that performs binary search on a sorted array `arr` to check whether `target` is present.
2. Initialize an empty result list `res`.
3. For each `num` in `arrays[0]`, check whether `contains(arr, num)` returns `true` for every remaining array `arr` in `arrays[1:]`.
4. If `num` is found in all arrays, append it to `res`.
5. Return `res`.

::tabs-start

```python
class Solution:
    def longestCommonSubsequence(self, arrays: List[List[int]]) -> List[int]:
        def contains(arr, target):
            l, r = 0, len(arr) - 1
            while l <= r:
                m = (l + r) // 2
                if arr[m] == target:
                    return True
                if arr[m] < target:
                    l = m + 1
                else:
                    r = m - 1
            return False

        res = []
        for num in arrays[0]:
            if all(contains(arr, num) for arr in arrays[1:]):
                res.append(num)
        return res
```

```java
public class Solution {
    public int[] longestCommonSubsequence(int[][] arrays) {
        List<Integer> res = new ArrayList<>();
        for (int num : arrays[0]) {
            boolean common = true;
            for (int i = 1; i < arrays.length && common; i++) {
                common = contains(arrays[i], num);
            }
            if (common) {
                res.add(num);
            }
        }
        return res.stream().mapToInt(Integer::intValue).toArray();
    }

    private boolean contains(int[] arr, int target) {
        int l = 0, r = arr.length - 1;
        while (l <= r) {
            int m = (l + r) / 2;
            if (arr[m] == target) {
                return true;
            }
            if (arr[m] < target) {
                l = m + 1;
            } else {
                r = m - 1;
            }
        }
        return false;
    }
}
```

```cpp
class Solution {
    bool contains(vector<int>& arr, int target) {
        int l = 0, r = arr.size() - 1;
        while (l <= r) {
            int m = (l + r) / 2;
            if (arr[m] == target) {
                return true;
            }
            if (arr[m] < target) {
                l = m + 1;
            } else {
                r = m - 1;
            }
        }
        return false;
    }

public:
    vector<int> longestCommonSubsequence(vector<vector<int>>& arrays) {
        vector<int> res;
        for (int num : arrays[0]) {
            bool common = true;
            for (int i = 1; i < arrays.size() && common; i++) {
                common = contains(arrays[i], num);
            }
            if (common) {
                res.push_back(num);
            }
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} arrays
     * @return {number[]}
     */
    longestCommonSubsequence(arrays) {
        const contains = (arr, target) => {
            let l = 0,
                r = arr.length - 1;
            while (l <= r) {
                const m = Math.floor((l + r) / 2);
                if (arr[m] === target) {
                    return true;
                }
                if (arr[m] < target) {
                    l = m + 1;
                } else {
                    r = m - 1;
                }
            }
            return false;
        };

        const res = [];
        for (const num of arrays[0]) {
            let common = true;
            for (let i = 1; i < arrays.length && common; i++) {
                common = contains(arrays[i], num);
            }
            if (common) {
                res.push(num);
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int[] LongestCommonSubsequence(int[][] arrays) {
        var res = new List<int>();
        foreach (int num in arrays[0]) {
            bool common = true;
            for (int i = 1; i < arrays.Length && common; i++) {
                common = Contains(arrays[i], num);
            }
            if (common) {
                res.Add(num);
            }
        }
        return res.ToArray();
    }

    private bool Contains(int[] arr, int target) {
        int l = 0, r = arr.Length - 1;
        while (l <= r) {
            int m = (l + r) / 2;
            if (arr[m] == target) {
                return true;
            }
            if (arr[m] < target) {
                l = m + 1;
            } else {
                r = m - 1;
            }
        }
        return false;
    }
}
```

```go
func longestCommonSubsequence(arrays [][]int) []int {
    contains := func(arr []int, target int) bool {
        l, r := 0, len(arr)-1
        for l <= r {
            m := (l + r) / 2
            if arr[m] == target {
                return true
            }
            if arr[m] < target {
                l = m + 1
            } else {
                r = m - 1
            }
        }
        return false
    }

    res := []int{}
    for _, num := range arrays[0] {
        common := true
        for i := 1; i < len(arrays) && common; i++ {
            common = contains(arrays[i], num)
        }
        if common {
            res = append(res, num)
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun longestCommonSubsequence(arrays: Array<IntArray>): IntArray {
        val res = mutableListOf<Int>()
        for (num in arrays[0]) {
            var common = true
            var i = 1
            while (i < arrays.size && common) {
                common = contains(arrays[i], num)
                i++
            }
            if (common) {
                res.add(num)
            }
        }
        return res.toIntArray()
    }

    private fun contains(arr: IntArray, target: Int): Boolean {
        var l = 0
        var r = arr.size - 1
        while (l <= r) {
            val m = (l + r) / 2
            if (arr[m] == target) {
                return true
            }
            if (arr[m] < target) {
                l = m + 1
            } else {
                r = m - 1
            }
        }
        return false
    }
}
```

```swift
class Solution {
    func longestCommonSubsequence(_ arrays: [[Int]]) -> [Int] {
        func contains(_ arr: [Int], _ target: Int) -> Bool {
            var l = 0, r = arr.count - 1
            while l <= r {
                let m = (l + r) / 2
                if arr[m] == target {
                    return true
                }
                if arr[m] < target {
                    l = m + 1
                } else {
                    r = m - 1
                }
            }
            return false
        }

        var res = [Int]()
        for num in arrays[0] {
            var common = true
            var i = 1
            while i < arrays.count && common {
                common = contains(arrays[i], num)
                i += 1
            }
            if common {
                res.append(num)
            }
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn longest_common_subsequence(arrays: Vec<Vec<i32>>) -> Vec<i32> {
        fn contains(arr: &Vec<i32>, target: i32) -> bool {
            let (mut l, mut r) = (0i32, arr.len() as i32 - 1);
            while l <= r {
                let m = (l + r) / 2;
                let val = arr[m as usize];
                if val == target {
                    return true;
                }
                if val < target {
                    l = m + 1;
                } else {
                    r = m - 1;
                }
            }
            false
        }

        let mut res = Vec::new();
        for &num in &arrays[0] {
            let mut common = true;
            let mut i = 1;
            while i < arrays.len() && common {
                common = contains(&arrays[i], num);
                i += 1;
            }
            if common {
                res.push(num);
            }
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} arrays
     * @return {number[]}
     */
    longestCommonSubsequence(arrays: number[][]): number[] {
        const contains = (arr: number[], target: number): boolean => {
            let l = 0,
                r = arr.length - 1;
            while (l <= r) {
                const m = Math.floor((l + r) / 2);
                if (arr[m] === target) {
                    return true;
                }
                if (arr[m] < target) {
                    l = m + 1;
                } else {
                    r = m - 1;
                }
            }
            return false;
        };

        const res: number[] = [];
        for (const num of arrays[0]) {
            let common = true;
            for (let i = 1; i < arrays.length && common; i++) {
                common = contains(arrays[i], num);
            }
            if (common) {
                res.push(num);
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m * n * \log m)$
- Space complexity:
    - $O(1)$ extra space.
    - $O(m)$ space for the output array.

> Where $n$ is the number of arrays and $m$ is the length of the longest array.

---

## 2. Two Pointers

### Intuition

We can find the elements common to all arrays by intersecting two sorted arrays at a time. Starting with `arrays[0]` as the current candidate subsequence `res`, we intersect `res` with each subsequent array using two pointers. Because both lists are strictly increasing, advancing the pointer at the smaller value finds every shared element in a single linear pass while preserving sorted order.

### Algorithm

1. Initialize `res` from `arrays[0]`.
2. For each subsequent array `arr` in `arrays[1:]`:
    - Initialize an empty list `common` and two pointers `i = 0` and `j = 0`.
    - While `i < len(res)` and `j < len(arr)`:
        - If `res[i] == arr[j]`, append `res[i]` to `common` and increment both `i` and `j`.
        - Else if `res[i] < arr[j]`, increment `i`.
        - Otherwise, increment `j`.
    - Replace `res` with `common`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def longestCommonSubsequence(self, arrays: List[List[int]]) -> List[int]:
        res = arrays[0]
        for arr in arrays[1:]:
            common = []
            i = j = 0
            while i < len(res) and j < len(arr):
                if res[i] == arr[j]:
                    common.append(res[i])
                    i += 1
                    j += 1
                elif res[i] < arr[j]:
                    i += 1
                else:
                    j += 1
            res = common
        return res
```

```java
public class Solution {
    public int[] longestCommonSubsequence(int[][] arrays) {
        List<Integer> res = new ArrayList<>();
        for (int num : arrays[0]) {
            res.add(num);
        }
        for (int k = 1; k < arrays.length; k++) {
            int[] arr = arrays[k];
            List<Integer> common = new ArrayList<>();
            int i = 0, j = 0;
            while (i < res.size() && j < arr.length) {
                if (res.get(i) == arr[j]) {
                    common.add(arr[j]);
                    i++;
                    j++;
                } else if (res.get(i) < arr[j]) {
                    i++;
                } else {
                    j++;
                }
            }
            res = common;
        }
        return res.stream().mapToInt(Integer::intValue).toArray();
    }
}
```

```cpp
class Solution {
public:
    vector<int> longestCommonSubsequence(vector<vector<int>>& arrays) {
        vector<int> res = arrays[0];
        for (int k = 1; k < arrays.size(); k++) {
            vector<int>& arr = arrays[k];
            vector<int> common;
            int i = 0, j = 0;
            while (i < res.size() && j < arr.size()) {
                if (res[i] == arr[j]) {
                    common.push_back(res[i]);
                    i++;
                    j++;
                } else if (res[i] < arr[j]) {
                    i++;
                } else {
                    j++;
                }
            }
            res = common;
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} arrays
     * @return {number[]}
     */
    longestCommonSubsequence(arrays) {
        let res = arrays[0];
        for (let k = 1; k < arrays.length; k++) {
            const arr = arrays[k];
            const common = [];
            let i = 0,
                j = 0;
            while (i < res.length && j < arr.length) {
                if (res[i] === arr[j]) {
                    common.push(res[i]);
                    i++;
                    j++;
                } else if (res[i] < arr[j]) {
                    i++;
                } else {
                    j++;
                }
            }
            res = common;
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int[] LongestCommonSubsequence(int[][] arrays) {
        var res = new List<int>(arrays[0]);
        for (int k = 1; k < arrays.Length; k++) {
            int[] arr = arrays[k];
            var common = new List<int>();
            int i = 0, j = 0;
            while (i < res.Count && j < arr.Length) {
                if (res[i] == arr[j]) {
                    common.Add(res[i]);
                    i++;
                    j++;
                } else if (res[i] < arr[j]) {
                    i++;
                } else {
                    j++;
                }
            }
            res = common;
        }
        return res.ToArray();
    }
}
```

```go
func longestCommonSubsequence(arrays [][]int) []int {
    res := arrays[0]
    for _, arr := range arrays[1:] {
        common := []int{}
        i, j := 0, 0
        for i < len(res) && j < len(arr) {
            if res[i] == arr[j] {
                common = append(common, res[i])
                i++
                j++
            } else if res[i] < arr[j] {
                i++
            } else {
                j++
            }
        }
        res = common
    }
    return res
}
```

```kotlin
class Solution {
    fun longestCommonSubsequence(arrays: Array<IntArray>): IntArray {
        var res = arrays[0].toMutableList()
        for (k in 1 until arrays.size) {
            val arr = arrays[k]
            val common = mutableListOf<Int>()
            var i = 0
            var j = 0
            while (i < res.size && j < arr.size) {
                if (res[i] == arr[j]) {
                    common.add(res[i])
                    i++
                    j++
                } else if (res[i] < arr[j]) {
                    i++
                } else {
                    j++
                }
            }
            res = common
        }
        return res.toIntArray()
    }
}
```

```swift
class Solution {
    func longestCommonSubsequence(_ arrays: [[Int]]) -> [Int] {
        var res = arrays[0]
        for arr in arrays.dropFirst() {
            var common = [Int]()
            var i = 0, j = 0
            while i < res.count && j < arr.count {
                if res[i] == arr[j] {
                    common.append(res[i])
                    i += 1
                    j += 1
                } else if res[i] < arr[j] {
                    i += 1
                } else {
                    j += 1
                }
            }
            res = common
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn longest_common_subsequence(arrays: Vec<Vec<i32>>) -> Vec<i32> {
        let mut res = arrays[0].clone();
        for arr in &arrays[1..] {
            let mut common = Vec::new();
            let (mut i, mut j) = (0, 0);
            while i < res.len() && j < arr.len() {
                if res[i] == arr[j] {
                    common.push(res[i]);
                    i += 1;
                    j += 1;
                } else if res[i] < arr[j] {
                    i += 1;
                } else {
                    j += 1;
                }
            }
            res = common;
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} arrays
     * @return {number[]}
     */
    longestCommonSubsequence(arrays: number[][]): number[] {
        let res = arrays[0];
        for (let k = 1; k < arrays.length; k++) {
            const arr = arrays[k];
            const common: number[] = [];
            let i = 0,
                j = 0;
            while (i < res.length && j < arr.length) {
                if (res[i] === arr[j]) {
                    common.push(res[i]);
                    i++;
                    j++;
                } else if (res[i] < arr[j]) {
                    i++;
                } else {
                    j++;
                }
            }
            res = common;
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n * m)$
- Space complexity: $O(m)$

> Where $n$ is the number of arrays and $m$ is the length of the longest array.

---

## 3. Hash Map

### Intuition

Because each inner array is strictly increasing, no integer can appear more than once within the same array. Therefore, an integer belongs to the longest common subsequence if and only if its total frequency across all arrays equals the number of arrays `len(arrays)`. Counting all occurrences in a hash map and then scanning `arrays[0]` lets us collect every common element in ascending order without sorting.

### Algorithm

1. Initialize a hash map `count` to record the frequency of each integer across all arrays.
2. Iterate through every array in `arrays` and every `num` in each array, incrementing `count[num]`.
3. Initialize an empty result list `res`.
4. Iterate through `num` in `arrays[0]`: if `count[num] == len(arrays)`, append `num` to `res`.
5. Return `res`.

::tabs-start

```python
class Solution:
    def longestCommonSubsequence(self, arrays: List[List[int]]) -> List[int]:
        count = {}
        for arr in arrays:
            for num in arr:
                count[num] = count.get(num, 0) + 1

        res = []
        for num in arrays[0]:
            if count[num] == len(arrays):
                res.append(num)
        return res
```

```java
public class Solution {
    public int[] longestCommonSubsequence(int[][] arrays) {
        Map<Integer, Integer> count = new HashMap<>();
        for (int[] arr : arrays) {
            for (int num : arr) {
                count.put(num, count.getOrDefault(num, 0) + 1);
            }
        }

        List<Integer> res = new ArrayList<>();
        for (int num : arrays[0]) {
            if (count.get(num) == arrays.length) {
                res.add(num);
            }
        }
        return res.stream().mapToInt(Integer::intValue).toArray();
    }
}
```

```cpp
class Solution {
public:
    vector<int> longestCommonSubsequence(vector<vector<int>>& arrays) {
        unordered_map<int, int> count;
        for (auto& arr : arrays) {
            for (int num : arr) {
                count[num]++;
            }
        }

        vector<int> res;
        for (int num : arrays[0]) {
            if (count[num] == arrays.size()) {
                res.push_back(num);
            }
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} arrays
     * @return {number[]}
     */
    longestCommonSubsequence(arrays) {
        const count = new Map();
        for (const arr of arrays) {
            for (const num of arr) {
                count.set(num, (count.get(num) || 0) + 1);
            }
        }

        const res = [];
        for (const num of arrays[0]) {
            if (count.get(num) === arrays.length) {
                res.push(num);
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int[] LongestCommonSubsequence(int[][] arrays) {
        var count = new Dictionary<int, int>();
        foreach (int[] arr in arrays) {
            foreach (int num in arr) {
                count[num] = count.GetValueOrDefault(num, 0) + 1;
            }
        }

        var res = new List<int>();
        foreach (int num in arrays[0]) {
            if (count[num] == arrays.Length) {
                res.Add(num);
            }
        }
        return res.ToArray();
    }
}
```

```go
func longestCommonSubsequence(arrays [][]int) []int {
    count := map[int]int{}
    for _, arr := range arrays {
        for _, num := range arr {
            count[num]++
        }
    }

    res := []int{}
    for _, num := range arrays[0] {
        if count[num] == len(arrays) {
            res = append(res, num)
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun longestCommonSubsequence(arrays: Array<IntArray>): IntArray {
        val count = HashMap<Int, Int>()
        for (arr in arrays) {
            for (num in arr) {
                count[num] = count.getOrDefault(num, 0) + 1
            }
        }

        val res = mutableListOf<Int>()
        for (num in arrays[0]) {
            if (count[num] == arrays.size) {
                res.add(num)
            }
        }
        return res.toIntArray()
    }
}
```

```swift
class Solution {
    func longestCommonSubsequence(_ arrays: [[Int]]) -> [Int] {
        var count = [Int: Int]()
        for arr in arrays {
            for num in arr {
                count[num, default: 0] += 1
            }
        }

        var res = [Int]()
        for num in arrays[0] {
            if count[num] == arrays.count {
                res.append(num)
            }
        }
        return res
    }
}
```

```rust
use std::collections::HashMap;

impl Solution {
    pub fn longest_common_subsequence(arrays: Vec<Vec<i32>>) -> Vec<i32> {
        let mut count: HashMap<i32, usize> = HashMap::new();
        for arr in &arrays {
            for &num in arr {
                *count.entry(num).or_insert(0) += 1;
            }
        }

        let mut res = Vec::new();
        for &num in &arrays[0] {
            if count[&num] == arrays.len() {
                res.push(num);
            }
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} arrays
     * @return {number[]}
     */
    longestCommonSubsequence(arrays: number[][]): number[] {
        const count = new Map<number, number>();
        for (const arr of arrays) {
            for (const num of arr) {
                count.set(num, (count.get(num) || 0) + 1);
            }
        }

        const res: number[] = [];
        for (const num of arrays[0]) {
            if (count.get(num) === arrays.length) {
                res.push(num);
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n * m)$
- Space complexity: $O(n * m)$

> Where $n$ is the number of arrays and $m$ is the length of the longest array.

---

## 4. Counting

### Intuition

The problem constraints guarantee that all values lie in the small fixed range $[1, 100]$. Instead of using a hash map, we can store element frequencies in a fixed-size array of length $101$ indexed directly by value. Scanning from `1` to `100` afterward naturally collects every value whose count equals `len(arrays)` in strictly increasing order.

### Algorithm

1. Initialize an integer array `count` of size `101` filled with zeros.
2. Iterate through every array in `arrays` and every `num` in each array, incrementing `count[num]`.
3. Initialize an empty result list `res`.
4. Loop `num` from `1` to `100`: if `count[num] == len(arrays)`, append `num` to `res`.
5. Return `res`.

::tabs-start

```python
class Solution:
    def longestCommonSubsequence(self, arrays: List[List[int]]) -> List[int]:
        count = [0] * 101
        for arr in arrays:
            for num in arr:
                count[num] += 1

        res = []
        for num in range(1, 101):
            if count[num] == len(arrays):
                res.append(num)
        return res
```

```java
public class Solution {
    public int[] longestCommonSubsequence(int[][] arrays) {
        int[] count = new int[101];
        for (int[] arr : arrays) {
            for (int num : arr) {
                count[num]++;
            }
        }

        List<Integer> res = new ArrayList<>();
        for (int num = 1; num <= 100; num++) {
            if (count[num] == arrays.length) {
                res.add(num);
            }
        }
        return res.stream().mapToInt(Integer::intValue).toArray();
    }
}
```

```cpp
class Solution {
public:
    vector<int> longestCommonSubsequence(vector<vector<int>>& arrays) {
        vector<int> count(101, 0);
        for (auto& arr : arrays) {
            for (int num : arr) {
                count[num]++;
            }
        }

        vector<int> res;
        for (int num = 1; num <= 100; num++) {
            if (count[num] == arrays.size()) {
                res.push_back(num);
            }
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} arrays
     * @return {number[]}
     */
    longestCommonSubsequence(arrays) {
        const count = new Array(101).fill(0);
        for (const arr of arrays) {
            for (const num of arr) {
                count[num]++;
            }
        }

        const res = [];
        for (let num = 1; num <= 100; num++) {
            if (count[num] === arrays.length) {
                res.push(num);
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int[] LongestCommonSubsequence(int[][] arrays) {
        int[] count = new int[101];
        foreach (int[] arr in arrays) {
            foreach (int num in arr) {
                count[num]++;
            }
        }

        var res = new List<int>();
        for (int num = 1; num <= 100; num++) {
            if (count[num] == arrays.Length) {
                res.Add(num);
            }
        }
        return res.ToArray();
    }
}
```

```go
func longestCommonSubsequence(arrays [][]int) []int {
    count := make([]int, 101)
    for _, arr := range arrays {
        for _, num := range arr {
            count[num]++
        }
    }

    res := []int{}
    for num := 1; num <= 100; num++ {
        if count[num] == len(arrays) {
            res = append(res, num)
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun longestCommonSubsequence(arrays: Array<IntArray>): IntArray {
        val count = IntArray(101)
        for (arr in arrays) {
            for (num in arr) {
                count[num]++
            }
        }

        val res = mutableListOf<Int>()
        for (num in 1..100) {
            if (count[num] == arrays.size) {
                res.add(num)
            }
        }
        return res.toIntArray()
    }
}
```

```swift
class Solution {
    func longestCommonSubsequence(_ arrays: [[Int]]) -> [Int] {
        var count = [Int](repeating: 0, count: 101)
        for arr in arrays {
            for num in arr {
                count[num] += 1
            }
        }

        var res = [Int]()
        for num in 1...100 {
            if count[num] == arrays.count {
                res.append(num)
            }
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn longest_common_subsequence(arrays: Vec<Vec<i32>>) -> Vec<i32> {
        let mut count = vec![0usize; 101];
        for arr in &arrays {
            for &num in arr {
                count[num as usize] += 1;
            }
        }

        let mut res = Vec::new();
        for num in 1..=100 {
            if count[num] == arrays.len() {
                res.push(num as i32);
            }
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} arrays
     * @return {number[]}
     */
    longestCommonSubsequence(arrays: number[][]): number[] {
        const count: number[] = new Array(101).fill(0);
        for (const arr of arrays) {
            for (const num of arr) {
                count[num]++;
            }
        }

        const res: number[] = [];
        for (let num = 1; num <= 100; num++) {
            if (count[num] === arrays.length) {
                res.push(num);
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n * m)$
- Space complexity:
    - $O(1)$ extra space since the values are in the range $[1, 100]$.
    - $O(m)$ space for the output array.

> Where $n$ is the number of arrays and $m$ is the length of the longest array.

---

## Common Pitfalls

### Applying General LCS Dynamic Programming

Treating this problem like standard longest common subsequence with 2D or multi-dimensional DP adds unnecessary complexity. Because every inner array is sorted in strictly increasing order, any subset of shared elements appears in the exact same order in every array, so the longest common subsequence is simply the sorted intersection of all arrays.

### Returning Unsorted Results From a Hash Map

Iterating directly over hash map keys to build the result can produce elements in arbitrary order (for example, in C++ `unordered_map` or Java `HashMap`). Always iterate over `arrays[0]` (which is already sorted) or loop over the fixed range `1` to `100` to preserve increasing order.

### Off-by-One Sizing on the Counting Array

Because values satisfy $1 \le \text{arrays}[i][j] \le 100$, allocating `count` with size `100` causes an out-of-bounds error whenever the value `100` appears. Allocate size `101` and iterate `num` from `1` through `100` inclusive.
