## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Sorting** - Putting the largest and smallest values at known positions in an array
- **Sign Rules for Products** - Knowing that two negative numbers multiply to a positive number
- **Greedy** - Tracking only the few extreme values that can affect the answer

---

## 1. Sorting

### Intuition

The best product of three numbers comes from one of two shapes. Either it uses the three largest numbers, or it uses the two smallest numbers (two negatives multiply to a positive) together with the largest number. Any other choice can be improved by swapping in a larger positive number or a more negative number.

After sorting, the three largest numbers are the last three entries, and the two smallest are the first two. We compute both candidates and return the bigger one. In `[1,2,3,4]` the answer is `2 * 3 * 4 = 24`, while an array like `[-10,-10,1,3]` would use `-10 * -10 * 3 = 300`.

### Algorithm

1. Sort `nums` in ascending order and let `n` be its length.
2. Compute `top = nums[n - 1] * nums[n - 2] * nums[n - 3]`.
3. Compute `edge = nums[0] * nums[1] * nums[n - 1]`.
4. Return the larger of `top` and `edge`.

::tabs-start

```python
class Solution:
    def maximumProduct(self, nums: List[int]) -> int:
        nums.sort()
        n = len(nums)
        top = nums[n - 1] * nums[n - 2] * nums[n - 3]
        edge = nums[0] * nums[1] * nums[n - 1]
        return max(top, edge)
```

```java
public class Solution {
    public int maximumProduct(int[] nums) {
        Arrays.sort(nums);
        int n = nums.length;
        int top = nums[n - 1] * nums[n - 2] * nums[n - 3];
        int edge = nums[0] * nums[1] * nums[n - 1];
        return Math.max(top, edge);
    }
}
```

```cpp
class Solution {
public:
    int maximumProduct(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        int n = nums.size();
        int top = nums[n - 1] * nums[n - 2] * nums[n - 3];
        int edge = nums[0] * nums[1] * nums[n - 1];
        return max(top, edge);
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    maximumProduct(nums) {
        nums.sort((a, b) => a - b);
        const n = nums.length;
        const top = nums[n - 1] * nums[n - 2] * nums[n - 3];
        const edge = nums[0] * nums[1] * nums[n - 1];
        return Math.max(top, edge);
    }
}
```

```csharp
public class Solution {
    public int MaximumProduct(int[] nums) {
        Array.Sort(nums);
        int n = nums.Length;
        int top = nums[n - 1] * nums[n - 2] * nums[n - 3];
        int edge = nums[0] * nums[1] * nums[n - 1];
        return Math.Max(top, edge);
    }
}
```

```go
func maximumProduct(nums []int) int {
    sort.Ints(nums)
    n := len(nums)
    top := nums[n-1] * nums[n-2] * nums[n-3]
    edge := nums[0] * nums[1] * nums[n-1]
    if top > edge {
        return top
    }
    return edge
}
```

```kotlin
class Solution {
    fun maximumProduct(nums: IntArray): Int {
        nums.sort()
        val n = nums.size
        val top = nums[n - 1] * nums[n - 2] * nums[n - 3]
        val edge = nums[0] * nums[1] * nums[n - 1]
        return maxOf(top, edge)
    }
}
```

```swift
class Solution {
    func maximumProduct(_ nums: [Int]) -> Int {
        let sorted = nums.sorted()
        let n = sorted.count
        let top = sorted[n - 1] * sorted[n - 2] * sorted[n - 3]
        let edge = sorted[0] * sorted[1] * sorted[n - 1]
        return max(top, edge)
    }
}
```

```rust
impl Solution {
    pub fn maximum_product(nums: Vec<i32>) -> i32 {
        let mut nums = nums;
        nums.sort();
        let n = nums.len();
        let top = nums[n - 1] * nums[n - 2] * nums[n - 3];
        let edge = nums[0] * nums[1] * nums[n - 1];
        top.max(edge)
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    maximumProduct(nums: number[]): number {
        nums.sort((a, b) => a - b);
        const n = nums.length;
        const top = nums[n - 1] * nums[n - 2] * nums[n - 3];
        const edge = nums[0] * nums[1] * nums[n - 1];
        return Math.max(top, edge);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n)$
- Space complexity: $O(1)$ or $O(n)$ depending on the sorting algorithm.

> Where $n$ is the length of `nums`.

---

## 2. One Pass (Track Extremes)

### Intuition

Sorting does more than we need. The two candidates only use the three largest values and the two smallest values, so we can find those five numbers in a single scan.

We keep `max1 >= max2 >= max3` for the three largest values seen so far, and `min1 <= min2` for the two smallest. When a new number arrives, it either slides into one of these slots, pushing the smaller ones down, or it is ignored. The answer is the larger of `max1 * max2 * max3` and `max1 * min1 * min2`. Because `nums` has at least three elements and values stay within $[-1000, 1000]$, sentinels just outside that range are always replaced.

### Algorithm

1. Set `max1 = max2 = max3 = -1001` and `min1 = min2 = 1001`.
2. For each number `x` in `nums`:
    - If `x > max1`, shift `max2` into `max3`, `max1` into `max2`, and set `max1 = x`. Otherwise, if `x > max2`, shift `max2` into `max3` and set `max2 = x`. Otherwise, if `x > max3`, set `max3 = x`.
    - If `x < min1`, shift `min1` into `min2` and set `min1 = x`. Otherwise, if `x < min2`, set `min2 = x`.
3. Return the larger of `max1 * max2 * max3` and `max1 * min1 * min2`.

::tabs-start

```python
class Solution:
    def maximumProduct(self, nums: List[int]) -> int:
        max1 = max2 = max3 = -1001
        min1 = min2 = 1001

        for x in nums:
            if x > max1:
                max3, max2, max1 = max2, max1, x
            elif x > max2:
                max3, max2 = max2, x
            elif x > max3:
                max3 = x

            if x < min1:
                min2, min1 = min1, x
            elif x < min2:
                min2 = x

        return max(max1 * max2 * max3, max1 * min1 * min2)
```

```java
public class Solution {
    public int maximumProduct(int[] nums) {
        int max1 = -1001, max2 = -1001, max3 = -1001;
        int min1 = 1001, min2 = 1001;

        for (int x : nums) {
            if (x > max1) {
                max3 = max2;
                max2 = max1;
                max1 = x;
            } else if (x > max2) {
                max3 = max2;
                max2 = x;
            } else if (x > max3) {
                max3 = x;
            }

            if (x < min1) {
                min2 = min1;
                min1 = x;
            } else if (x < min2) {
                min2 = x;
            }
        }

        return Math.max(max1 * max2 * max3, max1 * min1 * min2);
    }
}
```

```cpp
class Solution {
public:
    int maximumProduct(vector<int>& nums) {
        int max1 = -1001, max2 = -1001, max3 = -1001;
        int min1 = 1001, min2 = 1001;

        for (int x : nums) {
            if (x > max1) {
                max3 = max2;
                max2 = max1;
                max1 = x;
            } else if (x > max2) {
                max3 = max2;
                max2 = x;
            } else if (x > max3) {
                max3 = x;
            }

            if (x < min1) {
                min2 = min1;
                min1 = x;
            } else if (x < min2) {
                min2 = x;
            }
        }

        return max(max1 * max2 * max3, max1 * min1 * min2);
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    maximumProduct(nums) {
        let max1 = -1001, max2 = -1001, max3 = -1001;
        let min1 = 1001, min2 = 1001;

        for (const x of nums) {
            if (x > max1) {
                max3 = max2;
                max2 = max1;
                max1 = x;
            } else if (x > max2) {
                max3 = max2;
                max2 = x;
            } else if (x > max3) {
                max3 = x;
            }

            if (x < min1) {
                min2 = min1;
                min1 = x;
            } else if (x < min2) {
                min2 = x;
            }
        }

        return Math.max(max1 * max2 * max3, max1 * min1 * min2);
    }
}
```

```csharp
public class Solution {
    public int MaximumProduct(int[] nums) {
        int max1 = -1001, max2 = -1001, max3 = -1001;
        int min1 = 1001, min2 = 1001;

        foreach (int x in nums) {
            if (x > max1) {
                max3 = max2;
                max2 = max1;
                max1 = x;
            } else if (x > max2) {
                max3 = max2;
                max2 = x;
            } else if (x > max3) {
                max3 = x;
            }

            if (x < min1) {
                min2 = min1;
                min1 = x;
            } else if (x < min2) {
                min2 = x;
            }
        }

        return Math.Max(max1 * max2 * max3, max1 * min1 * min2);
    }
}
```

```go
func maximumProduct(nums []int) int {
    max1, max2, max3 := -1001, -1001, -1001
    min1, min2 := 1001, 1001

    for _, x := range nums {
        if x > max1 {
            max3 = max2
            max2 = max1
            max1 = x
        } else if x > max2 {
            max3 = max2
            max2 = x
        } else if x > max3 {
            max3 = x
        }

        if x < min1 {
            min2 = min1
            min1 = x
        } else if x < min2 {
            min2 = x
        }
    }

    a := max1 * max2 * max3
    b := max1 * min1 * min2
    if a > b {
        return a
    }
    return b
}
```

```kotlin
class Solution {
    fun maximumProduct(nums: IntArray): Int {
        var max1 = -1001
        var max2 = -1001
        var max3 = -1001
        var min1 = 1001
        var min2 = 1001

        for (x in nums) {
            if (x > max1) {
                max3 = max2
                max2 = max1
                max1 = x
            } else if (x > max2) {
                max3 = max2
                max2 = x
            } else if (x > max3) {
                max3 = x
            }

            if (x < min1) {
                min2 = min1
                min1 = x
            } else if (x < min2) {
                min2 = x
            }
        }

        return maxOf(max1 * max2 * max3, max1 * min1 * min2)
    }
}
```

```swift
class Solution {
    func maximumProduct(_ nums: [Int]) -> Int {
        var max1 = -1001, max2 = -1001, max3 = -1001
        var min1 = 1001, min2 = 1001

        for x in nums {
            if x > max1 {
                max3 = max2
                max2 = max1
                max1 = x
            } else if x > max2 {
                max3 = max2
                max2 = x
            } else if x > max3 {
                max3 = x
            }

            if x < min1 {
                min2 = min1
                min1 = x
            } else if x < min2 {
                min2 = x
            }
        }

        return max(max1 * max2 * max3, max1 * min1 * min2)
    }
}
```

```rust
impl Solution {
    pub fn maximum_product(nums: Vec<i32>) -> i32 {
        let (mut max1, mut max2, mut max3) = (-1001, -1001, -1001);
        let (mut min1, mut min2) = (1001, 1001);

        for &x in &nums {
            if x > max1 {
                max3 = max2;
                max2 = max1;
                max1 = x;
            } else if x > max2 {
                max3 = max2;
                max2 = x;
            } else if x > max3 {
                max3 = x;
            }

            if x < min1 {
                min2 = min1;
                min1 = x;
            } else if x < min2 {
                min2 = x;
            }
        }

        (max1 * max2 * max3).max(max1 * min1 * min2)
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    maximumProduct(nums: number[]): number {
        let max1 = -1001, max2 = -1001, max3 = -1001;
        let min1 = 1001, min2 = 1001;

        for (const x of nums) {
            if (x > max1) {
                max3 = max2;
                max2 = max1;
                max1 = x;
            } else if (x > max2) {
                max3 = max2;
                max2 = x;
            } else if (x > max3) {
                max3 = x;
            }

            if (x < min1) {
                min2 = min1;
                min1 = x;
            } else if (x < min2) {
                min2 = x;
            }
        }

        return Math.max(max1 * max2 * max3, max1 * min1 * min2);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

> Where $n$ is the length of `nums`.

---

## Common Pitfalls

### Ignoring Negative Numbers

Taking only the three largest values fails when the array has large negative numbers. Two negatives multiply to a positive, so the two smallest values combined with the largest value can beat the three largest. Always compare both candidates.

### Assuming the Answer Is Positive

When every number is negative, as in `[-1,-2,-3]`, the answer is negative. Starting the result at `0` would wrongly return `0` for such inputs. Compute the candidates directly from the numbers instead of from a default.

### Updating the Top Three in the Wrong Order

When a new maximum arrives, the old `max2` must move into `max3` before the old `max1` moves into `max2`. Assigning in the opposite order overwrites a value you still need and corrupts the top three.
