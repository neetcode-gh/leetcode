## 1. Brute Force

::tabs-start

```python
class Solution:
    def maxSubArrayLen(self, nums: List[int], k: int) -> int:
        n = len(nums)
        res = 0
        for i in range(n):
            cur = 0
            for j in range(i, n):
                cur += nums[j]
                if cur == k:
                    res = max(res, j - i + 1)
        return res
```

```java
public class Solution {
    public int maxSubArrayLen(int[] nums, int k) {
        int n = nums.length;
        int res = 0;
        for (int i = 0; i < n; i++) {
            long cur = 0;
            for (int j = i; j < n; j++) {
                cur += nums[j];
                if (cur == k) {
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
    int maxSubArrayLen(vector<int>& nums, int k) {
        int n = nums.size();
        int res = 0;
        for (int i = 0; i < n; i++) {
            long long cur = 0;
            for (int j = i; j < n; j++) {
                cur += nums[j];
                if (cur == k) {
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
     * @param {number[]} nums
     * @param {number} k
     * @return {number}
     */
    maxSubArrayLen(nums, k) {
        const n = nums.length;
        let res = 0;
        for (let i = 0; i < n; i++) {
            let cur = 0;
            for (let j = i; j < n; j++) {
                cur += nums[j];
                if (cur === k) {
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
    public int MaxSubArrayLen(int[] nums, int k) {
        int n = nums.Length;
        int res = 0;
        for (int i = 0; i < n; i++) {
            long cur = 0;
            for (int j = i; j < n; j++) {
                cur += nums[j];
                if (cur == k) {
                    res = Math.Max(res, j - i + 1);
                }
            }
        }
        return res;
    }
}
```

```go
func maxSubArrayLen(nums []int, k int) int {
    n := len(nums)
    res := 0
    for i := 0; i < n; i++ {
        cur := 0
        for j := i; j < n; j++ {
            cur += nums[j]
            if cur == k && j-i+1 > res {
                res = j - i + 1
            }
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun maxSubArrayLen(nums: IntArray, k: Int): Int {
        val n = nums.size
        var res = 0
        for (i in 0 until n) {
            var cur = 0L
            for (j in i until n) {
                cur += nums[j]
                if (cur == k.toLong()) {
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
    func maxSubArrayLen(_ nums: [Int], _ k: Int) -> Int {
        let n = nums.count
        var res = 0
        for i in 0..<n {
            var cur = 0
            for j in i..<n {
                cur += nums[j]
                if cur == k {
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
    pub fn max_sub_array_len(nums: Vec<i32>, k: i32) -> i32 {
        let n = nums.len();
        let mut res = 0;
        for i in 0..n {
            let mut cur: i64 = 0;
            for j in i..n {
                cur += nums[j] as i64;
                if cur == k as i64 {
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
     * @param {number[]} nums
     * @param {number} k
     * @return {number}
     */
    maxSubArrayLen(nums: number[], k: number): number {
        const n = nums.length;
        let res = 0;
        for (let i = 0; i < n; i++) {
            let cur = 0;
            for (let j = i; j < n; j++) {
                cur += nums[j];
                if (cur === k) {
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

> Where $n$ is the length of the array $nums$.

---

## 2. Prefix Sum

::tabs-start

```python
class Solution:
    def maxSubArrayLen(self, nums: List[int], k: int) -> int:
        n = len(nums)
        prefix = [0] * (n + 1)
        for i in range(n):
            prefix[i + 1] = prefix[i] + nums[i]

        res = 0
        for i in range(n):
            for j in range(i + 1, n + 1):
                if prefix[j] - prefix[i] == k:
                    res = max(res, j - i)
        return res
```

```java
public class Solution {
    public int maxSubArrayLen(int[] nums, int k) {
        int n = nums.length;
        long[] prefix = new long[n + 1];
        for (int i = 0; i < n; i++) {
            prefix[i + 1] = prefix[i] + nums[i];
        }

        int res = 0;
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j <= n; j++) {
                if (prefix[j] - prefix[i] == k) {
                    res = Math.max(res, j - i);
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
    int maxSubArrayLen(vector<int>& nums, int k) {
        int n = nums.size();
        vector<long long> prefix(n + 1, 0);
        for (int i = 0; i < n; i++) {
            prefix[i + 1] = prefix[i] + nums[i];
        }

        int res = 0;
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j <= n; j++) {
                if (prefix[j] - prefix[i] == k) {
                    res = max(res, j - i);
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
     * @param {number} k
     * @return {number}
     */
    maxSubArrayLen(nums, k) {
        const n = nums.length;
        const prefix = new Array(n + 1).fill(0);
        for (let i = 0; i < n; i++) {
            prefix[i + 1] = prefix[i] + nums[i];
        }

        let res = 0;
        for (let i = 0; i < n; i++) {
            for (let j = i + 1; j <= n; j++) {
                if (prefix[j] - prefix[i] === k) {
                    res = Math.max(res, j - i);
                }
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int MaxSubArrayLen(int[] nums, int k) {
        int n = nums.Length;
        long[] prefix = new long[n + 1];
        for (int i = 0; i < n; i++) {
            prefix[i + 1] = prefix[i] + nums[i];
        }

        int res = 0;
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j <= n; j++) {
                if (prefix[j] - prefix[i] == k) {
                    res = Math.Max(res, j - i);
                }
            }
        }
        return res;
    }
}
```

```go
func maxSubArrayLen(nums []int, k int) int {
    n := len(nums)
    prefix := make([]int, n+1)
    for i := 0; i < n; i++ {
        prefix[i+1] = prefix[i] + nums[i]
    }

    res := 0
    for i := 0; i < n; i++ {
        for j := i + 1; j <= n; j++ {
            if prefix[j]-prefix[i] == k && j-i > res {
                res = j - i
            }
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun maxSubArrayLen(nums: IntArray, k: Int): Int {
        val n = nums.size
        val prefix = LongArray(n + 1)
        for (i in 0 until n) {
            prefix[i + 1] = prefix[i] + nums[i]
        }

        var res = 0
        for (i in 0 until n) {
            for (j in i + 1..n) {
                if (prefix[j] - prefix[i] == k.toLong()) {
                    res = maxOf(res, j - i)
                }
            }
        }
        return res
    }
}
```

```swift
class Solution {
    func maxSubArrayLen(_ nums: [Int], _ k: Int) -> Int {
        let n = nums.count
        var prefix = [Int](repeating: 0, count: n + 1)
        for i in 0..<n {
            prefix[i + 1] = prefix[i] + nums[i]
        }

        var res = 0
        for i in 0..<n {
            for j in (i + 1)...n {
                if prefix[j] - prefix[i] == k {
                    res = max(res, j - i)
                }
            }
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn max_sub_array_len(nums: Vec<i32>, k: i32) -> i32 {
        let n = nums.len();
        let mut prefix = vec![0i64; n + 1];
        for i in 0..n {
            prefix[i + 1] = prefix[i] + nums[i] as i64;
        }

        let mut res = 0;
        for i in 0..n {
            for j in i + 1..=n {
                if prefix[j] - prefix[i] == k as i64 {
                    res = res.max(j - i);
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
     * @param {number[]} nums
     * @param {number} k
     * @return {number}
     */
    maxSubArrayLen(nums: number[], k: number): number {
        const n = nums.length;
        const prefix: number[] = new Array(n + 1).fill(0);
        for (let i = 0; i < n; i++) {
            prefix[i + 1] = prefix[i] + nums[i];
        }

        let res = 0;
        for (let i = 0; i < n; i++) {
            for (let j = i + 1; j <= n; j++) {
                if (prefix[j] - prefix[i] === k) {
                    res = Math.max(res, j - i);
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
- Space complexity: $O(n)$

> Where $n$ is the length of the array $nums$.

---

## 3. Prefix Sum + Hash Map

::tabs-start

```python
class Solution:
    def maxSubArrayLen(self, nums: List[int], k: int) -> int:
        first = {0: -1}
        prefix = res = 0
        for i, num in enumerate(nums):
            prefix += num
            if prefix - k in first:
                res = max(res, i - first[prefix - k])
            if prefix not in first:
                first[prefix] = i
        return res
```

```java
public class Solution {
    public int maxSubArrayLen(int[] nums, int k) {
        Map<Long, Integer> first = new HashMap<>();
        first.put(0L, -1);
        long prefix = 0;
        int res = 0;
        for (int i = 0; i < nums.length; i++) {
            prefix += nums[i];
            Integer j = first.get(prefix - k);
            if (j != null) {
                res = Math.max(res, i - j);
            }
            first.putIfAbsent(prefix, i);
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    int maxSubArrayLen(vector<int>& nums, int k) {
        unordered_map<long long, int> first;
        first[0] = -1;
        long long prefix = 0;
        int res = 0;
        for (int i = 0; i < nums.size(); i++) {
            prefix += nums[i];
            auto it = first.find(prefix - k);
            if (it != first.end()) {
                res = max(res, i - it->second);
            }
            if (!first.count(prefix)) {
                first[prefix] = i;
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
     * @param {number} k
     * @return {number}
     */
    maxSubArrayLen(nums, k) {
        const first = new Map([[0, -1]]);
        let prefix = 0;
        let res = 0;
        for (let i = 0; i < nums.length; i++) {
            prefix += nums[i];
            if (first.has(prefix - k)) {
                res = Math.max(res, i - first.get(prefix - k));
            }
            if (!first.has(prefix)) {
                first.set(prefix, i);
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int MaxSubArrayLen(int[] nums, int k) {
        Dictionary<long, int> first = new Dictionary<long, int>();
        first[0] = -1;
        long prefix = 0;
        int res = 0;
        for (int i = 0; i < nums.Length; i++) {
            prefix += nums[i];
            if (first.TryGetValue(prefix - k, out int j)) {
                res = Math.Max(res, i - j);
            }
            if (!first.ContainsKey(prefix)) {
                first[prefix] = i;
            }
        }
        return res;
    }
}
```

```go
func maxSubArrayLen(nums []int, k int) int {
    first := map[int]int{0: -1}
    prefix, res := 0, 0
    for i, num := range nums {
        prefix += num
        if j, ok := first[prefix-k]; ok && i-j > res {
            res = i - j
        }
        if _, ok := first[prefix]; !ok {
            first[prefix] = i
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun maxSubArrayLen(nums: IntArray, k: Int): Int {
        val first = HashMap<Long, Int>()
        first[0L] = -1
        var prefix = 0L
        var res = 0
        for (i in nums.indices) {
            prefix += nums[i]
            val j = first[prefix - k]
            if (j != null) {
                res = maxOf(res, i - j)
            }
            if (prefix !in first) {
                first[prefix] = i
            }
        }
        return res
    }
}
```

```swift
class Solution {
    func maxSubArrayLen(_ nums: [Int], _ k: Int) -> Int {
        var first: [Int: Int] = [0: -1]
        var prefix = 0
        var res = 0
        for (i, num) in nums.enumerated() {
            prefix += num
            if let j = first[prefix - k] {
                res = max(res, i - j)
            }
            if first[prefix] == nil {
                first[prefix] = i
            }
        }
        return res
    }
}
```

```rust
use std::collections::HashMap;

impl Solution {
    pub fn max_sub_array_len(nums: Vec<i32>, k: i32) -> i32 {
        let mut first: HashMap<i64, i32> = HashMap::new();
        first.insert(0, -1);
        let mut prefix: i64 = 0;
        let mut res = 0;
        for (i, &num) in nums.iter().enumerate() {
            let i = i as i32;
            prefix += num as i64;
            if let Some(&j) = first.get(&(prefix - k as i64)) {
                res = res.max(i - j);
            }
            first.entry(prefix).or_insert(i);
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number} k
     * @return {number}
     */
    maxSubArrayLen(nums: number[], k: number): number {
        const first = new Map<number, number>([[0, -1]]);
        let prefix = 0;
        let res = 0;
        for (let i = 0; i < nums.length; i++) {
            prefix += nums[i];
            if (first.has(prefix - k)) {
                res = Math.max(res, i - (first.get(prefix - k) as number));
            }
            if (!first.has(prefix)) {
                first.set(prefix, i);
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

> Where $n$ is the length of the array $nums$.
