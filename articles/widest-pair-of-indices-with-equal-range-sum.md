## 1. Brute Force

::tabs-start

```python
class Solution:
    def widestPairOfIndices(self, nums1: List[int], nums2: List[int]) -> int:
        n = len(nums1)
        res = 0
        for i in range(n):
            diff = 0
            for j in range(i, n):
                diff += nums1[j] - nums2[j]
                if diff == 0:
                    res = max(res, j - i + 1)
        return res
```

```java
public class Solution {
    public int widestPairOfIndices(int[] nums1, int[] nums2) {
        int n = nums1.length;
        int res = 0;
        for (int i = 0; i < n; i++) {
            int diff = 0;
            for (int j = i; j < n; j++) {
                diff += nums1[j] - nums2[j];
                if (diff == 0) {
                    res = Math.max(res, j - i + 1);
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
    int widestPairOfIndices(vector<int>& nums1, vector<int>& nums2) {
        int n = nums1.size();
        int res = 0;
        for (int i = 0; i < n; i++) {
            int diff = 0;
            for (int j = i; j < n; j++) {
                diff += nums1[j] - nums2[j];
                if (diff == 0) {
                    res = max(res, j - i + 1);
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
     * @return {number}
     */
    widestPairOfIndices(nums1, nums2) {
        const n = nums1.length;
        let res = 0;
        for (let i = 0; i < n; i++) {
            let diff = 0;
            for (let j = i; j < n; j++) {
                diff += nums1[j] - nums2[j];
                if (diff === 0) {
                    res = Math.max(res, j - i + 1);
                }
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int WidestPairOfIndices(int[] nums1, int[] nums2) {
        int n = nums1.Length;
        int res = 0;
        for (int i = 0; i < n; i++) {
            int diff = 0;
            for (int j = i; j < n; j++) {
                diff += nums1[j] - nums2[j];
                if (diff == 0) {
                    res = Math.Max(res, j - i + 1);
                }
            }
        }
        return res;
    }
}
```

```go
func widestPairOfIndices(nums1 []int, nums2 []int) int {
    n := len(nums1)
    res := 0
    for i := 0; i < n; i++ {
        diff := 0
        for j := i; j < n; j++ {
            diff += nums1[j] - nums2[j]
            if diff == 0 && j-i+1 > res {
                res = j - i + 1
            }
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun widestPairOfIndices(nums1: IntArray, nums2: IntArray): Int {
        val n = nums1.size
        var res = 0
        for (i in 0 until n) {
            var diff = 0
            for (j in i until n) {
                diff += nums1[j] - nums2[j]
                if (diff == 0) {
                    res = maxOf(res, j - i + 1)
                }
            }
        }
        return res
    }
}
```

```swift
class Solution {
    func widestPairOfIndices(_ nums1: [Int], _ nums2: [Int]) -> Int {
        let n = nums1.count
        var res = 0
        for i in 0..<n {
            var diff = 0
            for j in i..<n {
                diff += nums1[j] - nums2[j]
                if diff == 0 {
                    res = max(res, j - i + 1)
                }
            }
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn widest_pair_of_indices(nums1: Vec<i32>, nums2: Vec<i32>) -> i32 {
        let n = nums1.len();
        let mut res = 0;
        for i in 0..n {
            let mut diff = 0;
            for j in i..n {
                diff += nums1[j] - nums2[j];
                if diff == 0 {
                    res = res.max(j - i + 1);
                }
            }
        }
        res as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums1
     * @param {number[]} nums2
     * @return {number}
     */
    widestPairOfIndices(nums1: number[], nums2: number[]): number {
        const n = nums1.length;
        let res = 0;
        for (let i = 0; i < n; i++) {
            let diff = 0;
            for (let j = i; j < n; j++) {
                diff += nums1[j] - nums2[j];
                if (diff === 0) {
                    res = Math.max(res, j - i + 1);
                }
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n ^ 2)$
- Space complexity: $O(1)$

---

## 2. Prefix Sum + Hash Map

::tabs-start

```python
class Solution:
    def widestPairOfIndices(self, nums1: List[int], nums2: List[int]) -> int:
        first = {0: -1}
        diff = 0
        res = 0
        for i in range(len(nums1)):
            diff += nums1[i] - nums2[i]
            if diff in first:
                res = max(res, i - first[diff])
            else:
                first[diff] = i
        return res
```

```java
public class Solution {
    public int widestPairOfIndices(int[] nums1, int[] nums2) {
        Map<Integer, Integer> first = new HashMap<>();
        first.put(0, -1);
        int diff = 0;
        int res = 0;
        for (int i = 0; i < nums1.length; i++) {
            diff += nums1[i] - nums2[i];
            if (first.containsKey(diff)) {
                res = Math.max(res, i - first.get(diff));
            } else {
                first.put(diff, i);
            }
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    int widestPairOfIndices(vector<int>& nums1, vector<int>& nums2) {
        unordered_map<int, int> first;
        first[0] = -1;
        int diff = 0;
        int res = 0;
        for (int i = 0; i < nums1.size(); i++) {
            diff += nums1[i] - nums2[i];
            if (first.count(diff)) {
                res = max(res, i - first[diff]);
            } else {
                first[diff] = i;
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
     * @return {number}
     */
    widestPairOfIndices(nums1, nums2) {
        const first = new Map([[0, -1]]);
        let diff = 0;
        let res = 0;
        for (let i = 0; i < nums1.length; i++) {
            diff += nums1[i] - nums2[i];
            if (first.has(diff)) {
                res = Math.max(res, i - first.get(diff));
            } else {
                first.set(diff, i);
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int WidestPairOfIndices(int[] nums1, int[] nums2) {
        var first = new Dictionary<int, int>();
        first[0] = -1;
        int diff = 0;
        int res = 0;
        for (int i = 0; i < nums1.Length; i++) {
            diff += nums1[i] - nums2[i];
            if (first.ContainsKey(diff)) {
                res = Math.Max(res, i - first[diff]);
            } else {
                first[diff] = i;
            }
        }
        return res;
    }
}
```

```go
func widestPairOfIndices(nums1 []int, nums2 []int) int {
    first := map[int]int{0: -1}
    diff := 0
    res := 0
    for i := 0; i < len(nums1); i++ {
        diff += nums1[i] - nums2[i]
        if j, ok := first[diff]; ok {
            if i-j > res {
                res = i - j
            }
        } else {
            first[diff] = i
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun widestPairOfIndices(nums1: IntArray, nums2: IntArray): Int {
        val first = HashMap<Int, Int>()
        first[0] = -1
        var diff = 0
        var res = 0
        for (i in nums1.indices) {
            diff += nums1[i] - nums2[i]
            val j = first[diff]
            if (j != null) {
                res = maxOf(res, i - j)
            } else {
                first[diff] = i
            }
        }
        return res
    }
}
```

```swift
class Solution {
    func widestPairOfIndices(_ nums1: [Int], _ nums2: [Int]) -> Int {
        var first: [Int: Int] = [0: -1]
        var diff = 0
        var res = 0
        for i in 0..<nums1.count {
            diff += nums1[i] - nums2[i]
            if let j = first[diff] {
                res = max(res, i - j)
            } else {
                first[diff] = i
            }
        }
        return res
    }
}
```

```rust
use std::collections::HashMap;

impl Solution {
    pub fn widest_pair_of_indices(nums1: Vec<i32>, nums2: Vec<i32>) -> i32 {
        let mut first: HashMap<i32, i32> = HashMap::new();
        first.insert(0, -1);
        let mut diff = 0;
        let mut res = 0;
        for i in 0..nums1.len() {
            diff += nums1[i] - nums2[i];
            if let Some(&j) = first.get(&diff) {
                res = res.max(i as i32 - j);
            } else {
                first.insert(diff, i as i32);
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
     * @return {number}
     */
    widestPairOfIndices(nums1: number[], nums2: number[]): number {
        const first = new Map<number, number>([[0, -1]]);
        let diff = 0;
        let res = 0;
        for (let i = 0; i < nums1.length; i++) {
            diff += nums1[i] - nums2[i];
            if (first.has(diff)) {
                res = Math.max(res, i - (first.get(diff) as number));
            } else {
                first.set(diff, i);
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

---

## 3. Prefix Sum + Array

::tabs-start

```python
class Solution:
    def widestPairOfIndices(self, nums1: List[int], nums2: List[int]) -> int:
        n = len(nums1)
        first = [-1] * (2 * n + 1)
        diff = n
        first[diff] = 0
        res = 0
        for i in range(n):
            diff += nums1[i] - nums2[i]
            if first[diff] != -1:
                res = max(res, i + 1 - first[diff])
            else:
                first[diff] = i + 1
        return res
```

```java
public class Solution {
    public int widestPairOfIndices(int[] nums1, int[] nums2) {
        int n = nums1.length;
        int[] first = new int[2 * n + 1];
        Arrays.fill(first, -1);
        int diff = n;
        first[diff] = 0;
        int res = 0;
        for (int i = 0; i < n; i++) {
            diff += nums1[i] - nums2[i];
            if (first[diff] != -1) {
                res = Math.max(res, i + 1 - first[diff]);
            } else {
                first[diff] = i + 1;
            }
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    int widestPairOfIndices(vector<int>& nums1, vector<int>& nums2) {
        int n = nums1.size();
        vector<int> first(2 * n + 1, -1);
        int diff = n;
        first[diff] = 0;
        int res = 0;
        for (int i = 0; i < n; i++) {
            diff += nums1[i] - nums2[i];
            if (first[diff] != -1) {
                res = max(res, i + 1 - first[diff]);
            } else {
                first[diff] = i + 1;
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
     * @return {number}
     */
    widestPairOfIndices(nums1, nums2) {
        const n = nums1.length;
        const first = new Array(2 * n + 1).fill(-1);
        let diff = n;
        first[diff] = 0;
        let res = 0;
        for (let i = 0; i < n; i++) {
            diff += nums1[i] - nums2[i];
            if (first[diff] !== -1) {
                res = Math.max(res, i + 1 - first[diff]);
            } else {
                first[diff] = i + 1;
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int WidestPairOfIndices(int[] nums1, int[] nums2) {
        int n = nums1.Length;
        int[] first = new int[2 * n + 1];
        Array.Fill(first, -1);
        int diff = n;
        first[diff] = 0;
        int res = 0;
        for (int i = 0; i < n; i++) {
            diff += nums1[i] - nums2[i];
            if (first[diff] != -1) {
                res = Math.Max(res, i + 1 - first[diff]);
            } else {
                first[diff] = i + 1;
            }
        }
        return res;
    }
}
```

```go
func widestPairOfIndices(nums1 []int, nums2 []int) int {
    n := len(nums1)
    first := make([]int, 2*n+1)
    for i := range first {
        first[i] = -1
    }
    diff := n
    first[diff] = 0
    res := 0
    for i := 0; i < n; i++ {
        diff += nums1[i] - nums2[i]
        if first[diff] != -1 {
            if i+1-first[diff] > res {
                res = i + 1 - first[diff]
            }
        } else {
            first[diff] = i + 1
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun widestPairOfIndices(nums1: IntArray, nums2: IntArray): Int {
        val n = nums1.size
        val first = IntArray(2 * n + 1) { -1 }
        var diff = n
        first[diff] = 0
        var res = 0
        for (i in 0 until n) {
            diff += nums1[i] - nums2[i]
            if (first[diff] != -1) {
                res = maxOf(res, i + 1 - first[diff])
            } else {
                first[diff] = i + 1
            }
        }
        return res
    }
}
```

```swift
class Solution {
    func widestPairOfIndices(_ nums1: [Int], _ nums2: [Int]) -> Int {
        let n = nums1.count
        var first = [Int](repeating: -1, count: 2 * n + 1)
        var diff = n
        first[diff] = 0
        var res = 0
        for i in 0..<n {
            diff += nums1[i] - nums2[i]
            if first[diff] != -1 {
                res = max(res, i + 1 - first[diff])
            } else {
                first[diff] = i + 1
            }
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn widest_pair_of_indices(nums1: Vec<i32>, nums2: Vec<i32>) -> i32 {
        let n = nums1.len();
        let mut first = vec![-1i32; 2 * n + 1];
        let mut diff = n as i32;
        first[diff as usize] = 0;
        let mut res = 0;
        for i in 0..n {
            diff += nums1[i] - nums2[i];
            let d = diff as usize;
            if first[d] != -1 {
                res = res.max(i as i32 + 1 - first[d]);
            } else {
                first[d] = i as i32 + 1;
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
     * @return {number}
     */
    widestPairOfIndices(nums1: number[], nums2: number[]): number {
        const n = nums1.length;
        const first: number[] = new Array(2 * n + 1).fill(-1);
        let diff = n;
        first[diff] = 0;
        let res = 0;
        for (let i = 0; i < n; i++) {
            diff += nums1[i] - nums2[i];
            if (first[diff] !== -1) {
                res = Math.max(res, i + 1 - first[diff]);
            } else {
                first[diff] = i + 1;
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$
