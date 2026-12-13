## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Array Traversal** - Iterating through elements forward and backward to classify and place values
- **Stable Partitioning** - Understanding why preserving the relative order of elements differs from standard in-place quicksort partitioning
- **Two Pointers** - Using independent write indices from both ends of an output array to place elements in a single pass

---

## 1. Brute Force

### Intuition

The problem asks us to separate `nums` into three contiguous groups—elements less than `pivot`, equal to `pivot`, and greater than `pivot`—while preserving the original relative order within each group. The most direct way to guarantee stability is to collect each group in its own list as we scan `nums` from left to right, and then concatenate the three lists in order.

### Algorithm

1. Initialize three empty lists: `less`, `equal`, and `greater`.
2. Iterate through each `num` in `nums`:
   - If `num < pivot`, append `num` to `less`.
   - Else if `num == pivot`, append `num` to `equal`.
   - Otherwise, append `num` to `greater`.
3. Concatenate `less`, `equal`, and `greater` (or copy them sequentially into the result array) and return the result.

::tabs-start

```python
class Solution:
    def pivotArray(self, nums: List[int], pivot: int) -> List[int]:
        less, equal, greater = [], [], []
        for num in nums:
            if num < pivot:
                less.append(num)
            elif num == pivot:
                equal.append(num)
            else:
                greater.append(num)
        return less + equal + greater
```

```java
public class Solution {
    public int[] pivotArray(int[] nums, int pivot) {
        List<Integer> less = new ArrayList<>();
        List<Integer> equal = new ArrayList<>();
        List<Integer> greater = new ArrayList<>();
        for (int num : nums) {
            if (num < pivot) {
                less.add(num);
            } else if (num == pivot) {
                equal.add(num);
            } else {
                greater.add(num);
            }
        }

        int[] res = new int[nums.length];
        int i = 0;
        for (int num : less) {
            res[i++] = num;
        }
        for (int num : equal) {
            res[i++] = num;
        }
        for (int num : greater) {
            res[i++] = num;
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<int> pivotArray(vector<int>& nums, int pivot) {
        vector<int> less, equal, greater;
        for (int num : nums) {
            if (num < pivot) {
                less.push_back(num);
            } else if (num == pivot) {
                equal.push_back(num);
            } else {
                greater.push_back(num);
            }
        }

        less.insert(less.end(), equal.begin(), equal.end());
        less.insert(less.end(), greater.begin(), greater.end());
        return less;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number} pivot
     * @return {number[]}
     */
    pivotArray(nums, pivot) {
        const less = [];
        const equal = [];
        const greater = [];
        for (const num of nums) {
            if (num < pivot) {
                less.push(num);
            } else if (num === pivot) {
                equal.push(num);
            } else {
                greater.push(num);
            }
        }
        return [...less, ...equal, ...greater];
    }
}
```

```csharp
public class Solution {
    public int[] PivotArray(int[] nums, int pivot) {
        List<int> less = new List<int>();
        List<int> equal = new List<int>();
        List<int> greater = new List<int>();
        foreach (int num in nums) {
            if (num < pivot) {
                less.Add(num);
            } else if (num == pivot) {
                equal.Add(num);
            } else {
                greater.Add(num);
            }
        }

        less.AddRange(equal);
        less.AddRange(greater);
        return less.ToArray();
    }
}
```

```go
func pivotArray(nums []int, pivot int) []int {
    less, equal, greater := []int{}, []int{}, []int{}
    for _, num := range nums {
        if num < pivot {
            less = append(less, num)
        } else if num == pivot {
            equal = append(equal, num)
        } else {
            greater = append(greater, num)
        }
    }

    res := append(less, equal...)
    return append(res, greater...)
}
```

```kotlin
class Solution {
    fun pivotArray(nums: IntArray, pivot: Int): IntArray {
        val less = mutableListOf<Int>()
        val equal = mutableListOf<Int>()
        val greater = mutableListOf<Int>()
        for (num in nums) {
            if (num < pivot) {
                less.add(num)
            } else if (num == pivot) {
                equal.add(num)
            } else {
                greater.add(num)
            }
        }
        return (less + equal + greater).toIntArray()
    }
}
```

```swift
class Solution {
    func pivotArray(_ nums: [Int], _ pivot: Int) -> [Int] {
        var less = [Int]()
        var equal = [Int]()
        var greater = [Int]()
        for num in nums {
            if num < pivot {
                less.append(num)
            } else if num == pivot {
                equal.append(num)
            } else {
                greater.append(num)
            }
        }
        return less + equal + greater
    }
}
```

```rust
impl Solution {
    pub fn pivot_array(nums: Vec<i32>, pivot: i32) -> Vec<i32> {
        let mut less = Vec::new();
        let mut equal = Vec::new();
        let mut greater = Vec::new();
        for &num in &nums {
            if num < pivot {
                less.push(num);
            } else if num == pivot {
                equal.push(num);
            } else {
                greater.push(num);
            }
        }

        less.extend(equal);
        less.extend(greater);
        less
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number} pivot
     * @return {number[]}
     */
    pivotArray(nums: number[], pivot: number): number[] {
        const less: number[] = [];
        const equal: number[] = [];
        const greater: number[] = [];
        for (const num of nums) {
            if (num < pivot) {
                less.push(num);
            } else if (num === pivot) {
                equal.push(num);
            } else {
                greater.push(num);
            }
        }
        return [...less, ...equal, ...greater];
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the length of the array $nums$.

---

## 2. Iteration (Two Pass)

### Intuition

Instead of allocating three separate intermediate lists, we can write directly into the final result array if we know where each group begins. A first pass counts how many elements are strictly less than `pivot` and how many are equal to `pivot`, which fixes the exact starting indices for all three regions. A second pass then places each element into its region in original order.

### Algorithm

1. Initialize `lessCount = 0` and `equalCount = 0`, and scan `nums` to count elements `< pivot` and `== pivot`.
2. Allocate the output array `res` of length $n$, and set three write pointers: `i = 0`, `j = lessCount`, and `k = lessCount + equalCount`.
3. Scan `nums` a second time:
   - If `num < pivot`, place `num` at `res[i]` and increment `i`.
   - Else if `num == pivot`, place `num` at `res[j]` and increment `j`.
   - Otherwise, place `num` at `res[k]` and increment `k`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def pivotArray(self, nums: List[int], pivot: int) -> List[int]:
        lessCount = equalCount = 0
        for num in nums:
            if num < pivot:
                lessCount += 1
            elif num == pivot:
                equalCount += 1

        res = [0] * len(nums)
        i, j, k = 0, lessCount, lessCount + equalCount
        for num in nums:
            if num < pivot:
                res[i] = num
                i += 1
            elif num == pivot:
                res[j] = num
                j += 1
            else:
                res[k] = num
                k += 1
        return res
```

```java
public class Solution {
    public int[] pivotArray(int[] nums, int pivot) {
        int lessCount = 0, equalCount = 0;
        for (int num : nums) {
            if (num < pivot) {
                lessCount++;
            } else if (num == pivot) {
                equalCount++;
            }
        }

        int[] res = new int[nums.length];
        int i = 0, j = lessCount, k = lessCount + equalCount;
        for (int num : nums) {
            if (num < pivot) {
                res[i++] = num;
            } else if (num == pivot) {
                res[j++] = num;
            } else {
                res[k++] = num;
            }
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<int> pivotArray(vector<int>& nums, int pivot) {
        int lessCount = 0, equalCount = 0;
        for (int num : nums) {
            if (num < pivot) {
                lessCount++;
            } else if (num == pivot) {
                equalCount++;
            }
        }

        vector<int> res(nums.size());
        int i = 0, j = lessCount, k = lessCount + equalCount;
        for (int num : nums) {
            if (num < pivot) {
                res[i++] = num;
            } else if (num == pivot) {
                res[j++] = num;
            } else {
                res[k++] = num;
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
     * @param {number} pivot
     * @return {number[]}
     */
    pivotArray(nums, pivot) {
        let lessCount = 0;
        let equalCount = 0;
        for (const num of nums) {
            if (num < pivot) {
                lessCount++;
            } else if (num === pivot) {
                equalCount++;
            }
        }

        const res = new Array(nums.length);
        let i = 0;
        let j = lessCount;
        let k = lessCount + equalCount;
        for (const num of nums) {
            if (num < pivot) {
                res[i++] = num;
            } else if (num === pivot) {
                res[j++] = num;
            } else {
                res[k++] = num;
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int[] PivotArray(int[] nums, int pivot) {
        int lessCount = 0, equalCount = 0;
        foreach (int num in nums) {
            if (num < pivot) {
                lessCount++;
            } else if (num == pivot) {
                equalCount++;
            }
        }

        int[] res = new int[nums.Length];
        int i = 0, j = lessCount, k = lessCount + equalCount;
        foreach (int num in nums) {
            if (num < pivot) {
                res[i++] = num;
            } else if (num == pivot) {
                res[j++] = num;
            } else {
                res[k++] = num;
            }
        }
        return res;
    }
}
```

```go
func pivotArray(nums []int, pivot int) []int {
    lessCount, equalCount := 0, 0
    for _, num := range nums {
        if num < pivot {
            lessCount++
        } else if num == pivot {
            equalCount++
        }
    }

    res := make([]int, len(nums))
    i, j, k := 0, lessCount, lessCount+equalCount
    for _, num := range nums {
        if num < pivot {
            res[i] = num
            i++
        } else if num == pivot {
            res[j] = num
            j++
        } else {
            res[k] = num
            k++
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun pivotArray(nums: IntArray, pivot: Int): IntArray {
        var lessCount = 0
        var equalCount = 0
        for (num in nums) {
            if (num < pivot) {
                lessCount++
            } else if (num == pivot) {
                equalCount++
            }
        }

        val res = IntArray(nums.size)
        var i = 0
        var j = lessCount
        var k = lessCount + equalCount
        for (num in nums) {
            if (num < pivot) {
                res[i++] = num
            } else if (num == pivot) {
                res[j++] = num
            } else {
                res[k++] = num
            }
        }
        return res
    }
}
```

```swift
class Solution {
    func pivotArray(_ nums: [Int], _ pivot: Int) -> [Int] {
        var lessCount = 0
        var equalCount = 0
        for num in nums {
            if num < pivot {
                lessCount += 1
            } else if num == pivot {
                equalCount += 1
            }
        }

        var res = [Int](repeating: 0, count: nums.count)
        var i = 0
        var j = lessCount
        var k = lessCount + equalCount
        for num in nums {
            if num < pivot {
                res[i] = num
                i += 1
            } else if num == pivot {
                res[j] = num
                j += 1
            } else {
                res[k] = num
                k += 1
            }
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn pivot_array(nums: Vec<i32>, pivot: i32) -> Vec<i32> {
        let less_count = nums.iter().filter(|&&x| x < pivot).count();
        let equal_count = nums.iter().filter(|&&x| x == pivot).count();

        let mut res = vec![0; nums.len()];
        let (mut i, mut j, mut k) = (0, less_count, less_count + equal_count);
        for &num in &nums {
            if num < pivot {
                res[i] = num;
                i += 1;
            } else if num == pivot {
                res[j] = num;
                j += 1;
            } else {
                res[k] = num;
                k += 1;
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
     * @param {number} pivot
     * @return {number[]}
     */
    pivotArray(nums: number[], pivot: number): number[] {
        let lessCount = 0;
        let equalCount = 0;
        for (const num of nums) {
            if (num < pivot) {
                lessCount++;
            } else if (num === pivot) {
                equalCount++;
            }
        }

        const res: number[] = new Array(nums.length);
        let i = 0;
        let j = lessCount;
        let k = lessCount + equalCount;
        for (const num of nums) {
            if (num < pivot) {
                res[i++] = num;
            } else if (num === pivot) {
                res[j++] = num;
            } else {
                res[k++] = num;
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$ for the output array.

> Where $n$ is the length of the array $nums$.

---

## 3. Two Pointers

### Intuition

We can eliminate the counting pass by pre-filling the result array with `pivot` and writing the smaller and larger elements inward from opposite ends. Elements less than `pivot` are scanned left-to-right and written from index `0` onward, preserving their order. To preserve the order of elements greater than `pivot` while writing from index `n - 1` backward, we simultaneously scan `nums` from right to left; any untouched slots in the middle remain `pivot`.

### Algorithm

1. Let `n = len(nums)`. Initialize `res` of length `n` filled with `pivot`, and set write pointers `l = 0` and `r = n - 1`.
2. Loop `i` from `0` to `n - 1`, letting `j = n - 1 - i`:
   - If `nums[i] < pivot`, assign `res[l] = nums[i]` and increment `l`.
   - If `nums[j] > pivot`, assign `res[r] = nums[j]` and decrement `r`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def pivotArray(self, nums: List[int], pivot: int) -> List[int]:
        n = len(nums)
        res = [pivot] * n
        l, r = 0, n - 1
        for i in range(n):
            j = n - 1 - i
            if nums[i] < pivot:
                res[l] = nums[i]
                l += 1
            if nums[j] > pivot:
                res[r] = nums[j]
                r -= 1
        return res
```

```java
public class Solution {
    public int[] pivotArray(int[] nums, int pivot) {
        int n = nums.length;
        int[] res = new int[n];
        Arrays.fill(res, pivot);
        int l = 0, r = n - 1;
        for (int i = 0; i < n; i++) {
            int j = n - 1 - i;
            if (nums[i] < pivot) {
                res[l++] = nums[i];
            }
            if (nums[j] > pivot) {
                res[r--] = nums[j];
            }
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<int> pivotArray(vector<int>& nums, int pivot) {
        int n = nums.size();
        vector<int> res(n, pivot);
        int l = 0, r = n - 1;
        for (int i = 0; i < n; i++) {
            int j = n - 1 - i;
            if (nums[i] < pivot) {
                res[l++] = nums[i];
            }
            if (nums[j] > pivot) {
                res[r--] = nums[j];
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
     * @param {number} pivot
     * @return {number[]}
     */
    pivotArray(nums, pivot) {
        const n = nums.length;
        const res = new Array(n).fill(pivot);
        let l = 0;
        let r = n - 1;
        for (let i = 0; i < n; i++) {
            const j = n - 1 - i;
            if (nums[i] < pivot) {
                res[l++] = nums[i];
            }
            if (nums[j] > pivot) {
                res[r--] = nums[j];
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int[] PivotArray(int[] nums, int pivot) {
        int n = nums.Length;
        int[] res = new int[n];
        Array.Fill(res, pivot);
        int l = 0, r = n - 1;
        for (int i = 0; i < n; i++) {
            int j = n - 1 - i;
            if (nums[i] < pivot) {
                res[l++] = nums[i];
            }
            if (nums[j] > pivot) {
                res[r--] = nums[j];
            }
        }
        return res;
    }
}
```

```go
func pivotArray(nums []int, pivot int) []int {
    n := len(nums)
    res := make([]int, n)
    for i := range res {
        res[i] = pivot
    }
    l, r := 0, n-1
    for i := 0; i < n; i++ {
        j := n - 1 - i
        if nums[i] < pivot {
            res[l] = nums[i]
            l++
        }
        if nums[j] > pivot {
            res[r] = nums[j]
            r--
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun pivotArray(nums: IntArray, pivot: Int): IntArray {
        val n = nums.size
        val res = IntArray(n) { pivot }
        var l = 0
        var r = n - 1
        for (i in 0 until n) {
            val j = n - 1 - i
            if (nums[i] < pivot) {
                res[l++] = nums[i]
            }
            if (nums[j] > pivot) {
                res[r--] = nums[j]
            }
        }
        return res
    }
}
```

```swift
class Solution {
    func pivotArray(_ nums: [Int], _ pivot: Int) -> [Int] {
        let n = nums.count
        var res = [Int](repeating: pivot, count: n)
        var l = 0
        var r = n - 1
        for i in 0..<n {
            let j = n - 1 - i
            if nums[i] < pivot {
                res[l] = nums[i]
                l += 1
            }
            if nums[j] > pivot {
                res[r] = nums[j]
                r -= 1
            }
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn pivot_array(nums: Vec<i32>, pivot: i32) -> Vec<i32> {
        let n = nums.len();
        let mut res = vec![pivot; n];
        let mut l = 0;
        let mut r = n;
        for i in 0..n {
            let j = n - 1 - i;
            if nums[i] < pivot {
                res[l] = nums[i];
                l += 1;
            }
            if nums[j] > pivot {
                r -= 1;
                res[r] = nums[j];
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
     * @param {number} pivot
     * @return {number[]}
     */
    pivotArray(nums: number[], pivot: number): number[] {
        const n = nums.length;
        const res: number[] = new Array(n).fill(pivot);
        let l = 0;
        let r = n - 1;
        for (let i = 0; i < n; i++) {
            const j = n - 1 - i;
            if (nums[i] < pivot) {
                res[l++] = nums[i];
            }
            if (nums[j] > pivot) {
                res[r--] = nums[j];
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$ for the output array.

> Where $n$ is the length of the array $nums$.

---

## Common Pitfalls

### Using In-Place Three-Way Partitioning

Applying quicksort's in-place Dutch National Flag partition groups elements around `pivot`, but swapping destroys the original relative order of elements less than or greater than `pivot`. Because the problem requires stability within both groups, use an output array (or separate buckets) rather than in-place swaps.

### Filling Greater Elements Left-to-Right from the Back

In the two-pointer approach, writing `nums[i] > pivot` to `res[r]` while iterating `i` from `0` to `n - 1` reverses the greater-than group. Always scan from the right (`j = n - 1 - i`) when placing greater elements backward from `r = n - 1`.

### Leaving Middle Slots Uninitialized

When only `< pivot` and `> pivot` elements are written explicitly in the two-pointer pass, the remaining middle indices `[l, r]` belong to `pivot`. Pre-fill `res` with `pivot` (or explicitly fill indices `l` through `r` afterward) so they do not stay at default zero values.
