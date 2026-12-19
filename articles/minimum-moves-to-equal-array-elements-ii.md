## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Sorting** - Putting the array in order so the middle element is easy to find
- **Median** - The middle value of a sorted array, and why it minimizes the total absolute distance
- **Quickselect** - Finding the k-th smallest element without fully sorting the array

---

## 1. Brute Force (Try Every Target)

### Intuition

Every move changes one element by `1`, so making an element equal to a target `t` costs exactly `|num - t|` moves, and the total cost for a target is the sum of these distances. The best target is always one of the values already in the array, so we can try each element as the target, compute the total cost, and keep the smallest.

This checks `n` targets and each check scans `n` elements, which is too slow for `n` up to `10^5`.

### Algorithm

1. Initialize `res` to a very large value.
2. For each element `target` in `nums`:
    - Compute `cost`, the sum of `|num - target|` over all `num` in `nums`, using a 64-bit integer.
    - Update `res = min(res, cost)`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def minMoves2(self, nums: List[int]) -> int:
        res = float("inf")

        for target in nums:
            cost = 0
            for num in nums:
                cost += abs(num - target)
            res = min(res, cost)

        return res
```

```java
public class Solution {
    public int minMoves2(int[] nums) {
        long res = Long.MAX_VALUE;

        for (int target : nums) {
            long cost = 0;
            for (int num : nums) {
                cost += Math.abs((long) num - target);
            }
            res = Math.min(res, cost);
        }

        return (int) res;
    }
}
```

```cpp
class Solution {
public:
    int minMoves2(vector<int>& nums) {
        long long res = LLONG_MAX;

        for (int target : nums) {
            long long cost = 0;
            for (int num : nums) {
                cost += llabs((long long)num - target);
            }
            res = min(res, cost);
        }

        return (int)res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    minMoves2(nums) {
        let res = Infinity;

        for (const target of nums) {
            let cost = 0;
            for (const num of nums) {
                cost += Math.abs(num - target);
            }
            res = Math.min(res, cost);
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int MinMoves2(int[] nums) {
        long res = long.MaxValue;

        foreach (int target in nums) {
            long cost = 0;
            foreach (int num in nums) {
                cost += Math.Abs((long)num - target);
            }
            res = Math.Min(res, cost);
        }

        return (int)res;
    }
}
```

```go
func minMoves2(nums []int) int {
    res := math.MaxInt64

    for _, target := range nums {
        cost := 0
        for _, num := range nums {
            diff := num - target
            if diff < 0 {
                diff = -diff
            }
            cost += diff
        }
        if cost < res {
            res = cost
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun minMoves2(nums: IntArray): Int {
        var res = Long.MAX_VALUE

        for (target in nums) {
            var cost = 0L
            for (num in nums) {
                cost += Math.abs(num.toLong() - target)
            }
            res = minOf(res, cost)
        }

        return res.toInt()
    }
}
```

```swift
class Solution {
    func minMoves2(_ nums: [Int]) -> Int {
        var res = Int.max

        for target in nums {
            var cost = 0
            for num in nums {
                cost += abs(num - target)
            }
            res = min(res, cost)
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn min_moves2(nums: Vec<i32>) -> i32 {
        let mut res = i64::MAX;

        for &target in &nums {
            let mut cost: i64 = 0;
            for &num in &nums {
                cost += (num as i64 - target as i64).abs();
            }
            res = res.min(cost);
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
    minMoves2(nums: number[]): number {
        let res = Infinity;

        for (const target of nums) {
            let cost = 0;
            for (const num of nums) {
                cost += Math.abs(num - target);
            }
            res = Math.min(res, cost);
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^2)$
- Space complexity: $O(1)$

> Where $n$ is the length of `nums`.

---

## 2. Sorting (Median)

### Intuition

The total distance $\sum |num - t|$ is smallest when `t` is a median of the array. To see why, sort the array and pair the smallest element with the largest, the second smallest with the second largest, and so on. For any pair `(a, b)` with `a <= b`, any target between them costs exactly `b - a`, while a target outside costs more. The median lies between every such pair, so it is optimal for all pairs at once.

So we sort `nums`, take the middle element, and add up the distances to it. For `[1, 10, 2, 9]`, the sorted array is `[1, 2, 9, 10]`, the middle element is `9` at index `2`, and the cost is `8 + 7 + 0 + 1 = 16`. Using the other middle element `2` also gives `1 + 0 + 7 + 8 = 16`.

### Algorithm

1. Sort `nums`.
2. Let `median = nums[n / 2]`.
3. Sum `|num - median|` over every `num` in `nums`.
4. Return the sum.

::tabs-start

```python
class Solution:
    def minMoves2(self, nums: List[int]) -> int:
        nums.sort()
        median = nums[len(nums) // 2]
        return sum(abs(num - median) for num in nums)
```

```java
public class Solution {
    public int minMoves2(int[] nums) {
        Arrays.sort(nums);
        long median = nums[nums.length / 2];
        long res = 0;

        for (int num : nums) {
            res += Math.abs(num - median);
        }

        return (int) res;
    }
}
```

```cpp
class Solution {
public:
    int minMoves2(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        long long median = nums[nums.size() / 2];
        long long res = 0;

        for (int num : nums) {
            res += llabs(num - median);
        }

        return (int)res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    minMoves2(nums) {
        nums.sort((a, b) => a - b);
        const median = nums[Math.floor(nums.length / 2)];
        let res = 0;

        for (const num of nums) {
            res += Math.abs(num - median);
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int MinMoves2(int[] nums) {
        Array.Sort(nums);
        long median = nums[nums.Length / 2];
        long res = 0;

        foreach (int num in nums) {
            res += Math.Abs(num - median);
        }

        return (int)res;
    }
}
```

```go
func minMoves2(nums []int) int {
    sort.Ints(nums)
    median := nums[len(nums)/2]
    res := 0

    for _, num := range nums {
        diff := num - median
        if diff < 0 {
            diff = -diff
        }
        res += diff
    }

    return res
}
```

```kotlin
class Solution {
    fun minMoves2(nums: IntArray): Int {
        nums.sort()
        val median = nums[nums.size / 2].toLong()
        var res = 0L

        for (num in nums) {
            res += Math.abs(num - median)
        }

        return res.toInt()
    }
}
```

```swift
class Solution {
    func minMoves2(_ nums: [Int]) -> Int {
        let sorted = nums.sorted()
        let median = sorted[sorted.count / 2]
        var res = 0

        for num in sorted {
            res += abs(num - median)
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn min_moves2(mut nums: Vec<i32>) -> i32 {
        nums.sort_unstable();
        let median = nums[nums.len() / 2] as i64;
        let res: i64 = nums.iter().map(|&num| (num as i64 - median).abs()).sum();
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
    minMoves2(nums: number[]): number {
        nums.sort((a, b) => a - b);
        const median = nums[Math.floor(nums.length / 2)];
        let res = 0;

        for (const num of nums) {
            res += Math.abs(num - median);
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n)$
- Space complexity: $O(1)$ or $O(n)$ depending on the sorting algorithm.

> Where $n$ is the length of `nums`.

---

## 3. Quickselect

### Intuition

We only need the median value, not the whole sorted array. Quickselect finds the element that would sit at index `n / 2` after sorting, in $O(n)$ time on average. Pick a pivot and partition the range into three parts: values smaller than the pivot, equal to it, and larger. If index `k = n / 2` falls in the middle part, the pivot is the median. Otherwise we continue in the left or right part only, discarding the rest.

Splitting out the values equal to the pivot keeps the algorithm fast when the array has many duplicates. Once we have the median, a single pass adds up the distances.

### Algorithm

1. Set `k = n / 2`, `lo = 0` and `hi = n - 1`.
2. While `lo < hi`:
    - Pick `pivot = nums[(lo + hi) / 2]`.
    - Partition `nums[lo..hi]` into `< pivot`, `== pivot` and `> pivot`, with the equal block at indices `lt` to `gt`.
    - If `k < lt`, set `hi = lt - 1`. If `k > gt`, set `lo = gt + 1`. Otherwise stop.
3. Let `median = nums[k]`.
4. Sum `|num - median|` over every `num` in `nums`, and return the sum.

::tabs-start

```python
class Solution:
    def minMoves2(self, nums: List[int]) -> int:
        k = len(nums) // 2
        lo, hi = 0, len(nums) - 1

        while lo < hi:
            pivot = nums[(lo + hi) // 2]
            lt, i, gt = lo, lo, hi
            while i <= gt:
                if nums[i] < pivot:
                    nums[lt], nums[i] = nums[i], nums[lt]
                    lt += 1
                    i += 1
                elif nums[i] > pivot:
                    nums[i], nums[gt] = nums[gt], nums[i]
                    gt -= 1
                else:
                    i += 1

            if k < lt:
                hi = lt - 1
            elif k > gt:
                lo = gt + 1
            else:
                break

        median = nums[k]
        return sum(abs(num - median) for num in nums)
```

```java
public class Solution {
    public int minMoves2(int[] nums) {
        int k = nums.length / 2;
        int lo = 0, hi = nums.length - 1;

        while (lo < hi) {
            int pivot = nums[(lo + hi) / 2];
            int lt = lo, i = lo, gt = hi;
            while (i <= gt) {
                if (nums[i] < pivot) {
                    int tmp = nums[lt];
                    nums[lt] = nums[i];
                    nums[i] = tmp;
                    lt++;
                    i++;
                } else if (nums[i] > pivot) {
                    int tmp = nums[i];
                    nums[i] = nums[gt];
                    nums[gt] = tmp;
                    gt--;
                } else {
                    i++;
                }
            }

            if (k < lt) {
                hi = lt - 1;
            } else if (k > gt) {
                lo = gt + 1;
            } else {
                break;
            }
        }

        long median = nums[k];
        long res = 0;
        for (int num : nums) {
            res += Math.abs(num - median);
        }

        return (int) res;
    }
}
```

```cpp
class Solution {
public:
    int minMoves2(vector<int>& nums) {
        int k = nums.size() / 2;
        int lo = 0, hi = nums.size() - 1;

        while (lo < hi) {
            int pivot = nums[(lo + hi) / 2];
            int lt = lo, i = lo, gt = hi;
            while (i <= gt) {
                if (nums[i] < pivot) {
                    swap(nums[lt], nums[i]);
                    lt++;
                    i++;
                } else if (nums[i] > pivot) {
                    swap(nums[i], nums[gt]);
                    gt--;
                } else {
                    i++;
                }
            }

            if (k < lt) {
                hi = lt - 1;
            } else if (k > gt) {
                lo = gt + 1;
            } else {
                break;
            }
        }

        long long median = nums[k];
        long long res = 0;
        for (int num : nums) {
            res += llabs(num - median);
        }

        return (int)res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    minMoves2(nums) {
        const k = Math.floor(nums.length / 2);
        let lo = 0, hi = nums.length - 1;

        while (lo < hi) {
            const pivot = nums[Math.floor((lo + hi) / 2)];
            let lt = lo, i = lo, gt = hi;
            while (i <= gt) {
                if (nums[i] < pivot) {
                    [nums[lt], nums[i]] = [nums[i], nums[lt]];
                    lt++;
                    i++;
                } else if (nums[i] > pivot) {
                    [nums[i], nums[gt]] = [nums[gt], nums[i]];
                    gt--;
                } else {
                    i++;
                }
            }

            if (k < lt) {
                hi = lt - 1;
            } else if (k > gt) {
                lo = gt + 1;
            } else {
                break;
            }
        }

        const median = nums[k];
        let res = 0;
        for (const num of nums) {
            res += Math.abs(num - median);
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int MinMoves2(int[] nums) {
        int k = nums.Length / 2;
        int lo = 0, hi = nums.Length - 1;

        while (lo < hi) {
            int pivot = nums[(lo + hi) / 2];
            int lt = lo, i = lo, gt = hi;
            while (i <= gt) {
                if (nums[i] < pivot) {
                    (nums[lt], nums[i]) = (nums[i], nums[lt]);
                    lt++;
                    i++;
                } else if (nums[i] > pivot) {
                    (nums[i], nums[gt]) = (nums[gt], nums[i]);
                    gt--;
                } else {
                    i++;
                }
            }

            if (k < lt) {
                hi = lt - 1;
            } else if (k > gt) {
                lo = gt + 1;
            } else {
                break;
            }
        }

        long median = nums[k];
        long res = 0;
        foreach (int num in nums) {
            res += Math.Abs(num - median);
        }

        return (int)res;
    }
}
```

```go
func minMoves2(nums []int) int {
    k := len(nums) / 2
    lo, hi := 0, len(nums)-1

    for lo < hi {
        pivot := nums[(lo+hi)/2]
        lt, i, gt := lo, lo, hi
        for i <= gt {
            if nums[i] < pivot {
                nums[lt], nums[i] = nums[i], nums[lt]
                lt++
                i++
            } else if nums[i] > pivot {
                nums[i], nums[gt] = nums[gt], nums[i]
                gt--
            } else {
                i++
            }
        }

        if k < lt {
            hi = lt - 1
        } else if k > gt {
            lo = gt + 1
        } else {
            break
        }
    }

    median := nums[k]
    res := 0
    for _, num := range nums {
        diff := num - median
        if diff < 0 {
            diff = -diff
        }
        res += diff
    }

    return res
}
```

```kotlin
class Solution {
    fun minMoves2(nums: IntArray): Int {
        val k = nums.size / 2
        var lo = 0
        var hi = nums.size - 1

        while (lo < hi) {
            val pivot = nums[(lo + hi) / 2]
            var lt = lo
            var i = lo
            var gt = hi
            while (i <= gt) {
                if (nums[i] < pivot) {
                    val tmp = nums[lt]
                    nums[lt] = nums[i]
                    nums[i] = tmp
                    lt++
                    i++
                } else if (nums[i] > pivot) {
                    val tmp = nums[i]
                    nums[i] = nums[gt]
                    nums[gt] = tmp
                    gt--
                } else {
                    i++
                }
            }

            if (k < lt) {
                hi = lt - 1
            } else if (k > gt) {
                lo = gt + 1
            } else {
                break
            }
        }

        val median = nums[k].toLong()
        var res = 0L
        for (num in nums) {
            res += Math.abs(num - median)
        }

        return res.toInt()
    }
}
```

```swift
class Solution {
    func minMoves2(_ nums: [Int]) -> Int {
        var nums = nums
        let k = nums.count / 2
        var lo = 0
        var hi = nums.count - 1

        while lo < hi {
            let pivot = nums[(lo + hi) / 2]
            var lt = lo
            var i = lo
            var gt = hi
            while i <= gt {
                if nums[i] < pivot {
                    nums.swapAt(lt, i)
                    lt += 1
                    i += 1
                } else if nums[i] > pivot {
                    nums.swapAt(i, gt)
                    gt -= 1
                } else {
                    i += 1
                }
            }

            if k < lt {
                hi = lt - 1
            } else if k > gt {
                lo = gt + 1
            } else {
                break
            }
        }

        let median = nums[k]
        var res = 0
        for num in nums {
            res += abs(num - median)
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn min_moves2(mut nums: Vec<i32>) -> i32 {
        let k = (nums.len() / 2) as i32;
        let mut lo = 0i32;
        let mut hi = nums.len() as i32 - 1;

        while lo < hi {
            let pivot = nums[((lo + hi) / 2) as usize];
            let (mut lt, mut i, mut gt) = (lo, lo, hi);
            while i <= gt {
                if nums[i as usize] < pivot {
                    nums.swap(lt as usize, i as usize);
                    lt += 1;
                    i += 1;
                } else if nums[i as usize] > pivot {
                    nums.swap(i as usize, gt as usize);
                    gt -= 1;
                } else {
                    i += 1;
                }
            }

            if k < lt {
                hi = lt - 1;
            } else if k > gt {
                lo = gt + 1;
            } else {
                break;
            }
        }

        let median = nums[k as usize] as i64;
        let res: i64 = nums.iter().map(|&num| (num as i64 - median).abs()).sum();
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
    minMoves2(nums: number[]): number {
        const k = Math.floor(nums.length / 2);
        let lo = 0, hi = nums.length - 1;

        while (lo < hi) {
            const pivot = nums[Math.floor((lo + hi) / 2)];
            let lt = lo, i = lo, gt = hi;
            while (i <= gt) {
                if (nums[i] < pivot) {
                    [nums[lt], nums[i]] = [nums[i], nums[lt]];
                    lt++;
                    i++;
                } else if (nums[i] > pivot) {
                    [nums[i], nums[gt]] = [nums[gt], nums[i]];
                    gt--;
                } else {
                    i++;
                }
            }

            if (k < lt) {
                hi = lt - 1;
            } else if (k > gt) {
                lo = gt + 1;
            } else {
                break;
            }
        }

        const median = nums[k];
        let res = 0;
        for (const num of nums) {
            res += Math.abs(num - median);
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$ on average, $O(n^2)$ in the worst case
- Space complexity: $O(1)$

> Where $n$ is the length of `nums`.

---

## Common Pitfalls

### Integer Overflow in the Total

Values range from `-10^9` to `10^9`, so a single difference reaches at most `2 * 10^9`, which still fits in a signed 32-bit integer, and the answer itself fits as well. But the brute force also totals the cost of targets far from the median, and those sums can reach about `2 * 10^14`. Accumulate them in a 64-bit type.

### Using the Mean Instead of the Median

The mean minimizes the sum of squared distances, not the sum of absolute distances. For `[1, 2, 3, 102]` the mean is `27`, which costs `150` moves, while the median `3` costs only `102`. A single huge outlier drags the mean far from where most elements sit, while the median ignores it.

### Worrying About Even-Length Arrays

When `n` is even there are two middle elements, and any value between them (including both) gives the same minimum cost. Picking `nums[n / 2]` is enough, so there is no need to average the two.
