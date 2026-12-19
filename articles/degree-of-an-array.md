## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Hash Maps** - Counting how often each value appears and remembering where it first appeared
- **Arrays & Subarrays** - A subarray is a contiguous slice, and its length is `right - left + 1`

---

## 1. Frequency Count and Scanning for Each Candidate

### Intuition

The degree is the highest frequency of any value. A subarray that has the same degree must contain every copy of at least one value whose frequency equals the degree, because otherwise that value would appear fewer times. So the answer is the shortest span that covers all copies of one of these most frequent values.

That span starts at the first occurrence of the value and ends at its last occurrence, and nothing is gained by going wider. So we count the frequencies, find the degree, and for each value that reaches it, scan from the left to find its first index and from the right to find its last index. The smallest span is the answer.

### Algorithm

1. Count how many times each value appears in `nums`, and let `degree` be the largest count.
2. Set `res = n`.
3. For each value `v` whose count equals `degree`:
    - Move `left` from the start of the array until `nums[left] == v`.
    - Move `right` from the end of the array until `nums[right] == v`.
    - Update `res = min(res, right - left + 1)`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def findShortestSubArray(self, nums: List[int]) -> int:
        count = {}
        for x in nums:
            count[x] = count.get(x, 0) + 1

        degree = max(count.values())
        n = len(nums)
        res = n

        for val, c in count.items():
            if c != degree:
                continue
            left = 0
            while nums[left] != val:
                left += 1
            right = n - 1
            while nums[right] != val:
                right -= 1
            res = min(res, right - left + 1)

        return res
```

```java
public class Solution {
    public int findShortestSubArray(int[] nums) {
        Map<Integer, Integer> count = new HashMap<>();
        int degree = 0;
        for (int x : nums) {
            count.put(x, count.getOrDefault(x, 0) + 1);
            degree = Math.max(degree, count.get(x));
        }

        int n = nums.length;
        int res = n;

        for (Map.Entry<Integer, Integer> entry : count.entrySet()) {
            if (entry.getValue() != degree) {
                continue;
            }
            int val = entry.getKey();
            int left = 0;
            while (nums[left] != val) {
                left++;
            }
            int right = n - 1;
            while (nums[right] != val) {
                right--;
            }
            res = Math.min(res, right - left + 1);
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int findShortestSubArray(vector<int>& nums) {
        unordered_map<int, int> count;
        int degree = 0;
        for (int x : nums) {
            count[x]++;
            degree = max(degree, count[x]);
        }

        int n = nums.size();
        int res = n;

        for (auto& [val, c] : count) {
            if (c != degree) {
                continue;
            }
            int left = 0;
            while (nums[left] != val) {
                left++;
            }
            int right = n - 1;
            while (nums[right] != val) {
                right--;
            }
            res = min(res, right - left + 1);
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    findShortestSubArray(nums) {
        const count = new Map();
        let degree = 0;
        for (const x of nums) {
            const c = (count.get(x) || 0) + 1;
            count.set(x, c);
            degree = Math.max(degree, c);
        }

        const n = nums.length;
        let res = n;

        for (const [val, c] of count) {
            if (c !== degree) {
                continue;
            }
            let left = 0;
            while (nums[left] !== val) {
                left++;
            }
            let right = n - 1;
            while (nums[right] !== val) {
                right--;
            }
            res = Math.min(res, right - left + 1);
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int FindShortestSubArray(int[] nums) {
        Dictionary<int, int> count = new Dictionary<int, int>();
        int degree = 0;
        foreach (int x in nums) {
            count[x] = count.GetValueOrDefault(x, 0) + 1;
            degree = Math.Max(degree, count[x]);
        }

        int n = nums.Length;
        int res = n;

        foreach (var entry in count) {
            if (entry.Value != degree) {
                continue;
            }
            int val = entry.Key;
            int left = 0;
            while (nums[left] != val) {
                left++;
            }
            int right = n - 1;
            while (nums[right] != val) {
                right--;
            }
            res = Math.Min(res, right - left + 1);
        }

        return res;
    }
}
```

```go
func findShortestSubArray(nums []int) int {
    count := make(map[int]int)
    degree := 0
    for _, x := range nums {
        count[x]++
        if count[x] > degree {
            degree = count[x]
        }
    }

    n := len(nums)
    res := n

    for val, c := range count {
        if c != degree {
            continue
        }
        left := 0
        for nums[left] != val {
            left++
        }
        right := n - 1
        for nums[right] != val {
            right--
        }
        if right-left+1 < res {
            res = right - left + 1
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun findShortestSubArray(nums: IntArray): Int {
        val count = HashMap<Int, Int>()
        var degree = 0
        for (x in nums) {
            val c = (count[x] ?: 0) + 1
            count[x] = c
            degree = maxOf(degree, c)
        }

        val n = nums.size
        var res = n

        for ((v, c) in count) {
            if (c != degree) {
                continue
            }
            var left = 0
            while (nums[left] != v) {
                left++
            }
            var right = n - 1
            while (nums[right] != v) {
                right--
            }
            res = minOf(res, right - left + 1)
        }

        return res
    }
}
```

```swift
class Solution {
    func findShortestSubArray(_ nums: [Int]) -> Int {
        var count = [Int: Int]()
        var degree = 0
        for x in nums {
            count[x, default: 0] += 1
            degree = max(degree, count[x]!)
        }

        let n = nums.count
        var res = n

        for (val, c) in count {
            if c != degree {
                continue
            }
            var left = 0
            while nums[left] != val {
                left += 1
            }
            var right = n - 1
            while nums[right] != val {
                right -= 1
            }
            res = min(res, right - left + 1)
        }

        return res
    }
}
```

```rust
use std::collections::HashMap;

impl Solution {
    pub fn find_shortest_sub_array(nums: Vec<i32>) -> i32 {
        let mut count: HashMap<i32, i32> = HashMap::new();
        let mut degree = 0;
        for &x in &nums {
            let c = count.entry(x).or_insert(0);
            *c += 1;
            degree = degree.max(*c);
        }

        let n = nums.len();
        let mut res = n;

        for (&val, &c) in &count {
            if c != degree {
                continue;
            }
            let mut left = 0;
            while nums[left] != val {
                left += 1;
            }
            let mut right = n - 1;
            while nums[right] != val {
                right -= 1;
            }
            res = res.min(right - left + 1);
        }

        res as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    findShortestSubArray(nums: number[]): number {
        const count = new Map<number, number>();
        let degree = 0;
        for (const x of nums) {
            const c = (count.get(x) || 0) + 1;
            count.set(x, c);
            degree = Math.max(degree, c);
        }

        const n = nums.length;
        let res = n;

        for (const [val, c] of count) {
            if (c !== degree) {
                continue;
            }
            let left = 0;
            while (nums[left] !== val) {
                left++;
            }
            let right = n - 1;
            while (nums[right] !== val) {
                right--;
            }
            res = Math.min(res, right - left + 1);
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot d)$
- Space complexity: $O(d)$

> Where $n$ is the length of `nums` and $d$ is the number of distinct values in `nums`.

---

## 2. Hash Maps (One Pass)

### Intuition

We do not need a second scan to find where a value starts. As we walk through the array, we record the index of the first time each value is seen. The span for a value that currently ends at index `i` is `i - first[x] + 1`, and we already know its running count.

So after updating the count of `x`, we compare it with the best degree seen so far. A higher count means a new degree, and the answer resets to the current span. An equal count means another value ties the degree, and we keep the shorter of the two spans. A smaller count changes nothing. Because the span is checked every time a count changes, the span for each value is measured at its final occurrence when it matters.

### Algorithm

1. Create two hash maps, `first` for the first index of each value and `count` for its frequency. Set `degree = 0` and `res = 0`.
2. For each index `i` with value `x`:
    - If `x` is not in `first`, set `first[x] = i`.
    - Increase `count[x]` by `1`.
    - Let `length = i - first[x] + 1`.
    - If `count[x] > degree`, set `degree = count[x]` and `res = length`.
    - Otherwise, if `count[x] == degree`, set `res = min(res, length)`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def findShortestSubArray(self, nums: List[int]) -> int:
        first = {}
        count = {}
        degree = 0
        res = 0

        for i, x in enumerate(nums):
            if x not in first:
                first[x] = i
            count[x] = count.get(x, 0) + 1
            length = i - first[x] + 1

            if count[x] > degree:
                degree = count[x]
                res = length
            elif count[x] == degree:
                res = min(res, length)

        return res
```

```java
public class Solution {
    public int findShortestSubArray(int[] nums) {
        Map<Integer, Integer> first = new HashMap<>();
        Map<Integer, Integer> count = new HashMap<>();
        int degree = 0;
        int res = 0;

        for (int i = 0; i < nums.length; i++) {
            int x = nums[i];
            first.putIfAbsent(x, i);
            count.put(x, count.getOrDefault(x, 0) + 1);
            int length = i - first.get(x) + 1;

            if (count.get(x) > degree) {
                degree = count.get(x);
                res = length;
            } else if (count.get(x) == degree) {
                res = Math.min(res, length);
            }
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int findShortestSubArray(vector<int>& nums) {
        unordered_map<int, int> first, count;
        int degree = 0;
        int res = 0;

        for (int i = 0; i < (int)nums.size(); i++) {
            int x = nums[i];
            if (!first.count(x)) {
                first[x] = i;
            }
            count[x]++;
            int length = i - first[x] + 1;

            if (count[x] > degree) {
                degree = count[x];
                res = length;
            } else if (count[x] == degree) {
                res = min(res, length);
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
     * @return {number}
     */
    findShortestSubArray(nums) {
        const first = new Map();
        const count = new Map();
        let degree = 0;
        let res = 0;

        for (let i = 0; i < nums.length; i++) {
            const x = nums[i];
            if (!first.has(x)) {
                first.set(x, i);
            }
            const c = (count.get(x) || 0) + 1;
            count.set(x, c);
            const length = i - first.get(x) + 1;

            if (c > degree) {
                degree = c;
                res = length;
            } else if (c === degree) {
                res = Math.min(res, length);
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int FindShortestSubArray(int[] nums) {
        Dictionary<int, int> first = new Dictionary<int, int>();
        Dictionary<int, int> count = new Dictionary<int, int>();
        int degree = 0;
        int res = 0;

        for (int i = 0; i < nums.Length; i++) {
            int x = nums[i];
            if (!first.ContainsKey(x)) {
                first[x] = i;
            }
            count[x] = count.GetValueOrDefault(x, 0) + 1;
            int length = i - first[x] + 1;

            if (count[x] > degree) {
                degree = count[x];
                res = length;
            } else if (count[x] == degree) {
                res = Math.Min(res, length);
            }
        }

        return res;
    }
}
```

```go
func findShortestSubArray(nums []int) int {
    first := make(map[int]int)
    count := make(map[int]int)
    degree := 0
    res := 0

    for i, x := range nums {
        if _, ok := first[x]; !ok {
            first[x] = i
        }
        count[x]++
        length := i - first[x] + 1

        if count[x] > degree {
            degree = count[x]
            res = length
        } else if count[x] == degree && length < res {
            res = length
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun findShortestSubArray(nums: IntArray): Int {
        val first = HashMap<Int, Int>()
        val count = HashMap<Int, Int>()
        var degree = 0
        var res = 0

        for (i in nums.indices) {
            val x = nums[i]
            first.putIfAbsent(x, i)
            val c = (count[x] ?: 0) + 1
            count[x] = c
            val length = i - first[x]!! + 1

            if (c > degree) {
                degree = c
                res = length
            } else if (c == degree) {
                res = minOf(res, length)
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func findShortestSubArray(_ nums: [Int]) -> Int {
        var first = [Int: Int]()
        var count = [Int: Int]()
        var degree = 0
        var res = 0

        for i in 0..<nums.count {
            let x = nums[i]
            if first[x] == nil {
                first[x] = i
            }
            count[x, default: 0] += 1
            let c = count[x]!
            let length = i - first[x]! + 1

            if c > degree {
                degree = c
                res = length
            } else if c == degree {
                res = min(res, length)
            }
        }

        return res
    }
}
```

```rust
use std::collections::HashMap;

impl Solution {
    pub fn find_shortest_sub_array(nums: Vec<i32>) -> i32 {
        let mut first: HashMap<i32, usize> = HashMap::new();
        let mut count: HashMap<i32, usize> = HashMap::new();
        let mut degree = 0;
        let mut res = 0;

        for (i, &x) in nums.iter().enumerate() {
            first.entry(x).or_insert(i);
            let c = count.entry(x).or_insert(0);
            *c += 1;
            let c = *c;
            let length = i - first[&x] + 1;

            if c > degree {
                degree = c;
                res = length;
            } else if c == degree {
                res = res.min(length);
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
     * @return {number}
     */
    findShortestSubArray(nums: number[]): number {
        const first = new Map<number, number>();
        const count = new Map<number, number>();
        let degree = 0;
        let res = 0;

        for (let i = 0; i < nums.length; i++) {
            const x = nums[i];
            if (!first.has(x)) {
                first.set(x, i);
            }
            const c = (count.get(x) || 0) + 1;
            count.set(x, c);
            const length = i - first.get(x)! + 1;

            if (c > degree) {
                degree = c;
                res = length;
            } else if (c === degree) {
                res = Math.min(res, length);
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

> Where $n$ is the length of `nums`.

---

## Common Pitfalls

### Measuring the Whole Array Instead of One Value's Span

The answer is not the length of the array and not simply the degree. Each value has its own span from its first to its last occurrence, and the answer is the smallest span among the values that reach the degree. In `[4,7,7,4,2]`, both `4` and `7` have degree `2`, but their spans are `4` and `2`.

### Ignoring Ties for the Maximum Frequency

Several values can share the highest frequency, and the shortest span may belong to any of them. Keeping only the first value that reaches the degree gives the wrong answer for inputs like `[1,2,1,3,3]`: `1` reaches degree `2` first with a span of `3`, but `3` ties it later with a span of `2`. When a count equals the current degree, compare the spans and keep the shorter one.

### Resetting the Answer Too Late

When a value pushes the degree higher, the spans of all earlier candidates no longer matter, since they belong to a lower degree. The answer must be replaced by the new value's span, not combined with the old minimum through `min`.
