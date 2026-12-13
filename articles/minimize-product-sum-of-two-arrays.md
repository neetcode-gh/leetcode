## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Greedy Algorithms** - Understanding the exchange argument (Rearrangement Inequality) for pairing elements
- **Sorting** - Ordering both arrays so opposite extremes can be paired together
- **Counting Sort & Two Pointers** - Exploiting a small bounded value range to avoid comparison sorting

---

## 1. Sorting

### Intuition

To minimize the sum of pairwise products, we should pair the smallest elements of `nums1` with the largest elements of `nums2`. By an exchange argument (the Rearrangement Inequality), if any two pairs `(a1, b1)` and `(a2, b2)` satisfy `a1 < a2` and `b1 < b2`, swapping them changes the sum by `(a1 * b2 + a2 * b1) - (a1 * b1 + a2 * b2) = -(a2 - a1) * (b2 - b1) < 0`, strictly decreasing the total.

Sorting `nums1` in ascending order and `nums2` in descending order (or sorting both ascending and pairing opposite ends) produces the optimal pairing in a single pass.

### Algorithm

1. Sort `nums1` in ascending order and `nums2` in ascending order.
2. Initialize `res = 0`.
3. For each index `i` from `0` to `n - 1`, add `nums1[i] * nums2[n - 1 - i]` to `res`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def minProductSum(self, nums1: List[int], nums2: List[int]) -> int:
        nums1.sort()
        nums2.sort(reverse=True)

        res = 0
        for a, b in zip(nums1, nums2):
            res += a * b

        return res
```

```java
public class Solution {
    public int minProductSum(int[] nums1, int[] nums2) {
        Arrays.sort(nums1);
        Arrays.sort(nums2);

        int res = 0;
        int n = nums1.length;
        for (int i = 0; i < n; i++) {
            res += nums1[i] * nums2[n - 1 - i];
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int minProductSum(vector<int>& nums1, vector<int>& nums2) {
        sort(nums1.begin(), nums1.end());
        sort(nums2.rbegin(), nums2.rend());

        int res = 0;
        for (int i = 0; i < (int)nums1.size(); i++) {
            res += nums1[i] * nums2[i];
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
    minProductSum(nums1, nums2) {
        nums1.sort((a, b) => a - b);
        nums2.sort((a, b) => b - a);

        let res = 0;
        for (let i = 0; i < nums1.length; i++) {
            res += nums1[i] * nums2[i];
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int MinProductSum(int[] nums1, int[] nums2) {
        Array.Sort(nums1);
        Array.Sort(nums2);

        int res = 0;
        int n = nums1.Length;
        for (int i = 0; i < n; i++) {
            res += nums1[i] * nums2[n - 1 - i];
        }

        return res;
    }
}
```

```go
func minProductSum(nums1 []int, nums2 []int) int {
    sort.Ints(nums1)
    sort.Ints(nums2)

    res := 0
    n := len(nums1)
    for i := 0; i < n; i++ {
        res += nums1[i] * nums2[n-1-i]
    }

    return res
}
```

```kotlin
class Solution {
    fun minProductSum(nums1: IntArray, nums2: IntArray): Int {
        nums1.sort()
        nums2.sort()

        var res = 0
        val n = nums1.size
        for (i in 0 until n) {
            res += nums1[i] * nums2[n - 1 - i]
        }

        return res
    }
}
```

```swift
class Solution {
    func minProductSum(_ nums1: [Int], _ nums2: [Int]) -> Int {
        let a = nums1.sorted()
        let b = nums2.sorted(by: >)

        var res = 0
        for i in a.indices {
            res += a[i] * b[i]
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn min_product_sum(nums1: Vec<i32>, nums2: Vec<i32>) -> i32 {
        let mut nums1 = nums1;
        let mut nums2 = nums2;
        nums1.sort_unstable();
        nums2.sort_unstable();

        nums1
            .iter()
            .zip(nums2.iter().rev())
            .map(|(a, b)| a * b)
            .sum()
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
    minProductSum(nums1: number[], nums2: number[]): number {
        nums1.sort((a, b) => a - b);
        nums2.sort((a, b) => b - a);

        let res = 0;
        for (let i = 0; i < nums1.length; i++) {
            res += nums1[i] * nums2[i];
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n)$
- Space complexity: $O(1)$ or $O(n)$ depending on the sorting algorithm.

> Where $n$ is the length of the input arrays.

---

## 2. Counting Sort + Two Pointers

### Intuition

Notice from the constraints that every value in both arrays lies in the small fixed range `[1, 100]`. Instead of running an $O(n \log n)$ comparison sort, we can count the frequency of each value from `1` to `100` in two fixed-size frequency arrays `count1` and `count2`.

Then we sweep `p1` forward from `1` to `100` (smallest remaining value in `nums1`) and `p2` backward from `100` to `1` (largest remaining value in `nums2`). Whenever both have non-zero counts, we can pair `take = min(count1[p1], count2[p2])` copies at once, adding `take * p1 * p2` to the result in a single step.

### Algorithm

1. Create two frequency arrays `count1` and `count2` of length `101`, initialized to `0`.
2. Count occurrences of each element in `nums1` and `nums2`.
3. Initialize `p1 = 1`, `p2 = 100`, and `res = 0`.
4. While `p1 <= 100` and `p2 >= 1`:
   - Advance `p1` while `p1 <= 100` and `count1[p1] == 0`.
   - Decrement `p2` while `p2 >= 1` and `count2[p2] == 0`.
   - If `p1 > 100` or `p2 < 1`, break.
   - Let `take = min(count1[p1], count2[p2])`.
   - Add `take * p1 * p2` to `res`, and subtract `take` from both `count1[p1]` and `count2[p2]`.
5. Return `res`.

::tabs-start

```python
class Solution:
    def minProductSum(self, nums1: List[int], nums2: List[int]) -> int:
        count1 = [0] * 101
        count2 = [0] * 101

        for x in nums1:
            count1[x] += 1
        for x in nums2:
            count2[x] += 1

        p1, p2 = 1, 100
        res = 0

        while p1 <= 100 and p2 >= 1:
            while p1 <= 100 and count1[p1] == 0:
                p1 += 1
            while p2 >= 1 and count2[p2] == 0:
                p2 -= 1
            if p1 > 100 or p2 < 1:
                break

            take = min(count1[p1], count2[p2])
            res += take * p1 * p2
            count1[p1] -= take
            count2[p2] -= take

        return res
```

```java
public class Solution {
    public int minProductSum(int[] nums1, int[] nums2) {
        int[] count1 = new int[101];
        int[] count2 = new int[101];

        for (int x : nums1) {
            count1[x]++;
        }
        for (int x : nums2) {
            count2[x]++;
        }

        int p1 = 1;
        int p2 = 100;
        int res = 0;

        while (p1 <= 100 && p2 >= 1) {
            while (p1 <= 100 && count1[p1] == 0) {
                p1++;
            }
            while (p2 >= 1 && count2[p2] == 0) {
                p2--;
            }
            if (p1 > 100 || p2 < 1) {
                break;
            }

            int take = Math.min(count1[p1], count2[p2]);
            res += take * p1 * p2;
            count1[p1] -= take;
            count2[p2] -= take;
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int minProductSum(vector<int>& nums1, vector<int>& nums2) {
        int count1[101] = {0};
        int count2[101] = {0};

        for (int x : nums1) {
            count1[x]++;
        }
        for (int x : nums2) {
            count2[x]++;
        }

        int p1 = 1;
        int p2 = 100;
        int res = 0;

        while (p1 <= 100 && p2 >= 1) {
            while (p1 <= 100 && count1[p1] == 0) {
                p1++;
            }
            while (p2 >= 1 && count2[p2] == 0) {
                p2--;
            }
            if (p1 > 100 || p2 < 1) {
                break;
            }

            int take = min(count1[p1], count2[p2]);
            res += take * p1 * p2;
            count1[p1] -= take;
            count2[p2] -= take;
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
    minProductSum(nums1, nums2) {
        const count1 = new Array(101).fill(0);
        const count2 = new Array(101).fill(0);

        for (const x of nums1) {
            count1[x]++;
        }
        for (const x of nums2) {
            count2[x]++;
        }

        let p1 = 1;
        let p2 = 100;
        let res = 0;

        while (p1 <= 100 && p2 >= 1) {
            while (p1 <= 100 && count1[p1] === 0) {
                p1++;
            }
            while (p2 >= 1 && count2[p2] === 0) {
                p2--;
            }
            if (p1 > 100 || p2 < 1) {
                break;
            }

            const take = Math.min(count1[p1], count2[p2]);
            res += take * p1 * p2;
            count1[p1] -= take;
            count2[p2] -= take;
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int MinProductSum(int[] nums1, int[] nums2) {
        int[] count1 = new int[101];
        int[] count2 = new int[101];

        foreach (int x in nums1) {
            count1[x]++;
        }
        foreach (int x in nums2) {
            count2[x]++;
        }

        int p1 = 1;
        int p2 = 100;
        int res = 0;

        while (p1 <= 100 && p2 >= 1) {
            while (p1 <= 100 && count1[p1] == 0) {
                p1++;
            }
            while (p2 >= 1 && count2[p2] == 0) {
                p2--;
            }
            if (p1 > 100 || p2 < 1) {
                break;
            }

            int take = Math.Min(count1[p1], count2[p2]);
            res += take * p1 * p2;
            count1[p1] -= take;
            count2[p2] -= take;
        }

        return res;
    }
}
```

```go
func minProductSum(nums1 []int, nums2 []int) int {
    var count1 [101]int
    var count2 [101]int

    for _, x := range nums1 {
        count1[x]++
    }
    for _, x := range nums2 {
        count2[x]++
    }

    p1, p2 := 1, 100
    res := 0

    for p1 <= 100 && p2 >= 1 {
        for p1 <= 100 && count1[p1] == 0 {
            p1++
        }
        for p2 >= 1 && count2[p2] == 0 {
            p2--
        }
        if p1 > 100 || p2 < 1 {
            break
        }

        take := count1[p1]
        if count2[p2] < take {
            take = count2[p2]
        }
        res += take * p1 * p2
        count1[p1] -= take
        count2[p2] -= take
    }

    return res
}
```

```kotlin
class Solution {
    fun minProductSum(nums1: IntArray, nums2: IntArray): Int {
        val count1 = IntArray(101)
        val count2 = IntArray(101)

        for (x in nums1) {
            count1[x]++
        }
        for (x in nums2) {
            count2[x]++
        }

        var p1 = 1
        var p2 = 100
        var res = 0

        while (p1 <= 100 && p2 >= 1) {
            while (p1 <= 100 && count1[p1] == 0) {
                p1++
            }
            while (p2 >= 1 && count2[p2] == 0) {
                p2--
            }
            if (p1 > 100 || p2 < 1) {
                break
            }

            val take = minOf(count1[p1], count2[p2])
            res += take * p1 * p2
            count1[p1] -= take
            count2[p2] -= take
        }

        return res
    }
}
```

```swift
class Solution {
    func minProductSum(_ nums1: [Int], _ nums2: [Int]) -> Int {
        var count1 = Array(repeating: 0, count: 101)
        var count2 = Array(repeating: 0, count: 101)

        for x in nums1 {
            count1[x] += 1
        }
        for x in nums2 {
            count2[x] += 1
        }

        var p1 = 1
        var p2 = 100
        var res = 0

        while p1 <= 100 && p2 >= 1 {
            while p1 <= 100 && count1[p1] == 0 {
                p1 += 1
            }
            while p2 >= 1 && count2[p2] == 0 {
                p2 -= 1
            }
            if p1 > 100 || p2 < 1 {
                break
            }

            let take = min(count1[p1], count2[p2])
            res += take * p1 * p2
            count1[p1] -= take
            count2[p2] -= take
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn min_product_sum(nums1: Vec<i32>, nums2: Vec<i32>) -> i32 {
        let mut count1 = [0i32; 101];
        let mut count2 = [0i32; 101];

        for x in nums1 {
            count1[x as usize] += 1;
        }
        for x in nums2 {
            count2[x as usize] += 1;
        }

        let mut p1: usize = 1;
        let mut p2: usize = 100;
        let mut res: i32 = 0;

        while p1 <= 100 && p2 >= 1 {
            while p1 <= 100 && count1[p1] == 0 {
                p1 += 1;
            }
            while p2 >= 1 && count2[p2] == 0 {
                p2 -= 1;
            }
            if p1 > 100 || p2 < 1 {
                break;
            }

            let take = count1[p1].min(count2[p2]);
            res += take * (p1 as i32) * (p2 as i32);
            count1[p1] -= take;
            count2[p2] -= take;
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
    minProductSum(nums1: number[], nums2: number[]): number {
        const count1 = new Array(101).fill(0);
        const count2 = new Array(101).fill(0);

        for (const x of nums1) {
            count1[x]++;
        }
        for (const x of nums2) {
            count2[x]++;
        }

        let p1 = 1;
        let p2 = 100;
        let res = 0;

        while (p1 <= 100 && p2 >= 1) {
            while (p1 <= 100 && count1[p1] === 0) {
                p1++;
            }
            while (p2 >= 1 && count2[p2] === 0) {
                p2--;
            }
            if (p1 > 100 || p2 < 1) {
                break;
            }

            const take = Math.min(count1[p1], count2[p2]);
            res += take * p1 * p2;
            count1[p1] -= take;
            count2[p2] -= take;
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n + k)$
- Space complexity: $O(k)$

> Where $n$ is the length of the arrays and $k = 100$ is the maximum possible element value (making this effectively $O(n)$ time and $O(1)$ space).

---

## Common Pitfalls

### Default Lexicographical Sorting in JavaScript/TypeScript

Calling `nums1.sort()` without a numeric comparator sorts numbers as strings (placing `100` before `2`). Always pass `(a, b) => a - b` for ascending order and `(a, b) => b - a` for descending order.

### Thinking Only `nums1` Can Be Sorted

Although the problem states you rearrange `nums1` while keeping `nums2` fixed, the product sum is invariant under applying the same permutation to both arrays. Sorting both arrays in opposite orders produces the exact same minimum product sum as sorting `nums1` relative to `nums2`.
