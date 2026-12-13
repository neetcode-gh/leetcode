## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Bitwise AND Properties** - Knowing that `a & b <= min(a, b)` for non-negative integers because AND only clears bits
- **Array Traversal** - Scanning an array to track running streaks and maximum values
- **Subarray Reasoning** - Recognizing when a contiguous subarray property reduces to counting consecutive equal elements

---

## 1. Two Pass

### Intuition

For any two non-negative integers `a` and `b`, their bitwise AND satisfies `a & b <= min(a, b)` because bitwise AND can never turn a `0` bit into a `1` bit. Consequently, the bitwise AND of any subarray can never exceed the largest element `maxVal` in `nums`.

A single-element subarray `[maxVal]` achieves an AND of `maxVal`, and adding any smaller number immediately drops the AND strictly below `maxVal`. Therefore, a subarray achieves the maximum possible bitwise AND if and only if every element in it equals `maxVal`, reducing the problem to finding the longest contiguous run of `maxVal`.

### Algorithm

1. Scan `nums` to find the maximum element `maxVal`.
2. Initialize `res = 0` and `curLen = 0`.
3. Iterate through each `num` in `nums`:
   - If `num == maxVal`, increment `curLen` and update `res = max(res, curLen)`.
   - Otherwise, reset `curLen = 0`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def longestSubarray(self, nums: List[int]) -> int:
        maxVal = max(nums)
        res = 0
        curLen = 0

        for num in nums:
            if num == maxVal:
                curLen += 1
                res = max(res, curLen)
            else:
                curLen = 0

        return res
```

```java
public class Solution {
    public int longestSubarray(int[] nums) {
        int maxVal = 0;
        for (int num : nums) {
            maxVal = Math.max(maxVal, num);
        }

        int res = 0;
        int curLen = 0;
        for (int num : nums) {
            if (num == maxVal) {
                curLen++;
                res = Math.max(res, curLen);
            } else {
                curLen = 0;
            }
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int maxVal = *max_element(nums.begin(), nums.end());
        int res = 0;
        int curLen = 0;

        for (int num : nums) {
            if (num == maxVal) {
                curLen++;
                res = max(res, curLen);
            } else {
                curLen = 0;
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
    longestSubarray(nums) {
        let maxVal = 0;
        for (const num of nums) {
            maxVal = Math.max(maxVal, num);
        }

        let res = 0;
        let curLen = 0;
        for (const num of nums) {
            if (num === maxVal) {
                curLen++;
                res = Math.max(res, curLen);
            } else {
                curLen = 0;
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int LongestSubarray(int[] nums) {
        int maxVal = 0;
        foreach (int num in nums) {
            maxVal = Math.Max(maxVal, num);
        }

        int res = 0;
        int curLen = 0;
        foreach (int num in nums) {
            if (num == maxVal) {
                curLen++;
                res = Math.Max(res, curLen);
            } else {
                curLen = 0;
            }
        }
        return res;
    }
}
```

```go
func longestSubarray(nums []int) int {
    maxVal := 0
    for _, num := range nums {
        if num > maxVal {
            maxVal = num
        }
    }

    res, curLen := 0, 0
    for _, num := range nums {
        if num == maxVal {
            curLen++
            if curLen > res {
                res = curLen
            }
        } else {
            curLen = 0
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun longestSubarray(nums: IntArray): Int {
        var maxVal = 0
        for (num in nums) {
            maxVal = maxOf(maxVal, num)
        }

        var res = 0
        var curLen = 0
        for (num in nums) {
            if (num == maxVal) {
                curLen++
                res = maxOf(res, curLen)
            } else {
                curLen = 0
            }
        }
        return res
    }
}
```

```swift
class Solution {
    func longestSubarray(_ nums: [Int]) -> Int {
        let maxVal = nums.max()!
        var res = 0
        var curLen = 0

        for num in nums {
            if num == maxVal {
                curLen += 1
                res = max(res, curLen)
            } else {
                curLen = 0
            }
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn longest_subarray(nums: Vec<i32>) -> i32 {
        let max_val = *nums.iter().max().unwrap();
        let mut res = 0;
        let mut cur_len = 0;

        for num in nums {
            if num == max_val {
                cur_len += 1;
                res = res.max(cur_len);
            } else {
                cur_len = 0;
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
     * @return {number}
     */
    longestSubarray(nums: number[]): number {
        let maxVal = 0;
        for (const num of nums) {
            maxVal = Math.max(maxVal, num);
        }

        let res = 0;
        let curLen = 0;
        for (const num of nums) {
            if (num === maxVal) {
                curLen++;
                res = Math.max(res, curLen);
            } else {
                curLen = 0;
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

> Where $n$ is the length of `nums`.

---

## 2. One Pass

### Intuition

Instead of scanning the array twice, we can track the running maximum `maxVal`, the current streak length `curLen`, and the longest streak `res` in one pass. Whenever we encounter an element strictly greater than `maxVal`, every earlier streak belonged to a smaller maximum and is invalidated, so we reset both `curLen` and `res` to `1`.

### Algorithm

1. Initialize `maxVal = 0`, `res = 0`, and `curLen = 0`.
2. Iterate through each `num` in `nums`:
   - If `num > maxVal`: set `maxVal = num`, `curLen = 1`, and `res = 1`.
   - Else if `num == maxVal`: increment `curLen` and update `res = max(res, curLen)`.
   - Else (`num < maxVal`): reset `curLen = 0`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def longestSubarray(self, nums: List[int]) -> int:
        maxVal = 0
        res = 0
        curLen = 0

        for num in nums:
            if num > maxVal:
                maxVal = num
                curLen = 1
                res = 1
            elif num == maxVal:
                curLen += 1
                res = max(res, curLen)
            else:
                curLen = 0

        return res
```

```java
public class Solution {
    public int longestSubarray(int[] nums) {
        int maxVal = 0;
        int res = 0;
        int curLen = 0;

        for (int num : nums) {
            if (num > maxVal) {
                maxVal = num;
                curLen = 1;
                res = 1;
            } else if (num == maxVal) {
                curLen++;
                res = Math.max(res, curLen);
            } else {
                curLen = 0;
            }
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int maxVal = 0;
        int res = 0;
        int curLen = 0;

        for (int num : nums) {
            if (num > maxVal) {
                maxVal = num;
                curLen = 1;
                res = 1;
            } else if (num == maxVal) {
                curLen++;
                res = max(res, curLen);
            } else {
                curLen = 0;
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
    longestSubarray(nums) {
        let maxVal = 0;
        let res = 0;
        let curLen = 0;

        for (const num of nums) {
            if (num > maxVal) {
                maxVal = num;
                curLen = 1;
                res = 1;
            } else if (num === maxVal) {
                curLen++;
                res = Math.max(res, curLen);
            } else {
                curLen = 0;
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int LongestSubarray(int[] nums) {
        int maxVal = 0;
        int res = 0;
        int curLen = 0;

        foreach (int num in nums) {
            if (num > maxVal) {
                maxVal = num;
                curLen = 1;
                res = 1;
            } else if (num == maxVal) {
                curLen++;
                res = Math.Max(res, curLen);
            } else {
                curLen = 0;
            }
        }
        return res;
    }
}
```

```go
func longestSubarray(nums []int) int {
    maxVal, res, curLen := 0, 0, 0

    for _, num := range nums {
        if num > maxVal {
            maxVal = num
            curLen = 1
            res = 1
        } else if num == maxVal {
            curLen++
            if curLen > res {
                res = curLen
            }
        } else {
            curLen = 0
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun longestSubarray(nums: IntArray): Int {
        var maxVal = 0
        var res = 0
        var curLen = 0

        for (num in nums) {
            if (num > maxVal) {
                maxVal = num
                curLen = 1
                res = 1
            } else if (num == maxVal) {
                curLen++
                res = maxOf(res, curLen)
            } else {
                curLen = 0
            }
        }
        return res
    }
}
```

```swift
class Solution {
    func longestSubarray(_ nums: [Int]) -> Int {
        var maxVal = 0
        var res = 0
        var curLen = 0

        for num in nums {
            if num > maxVal {
                maxVal = num
                curLen = 1
                res = 1
            } else if num == maxVal {
                curLen += 1
                res = max(res, curLen)
            } else {
                curLen = 0
            }
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn longest_subarray(nums: Vec<i32>) -> i32 {
        let mut max_val = 0;
        let mut res = 0;
        let mut cur_len = 0;

        for num in nums {
            if num > max_val {
                max_val = num;
                cur_len = 1;
                res = 1;
            } else if num == max_val {
                cur_len += 1;
                res = res.max(cur_len);
            } else {
                cur_len = 0;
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
     * @return {number}
     */
    longestSubarray(nums: number[]): number {
        let maxVal = 0;
        let res = 0;
        let curLen = 0;

        for (const num of nums) {
            if (num > maxVal) {
                maxVal = num;
                curLen = 1;
                res = 1;
            } else if (num === maxVal) {
                curLen++;
                res = Math.max(res, curLen);
            } else {
                curLen = 0;
            }
        }
        return res;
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

### Forgetting to Reset `res` on a New Maximum

In the one-pass approach, when `num > maxVal`, resetting only `curLen = 1` without resetting `res = 1` will wrongly carry over a longer streak from a smaller earlier value (for example, `[1, 1, 1, 2]` would return `3` instead of `1`). Always reset both `curLen` and `res` to `1` whenever `maxVal` increases.

### Assuming Bitwise AND Can Exceed or Equal `maxVal` With Smaller Elements

Because `a & b` clears any bit that is `0` in either operand, combining `maxVal` with any element strictly less than `maxVal` must clear at least one set bit of `maxVal`. You do not need to compute actual running bitwise ANDs across subarrays—only consecutive occurrences of `maxVal` matter.
