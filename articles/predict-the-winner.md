## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Recursion** - Breaking a game state into smaller states after one move
- **Minimax Thinking** - Assuming the opponent also plays their best move, and scoring a state by the difference between the two players
- **Dynamic Programming (Intervals)** - Storing an answer for every subarray `nums[l..r]` and filling the table from short intervals to long ones

---

## 1. Recursion (Score Difference)

### Intuition

Instead of tracking both scores, track one number: the current player's score minus the opponent's score, from the current player's point of view. Let `diff(l, r)` be the best value of that difference when the remaining numbers are `nums[l..r]` and it is our turn.

The current player takes either end. If they take `nums[l]`, they gain `nums[l]`, and then the opponent faces `nums[l + 1..r]` and gets their own best difference `diff(l + 1, r)`, which counts against us. So taking the left end is worth `nums[l] - diff(l + 1, r)`, and taking the right end is worth `nums[r] - diff(l, r - 1)`. Player 1 wins or ties exactly when `diff(0, n - 1) >= 0`.

### Algorithm

1. Define `diff(l, r)`:
    - If `l == r`, return `nums[l]` since only one number is left.
    - Otherwise return `max(nums[l] - diff(l + 1, r), nums[r] - diff(l, r - 1))`.
2. Return `true` if `diff(0, n - 1) >= 0`, otherwise `false`.

::tabs-start

```python
class Solution:
    def predictTheWinner(self, nums: List[int]) -> bool:
        def diff(l, r):
            if l == r:
                return nums[l]
            return max(nums[l] - diff(l + 1, r), nums[r] - diff(l, r - 1))

        return diff(0, len(nums) - 1) >= 0
```

```java
public class Solution {
    public boolean predictTheWinner(int[] nums) {
        return diff(nums, 0, nums.length - 1) >= 0;
    }

    private int diff(int[] nums, int l, int r) {
        if (l == r) {
            return nums[l];
        }
        return Math.max(nums[l] - diff(nums, l + 1, r), nums[r] - diff(nums, l, r - 1));
    }
}
```

```cpp
class Solution {
public:
    bool predictTheWinner(vector<int>& nums) {
        return diff(nums, 0, nums.size() - 1) >= 0;
    }

private:
    int diff(vector<int>& nums, int l, int r) {
        if (l == r) {
            return nums[l];
        }
        return max(nums[l] - diff(nums, l + 1, r), nums[r] - diff(nums, l, r - 1));
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @return {boolean}
     */
    predictTheWinner(nums) {
        const diff = (l, r) => {
            if (l === r) {
                return nums[l];
            }
            return Math.max(nums[l] - diff(l + 1, r), nums[r] - diff(l, r - 1));
        };

        return diff(0, nums.length - 1) >= 0;
    }
}
```

```csharp
public class Solution {
    public bool PredictTheWinner(int[] nums) {
        return Diff(nums, 0, nums.Length - 1) >= 0;
    }

    private int Diff(int[] nums, int l, int r) {
        if (l == r) {
            return nums[l];
        }
        return Math.Max(nums[l] - Diff(nums, l + 1, r), nums[r] - Diff(nums, l, r - 1));
    }
}
```

```go
func predictTheWinner(nums []int) bool {
    var diff func(l, r int) int
    diff = func(l, r int) int {
        if l == r {
            return nums[l]
        }
        a := nums[l] - diff(l+1, r)
        b := nums[r] - diff(l, r-1)
        if a > b {
            return a
        }
        return b
    }

    return diff(0, len(nums)-1) >= 0
}
```

```kotlin
class Solution {
    fun predictTheWinner(nums: IntArray): Boolean {
        fun diff(l: Int, r: Int): Int {
            if (l == r) {
                return nums[l]
            }
            return maxOf(nums[l] - diff(l + 1, r), nums[r] - diff(l, r - 1))
        }

        return diff(0, nums.size - 1) >= 0
    }
}
```

```swift
class Solution {
    func predictTheWinner(_ nums: [Int]) -> Bool {
        func diff(_ l: Int, _ r: Int) -> Int {
            if l == r {
                return nums[l]
            }
            return max(nums[l] - diff(l + 1, r), nums[r] - diff(l, r - 1))
        }

        return diff(0, nums.count - 1) >= 0
    }
}
```

```rust
impl Solution {
    pub fn predict_the_winner(nums: Vec<i32>) -> bool {
        fn diff(nums: &Vec<i32>, l: usize, r: usize) -> i32 {
            if l == r {
                return nums[l];
            }
            (nums[l] - diff(nums, l + 1, r)).max(nums[r] - diff(nums, l, r - 1))
        }

        diff(&nums, 0, nums.len() - 1) >= 0
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @return {boolean}
     */
    predictTheWinner(nums: number[]): boolean {
        const diff = (l: number, r: number): number => {
            if (l === r) {
                return nums[l];
            }
            return Math.max(nums[l] - diff(l + 1, r), nums[r] - diff(l, r - 1));
        };

        return diff(0, nums.length - 1) >= 0;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(2^n)$
- Space complexity: $O(n)$

> Where $n$ is the length of `nums`.

---

## 2. Dynamic Programming (2-D Table)

### Intuition

The recursion keeps asking for the same subarrays. For example, taking left then right and taking right then left both leave `nums[l + 1..r - 1]`. There are only $O(n^2)$ different subarrays, so we store `dp[l][r] = diff(l, r)` and fill the table by interval length.

A single element is its own answer: `dp[i][i] = nums[i]`. Longer intervals use the same transition as the recursion, and each one reads two shorter intervals (`dp[l + 1][r]` and `dp[l][r - 1]`). Going `l` from right to left and `r` from left to right guarantees those cells are ready.

### Algorithm

1. Create an `n x n` table `dp` and set `dp[i][i] = nums[i]` for every `i`.
2. For `l` from `n - 2` down to `0`, and for `r` from `l + 1` to `n - 1`:
    - `dp[l][r] = max(nums[l] - dp[l + 1][r], nums[r] - dp[l][r - 1])`.
3. Return `true` if `dp[0][n - 1] >= 0`, otherwise `false`.

::tabs-start

```python
class Solution:
    def predictTheWinner(self, nums: List[int]) -> bool:
        n = len(nums)
        dp = [[0] * n for _ in range(n)]
        for i in range(n):
            dp[i][i] = nums[i]

        for l in range(n - 2, -1, -1):
            for r in range(l + 1, n):
                dp[l][r] = max(nums[l] - dp[l + 1][r], nums[r] - dp[l][r - 1])

        return dp[0][n - 1] >= 0
```

```java
public class Solution {
    public boolean predictTheWinner(int[] nums) {
        int n = nums.length;
        int[][] dp = new int[n][n];
        for (int i = 0; i < n; i++) {
            dp[i][i] = nums[i];
        }

        for (int l = n - 2; l >= 0; l--) {
            for (int r = l + 1; r < n; r++) {
                dp[l][r] = Math.max(nums[l] - dp[l + 1][r], nums[r] - dp[l][r - 1]);
            }
        }

        return dp[0][n - 1] >= 0;
    }
}
```

```cpp
class Solution {
public:
    bool predictTheWinner(vector<int>& nums) {
        int n = nums.size();
        vector<vector<int>> dp(n, vector<int>(n, 0));
        for (int i = 0; i < n; i++) {
            dp[i][i] = nums[i];
        }

        for (int l = n - 2; l >= 0; l--) {
            for (int r = l + 1; r < n; r++) {
                dp[l][r] = max(nums[l] - dp[l + 1][r], nums[r] - dp[l][r - 1]);
            }
        }

        return dp[0][n - 1] >= 0;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @return {boolean}
     */
    predictTheWinner(nums) {
        const n = nums.length;
        const dp = Array.from({ length: n }, () => new Array(n).fill(0));
        for (let i = 0; i < n; i++) {
            dp[i][i] = nums[i];
        }

        for (let l = n - 2; l >= 0; l--) {
            for (let r = l + 1; r < n; r++) {
                dp[l][r] = Math.max(nums[l] - dp[l + 1][r], nums[r] - dp[l][r - 1]);
            }
        }

        return dp[0][n - 1] >= 0;
    }
}
```

```csharp
public class Solution {
    public bool PredictTheWinner(int[] nums) {
        int n = nums.Length;
        int[,] dp = new int[n, n];
        for (int i = 0; i < n; i++) {
            dp[i, i] = nums[i];
        }

        for (int l = n - 2; l >= 0; l--) {
            for (int r = l + 1; r < n; r++) {
                dp[l, r] = Math.Max(nums[l] - dp[l + 1, r], nums[r] - dp[l, r - 1]);
            }
        }

        return dp[0, n - 1] >= 0;
    }
}
```

```go
func predictTheWinner(nums []int) bool {
    n := len(nums)
    dp := make([][]int, n)
    for i := range dp {
        dp[i] = make([]int, n)
        dp[i][i] = nums[i]
    }

    for l := n - 2; l >= 0; l-- {
        for r := l + 1; r < n; r++ {
            a := nums[l] - dp[l+1][r]
            b := nums[r] - dp[l][r-1]
            if a > b {
                dp[l][r] = a
            } else {
                dp[l][r] = b
            }
        }
    }

    return dp[0][n-1] >= 0
}
```

```kotlin
class Solution {
    fun predictTheWinner(nums: IntArray): Boolean {
        val n = nums.size
        val dp = Array(n) { IntArray(n) }
        for (i in 0 until n) {
            dp[i][i] = nums[i]
        }

        for (l in n - 2 downTo 0) {
            for (r in l + 1 until n) {
                dp[l][r] = maxOf(nums[l] - dp[l + 1][r], nums[r] - dp[l][r - 1])
            }
        }

        return dp[0][n - 1] >= 0
    }
}
```

```swift
class Solution {
    func predictTheWinner(_ nums: [Int]) -> Bool {
        let n = nums.count
        var dp = Array(repeating: Array(repeating: 0, count: n), count: n)
        for i in 0..<n {
            dp[i][i] = nums[i]
        }

        if n >= 2 {
            for l in stride(from: n - 2, through: 0, by: -1) {
                for r in (l + 1)..<n {
                    dp[l][r] = max(nums[l] - dp[l + 1][r], nums[r] - dp[l][r - 1])
                }
            }
        }

        return dp[0][n - 1] >= 0
    }
}
```

```rust
impl Solution {
    pub fn predict_the_winner(nums: Vec<i32>) -> bool {
        let n = nums.len();
        let mut dp = vec![vec![0; n]; n];
        for i in 0..n {
            dp[i][i] = nums[i];
        }

        for l in (0..n.saturating_sub(1)).rev() {
            for r in l + 1..n {
                dp[l][r] = (nums[l] - dp[l + 1][r]).max(nums[r] - dp[l][r - 1]);
            }
        }

        dp[0][n - 1] >= 0
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @return {boolean}
     */
    predictTheWinner(nums: number[]): boolean {
        const n = nums.length;
        const dp: number[][] = Array.from({ length: n }, () => new Array(n).fill(0));
        for (let i = 0; i < n; i++) {
            dp[i][i] = nums[i];
        }

        for (let l = n - 2; l >= 0; l--) {
            for (let r = l + 1; r < n; r++) {
                dp[l][r] = Math.max(nums[l] - dp[l + 1][r], nums[r] - dp[l][r - 1]);
            }
        }

        return dp[0][n - 1] >= 0;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^2)$
- Space complexity: $O(n^2)$

> Where $n$ is the length of `nums`.

---

## 3. Dynamic Programming (1-D Array)

### Intuition

Row `l` of the table only reads row `l + 1` and earlier cells of its own row. So one array is enough: keep `dp[r]` holding the value for the current left end `l`. Before it is overwritten, `dp[r]` still holds the old `dp[l + 1][r]`, and `dp[r - 1]` has already been updated to `dp[l][r - 1]` because we move `r` from left to right.

### Algorithm

1. Create `dp` as a copy of `nums`, so `dp[i] = nums[i]` (the single-element intervals).
2. For `l` from `n - 2` down to `0`, and for `r` from `l + 1` to `n - 1`:
    - `dp[r] = max(nums[l] - dp[r], nums[r] - dp[r - 1])`.
3. Return `true` if `dp[n - 1] >= 0`, otherwise `false`.

::tabs-start

```python
class Solution:
    def predictTheWinner(self, nums: List[int]) -> bool:
        n = len(nums)
        dp = nums[:]

        for l in range(n - 2, -1, -1):
            for r in range(l + 1, n):
                dp[r] = max(nums[l] - dp[r], nums[r] - dp[r - 1])

        return dp[n - 1] >= 0
```

```java
public class Solution {
    public boolean predictTheWinner(int[] nums) {
        int n = nums.length;
        int[] dp = nums.clone();

        for (int l = n - 2; l >= 0; l--) {
            for (int r = l + 1; r < n; r++) {
                dp[r] = Math.max(nums[l] - dp[r], nums[r] - dp[r - 1]);
            }
        }

        return dp[n - 1] >= 0;
    }
}
```

```cpp
class Solution {
public:
    bool predictTheWinner(vector<int>& nums) {
        int n = nums.size();
        vector<int> dp(nums);

        for (int l = n - 2; l >= 0; l--) {
            for (int r = l + 1; r < n; r++) {
                dp[r] = max(nums[l] - dp[r], nums[r] - dp[r - 1]);
            }
        }

        return dp[n - 1] >= 0;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @return {boolean}
     */
    predictTheWinner(nums) {
        const n = nums.length;
        const dp = [...nums];

        for (let l = n - 2; l >= 0; l--) {
            for (let r = l + 1; r < n; r++) {
                dp[r] = Math.max(nums[l] - dp[r], nums[r] - dp[r - 1]);
            }
        }

        return dp[n - 1] >= 0;
    }
}
```

```csharp
public class Solution {
    public bool PredictTheWinner(int[] nums) {
        int n = nums.Length;
        int[] dp = (int[])nums.Clone();

        for (int l = n - 2; l >= 0; l--) {
            for (int r = l + 1; r < n; r++) {
                dp[r] = Math.Max(nums[l] - dp[r], nums[r] - dp[r - 1]);
            }
        }

        return dp[n - 1] >= 0;
    }
}
```

```go
func predictTheWinner(nums []int) bool {
    n := len(nums)
    dp := make([]int, n)
    copy(dp, nums)

    for l := n - 2; l >= 0; l-- {
        for r := l + 1; r < n; r++ {
            a := nums[l] - dp[r]
            b := nums[r] - dp[r-1]
            if a > b {
                dp[r] = a
            } else {
                dp[r] = b
            }
        }
    }

    return dp[n-1] >= 0
}
```

```kotlin
class Solution {
    fun predictTheWinner(nums: IntArray): Boolean {
        val n = nums.size
        val dp = nums.copyOf()

        for (l in n - 2 downTo 0) {
            for (r in l + 1 until n) {
                dp[r] = maxOf(nums[l] - dp[r], nums[r] - dp[r - 1])
            }
        }

        return dp[n - 1] >= 0
    }
}
```

```swift
class Solution {
    func predictTheWinner(_ nums: [Int]) -> Bool {
        let n = nums.count
        var dp = nums

        if n >= 2 {
            for l in stride(from: n - 2, through: 0, by: -1) {
                for r in (l + 1)..<n {
                    dp[r] = max(nums[l] - dp[r], nums[r] - dp[r - 1])
                }
            }
        }

        return dp[n - 1] >= 0
    }
}
```

```rust
impl Solution {
    pub fn predict_the_winner(nums: Vec<i32>) -> bool {
        let n = nums.len();
        let mut dp = nums.clone();

        for l in (0..n.saturating_sub(1)).rev() {
            for r in l + 1..n {
                dp[r] = (nums[l] - dp[r]).max(nums[r] - dp[r - 1]);
            }
        }

        dp[n - 1] >= 0
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @return {boolean}
     */
    predictTheWinner(nums: number[]): boolean {
        const n = nums.length;
        const dp: number[] = [...nums];

        for (let l = n - 2; l >= 0; l--) {
            for (let r = l + 1; r < n; r++) {
                dp[r] = Math.max(nums[l] - dp[r], nums[r] - dp[r - 1]);
            }
        }

        return dp[n - 1] >= 0;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^2)$
- Space complexity: $O(n)$

> Where $n$ is the length of `nums`.

---

## Common Pitfalls

### Greedily Taking the Larger End

Taking the bigger of the two ends each turn is not optimal, because it can expose a large number to the opponent. In `[1,5,2]` and `[1,5,233,7]` the best move depends on what the opponent can reach next, which is why the whole game needs to be searched or tabulated.

### Forgetting That Ties Go to Player 1

Player 1 wins when their score is greater than **or equal to** Player 2's. Check `diff >= 0`, not `diff > 0`; otherwise inputs like `[0]` or `[1,1]` return the wrong answer.

### Adding the Opponent's Best Instead of Subtracting It

Because `diff` is measured from the current player's side, the recursive value belongs to the opponent and must be subtracted: `nums[l] - diff(l + 1, r)`. Adding it would reward the player for points the opponent collects.
