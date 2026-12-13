## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Sorting** - Ordering elements so duplicates become adjacent and easy to resolve greedily
- **Greedy Algorithms** - Assigning each element the smallest valid unique value without hurting future choices
- **Counting Sort / Frequency Arrays** - Exploiting bounded non-negative values to achieve linear time complexity

---

## 1. Sorting + Greedy

### Intuition

The order of elements in `nums` does not affect the minimum number of increments needed to make all values distinct. Once `nums` is sorted in non-decreasing order, each element only needs to be strictly greater than all elements placed before it.

Suppose we maintain `nextVal`, the smallest integer that has not yet been assigned to any earlier element. When processing the next element `x`:
- If `x >= nextVal`, we can leave `x` unchanged (0 moves) and advance `nextVal` to `x + 1`.
- If `x < nextVal`, we must increment `x` up to `nextVal` (`nextVal - x` moves) and advance `nextVal` to `nextVal + 1`.

Combining both cases, `x` takes the value `chosen = max(x, nextVal)`, adds `chosen - x` moves, and updates `nextVal = chosen + 1`.

### Algorithm

1. Sort `nums` in ascending order.
2. Initialize `moves = 0` and `nextVal = 0`.
3. For each number `x` in the sorted array:
    - Set `chosen = max(x, nextVal)`.
    - Add `chosen - x` to `moves`.
    - Set `nextVal = chosen + 1`.
4. Return `moves`.

::tabs-start

```python
class Solution:
    def minIncrementForUnique(self, nums: List[int]) -> int:
        nums.sort()
        moves = 0
        next_val = 0

        for x in nums:
            chosen = max(x, next_val)
            moves += chosen - x
            next_val = chosen + 1

        return moves
```

```java
public class Solution {
    public int minIncrementForUnique(int[] nums) {
        Arrays.sort(nums);
        int moves = 0;
        int nextVal = 0;

        for (int x : nums) {
            int chosen = Math.max(x, nextVal);
            moves += chosen - x;
            nextVal = chosen + 1;
        }

        return moves;
    }
}
```

```cpp
class Solution {
public:
    int minIncrementForUnique(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        int moves = 0;
        int nextVal = 0;

        for (int x : nums) {
            int chosen = max(x, nextVal);
            moves += chosen - x;
            nextVal = chosen + 1;
        }

        return moves;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    minIncrementForUnique(nums) {
        nums.sort((a, b) => a - b);
        let moves = 0;
        let nextVal = 0;

        for (const x of nums) {
            const chosen = Math.max(x, nextVal);
            moves += chosen - x;
            nextVal = chosen + 1;
        }

        return moves;
    }
}
```

```csharp
public class Solution {
    public int MinIncrementForUnique(int[] nums) {
        Array.Sort(nums);
        int moves = 0;
        int nextVal = 0;

        foreach (int x in nums) {
            int chosen = Math.Max(x, nextVal);
            moves += chosen - x;
            nextVal = chosen + 1;
        }

        return moves;
    }
}
```

```go
func minIncrementForUnique(nums []int) int {
	sort.Ints(nums)
	moves := 0
	nextVal := 0

	for _, x := range nums {
		chosen := x
		if nextVal > chosen {
			chosen = nextVal
		}
		moves += chosen - x
		nextVal = chosen + 1
	}

	return moves
}
```

```kotlin
class Solution {
    fun minIncrementForUnique(nums: IntArray): Int {
        nums.sort()
        var moves = 0
        var nextVal = 0

        for (x in nums) {
            val chosen = maxOf(x, nextVal)
            moves += chosen - x
            nextVal = chosen + 1
        }

        return moves
    }
}
```

```swift
class Solution {
    func minIncrementForUnique(_ nums: [Int]) -> Int {
        let sortedNums = nums.sorted()
        var moves = 0
        var nextVal = 0

        for x in sortedNums {
            let chosen = max(x, nextVal)
            moves += chosen - x
            nextVal = chosen + 1
        }

        return moves
    }
}
```

```rust
impl Solution {
    pub fn min_increment_for_unique(mut nums: Vec<i32>) -> i32 {
        nums.sort_unstable();
        let mut moves = 0;
        let mut next_val = 0;

        for x in nums {
            let chosen = x.max(next_val);
            moves += chosen - x;
            next_val = chosen + 1;
        }

        moves
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    minIncrementForUnique(nums: number[]): number {
        nums.sort((a, b) => a - b);
        let moves = 0;
        let nextVal = 0;

        for (const x of nums) {
            const chosen = Math.max(x, nextVal);
            moves += chosen - x;
            nextVal = chosen + 1;
        }

        return moves;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n)$
- Space complexity: $O(1)$ or $O(n)$ depending on the sorting algorithm

> Where $n$ is the length of `nums`.

---

## 2. Counting Sort (Frequency Array)

### Intuition

Because every value in `nums` is bounded by $0 \le \text{nums}[i] \le 10^5$, we can avoid comparison sorting altogether and count frequencies directly. In the worst case, all $n$ elements equal the maximum value $M = \max(\text{nums})$, so the final unique values can extend up to $M + n - 1$.

If we sweep through each value `val` from `0` to `M + n - 1`:
- Whenever `freq[val] > 1`, one copy can stay at `val`, while the remaining `duplicates = freq[val] - 1` copies must each be incremented by at least `1`.
- Carrying those `duplicates` forward to `freq[val + 1]` adds `duplicates` to `moves` (one increment per carried element) and automatically accounts for any further increments they need at larger values.

### Algorithm

1. Find `maxVal`, the maximum element in `nums`.
2. Create an integer array `freq` of size `maxVal + n`, initialized to `0`, and count the occurrences of each value in `nums`.
3. Initialize `moves = 0`.
4. Iterate `val` from `0` to `maxVal + n - 1`:
    - If `freq[val] > 1`:
        - Compute `duplicates = freq[val] - 1`.
        - Add `duplicates` to `freq[val + 1]`.
        - Add `duplicates` to `moves`.
5. Return `moves`.

::tabs-start

```python
class Solution:
    def minIncrementForUnique(self, nums: List[int]) -> int:
        n = len(nums)
        max_val = max(nums)
        freq = [0] * (max_val + n)

        for x in nums:
            freq[x] += 1

        moves = 0
        for val in range(len(freq)):
            if freq[val] > 1:
                duplicates = freq[val] - 1
                freq[val + 1] += duplicates
                moves += duplicates

        return moves
```

```java
public class Solution {
    public int minIncrementForUnique(int[] nums) {
        int n = nums.length;
        int maxVal = 0;
        for (int x : nums) {
            if (x > maxVal) {
                maxVal = x;
            }
        }

        int[] freq = new int[maxVal + n];
        for (int x : nums) {
            freq[x]++;
        }

        int moves = 0;
        for (int val = 0; val < freq.length; val++) {
            if (freq[val] > 1) {
                int duplicates = freq[val] - 1;
                freq[val + 1] += duplicates;
                moves += duplicates;
            }
        }

        return moves;
    }
}
```

```cpp
class Solution {
public:
    int minIncrementForUnique(vector<int>& nums) {
        int n = nums.size();
        int maxVal = 0;
        for (int x : nums) {
            maxVal = max(maxVal, x);
        }

        vector<int> freq(maxVal + n, 0);
        for (int x : nums) {
            freq[x]++;
        }

        int moves = 0;
        for (int val = 0; val < (int)freq.size(); val++) {
            if (freq[val] > 1) {
                int duplicates = freq[val] - 1;
                freq[val + 1] += duplicates;
                moves += duplicates;
            }
        }

        return moves;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    minIncrementForUnique(nums) {
        const n = nums.length;
        let maxVal = 0;
        for (const x of nums) {
            if (x > maxVal) maxVal = x;
        }

        const freq = new Int32Array(maxVal + n);
        for (const x of nums) {
            freq[x]++;
        }

        let moves = 0;
        for (let val = 0; val < freq.length; val++) {
            if (freq[val] > 1) {
                const duplicates = freq[val] - 1;
                freq[val + 1] += duplicates;
                moves += duplicates;
            }
        }

        return moves;
    }
}
```

```csharp
public class Solution {
    public int MinIncrementForUnique(int[] nums) {
        int n = nums.Length;
        int maxVal = 0;
        foreach (int x in nums) {
            if (x > maxVal) {
                maxVal = x;
            }
        }

        int[] freq = new int[maxVal + n];
        foreach (int x in nums) {
            freq[x]++;
        }

        int moves = 0;
        for (int val = 0; val < freq.Length; val++) {
            if (freq[val] > 1) {
                int duplicates = freq[val] - 1;
                freq[val + 1] += duplicates;
                moves += duplicates;
            }
        }

        return moves;
    }
}
```

```go
func minIncrementForUnique(nums []int) int {
	n := len(nums)
	maxVal := 0
	for _, x := range nums {
		if x > maxVal {
			maxVal = x
		}
	}

	freq := make([]int, maxVal+n)
	for _, x := range nums {
		freq[x]++
	}

	moves := 0
	for val := 0; val < len(freq); val++ {
		if freq[val] > 1 {
			duplicates := freq[val] - 1
			freq[val+1] += duplicates
			moves += duplicates
		}
	}

	return moves
}
```

```kotlin
class Solution {
    fun minIncrementForUnique(nums: IntArray): Int {
        val n = nums.size
        var maxVal = 0
        for (x in nums) {
            if (x > maxVal) {
                maxVal = x
            }
        }

        val freq = IntArray(maxVal + n)
        for (x in nums) {
            freq[x]++
        }

        var moves = 0
        for (valIdx in freq.indices) {
            if (freq[valIdx] > 1) {
                val duplicates = freq[valIdx] - 1
                freq[valIdx + 1] += duplicates
                moves += duplicates
            }
        }

        return moves
    }
}
```

```swift
class Solution {
    func minIncrementForUnique(_ nums: [Int]) -> Int {
        let n = nums.count
        let maxVal = nums.max() ?? 0
        var freq = Array(repeating: 0, count: maxVal + n)

        for x in nums {
            freq[x] += 1
        }

        var moves = 0
        for val in 0..<freq.count {
            if freq[val] > 1 {
                let duplicates = freq[val] - 1
                freq[val + 1] += duplicates
                moves += duplicates
            }
        }

        return moves
    }
}
```

```rust
impl Solution {
    pub fn min_increment_for_unique(nums: Vec<i32>) -> i32 {
        let n = nums.len();
        let max_val = nums.iter().copied().max().unwrap_or(0) as usize;
        let mut freq = vec![0i32; max_val + n];

        for x in nums {
            freq[x as usize] += 1;
        }

        let mut moves = 0;
        for val in 0..freq.len() {
            if freq[val] > 1 {
                let duplicates = freq[val] - 1;
                freq[val + 1] += duplicates;
                moves += duplicates;
            }
        }

        moves
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    minIncrementForUnique(nums: number[]): number {
        const n = nums.length;
        let maxVal = 0;
        for (const x of nums) {
            if (x > maxVal) maxVal = x;
        }

        const freq = new Int32Array(maxVal + n);
        for (const x of nums) {
            freq[x]++;
        }

        let moves = 0;
        for (let val = 0; val < freq.length; val++) {
            if (freq[val] > 1) {
                const duplicates = freq[val] - 1;
                freq[val + 1] += duplicates;
                moves += duplicates;
            }
        }

        return moves;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n + M)$
- Space complexity: $O(n + M)$

> Where $n$ is the length of `nums` and $M$ is the maximum value in `nums`.

---

## Common Pitfalls

### Sizing the Frequency Array Only Up to `max(nums)`

In the counting sort approach, duplicates at `maxVal` overflow into `maxVal + 1`, `maxVal + 2`, and up to `maxVal + n - 1` when all elements are equal. Allocating `freq` with only `maxVal + 1` slots either causes an out-of-bounds write or forgets to count the moves for the carried duplicates past `maxVal`.

### Intermediate Overflow with Closed-Form Triangular Sums

If you stop the counting sweep at `maxVal` and try to compute the remaining moves for `k` leftover duplicates as `k * (k - 1) / 2`, the product `k * (k - 1)` overflows a signed 32-bit integer when `k = 65,536` (even though the final answer fits in 32 bits). Either use 64-bit arithmetic for that product or extend `freq` to `maxVal + n` so increments are accumulated linearly.

### Using Lexicographic Sort in JavaScript or TypeScript

Calling `nums.sort()` without a comparator in JavaScript or TypeScript sorts numbers as strings (placing `10` before `2`). Always pass `(a, b) => a - b` when sorting numeric arrays.
