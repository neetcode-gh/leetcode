## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Arrays & Subarrays** - A subarray is a contiguous slice, and every subarray can be identified by its start and end index
- **Dynamic Programming (Subarrays Ending at an Index)** - Building the answer for index `i` from the answer at index `i - 1`
- **Modular Arithmetic** - Keeping sums under `10^9 + 7` and avoiding integer overflow with 64-bit values

---

## 1. Brute Force

### Intuition

Every consecutive subarray is either a single element, or it keeps the same step (`+1` everywhere or `-1` everywhere). So for each starting index `i`, we can start with the single element `[nums[i]]`, then look at `nums[i + 1] - nums[i]`. If it is `1` or `-1`, that step is locked in, and we keep extending to the right for as long as the next difference equals the same step. Each extension is a new consecutive subarray, and we add its running sum to the answer.

The running sum of one start index can reach about `5 * 10^9`, so it needs a 64-bit integer. The answer is reduced modulo `10^9 + 7` as we go.

### Algorithm

1. Set `res = 0`.
2. For each start index `i`:
    - Add `nums[i]` to `res`, since a single element is always consecutive.
    - If `i + 1 < n` and `|nums[i + 1] - nums[i]| == 1`, set `step = nums[i + 1] - nums[i]` and `total = nums[i]`.
    - Starting at `j = i + 1`, while `j < n` and `nums[j] - nums[j - 1] == step`, add `nums[j]` to `total`, add `total` to `res` (modulo `10^9 + 7`), and move `j` forward.
3. Return `res`.

::tabs-start

```python
class Solution:
    def getSum(self, nums: List[int]) -> int:
        MOD = 10**9 + 7
        n = len(nums)
        res = 0

        for i in range(n):
            res = (res + nums[i]) % MOD
            if i + 1 < n and abs(nums[i + 1] - nums[i]) == 1:
                step = nums[i + 1] - nums[i]
                total = nums[i]
                j = i + 1
                while j < n and nums[j] - nums[j - 1] == step:
                    total += nums[j]
                    res = (res + total) % MOD
                    j += 1

        return res
```

```java
public class Solution {
    public int getSum(int[] nums) {
        final int MOD = 1_000_000_007;
        int n = nums.length;
        long res = 0;

        for (int i = 0; i < n; i++) {
            res = (res + nums[i]) % MOD;
            if (i + 1 < n && Math.abs(nums[i + 1] - nums[i]) == 1) {
                int step = nums[i + 1] - nums[i];
                long total = nums[i];
                int j = i + 1;
                while (j < n && nums[j] - nums[j - 1] == step) {
                    total += nums[j];
                    res = (res + total) % MOD;
                    j++;
                }
            }
        }

        return (int) res;
    }
}
```

```cpp
class Solution {
public:
    int getSum(vector<int>& nums) {
        const long long MOD = 1000000007;
        int n = nums.size();
        long long res = 0;

        for (int i = 0; i < n; i++) {
            res = (res + nums[i]) % MOD;
            if (i + 1 < n && abs(nums[i + 1] - nums[i]) == 1) {
                int step = nums[i + 1] - nums[i];
                long long total = nums[i];
                int j = i + 1;
                while (j < n && nums[j] - nums[j - 1] == step) {
                    total += nums[j];
                    res = (res + total) % MOD;
                    j++;
                }
            }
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
    getSum(nums) {
        const MOD = 1000000007;
        const n = nums.length;
        let res = 0;

        for (let i = 0; i < n; i++) {
            res = (res + nums[i]) % MOD;
            if (i + 1 < n && Math.abs(nums[i + 1] - nums[i]) === 1) {
                const step = nums[i + 1] - nums[i];
                let total = nums[i];
                let j = i + 1;
                while (j < n && nums[j] - nums[j - 1] === step) {
                    total += nums[j];
                    res = (res + total) % MOD;
                    j++;
                }
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int GetSum(int[] nums) {
        const int MOD = 1000000007;
        int n = nums.Length;
        long res = 0;

        for (int i = 0; i < n; i++) {
            res = (res + nums[i]) % MOD;
            if (i + 1 < n && Math.Abs(nums[i + 1] - nums[i]) == 1) {
                int step = nums[i + 1] - nums[i];
                long total = nums[i];
                int j = i + 1;
                while (j < n && nums[j] - nums[j - 1] == step) {
                    total += nums[j];
                    res = (res + total) % MOD;
                    j++;
                }
            }
        }

        return (int)res;
    }
}
```

```go
func getSum(nums []int) int {
    const MOD = 1000000007
    n := len(nums)
    res := 0

    for i := 0; i < n; i++ {
        res = (res + nums[i]) % MOD
        if i+1 < n && (nums[i+1]-nums[i] == 1 || nums[i+1]-nums[i] == -1) {
            step := nums[i+1] - nums[i]
            total := nums[i]
            j := i + 1
            for j < n && nums[j]-nums[j-1] == step {
                total += nums[j]
                res = (res + total) % MOD
                j++
            }
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun getSum(nums: IntArray): Int {
        val MOD = 1_000_000_007L
        val n = nums.size
        var res = 0L

        for (i in 0 until n) {
            res = (res + nums[i]) % MOD
            if (i + 1 < n && Math.abs(nums[i + 1] - nums[i]) == 1) {
                val step = nums[i + 1] - nums[i]
                var total = nums[i].toLong()
                var j = i + 1
                while (j < n && nums[j] - nums[j - 1] == step) {
                    total += nums[j]
                    res = (res + total) % MOD
                    j++
                }
            }
        }

        return res.toInt()
    }
}
```

```swift
class Solution {
    func getSum(_ nums: [Int]) -> Int {
        let MOD = 1_000_000_007
        let n = nums.count
        var res = 0

        for i in 0..<n {
            res = (res + nums[i]) % MOD
            if i + 1 < n && abs(nums[i + 1] - nums[i]) == 1 {
                let step = nums[i + 1] - nums[i]
                var total = nums[i]
                var j = i + 1
                while j < n && nums[j] - nums[j - 1] == step {
                    total += nums[j]
                    res = (res + total) % MOD
                    j += 1
                }
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn get_sum(nums: Vec<i32>) -> i32 {
        const MOD: i64 = 1_000_000_007;
        let n = nums.len();
        let mut res: i64 = 0;

        for i in 0..n {
            res = (res + nums[i] as i64) % MOD;
            if i + 1 < n && (nums[i + 1] - nums[i]).abs() == 1 {
                let step = nums[i + 1] - nums[i];
                let mut total = nums[i] as i64;
                let mut j = i + 1;
                while j < n && nums[j] - nums[j - 1] == step {
                    total += nums[j] as i64;
                    res = (res + total) % MOD;
                    j += 1;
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
     * @return {number}
     */
    getSum(nums: number[]): number {
        const MOD = 1000000007;
        const n = nums.length;
        let res = 0;

        for (let i = 0; i < n; i++) {
            res = (res + nums[i]) % MOD;
            if (i + 1 < n && Math.abs(nums[i + 1] - nums[i]) === 1) {
                const step = nums[i + 1] - nums[i];
                let total = nums[i];
                let j = i + 1;
                while (j < n && nums[j] - nums[j - 1] === step) {
                    total += nums[j];
                    res = (res + total) % MOD;
                    j++;
                }
            }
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

## 2. Dynamic Programming (Subarrays Ending at Each Index)

### Intuition

Group the consecutive subarrays by the index where they end. A subarray ending at `i` is one of three things: the single element `[nums[i]]`, an increasing subarray (steps of `+1`), or a decreasing subarray (steps of `-1`).

For the increasing kind, keep two values: `upCount`, the number of increasing subarrays ending at `i` (including the single element), and `upSum`, the total of their sums. If `nums[i] - nums[i - 1] == 1`, every increasing subarray ending at `i - 1` can be extended by `nums[i]`, and the single element `[nums[i]]` is added too. That makes `upCount` grow by one, and each of the `upCount` subarrays now contains `nums[i]`, so `upSum += upCount * nums[i]`. If the step is not `+1`, the run breaks and only the single element is left: `upCount = 1` and `upSum = nums[i]`. The decreasing kind works the same way with a step of `-1`.

The single element is counted in both groups, so we subtract `nums[i]` once when adding the totals for index `i` to the answer.

### Algorithm

1. Set `res = 0`, `upCount = downCount = 0` and `upSum = downSum = 0`.
2. For each index `i` with value `x = nums[i]`:
    - If `i > 0` and `x - nums[i - 1] == 1`, do `upCount += 1` and `upSum += upCount * x`. Otherwise set `upCount = 1` and `upSum = x`.
    - If `i > 0` and `x - nums[i - 1] == -1`, do `downCount += 1` and `downSum += downCount * x`. Otherwise set `downCount = 1` and `downSum = x`.
    - Add `upSum + downSum - x` to `res`.
    - Take all of these values modulo `10^9 + 7`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def getSum(self, nums: List[int]) -> int:
        MOD = 10**9 + 7
        res = 0
        up_count = down_count = 0
        up_sum = down_sum = 0

        for i, x in enumerate(nums):
            if i > 0 and x - nums[i - 1] == 1:
                up_count += 1
                up_sum = (up_sum + up_count * x) % MOD
            else:
                up_count, up_sum = 1, x

            if i > 0 and x - nums[i - 1] == -1:
                down_count += 1
                down_sum = (down_sum + down_count * x) % MOD
            else:
                down_count, down_sum = 1, x

            res = (res + up_sum + down_sum - x) % MOD

        return res
```

```java
public class Solution {
    public int getSum(int[] nums) {
        final long MOD = 1_000_000_007L;
        long res = 0;
        long upCount = 0, downCount = 0;
        long upSum = 0, downSum = 0;

        for (int i = 0; i < nums.length; i++) {
            long x = nums[i];
            if (i > 0 && nums[i] - nums[i - 1] == 1) {
                upCount++;
                upSum = (upSum + upCount * x) % MOD;
            } else {
                upCount = 1;
                upSum = x;
            }

            if (i > 0 && nums[i] - nums[i - 1] == -1) {
                downCount++;
                downSum = (downSum + downCount * x) % MOD;
            } else {
                downCount = 1;
                downSum = x;
            }

            res = (res + upSum + downSum - x + MOD) % MOD;
        }

        return (int) res;
    }
}
```

```cpp
class Solution {
public:
    int getSum(vector<int>& nums) {
        const long long MOD = 1000000007;
        long long res = 0;
        long long upCount = 0, downCount = 0;
        long long upSum = 0, downSum = 0;

        for (int i = 0; i < (int)nums.size(); i++) {
            long long x = nums[i];
            if (i > 0 && nums[i] - nums[i - 1] == 1) {
                upCount++;
                upSum = (upSum + upCount * x) % MOD;
            } else {
                upCount = 1;
                upSum = x;
            }

            if (i > 0 && nums[i] - nums[i - 1] == -1) {
                downCount++;
                downSum = (downSum + downCount * x) % MOD;
            } else {
                downCount = 1;
                downSum = x;
            }

            res = (res + upSum + downSum - x + MOD) % MOD;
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
    getSum(nums) {
        const MOD = 1000000007;
        let res = 0;
        let upCount = 0, downCount = 0;
        let upSum = 0, downSum = 0;

        for (let i = 0; i < nums.length; i++) {
            const x = nums[i];
            if (i > 0 && x - nums[i - 1] === 1) {
                upCount++;
                upSum = (upSum + upCount * x) % MOD;
            } else {
                upCount = 1;
                upSum = x;
            }

            if (i > 0 && x - nums[i - 1] === -1) {
                downCount++;
                downSum = (downSum + downCount * x) % MOD;
            } else {
                downCount = 1;
                downSum = x;
            }

            res = (res + upSum + downSum - x + MOD) % MOD;
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int GetSum(int[] nums) {
        const long MOD = 1000000007L;
        long res = 0;
        long upCount = 0, downCount = 0;
        long upSum = 0, downSum = 0;

        for (int i = 0; i < nums.Length; i++) {
            long x = nums[i];
            if (i > 0 && nums[i] - nums[i - 1] == 1) {
                upCount++;
                upSum = (upSum + upCount * x) % MOD;
            } else {
                upCount = 1;
                upSum = x;
            }

            if (i > 0 && nums[i] - nums[i - 1] == -1) {
                downCount++;
                downSum = (downSum + downCount * x) % MOD;
            } else {
                downCount = 1;
                downSum = x;
            }

            res = (res + upSum + downSum - x + MOD) % MOD;
        }

        return (int)res;
    }
}
```

```go
func getSum(nums []int) int {
    const MOD = 1000000007
    res := 0
    upCount, downCount := 0, 0
    upSum, downSum := 0, 0

    for i, x := range nums {
        if i > 0 && x-nums[i-1] == 1 {
            upCount++
            upSum = (upSum + upCount*x) % MOD
        } else {
            upCount = 1
            upSum = x
        }

        if i > 0 && x-nums[i-1] == -1 {
            downCount++
            downSum = (downSum + downCount*x) % MOD
        } else {
            downCount = 1
            downSum = x
        }

        res = (res + upSum + downSum - x + MOD) % MOD
    }

    return res
}
```

```kotlin
class Solution {
    fun getSum(nums: IntArray): Int {
        val MOD = 1_000_000_007L
        var res = 0L
        var upCount = 0L
        var downCount = 0L
        var upSum = 0L
        var downSum = 0L

        for (i in nums.indices) {
            val x = nums[i].toLong()
            if (i > 0 && nums[i] - nums[i - 1] == 1) {
                upCount++
                upSum = (upSum + upCount * x) % MOD
            } else {
                upCount = 1
                upSum = x
            }

            if (i > 0 && nums[i] - nums[i - 1] == -1) {
                downCount++
                downSum = (downSum + downCount * x) % MOD
            } else {
                downCount = 1
                downSum = x
            }

            res = (res + upSum + downSum - x + MOD) % MOD
        }

        return res.toInt()
    }
}
```

```swift
class Solution {
    func getSum(_ nums: [Int]) -> Int {
        let MOD = 1_000_000_007
        var res = 0
        var upCount = 0, downCount = 0
        var upSum = 0, downSum = 0

        for i in 0..<nums.count {
            let x = nums[i]
            if i > 0 && x - nums[i - 1] == 1 {
                upCount += 1
                upSum = (upSum + upCount * x) % MOD
            } else {
                upCount = 1
                upSum = x
            }

            if i > 0 && x - nums[i - 1] == -1 {
                downCount += 1
                downSum = (downSum + downCount * x) % MOD
            } else {
                downCount = 1
                downSum = x
            }

            res = (res + upSum + downSum - x + MOD) % MOD
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn get_sum(nums: Vec<i32>) -> i32 {
        const MOD: i64 = 1_000_000_007;
        let mut res: i64 = 0;
        let (mut up_count, mut down_count): (i64, i64) = (0, 0);
        let (mut up_sum, mut down_sum): (i64, i64) = (0, 0);

        for i in 0..nums.len() {
            let x = nums[i] as i64;
            if i > 0 && nums[i] - nums[i - 1] == 1 {
                up_count += 1;
                up_sum = (up_sum + up_count * x) % MOD;
            } else {
                up_count = 1;
                up_sum = x;
            }

            if i > 0 && nums[i] - nums[i - 1] == -1 {
                down_count += 1;
                down_sum = (down_sum + down_count * x) % MOD;
            } else {
                down_count = 1;
                down_sum = x;
            }

            res = (res + up_sum + down_sum - x + MOD) % MOD;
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
    getSum(nums: number[]): number {
        const MOD = 1000000007;
        let res = 0;
        let upCount = 0, downCount = 0;
        let upSum = 0, downSum = 0;

        for (let i = 0; i < nums.length; i++) {
            const x = nums[i];
            if (i > 0 && x - nums[i - 1] === 1) {
                upCount++;
                upSum = (upSum + upCount * x) % MOD;
            } else {
                upCount = 1;
                upSum = x;
            }

            if (i > 0 && x - nums[i - 1] === -1) {
                downCount++;
                downSum = (downSum + downCount * x) % MOD;
            } else {
                downCount = 1;
                downSum = x;
            }

            res = (res + upSum + downSum - x + MOD) % MOD;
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

### Double Counting Single Elements

A single element is both a trivially increasing and a trivially decreasing subarray, so it shows up in both `upSum` and `downSum`. Adding the two sums without subtracting `nums[i]` once counts every single element twice. For `nums = [1, 3, 5, 7]` this would give `32` instead of the correct `16`.

### Mixing Directions in One Subarray

A consecutive subarray must keep the same step all the way through. `[1, 2, 1]` is not consecutive, because it rises and then falls, even though each neighboring difference is `1` in absolute value. Track the up runs and down runs separately, and reset a run as soon as its own step breaks.

### Integer Overflow

The sum of a long run is as large as about `5 * 10^9`, and `upCount * nums[i]` is too large for a 32-bit integer. Use 64-bit integers for the counts and sums in Java, C++, C#, Kotlin and Rust, and reduce modulo `10^9 + 7` while accumulating.
