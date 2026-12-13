## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Fixed-Size Sliding Window** - Shifting a contiguous window of length `k` across an array in linear time
- **Hash Maps** - Tracking element frequencies and maintaining distinct key counts during window updates
- **Frequency Arrays** - Using direct array indexing instead of hashing when values lie in a bounded integer range

---

## 1. Sliding Window (Hash Map)

### Intuition

Consecutive windows of length `k` overlap in `k - 1` elements: moving from `[i - k, i - 1]` to `[i - k + 1, i]` only removes `nums[i - k]` and adds `nums[i]`. Instead of rebuilding a set for every subarray in $O(k)$ time, we maintain a hash map `freq` storing the count of each value currently inside the window.

When a value enters the window, we increment its count. When a value leaves the window, we decrement its count and erase the key if its frequency drops to `0`. That way, the number of keys currently in `freq` always equals the exact number of distinct values in the active window.

### Algorithm

1. Initialize an empty hash map `freq` and a result array `res` of length `n - k + 1`.
2. Iterate `i` from `0` to `n - 1`:
    - Increment `freq[nums[i]]`.
    - If `i >= k`:
        - Decrement `freq[nums[i - k]]`.
        - If `freq[nums[i - k]]` becomes `0`, remove `nums[i - k]` from `freq`.
    - If `i >= k - 1`, store the current size of `freq` at `res[i - k + 1]`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def distinctNumbers(self, nums: List[int], k: int) -> List[int]:
        freq = {}
        res = []

        for i, val in enumerate(nums):
            freq[val] = freq.get(val, 0) + 1

            if i >= k:
                left_val = nums[i - k]
                freq[left_val] -= 1
                if freq[left_val] == 0:
                    del freq[left_val]

            if i >= k - 1:
                res.append(len(freq))

        return res
```

```java
class Solution {
    public int[] distinctNumbers(int[] nums, int k) {
        Map<Integer, Integer> freq = new HashMap<>();
        int[] res = new int[nums.length - k + 1];

        for (int i = 0; i < nums.length; i++) {
            freq.put(nums[i], freq.getOrDefault(nums[i], 0) + 1);

            if (i >= k) {
                int leftVal = nums[i - k];
                int updated = freq.get(leftVal) - 1;
                if (updated == 0) {
                    freq.remove(leftVal);
                } else {
                    freq.put(leftVal, updated);
                }
            }

            if (i >= k - 1) {
                res[i - k + 1] = freq.size();
            }
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<int> distinctNumbers(vector<int>& nums, int k) {
        unordered_map<int, int> freq;
        int n = nums.size();
        vector<int> res;
        res.reserve(n - k + 1);

        for (int i = 0; i < n; i++) {
            freq[nums[i]]++;

            if (i >= k) {
                int leftVal = nums[i - k];
                if (--freq[leftVal] == 0) {
                    freq.erase(leftVal);
                }
            }

            if (i >= k - 1) {
                res.push_back(freq.size());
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
     * @return {number[]}
     */
    distinctNumbers(nums, k) {
        const freq = new Map();
        const res = new Array(nums.length - k + 1);

        for (let i = 0; i < nums.length; i++) {
            freq.set(nums[i], (freq.get(nums[i]) || 0) + 1);

            if (i >= k) {
                const leftVal = nums[i - k];
                const updated = freq.get(leftVal) - 1;
                if (updated === 0) {
                    freq.delete(leftVal);
                } else {
                    freq.set(leftVal, updated);
                }
            }

            if (i >= k - 1) {
                res[i - k + 1] = freq.size;
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int[] DistinctNumbers(int[] nums, int k) {
        var freq = new Dictionary<int, int>();
        int[] res = new int[nums.Length - k + 1];

        for (int i = 0; i < nums.Length; i++) {
            freq[nums[i]] = freq.GetValueOrDefault(nums[i], 0) + 1;

            if (i >= k) {
                int leftVal = nums[i - k];
                freq[leftVal]--;
                if (freq[leftVal] == 0) {
                    freq.Remove(leftVal);
                }
            }

            if (i >= k - 1) {
                res[i - k + 1] = freq.Count;
            }
        }

        return res;
    }
}
```

```go
func distinctNumbers(nums []int, k int) []int {
    freq := make(map[int]int)
    res := make([]int, 0, len(nums)-k+1)

    for i, val := range nums {
        freq[val]++

        if i >= k {
            leftVal := nums[i-k]
            freq[leftVal]--
            if freq[leftVal] == 0 {
                delete(freq, leftVal)
            }
        }

        if i >= k-1 {
            res = append(res, len(freq))
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun distinctNumbers(nums: IntArray, k: Int): IntArray {
        val freq = HashMap<Int, Int>()
        val res = IntArray(nums.size - k + 1)

        for (i in nums.indices) {
            freq[nums[i]] = (freq[nums[i]] ?: 0) + 1

            if (i >= k) {
                val leftVal = nums[i - k]
                val updated = freq[leftVal]!! - 1
                if (updated == 0) {
                    freq.remove(leftVal)
                } else {
                    freq[leftVal] = updated
                }
            }

            if (i >= k - 1) {
                res[i - k + 1] = freq.size
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func distinctNumbers(_ nums: [Int], _ k: Int) -> [Int] {
        var freq = [Int: Int]()
        var res = [Int]()
        res.reserveCapacity(nums.count - k + 1)

        for i in nums.indices {
            freq[nums[i], default: 0] += 1

            if i >= k {
                let leftVal = nums[i - k]
                if let current = freq[leftVal] {
                    if current == 1 {
                        freq.removeValue(forKey: leftVal)
                    } else {
                        freq[leftVal] = current - 1
                    }
                }
            }

            if i >= k - 1 {
                res.append(freq.count)
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn distinct_numbers(nums: Vec<i32>, k: i32) -> Vec<i32> {
        let k = k as usize;
        let mut freq: HashMap<i32, i32> = HashMap::new();
        let mut res = Vec::with_capacity(nums.len() - k + 1);

        for i in 0..nums.len() {
            *freq.entry(nums[i]).or_insert(0) += 1;

            if i >= k {
                let left_val = nums[i - k];
                if let Some(c) = freq.get_mut(&left_val) {
                    *c -= 1;
                    if *c == 0 {
                        freq.remove(&left_val);
                    }
                }
            }

            if i + 1 >= k {
                res.push(freq.len() as i32);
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
     * @param {number} k
     * @return {number[]}
     */
    distinctNumbers(nums: number[], k: number): number[] {
        const freq = new Map<number, number>();
        const res: number[] = new Array(nums.length - k + 1);

        for (let i = 0; i < nums.length; i++) {
            freq.set(nums[i], (freq.get(nums[i]) || 0) + 1);

            if (i >= k) {
                const leftVal = nums[i - k];
                const updated = freq.get(leftVal)! - 1;
                if (updated === 0) {
                    freq.delete(leftVal);
                } else {
                    freq.set(leftVal, updated);
                }
            }

            if (i >= k - 1) {
                res[i - k + 1] = freq.size;
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity:
    - $O(k)$ auxiliary space for the hash map.
    - $O(n - k + 1)$ space for the output array.

> Where $n$ is the length of `nums` and $k$ is the window size.

---

## 2. Sliding Window (Frequency Array)

### Intuition

Since every value in `nums` satisfies `1 <= nums[i] <= 100000`, we can replace the hash map with a flat integer array `freq` of size `maxVal + 1`. We track the number of distinct elements in the current window with a single integer `distinct`: increment it whenever a value's count rises from `0` to `1`, and decrement it whenever a departing value's count drops from `1` to `0`. This removes all hashing overhead and runs with strict $O(1)$ worst-case updates per step.

### Algorithm

1. Find `maxVal`, the maximum element in `nums`, and allocate an integer array `freq` of size `maxVal + 1` filled with `0`.
2. Initialize `distinct = 0` and a result array `res` of length `n - k + 1`.
3. For each index `i` from `0` to `n - 1`:
    - If `freq[nums[i]] == 0`, increment `distinct`. Increment `freq[nums[i]]`.
    - If `i >= k`:
        - Decrement `freq[nums[i - k]]`.
        - If `freq[nums[i - k]] == 0`, decrement `distinct`.
    - If `i >= k - 1`, set `res[i - k + 1] = distinct`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def distinctNumbers(self, nums: List[int], k: int) -> List[int]:
        max_val = max(nums)
        freq = [0] * (max_val + 1)
        res = []
        distinct = 0

        for i, val in enumerate(nums):
            if freq[val] == 0:
                distinct += 1
            freq[val] += 1

            if i >= k:
                left_val = nums[i - k]
                freq[left_val] -= 1
                if freq[left_val] == 0:
                    distinct -= 1

            if i >= k - 1:
                res.append(distinct)

        return res
```

```java
class Solution {
    public int[] distinctNumbers(int[] nums, int k) {
        int maxVal = 0;
        for (int val : nums) {
            if (val > maxVal) {
                maxVal = val;
            }
        }

        int[] freq = new int[maxVal + 1];
        int[] res = new int[nums.length - k + 1];
        int distinct = 0;

        for (int i = 0; i < nums.length; i++) {
            if (freq[nums[i]]++ == 0) {
                distinct++;
            }
            if (i >= k && --freq[nums[i - k]] == 0) {
                distinct--;
            }
            if (i >= k - 1) {
                res[i - k + 1] = distinct;
            }
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<int> distinctNumbers(vector<int>& nums, int k) {
        int maxVal = *max_element(nums.begin(), nums.end());
        vector<int> freq(maxVal + 1, 0);
        int n = nums.size();
        vector<int> res;
        res.reserve(n - k + 1);
        int distinct = 0;

        for (int i = 0; i < n; i++) {
            if (freq[nums[i]]++ == 0) {
                distinct++;
            }
            if (i >= k && --freq[nums[i - k]] == 0) {
                distinct--;
            }
            if (i >= k - 1) {
                res.push_back(distinct);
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
     * @return {number[]}
     */
    distinctNumbers(nums, k) {
        let maxVal = 0;
        for (const val of nums) {
            if (val > maxVal) {
                maxVal = val;
            }
        }

        const freq = new Int32Array(maxVal + 1);
        const res = new Array(nums.length - k + 1);
        let distinct = 0;

        for (let i = 0; i < nums.length; i++) {
            if (freq[nums[i]]++ === 0) {
                distinct++;
            }
            if (i >= k && --freq[nums[i - k]] === 0) {
                distinct--;
            }
            if (i >= k - 1) {
                res[i - k + 1] = distinct;
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int[] DistinctNumbers(int[] nums, int k) {
        int maxVal = 0;
        foreach (int val in nums) {
            if (val > maxVal) {
                maxVal = val;
            }
        }

        int[] freq = new int[maxVal + 1];
        int[] res = new int[nums.Length - k + 1];
        int distinct = 0;

        for (int i = 0; i < nums.Length; i++) {
            if (freq[nums[i]]++ == 0) {
                distinct++;
            }
            if (i >= k && --freq[nums[i - k]] == 0) {
                distinct--;
            }
            if (i >= k - 1) {
                res[i - k + 1] = distinct;
            }
        }

        return res;
    }
}
```

```go
func distinctNumbers(nums []int, k int) []int {
    maxVal := 0
    for _, val := range nums {
        if val > maxVal {
            maxVal = val
        }
    }

    freq := make([]int, maxVal+1)
    res := make([]int, 0, len(nums)-k+1)
    distinct := 0

    for i, val := range nums {
        if freq[val] == 0 {
            distinct++
        }
        freq[val]++

        if i >= k {
            leftVal := nums[i-k]
            freq[leftVal]--
            if freq[leftVal] == 0 {
                distinct--
            }
        }

        if i >= k-1 {
            res = append(res, distinct)
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun distinctNumbers(nums: IntArray, k: Int): IntArray {
        var maxVal = 0
        for (valNum in nums) {
            if (valNum > maxVal) {
                maxVal = valNum
            }
        }

        val freq = IntArray(maxVal + 1)
        val res = IntArray(nums.size - k + 1)
        var distinct = 0

        for (i in nums.indices) {
            if (freq[nums[i]]++ == 0) {
                distinct++
            }
            if (i >= k && --freq[nums[i - k]] == 0) {
                distinct--
            }
            if (i >= k - 1) {
                res[i - k + 1] = distinct
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func distinctNumbers(_ nums: [Int], _ k: Int) -> [Int] {
        var maxVal = 0
        for val in nums {
            if val > maxVal {
                maxVal = val
            }
        }

        var freq = [Int](repeating: 0, count: maxVal + 1)
        var res = [Int]()
        res.reserveCapacity(nums.count - k + 1)
        var distinct = 0

        for i in nums.indices {
            if freq[nums[i]] == 0 {
                distinct += 1
            }
            freq[nums[i]] += 1

            if i >= k {
                let leftVal = nums[i - k]
                freq[leftVal] -= 1
                if freq[leftVal] == 0 {
                    distinct -= 1
                }
            }

            if i >= k - 1 {
                res.append(distinct)
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn distinct_numbers(nums: Vec<i32>, k: i32) -> Vec<i32> {
        let k = k as usize;
        let max_val = *nums.iter().max().unwrap() as usize;
        let mut freq = vec![0; max_val + 1];
        let mut res = Vec::with_capacity(nums.len() - k + 1);
        let mut distinct = 0;

        for i in 0..nums.len() {
            let val = nums[i] as usize;
            if freq[val] == 0 {
                distinct += 1;
            }
            freq[val] += 1;

            if i >= k {
                let left_val = nums[i - k] as usize;
                freq[left_val] -= 1;
                if freq[left_val] == 0 {
                    distinct -= 1;
                }
            }

            if i + 1 >= k {
                res.push(distinct);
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
     * @param {number} k
     * @return {number[]}
     */
    distinctNumbers(nums: number[], k: number): number[] {
        let maxVal = 0;
        for (const val of nums) {
            if (val > maxVal) {
                maxVal = val;
            }
        }

        const freq = new Int32Array(maxVal + 1);
        const res: number[] = new Array(nums.length - k + 1);
        let distinct = 0;

        for (let i = 0; i < nums.length; i++) {
            if (freq[nums[i]]++ === 0) {
                distinct++;
            }
            if (i >= k && --freq[nums[i - k]] === 0) {
                distinct--;
            }
            if (i >= k - 1) {
                res[i - k + 1] = distinct;
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n + m)$
- Space complexity:
    - $O(m)$ auxiliary space for the frequency array.
    - $O(n - k + 1)$ space for the output array.

> Where $n$ is the length of `nums` and $m$ is the maximum value in `nums`.

---

## Common Pitfalls

### Using a Hash Set Instead of a Frequency Map

A hash set cannot distinguish between a value that appears once in the current window and one that appears multiple times. Removing `nums[i - k]` from a set when another copy of that value is still inside the window causes the distinct count to be undercounted. Always store element frequencies so you only remove a value when its count drops to `0`.

### Off-by-One Window Boundaries

The first complete window ends at index `k - 1`, and the first element that falls out of the window does so when `i == k` (evicting `nums[i - k]`). Recording results starting at `i >= k` misses the very first window, while evicting starting at `i >= k - 1` shrinks every window to length `k - 1`.

### Unsigned Underflow in Rust When Checking `i >= k - 1`

When `k` is a `usize` in Rust, writing `i >= k - 1` works only because `k >= 1`, whereas writing `i + 1 >= k` is safer and avoids potential unsigned subtraction issues if a window size could ever be `0`. Similarly, avoid spreading large arrays into `Math.max(...nums)` in JavaScript or TypeScript, as `100000` arguments can exceed the call stack limit.
