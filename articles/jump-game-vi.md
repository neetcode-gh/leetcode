## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Dynamic Programming** - Defining `dp[i]` as the best score for reaching index `i` and building it from earlier states
- **Sliding Window** - Looking only at the last `k` states when computing the next one
- **Monotonic Deque** - Keeping the maximum of a sliding window available in $O(1)$ time

---

## 1. Dynamic Programming (Brute Force)

### Intuition

Let `dp[i]` be the maximum score of any path that starts at index `0` and ends at index `i`. The last jump into `i` came from some index `j` with `i - k <= j < i`, so the best path to `i` is the best path to one of those `j` plus `nums[i]`. Since every `nums[i]` is added regardless of where we came from, we simply pick the `j` with the largest `dp[j]`.

The base case is `dp[0] = nums[0]`, and the answer is `dp[n - 1]`. Scanning all `k` candidates for every index is simple, but it can take $O(n \cdot k)$ time.

### Algorithm

1. Create an array `dp` of size `n` and set `dp[0] = nums[0]`.
2. For each index `i` from `1` to `n - 1`:
    - Find `best`, the maximum of `dp[j]` for `j` from `max(0, i - k)` to `i - 1`.
    - Set `dp[i] = nums[i] + best`.
3. Return `dp[n - 1]`.

::tabs-start

```python
class Solution:
    def maxResult(self, nums: List[int], k: int) -> int:
        n = len(nums)
        dp = [0] * n
        dp[0] = nums[0]

        for i in range(1, n):
            best = dp[i - 1]
            for j in range(max(0, i - k), i):
                best = max(best, dp[j])
            dp[i] = nums[i] + best

        return dp[n - 1]
```

```java
public class Solution {
    public int maxResult(int[] nums, int k) {
        int n = nums.length;
        int[] dp = new int[n];
        dp[0] = nums[0];

        for (int i = 1; i < n; i++) {
            int best = dp[i - 1];
            for (int j = Math.max(0, i - k); j < i; j++) {
                best = Math.max(best, dp[j]);
            }
            dp[i] = nums[i] + best;
        }

        return dp[n - 1];
    }
}
```

```cpp
class Solution {
public:
    int maxResult(vector<int>& nums, int k) {
        int n = nums.size();
        vector<int> dp(n);
        dp[0] = nums[0];

        for (int i = 1; i < n; i++) {
            int best = dp[i - 1];
            for (int j = max(0, i - k); j < i; j++) {
                best = max(best, dp[j]);
            }
            dp[i] = nums[i] + best;
        }

        return dp[n - 1];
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
    maxResult(nums, k) {
        const n = nums.length;
        const dp = new Array(n).fill(0);
        dp[0] = nums[0];

        for (let i = 1; i < n; i++) {
            let best = dp[i - 1];
            for (let j = Math.max(0, i - k); j < i; j++) {
                best = Math.max(best, dp[j]);
            }
            dp[i] = nums[i] + best;
        }

        return dp[n - 1];
    }
}
```

```csharp
public class Solution {
    public int MaxResult(int[] nums, int k) {
        int n = nums.Length;
        int[] dp = new int[n];
        dp[0] = nums[0];

        for (int i = 1; i < n; i++) {
            int best = dp[i - 1];
            for (int j = Math.Max(0, i - k); j < i; j++) {
                best = Math.Max(best, dp[j]);
            }
            dp[i] = nums[i] + best;
        }

        return dp[n - 1];
    }
}
```

```go
func maxResult(nums []int, k int) int {
    n := len(nums)
    dp := make([]int, n)
    dp[0] = nums[0]

    for i := 1; i < n; i++ {
        best := dp[i-1]
        for j := max(0, i-k); j < i; j++ {
            best = max(best, dp[j])
        }
        dp[i] = nums[i] + best
    }

    return dp[n-1]
}
```

```kotlin
class Solution {
    fun maxResult(nums: IntArray, k: Int): Int {
        val n = nums.size
        val dp = IntArray(n)
        dp[0] = nums[0]

        for (i in 1 until n) {
            var best = dp[i - 1]
            for (j in maxOf(0, i - k) until i) {
                best = maxOf(best, dp[j])
            }
            dp[i] = nums[i] + best
        }

        return dp[n - 1]
    }
}
```

```swift
class Solution {
    func maxResult(_ nums: [Int], _ k: Int) -> Int {
        let n = nums.count
        var dp = [Int](repeating: 0, count: n)
        dp[0] = nums[0]

        for i in stride(from: 1, to: n, by: 1) {
            var best = dp[i - 1]
            for j in max(0, i - k)..<i {
                best = max(best, dp[j])
            }
            dp[i] = nums[i] + best
        }

        return dp[n - 1]
    }
}
```

```rust
impl Solution {
    pub fn max_result(nums: Vec<i32>, k: i32) -> i32 {
        let n = nums.len();
        let k = k as usize;
        let mut dp = vec![0; n];
        dp[0] = nums[0];

        for i in 1..n {
            let mut best = dp[i - 1];
            for j in i.saturating_sub(k)..i {
                best = best.max(dp[j]);
            }
            dp[i] = nums[i] + best;
        }

        dp[n - 1]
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
    maxResult(nums: number[], k: number): number {
        const n = nums.length;
        const dp: number[] = new Array(n).fill(0);
        dp[0] = nums[0];

        for (let i = 1; i < n; i++) {
            let best = dp[i - 1];
            for (let j = Math.max(0, i - k); j < i; j++) {
                best = Math.max(best, dp[j]);
            }
            dp[i] = nums[i] + best;
        }

        return dp[n - 1];
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot k)$
- Space complexity: $O(n)$

> Where $n$ is the length of the array `nums` and $k$ is the maximum jump length.

---

## 2. Dynamic Programming (Monotonic Deque)

### Intuition

The slow part of the brute force is finding the maximum `dp` value over the last `k` indices. That is exactly a sliding window maximum, which a monotonic deque answers in amortized $O(1)$.

The deque stores indices whose `dp` values are in decreasing order from front to back, so the front always holds the best index in the window. Before using it, drop the front if it is more than `k` steps behind `i`. After computing `dp[i]`, pop every index from the back whose `dp` value is not larger than `dp[i]`: such an index is both older and no better than `i`, so it can never be the best choice again. Then push `i`.

### Algorithm

1. Set `dp[0] = nums[0]` and put index `0` in the deque.
2. For each index `i` from `1` to `n - 1`:
    - If the front index is less than `i - k`, remove it from the front.
    - Set `dp[i] = dp[front] + nums[i]`.
    - While the back index has `dp` value less than or equal to `dp[i]`, remove it from the back.
    - Push `i` onto the back.
3. Return `dp[n - 1]`.

::tabs-start

```python
class Solution:
    def maxResult(self, nums: List[int], k: int) -> int:
        dp = [0] * len(nums)
        dp[0] = nums[0]
        q = deque([0])

        for i in range(1, len(nums)):
            if q[0] < i - k:
                q.popleft()
            dp[i] = dp[q[0]] + nums[i]
            while q and dp[q[-1]] <= dp[i]:
                q.pop()
            q.append(i)

        return dp[-1]
```

```java
public class Solution {
    public int maxResult(int[] nums, int k) {
        int n = nums.length;
        int[] dp = new int[n];
        dp[0] = nums[0];
        Deque<Integer> q = new ArrayDeque<>();
        q.addLast(0);

        for (int i = 1; i < n; i++) {
            if (q.peekFirst() < i - k) {
                q.pollFirst();
            }
            dp[i] = dp[q.peekFirst()] + nums[i];
            while (!q.isEmpty() && dp[q.peekLast()] <= dp[i]) {
                q.pollLast();
            }
            q.addLast(i);
        }

        return dp[n - 1];
    }
}
```

```cpp
class Solution {
public:
    int maxResult(vector<int>& nums, int k) {
        int n = nums.size();
        vector<int> dp(n);
        dp[0] = nums[0];
        deque<int> q;
        q.push_back(0);

        for (int i = 1; i < n; i++) {
            if (q.front() < i - k) {
                q.pop_front();
            }
            dp[i] = dp[q.front()] + nums[i];
            while (!q.empty() && dp[q.back()] <= dp[i]) {
                q.pop_back();
            }
            q.push_back(i);
        }

        return dp[n - 1];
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
    maxResult(nums, k) {
        const n = nums.length;
        const dp = new Array(n).fill(0);
        dp[0] = nums[0];
        const q = [0];
        let head = 0;

        for (let i = 1; i < n; i++) {
            if (q[head] < i - k) {
                head++;
            }
            dp[i] = dp[q[head]] + nums[i];
            while (q.length > head && dp[q[q.length - 1]] <= dp[i]) {
                q.pop();
            }
            q.push(i);
        }

        return dp[n - 1];
    }
}
```

```csharp
public class Solution {
    public int MaxResult(int[] nums, int k) {
        int n = nums.Length;
        int[] dp = new int[n];
        dp[0] = nums[0];
        LinkedList<int> q = new LinkedList<int>();
        q.AddLast(0);

        for (int i = 1; i < n; i++) {
            if (q.First.Value < i - k) {
                q.RemoveFirst();
            }
            dp[i] = dp[q.First.Value] + nums[i];
            while (q.Count > 0 && dp[q.Last.Value] <= dp[i]) {
                q.RemoveLast();
            }
            q.AddLast(i);
        }

        return dp[n - 1];
    }
}
```

```go
func maxResult(nums []int, k int) int {
    n := len(nums)
    dp := make([]int, n)
    dp[0] = nums[0]
    q := []int{0}

    for i := 1; i < n; i++ {
        if q[0] < i-k {
            q = q[1:]
        }
        dp[i] = dp[q[0]] + nums[i]
        for len(q) > 0 && dp[q[len(q)-1]] <= dp[i] {
            q = q[:len(q)-1]
        }
        q = append(q, i)
    }

    return dp[n-1]
}
```

```kotlin
class Solution {
    fun maxResult(nums: IntArray, k: Int): Int {
        val n = nums.size
        val dp = IntArray(n)
        dp[0] = nums[0]
        val q = ArrayDeque<Int>()
        q.addLast(0)

        for (i in 1 until n) {
            if (q.first() < i - k) {
                q.removeFirst()
            }
            dp[i] = dp[q.first()] + nums[i]
            while (q.isNotEmpty() && dp[q.last()] <= dp[i]) {
                q.removeLast()
            }
            q.addLast(i)
        }

        return dp[n - 1]
    }
}
```

```swift
class Solution {
    func maxResult(_ nums: [Int], _ k: Int) -> Int {
        let n = nums.count
        var dp = [Int](repeating: 0, count: n)
        dp[0] = nums[0]
        var q = [0]
        var head = 0

        for i in stride(from: 1, to: n, by: 1) {
            if q[head] < i - k {
                head += 1
            }
            dp[i] = dp[q[head]] + nums[i]
            while q.count > head && dp[q[q.count - 1]] <= dp[i] {
                q.removeLast()
            }
            q.append(i)
        }

        return dp[n - 1]
    }
}
```

```rust
impl Solution {
    pub fn max_result(nums: Vec<i32>, k: i32) -> i32 {
        let n = nums.len();
        let k = k as usize;
        let mut dp = vec![0; n];
        dp[0] = nums[0];
        let mut q: VecDeque<usize> = VecDeque::new();
        q.push_back(0);

        for i in 1..n {
            if *q.front().unwrap() + k < i {
                q.pop_front();
            }
            dp[i] = dp[*q.front().unwrap()] + nums[i];
            while let Some(&back) = q.back() {
                if dp[back] <= dp[i] {
                    q.pop_back();
                } else {
                    break;
                }
            }
            q.push_back(i);
        }

        dp[n - 1]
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
    maxResult(nums: number[], k: number): number {
        const n = nums.length;
        const dp: number[] = new Array(n).fill(0);
        dp[0] = nums[0];
        const q: number[] = [0];
        let head = 0;

        for (let i = 1; i < n; i++) {
            if (q[head] < i - k) {
                head++;
            }
            dp[i] = dp[q[head]] + nums[i];
            while (q.length > head && dp[q[q.length - 1]] <= dp[i]) {
                q.pop();
            }
            q.push(i);
        }

        return dp[n - 1];
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the length of the array `nums`.

---

## Common Pitfalls

### Forgetting to Expire Indices Older Than `k`

The deque front must be within `k` steps of the current index. Skipping the check `q[0] < i - k` lets the algorithm jump from an index that is too far back and return a score that is not reachable. Only one index can fall out of the window per step, so a single `if` is enough.

### Using the Wrong Comparison When Popping the Back

Popping while `dp[back] <= dp[i]` keeps the deque strictly decreasing, so the front is always the maximum. Using the wrong direction (or comparing `nums` instead of `dp`) keeps worse candidates ahead of better ones and gives wrong scores.

### Initializing the Maximum to Zero

The values in `dp` can be negative, so the best predecessor may also be negative. For `nums = [-1,-2,-3]` every path is forced to add negatives, and starting a running maximum at `0` would pretend there is a free jump that adds nothing. Seed the maximum with a real `dp` value, such as `dp[i - 1]`.
