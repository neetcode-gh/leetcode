## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Sorting** - Ordering elements from largest to smallest to maximize sums greedily
- **Parity Properties** - Knowing that a sum is even if and only if it includes an even number of odd elements
- **Prefix Sums** - Querying the sum of the largest `c` elements in $O(1)$ time

---

## 1. Sorting + Prefix Sums (Split by Parity)

### Intuition

A subsequence of size `k` has an even sum if and only if it contains an even number of odd elements (`0, 2, 4, ...`). Because the order of elements in a subsequence does not affect its sum, choosing the largest sum for a fixed count `oddCount` of odd numbers and `evenCount = k - oddCount` of even numbers simply means taking the `oddCount` largest odd numbers and the `evenCount` largest even numbers.

If we sort the even and odd numbers separately in descending order and compute their prefix sums, we can test every valid even `oddCount` in $O(1)$ time and track the maximum total.

### Algorithm

1. Sort `nums` in descending order (or separate `nums` into even and odd arrays and sort each descending).
2. Build 64-bit prefix sum arrays `evenPrefix` and `oddPrefix`, each starting with `0`.
3. Initialize `res = -1`.
4. Loop `oddCount` from `0` to `min(k, oddLen)` in steps of `2`:
   - Let `evenCount = k - oddCount`.
   - If `evenCount <= evenLen`, update `res = max(res, oddPrefix[oddCount] + evenPrefix[evenCount])`.
5. Return `res`.

::tabs-start

```python
class Solution:
    def largestEvenSum(self, nums: List[int], k: int) -> int:
        evens = sorted((x for x in nums if x % 2 == 0), reverse=True)
        odds = sorted((x for x in nums if x % 2 == 1), reverse=True)

        even_prefix = [0]
        for x in evens:
            even_prefix.append(even_prefix[-1] + x)

        odd_prefix = [0]
        for x in odds:
            odd_prefix.append(odd_prefix[-1] + x)

        res = -1
        for odd_count in range(0, min(k, len(odds)) + 1, 2):
            even_count = k - odd_count
            if even_count <= len(evens):
                res = max(res, odd_prefix[odd_count] + even_prefix[even_count])

        return res
```

```java
public class Solution {
    public long largestEvenSum(int[] nums, int k) {
        Arrays.sort(nums);
        long[] evenPrefix = new long[nums.length + 1];
        long[] oddPrefix = new long[nums.length + 1];
        int evenLen = 0;
        int oddLen = 0;

        for (int i = nums.length - 1; i >= 0; i--) {
            int x = nums[i];
            if (x % 2 == 0) {
                evenPrefix[evenLen + 1] = evenPrefix[evenLen] + x;
                evenLen++;
            } else {
                oddPrefix[oddLen + 1] = oddPrefix[oddLen] + x;
                oddLen++;
            }
        }

        long res = -1;
        for (int oddCount = 0; oddCount <= Math.min(k, oddLen); oddCount += 2) {
            int evenCount = k - oddCount;
            if (evenCount <= evenLen) {
                res = Math.max(res, oddPrefix[oddCount] + evenPrefix[evenCount]);
            }
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    long long largestEvenSum(vector<int>& nums, int k) {
        sort(nums.rbegin(), nums.rend());
        vector<long long> evenPrefix(1, 0);
        vector<long long> oddPrefix(1, 0);

        for (int x : nums) {
            if (x % 2 == 0) {
                evenPrefix.push_back(evenPrefix.back() + x);
            } else {
                oddPrefix.push_back(oddPrefix.back() + x);
            }
        }

        long long res = -1;
        int evenLen = (int)evenPrefix.size() - 1;
        int oddLen = (int)oddPrefix.size() - 1;
        for (int oddCount = 0; oddCount <= min(k, oddLen); oddCount += 2) {
            int evenCount = k - oddCount;
            if (evenCount <= evenLen) {
                res = max(res, oddPrefix[oddCount] + evenPrefix[evenCount]);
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
    largestEvenSum(nums, k) {
        const evens = nums.filter(x => x % 2 === 0).sort((a, b) => b - a);
        const odds = nums.filter(x => x % 2 === 1).sort((a, b) => b - a);

        const evenPrefix = [0];
        for (const x of evens) {
            evenPrefix.push(evenPrefix[evenPrefix.length - 1] + x);
        }

        const oddPrefix = [0];
        for (const x of odds) {
            oddPrefix.push(oddPrefix[oddPrefix.length - 1] + x);
        }

        let res = -1;
        for (let oddCount = 0; oddCount <= Math.min(k, odds.length); oddCount += 2) {
            const evenCount = k - oddCount;
            if (evenCount <= evens.length) {
                res = Math.max(res, oddPrefix[oddCount] + evenPrefix[evenCount]);
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public long LargestEvenSum(int[] nums, int k) {
        Array.Sort(nums);
        long[] evenPrefix = new long[nums.Length + 1];
        long[] oddPrefix = new long[nums.Length + 1];
        int evenLen = 0;
        int oddLen = 0;

        for (int i = nums.Length - 1; i >= 0; i--) {
            int x = nums[i];
            if (x % 2 == 0) {
                evenPrefix[evenLen + 1] = evenPrefix[evenLen] + x;
                evenLen++;
            } else {
                oddPrefix[oddLen + 1] = oddPrefix[oddLen] + x;
                oddLen++;
            }
        }

        long res = -1;
        for (int oddCount = 0; oddCount <= Math.Min(k, oddLen); oddCount += 2) {
            int evenCount = k - oddCount;
            if (evenCount <= evenLen) {
                res = Math.Max(res, oddPrefix[oddCount] + evenPrefix[evenCount]);
            }
        }

        return res;
    }
}
```

```go
func largestEvenSum(nums []int, k int) int64 {
    sort.Sort(sort.Reverse(sort.IntSlice(nums)))
    evenPrefix := []int64{0}
    oddPrefix := []int64{0}

    for _, x := range nums {
        if x%2 == 0 {
            evenPrefix = append(evenPrefix, evenPrefix[len(evenPrefix)-1]+int64(x))
        } else {
            oddPrefix = append(oddPrefix, oddPrefix[len(oddPrefix)-1]+int64(x))
        }
    }

    res := int64(-1)
    for oddCount := 0; oddCount <= k && oddCount < len(oddPrefix); oddCount += 2 {
        evenCount := k - oddCount
        if evenCount < len(evenPrefix) {
            cur := oddPrefix[oddCount] + evenPrefix[evenCount]
            if cur > res {
                res = cur
            }
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun largestEvenSum(nums: IntArray, k: Int): Long {
        nums.sortDescending()
        val evenPrefix = LongArray(nums.size + 1)
        val oddPrefix = LongArray(nums.size + 1)
        var evenLen = 0
        var oddLen = 0

        for (x in nums) {
            if (x % 2 == 0) {
                evenPrefix[evenLen + 1] = evenPrefix[evenLen] + x
                evenLen++
            } else {
                oddPrefix[oddLen + 1] = oddPrefix[oddLen] + x
                oddLen++
            }
        }

        var res = -1L
        for (oddCount in 0..minOf(k, oddLen) step 2) {
            val evenCount = k - oddCount
            if (evenCount <= evenLen) {
                res = maxOf(res, oddPrefix[oddCount] + evenPrefix[evenCount])
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func largestEvenSum(_ nums: [Int], _ k: Int) -> Int {
        var evenPrefix = [0]
        var oddPrefix = [0]

        for x in nums.sorted(by: >) {
            if x % 2 == 0 {
                evenPrefix.append(evenPrefix.last! + x)
            } else {
                oddPrefix.append(oddPrefix.last! + x)
            }
        }

        var res = -1
        for oddCount in stride(from: 0, through: min(k, oddPrefix.count - 1), by: 2) {
            let evenCount = k - oddCount
            if evenCount < evenPrefix.count {
                res = max(res, oddPrefix[oddCount] + evenPrefix[evenCount])
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn largest_even_sum(nums: Vec<i32>, k: i32) -> i64 {
        let mut nums = nums;
        nums.sort_unstable_by(|a, b| b.cmp(a));
        let k = k as usize;
        let mut even_prefix = vec![0i64];
        let mut odd_prefix = vec![0i64];

        for x in nums {
            if x % 2 == 0 {
                even_prefix.push(even_prefix.last().unwrap() + x as i64);
            } else {
                odd_prefix.push(odd_prefix.last().unwrap() + x as i64);
            }
        }

        let mut res = -1i64;
        for odd_count in (0..=k.min(odd_prefix.len() - 1)).step_by(2) {
            let even_count = k - odd_count;
            if even_count < even_prefix.len() {
                res = res.max(odd_prefix[odd_count] + even_prefix[even_count]);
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
     * @return {number}
     */
    largestEvenSum(nums: number[], k: number): number {
        const evens = nums.filter(x => x % 2 === 0).sort((a, b) => b - a);
        const odds = nums.filter(x => x % 2 === 1).sort((a, b) => b - a);

        const evenPrefix = [0];
        for (const x of evens) {
            evenPrefix.push(evenPrefix[evenPrefix.length - 1] + x);
        }

        const oddPrefix = [0];
        for (const x of odds) {
            oddPrefix.push(oddPrefix[oddPrefix.length - 1] + x);
        }

        let res = -1;
        for (let oddCount = 0; oddCount <= Math.min(k, odds.length); oddCount += 2) {
            const evenCount = k - oddCount;
            if (evenCount <= evens.length) {
                res = Math.max(res, oddPrefix[oddCount] + evenPrefix[evenCount]);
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

> Where $n$ is the length of the `nums` array.

---

## 2. Sorting + Greedy Parity Swap

### Intuition

Start by sorting `nums` in descending order and summing the `k` largest elements. If this sum is already even, it is immediately the largest possible even sum.

If the sum is odd, we must change its parity while losing as little value as possible. Since every chosen element is greater than or equal to every unchosen element, any swap reduces (or preserves) the sum, and changing parity requires swapping at least one chosen element with an unchosen element of the opposite parity. Therefore, the optimal adjustment is always a single swap — either:
- Replace the smallest chosen **odd** number with the largest unchosen **even** number.
- Replace the smallest chosen **even** number with the largest unchosen **odd** number.

We compute both valid candidates and return the larger one, or `-1` if neither swap is possible. This avoids allocating prefix sum arrays altogether.

### Algorithm

1. Sort `nums` in descending order (or sort ascending and read from the back).
2. Sum the `k` largest elements into a 64-bit integer `total`, while tracking the smallest chosen odd (`minOdd`) and smallest chosen even (`minEven`), both initialized to `-1`.
3. If `total % 2 == 0`, return `total`.
4. Scan the remaining `n - k` elements from largest to smallest to find the largest unchosen even (`maxEven`) and largest unchosen odd (`maxOdd`), initialized to `-1`.
5. Initialize `res = -1`. If `minOdd != -1` and `maxEven != -1`, update `res = max(res, total - minOdd + maxEven)`. If `minEven != -1` and `maxOdd != -1`, update `res = max(res, total - minEven + maxOdd)`.
6. Return `res`.

::tabs-start

```python
class Solution:
    def largestEvenSum(self, nums: List[int], k: int) -> int:
        nums.sort(reverse=True)
        total = 0
        min_odd = -1
        min_even = -1

        for i in range(k):
            total += nums[i]
            if nums[i] % 2 == 1:
                min_odd = nums[i]
            else:
                min_even = nums[i]

        if total % 2 == 0:
            return total

        max_odd = -1
        max_even = -1
        for i in range(k, len(nums)):
            if nums[i] % 2 == 1 and max_odd == -1:
                max_odd = nums[i]
            elif nums[i] % 2 == 0 and max_even == -1:
                max_even = nums[i]
            if max_odd != -1 and max_even != -1:
                break

        res = -1
        if min_odd != -1 and max_even != -1:
            res = max(res, total - min_odd + max_even)
        if min_even != -1 and max_odd != -1:
            res = max(res, total - min_even + max_odd)

        return res
```

```java
public class Solution {
    public long largestEvenSum(int[] nums, int k) {
        Arrays.sort(nums);
        int n = nums.length;
        long total = 0;
        int minOdd = -1;
        int minEven = -1;

        for (int i = n - 1; i >= n - k; i--) {
            total += nums[i];
            if (nums[i] % 2 == 1) {
                minOdd = nums[i];
            } else {
                minEven = nums[i];
            }
        }

        if (total % 2 == 0) {
            return total;
        }

        int maxOdd = -1;
        int maxEven = -1;
        for (int i = n - k - 1; i >= 0; i--) {
            if (nums[i] % 2 == 1 && maxOdd == -1) {
                maxOdd = nums[i];
            } else if (nums[i] % 2 == 0 && maxEven == -1) {
                maxEven = nums[i];
            }
            if (maxOdd != -1 && maxEven != -1) {
                break;
            }
        }

        long res = -1;
        if (minOdd != -1 && maxEven != -1) {
            res = Math.max(res, total - minOdd + maxEven);
        }
        if (minEven != -1 && maxOdd != -1) {
            res = Math.max(res, total - minEven + maxOdd);
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    long long largestEvenSum(vector<int>& nums, int k) {
        sort(nums.rbegin(), nums.rend());
        long long total = 0;
        int minOdd = -1;
        int minEven = -1;

        for (int i = 0; i < k; i++) {
            total += nums[i];
            if (nums[i] % 2 == 1) {
                minOdd = nums[i];
            } else {
                minEven = nums[i];
            }
        }

        if (total % 2 == 0) {
            return total;
        }

        int maxOdd = -1;
        int maxEven = -1;
        for (int i = k; i < (int)nums.size(); i++) {
            if (nums[i] % 2 == 1 && maxOdd == -1) {
                maxOdd = nums[i];
            } else if (nums[i] % 2 == 0 && maxEven == -1) {
                maxEven = nums[i];
            }
            if (maxOdd != -1 && maxEven != -1) {
                break;
            }
        }

        long long res = -1;
        if (minOdd != -1 && maxEven != -1) {
            res = max(res, total - minOdd + maxEven);
        }
        if (minEven != -1 && maxOdd != -1) {
            res = max(res, total - minEven + maxOdd);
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
    largestEvenSum(nums, k) {
        nums.sort((a, b) => b - a);
        let total = 0;
        let minOdd = -1;
        let minEven = -1;

        for (let i = 0; i < k; i++) {
            total += nums[i];
            if (nums[i] % 2 === 1) {
                minOdd = nums[i];
            } else {
                minEven = nums[i];
            }
        }

        if (total % 2 === 0) {
            return total;
        }

        let maxOdd = -1;
        let maxEven = -1;
        for (let i = k; i < nums.length; i++) {
            if (nums[i] % 2 === 1 && maxOdd === -1) {
                maxOdd = nums[i];
            } else if (nums[i] % 2 === 0 && maxEven === -1) {
                maxEven = nums[i];
            }
            if (maxOdd !== -1 && maxEven !== -1) {
                break;
            }
        }

        let res = -1;
        if (minOdd !== -1 && maxEven !== -1) {
            res = Math.max(res, total - minOdd + maxEven);
        }
        if (minEven !== -1 && maxOdd !== -1) {
            res = Math.max(res, total - minEven + maxOdd);
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public long LargestEvenSum(int[] nums, int k) {
        Array.Sort(nums);
        int n = nums.Length;
        long total = 0;
        int minOdd = -1;
        int minEven = -1;

        for (int i = n - 1; i >= n - k; i--) {
            total += nums[i];
            if (nums[i] % 2 == 1) {
                minOdd = nums[i];
            } else {
                minEven = nums[i];
            }
        }

        if (total % 2 == 0) {
            return total;
        }

        int maxOdd = -1;
        int maxEven = -1;
        for (int i = n - k - 1; i >= 0; i--) {
            if (nums[i] % 2 == 1 && maxOdd == -1) {
                maxOdd = nums[i];
            } else if (nums[i] % 2 == 0 && maxEven == -1) {
                maxEven = nums[i];
            }
            if (maxOdd != -1 && maxEven != -1) {
                break;
            }
        }

        long res = -1;
        if (minOdd != -1 && maxEven != -1) {
            res = Math.Max(res, total - minOdd + maxEven);
        }
        if (minEven != -1 && maxOdd != -1) {
            res = Math.Max(res, total - minEven + maxOdd);
        }

        return res;
    }
}
```

```go
func largestEvenSum(nums []int, k int) int64 {
    sort.Sort(sort.Reverse(sort.IntSlice(nums)))
    var total int64
    minOdd, minEven := -1, -1

    for i := 0; i < k; i++ {
        total += int64(nums[i])
        if nums[i]%2 == 1 {
            minOdd = nums[i]
        } else {
            minEven = nums[i]
        }
    }

    if total%2 == 0 {
        return total
    }

    maxOdd, maxEven := -1, -1
    for i := k; i < len(nums); i++ {
        if nums[i]%2 == 1 && maxOdd == -1 {
            maxOdd = nums[i]
        } else if nums[i]%2 == 0 && maxEven == -1 {
            maxEven = nums[i]
        }
        if maxOdd != -1 && maxEven != -1 {
            break
        }
    }

    res := int64(-1)
    if minOdd != -1 && maxEven != -1 {
        cand := total - int64(minOdd) + int64(maxEven)
        if cand > res {
            res = cand
        }
    }
    if minEven != -1 && maxOdd != -1 {
        cand := total - int64(minEven) + int64(maxOdd)
        if cand > res {
            res = cand
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun largestEvenSum(nums: IntArray, k: Int): Long {
        nums.sortDescending()
        var total = 0L
        var minOdd = -1
        var minEven = -1

        for (i in 0 until k) {
            total += nums[i]
            if (nums[i] % 2 == 1) {
                minOdd = nums[i]
            } else {
                minEven = nums[i]
            }
        }

        if (total % 2L == 0L) {
            return total
        }

        var maxOdd = -1
        var maxEven = -1
        for (i in k until nums.size) {
            if (nums[i] % 2 == 1 && maxOdd == -1) {
                maxOdd = nums[i]
            } else if (nums[i] % 2 == 0 && maxEven == -1) {
                maxEven = nums[i]
            }
            if (maxOdd != -1 && maxEven != -1) {
                break
            }
        }

        var res = -1L
        if (minOdd != -1 && maxEven != -1) {
            res = maxOf(res, total - minOdd + maxEven)
        }
        if (minEven != -1 && maxOdd != -1) {
            res = maxOf(res, total - minEven + maxOdd)
        }

        return res
    }
}
```

```swift
class Solution {
    func largestEvenSum(_ nums: [Int], _ k: Int) -> Int {
        let sorted = nums.sorted(by: >)
        var total = 0
        var minOdd = -1
        var minEven = -1

        for i in 0..<k {
            total += sorted[i]
            if sorted[i] % 2 == 1 {
                minOdd = sorted[i]
            } else {
                minEven = sorted[i]
            }
        }

        if total % 2 == 0 {
            return total
        }

        var maxOdd = -1
        var maxEven = -1
        for i in k..<sorted.count {
            if sorted[i] % 2 == 1 && maxOdd == -1 {
                maxOdd = sorted[i]
            } else if sorted[i] % 2 == 0 && maxEven == -1 {
                maxEven = sorted[i]
            }
            if maxOdd != -1 && maxEven != -1 {
                break
            }
        }

        var res = -1
        if minOdd != -1 && maxEven != -1 {
            res = max(res, total - minOdd + maxEven)
        }
        if minEven != -1 && maxOdd != -1 {
            res = max(res, total - minEven + maxOdd)
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn largest_even_sum(nums: Vec<i32>, k: i32) -> i64 {
        let mut nums = nums;
        nums.sort_unstable_by(|a, b| b.cmp(a));
        let k = k as usize;
        let mut total: i64 = 0;
        let mut min_odd = -1;
        let mut min_even = -1;

        for i in 0..k {
            total += nums[i] as i64;
            if nums[i] % 2 == 1 {
                min_odd = nums[i];
            } else {
                min_even = nums[i];
            }
        }

        if total % 2 == 0 {
            return total;
        }

        let mut max_odd = -1;
        let mut max_even = -1;
        for i in k..nums.len() {
            if nums[i] % 2 == 1 && max_odd == -1 {
                max_odd = nums[i];
            } else if nums[i] % 2 == 0 && max_even == -1 {
                max_even = nums[i];
            }
            if max_odd != -1 && max_even != -1 {
                break;
            }
        }

        let mut res = -1i64;
        if min_odd != -1 && max_even != -1 {
            res = res.max(total - min_odd as i64 + max_even as i64);
        }
        if min_even != -1 && max_odd != -1 {
            res = res.max(total - min_even as i64 + max_odd as i64);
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
    largestEvenSum(nums: number[], k: number): number {
        nums.sort((a, b) => b - a);
        let total = 0;
        let minOdd = -1;
        let minEven = -1;

        for (let i = 0; i < k; i++) {
            total += nums[i];
            if (nums[i] % 2 === 1) {
                minOdd = nums[i];
            } else {
                minEven = nums[i];
            }
        }

        if (total % 2 === 0) {
            return total;
        }

        let maxOdd = -1;
        let maxEven = -1;
        for (let i = k; i < nums.length; i++) {
            if (nums[i] % 2 === 1 && maxOdd === -1) {
                maxOdd = nums[i];
            } else if (nums[i] % 2 === 0 && maxEven === -1) {
                maxEven = nums[i];
            }
            if (maxOdd !== -1 && maxEven !== -1) {
                break;
            }
        }

        let res = -1;
        if (minOdd !== -1 && maxEven !== -1) {
            res = Math.max(res, total - minOdd + maxEven);
        }
        if (minEven !== -1 && maxOdd !== -1) {
            res = Math.max(res, total - minEven + maxOdd);
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n)$
- Space complexity: $O(1)$ or $O(n)$ depending on the sorting algorithm.

> Where $n$ is the length of the `nums` array.

---

## Common Pitfalls

### Using `0` as a Sentinel for Missing Values

Because `0 <= nums[i]`, zero is a valid even element and `0` is a valid even sum (for example, `nums = [0, 1, 0], k = 2` has answer `0`). Always use `-1` as the sentinel for uninitialized candidate elements and the default return value rather than `0`.

### Only Trying One Parity Swap Direction

When the top-`k` sum is odd, replacing the smallest chosen odd with the largest unchosen even is not always optimal (or even possible). You must also consider replacing the smallest chosen even with the largest unchosen odd, and take the maximum of both valid swaps.

### 32-bit Integer Overflow

With `n` and `nums[i]` up to $10^5$, the sum can reach $10^{10}$, exceeding the 32-bit signed integer limit. Accumulate sums and prefix totals in 64-bit integer types (`long`, `long long`, `int64`, `i64`).
