## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Greedy Algorithms** - Making forced left-to-right decisions when each index has only one valid remaining flip
- **Sliding Window & Queues** - Tracking active operations whose effects expire after `k` steps
- **Difference Arrays & Bitwise XOR** - Maintaining parity of overlapping range flips in $O(1)$ time per index

---

## 1. Sliding Window (Queue)

### Intuition

Scan `nums` from left to right. At index `0`, the only subarray of length `k` that affects `nums[0]` is `[0, k - 1]`. More generally, once every index before `i` has been turned into `1`, the only way to fix a `0` at index `i` without disturbing earlier indices is to start a flip at `i` covering `[i, i + k - 1]`.

Because flipping `k` elements explicitly each time would take $O(n \cdot k)$ time, we instead keep a queue of the starting indices of all currently active flips. Any flip that started at index `i - k` or earlier no longer affects index `i`, so we remove it from the front of the queue. The parity of the queue's size tells us whether `nums[i]` has been flipped an odd or even number of times.

### Algorithm

1. Initialize an empty queue `q` and a flip counter `res = 0`.
2. Iterate `i` from `0` to `n - 1`:
    - While `q` is not empty and `q.front() + k <= i`, pop the front element because that flip has expired.
    - Check if `(nums[i] + q.size()) % 2 == 0` (meaning the current bit is `0`):
        - If `i + k > n`, a full flip of length `k` cannot fit, so return `-1`.
        - Push `i` into `q` and increment `res`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def minKBitFlips(self, nums: List[int], k: int) -> int:
        n = len(nums)
        q = deque()
        res = 0

        for i in range(n):
            while q and q[0] + k <= i:
                q.popleft()
            if (nums[i] + len(q)) % 2 == 0:
                if i + k > n:
                    return -1
                q.append(i)
                res += 1

        return res
```

```java
class Solution {
    public int minKBitFlips(int[] nums, int k) {
        int n = nums.length;
        ArrayDeque<Integer> q = new ArrayDeque<>();
        int res = 0;

        for (int i = 0; i < n; i++) {
            while (!q.isEmpty() && q.peekFirst() + k <= i) {
                q.pollFirst();
            }
            if ((nums[i] + q.size()) % 2 == 0) {
                if (i + k > n) {
                    return -1;
                }
                q.offerLast(i);
                res++;
            }
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int minKBitFlips(vector<int>& nums, int k) {
        int n = nums.size();
        queue<int> q;
        int res = 0;

        for (int i = 0; i < n; i++) {
            while (!q.empty() && q.front() + k <= i) {
                q.pop();
            }
            if ((nums[i] + (int)q.size()) % 2 == 0) {
                if (i + k > n) {
                    return -1;
                }
                q.push(i);
                res++;
            }
        }

        return res;
    }
};
```

```javascript
/**
 * const { Queue } = require('@datastructures-js/queue');
 */

class Solution {
    /**
     * @param {number[]} nums
     * @param {number} k
     * @return {number}
     */
    minKBitFlips(nums, k) {
        const n = nums.length;
        const q = new Queue();
        let res = 0;

        for (let i = 0; i < n; i++) {
            while (!q.isEmpty() && q.front() + k <= i) {
                q.pop();
            }
            if ((nums[i] + q.size()) % 2 === 0) {
                if (i + k > n) {
                    return -1;
                }
                q.push(i);
                res++;
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int MinKBitFlips(int[] nums, int k) {
        int n = nums.Length;
        var q = new Queue<int>();
        int res = 0;

        for (int i = 0; i < n; i++) {
            while (q.Count > 0 && q.Peek() + k <= i) {
                q.Dequeue();
            }
            if ((nums[i] + q.Count) % 2 == 0) {
                if (i + k > n) {
                    return -1;
                }
                q.Enqueue(i);
                res++;
            }
        }

        return res;
    }
}
```

```go
func minKBitFlips(nums []int, k int) int {
    n := len(nums)
    q := []int{}
    res := 0

    for i := 0; i < n; i++ {
        for len(q) > 0 && q[0]+k <= i {
            q = q[1:]
        }
        if (nums[i]+len(q))%2 == 0 {
            if i+k > n {
                return -1
            }
            q = append(q, i)
            res++
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun minKBitFlips(nums: IntArray, k: Int): Int {
        val n = nums.size
        val q = ArrayDeque<Int>()
        var res = 0

        for (i in 0 until n) {
            while (q.isNotEmpty() && q.first() + k <= i) {
                q.removeFirst()
            }
            if ((nums[i] + q.size) % 2 == 0) {
                if (i + k > n) {
                    return -1
                }
                q.addLast(i)
                res++
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func minKBitFlips(_ nums: [Int], _ k: Int) -> Int {
        let n = nums.count
        var q = Deque<Int>()
        var res = 0

        for i in 0..<n {
            while let front = q.first, front + k <= i {
                q.popFirst()
            }
            if (nums[i] + q.count) % 2 == 0 {
                if i + k > n {
                    return -1
                }
                q.append(i)
                res += 1
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn min_k_bit_flips(nums: Vec<i32>, k: i32) -> i32 {
        let n = nums.len();
        let k = k as usize;
        let mut q = VecDeque::new();
        let mut res = 0;

        for i in 0..n {
            while let Some(&front) = q.front() {
                if front + k <= i {
                    q.pop_front();
                } else {
                    break;
                }
            }
            if (nums[i] + (q.len() as i32)) % 2 == 0 {
                if i + k > n {
                    return -1;
                }
                q.push_back(i);
                res += 1;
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
    minKBitFlips(nums: number[], k: number): number {
        const n = nums.length;
        const q = new Queue();
        let res = 0;

        for (let i = 0; i < n; i++) {
            while (!q.isEmpty() && q.front() + k <= i) {
                q.pop();
            }
            if ((nums[i] + q.size()) % 2 === 0) {
                if (i + k > n) {
                    return -1;
                }
                q.push(i);
                res++;
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(k)$

> Where $n$ is the length of `nums` and $k$ is the flip window size.

---

## 2. Difference Array

### Intuition

Instead of storing active flip start indices in a queue, we can use a difference array `diff` of size `n + 1` together with a running XOR parity `flipped`. Starting a flip at index `i` toggles the active flip parity from `i` through `i + k - 1`, which means toggling `flipped` right away and marking `diff[i + k] ^= 1` to undo that flip once we reach `i + k`.

At each index `i`, we XOR `flipped` with `diff[i]` to account for any flip that expires at `i`, then check `(nums[i] ^ flipped) == 0` to decide whether a new flip must begin at `i`.

### Algorithm

1. Create an array `diff` of size `n + 1` initialized to `0`, and set `flipped = 0` and `res = 0`.
2. Iterate `i` from `0` to `n - 1`:
    - Update `flipped ^= diff[i]`.
    - If `(nums[i] ^ flipped) == 0`:
        - If `i + k > n`, return `-1`.
        - Increment `res`, toggle `flipped ^= 1`, and mark `diff[i + k] ^= 1`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def minKBitFlips(self, nums: List[int], k: int) -> int:
        n = len(nums)
        diff = [0] * (n + 1)
        flipped = 0
        res = 0

        for i in range(n):
            flipped ^= diff[i]
            if (nums[i] ^ flipped) == 0:
                if i + k > n:
                    return -1
                res += 1
                flipped ^= 1
                diff[i + k] ^= 1

        return res
```

```java
class Solution {
    public int minKBitFlips(int[] nums, int k) {
        int n = nums.length;
        int[] diff = new int[n + 1];
        int flipped = 0;
        int res = 0;

        for (int i = 0; i < n; i++) {
            flipped ^= diff[i];
            if ((nums[i] ^ flipped) == 0) {
                if (i + k > n) {
                    return -1;
                }
                res++;
                flipped ^= 1;
                diff[i + k] ^= 1;
            }
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int minKBitFlips(vector<int>& nums, int k) {
        int n = nums.size();
        vector<int> diff(n + 1, 0);
        int flipped = 0;
        int res = 0;

        for (int i = 0; i < n; i++) {
            flipped ^= diff[i];
            if ((nums[i] ^ flipped) == 0) {
                if (i + k > n) {
                    return -1;
                }
                res++;
                flipped ^= 1;
                diff[i + k] ^= 1;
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
    minKBitFlips(nums, k) {
        const n = nums.length;
        const diff = new Array(n + 1).fill(0);
        let flipped = 0;
        let res = 0;

        for (let i = 0; i < n; i++) {
            flipped ^= diff[i];
            if ((nums[i] ^ flipped) === 0) {
                if (i + k > n) {
                    return -1;
                }
                res++;
                flipped ^= 1;
                diff[i + k] ^= 1;
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int MinKBitFlips(int[] nums, int k) {
        int n = nums.Length;
        int[] diff = new int[n + 1];
        int flipped = 0;
        int res = 0;

        for (int i = 0; i < n; i++) {
            flipped ^= diff[i];
            if ((nums[i] ^ flipped) == 0) {
                if (i + k > n) {
                    return -1;
                }
                res++;
                flipped ^= 1;
                diff[i + k] ^= 1;
            }
        }

        return res;
    }
}
```

```go
func minKBitFlips(nums []int, k int) int {
    n := len(nums)
    diff := make([]int, n+1)
    flipped, res := 0, 0

    for i := 0; i < n; i++ {
        flipped ^= diff[i]
        if (nums[i] ^ flipped) == 0 {
            if i+k > n {
                return -1
            }
            res++
            flipped ^= 1
            diff[i+k] ^= 1
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun minKBitFlips(nums: IntArray, k: Int): Int {
        val n = nums.size
        val diff = IntArray(n + 1)
        var flipped = 0
        var res = 0

        for (i in 0 until n) {
            flipped = flipped xor diff[i]
            if ((nums[i] xor flipped) == 0) {
                if (i + k > n) {
                    return -1
                }
                res++
                flipped = flipped xor 1
                diff[i + k] = diff[i + k] xor 1
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func minKBitFlips(_ nums: [Int], _ k: Int) -> Int {
        let n = nums.count
        var diff = Array(repeating: 0, count: n + 1)
        var flipped = 0
        var res = 0

        for i in 0..<n {
            flipped ^= diff[i]
            if (nums[i] ^ flipped) == 0 {
                if i + k > n {
                    return -1
                }
                res += 1
                flipped ^= 1
                diff[i + k] ^= 1
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn min_k_bit_flips(nums: Vec<i32>, k: i32) -> i32 {
        let n = nums.len();
        let k = k as usize;
        let mut diff = vec![0; n + 1];
        let mut flipped = 0;
        let mut res = 0;

        for i in 0..n {
            flipped ^= diff[i];
            if (nums[i] ^ flipped) == 0 {
                if i + k > n {
                    return -1;
                }
                res += 1;
                flipped ^= 1;
                diff[i + k] ^= 1;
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
    minKBitFlips(nums: number[], k: number): number {
        const n = nums.length;
        const diff: number[] = new Array(n + 1).fill(0);
        let flipped = 0;
        let res = 0;

        for (let i = 0; i < n; i++) {
            flipped ^= diff[i];
            if ((nums[i] ^ flipped) === 0) {
                if (i + k > n) {
                    return -1;
                }
                res++;
                flipped ^= 1;
                diff[i + k] ^= 1;
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the length of `nums`.

---

## 3. Sliding Window (In-Place)

### Intuition

We can eliminate all auxiliary data structures by reusing `nums` itself to record where flips began. Since every entry of `nums` is originally `0` or `1`, we can set `nums[i] = 2` whenever we start a flip at index `i`.

When we later advance to index `i >= k`, checking `nums[i - k] == 2` immediately tells us whether a flip started `k` positions ago and is now expiring, so we toggle `flipped ^= 1`. This preserves the exact same $O(n)$ pass while reducing extra space to $O(1)$.

### Algorithm

1. Initialize `flipped = 0` and `res = 0`.
2. Iterate `i` from `0` to `n - 1`:
    - If `i >= k` and `nums[i - k] == 2`, toggle `flipped ^= 1` because that flip has exited the window.
    - If `(nums[i] ^ flipped) == 0`:
        - If `i + k > n`, return `-1`.
        - Mark `nums[i] = 2`, toggle `flipped ^= 1`, and increment `res`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def minKBitFlips(self, nums: List[int], k: int) -> int:
        n = len(nums)
        flipped = 0
        res = 0

        for i in range(n):
            if i >= k and nums[i - k] == 2:
                flipped ^= 1
            if (nums[i] ^ flipped) == 0:
                if i + k > n:
                    return -1
                nums[i] = 2
                flipped ^= 1
                res += 1

        return res
```

```java
class Solution {
    public int minKBitFlips(int[] nums, int k) {
        int n = nums.length;
        int flipped = 0;
        int res = 0;

        for (int i = 0; i < n; i++) {
            if (i >= k && nums[i - k] == 2) {
                flipped ^= 1;
            }
            if ((nums[i] ^ flipped) == 0) {
                if (i + k > n) {
                    return -1;
                }
                nums[i] = 2;
                flipped ^= 1;
                res++;
            }
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int minKBitFlips(vector<int>& nums, int k) {
        int n = nums.size();
        int flipped = 0;
        int res = 0;

        for (int i = 0; i < n; i++) {
            if (i >= k && nums[i - k] == 2) {
                flipped ^= 1;
            }
            if ((nums[i] ^ flipped) == 0) {
                if (i + k > n) {
                    return -1;
                }
                nums[i] = 2;
                flipped ^= 1;
                res++;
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
    minKBitFlips(nums, k) {
        const n = nums.length;
        let flipped = 0;
        let res = 0;

        for (let i = 0; i < n; i++) {
            if (i >= k && nums[i - k] === 2) {
                flipped ^= 1;
            }
            if ((nums[i] ^ flipped) === 0) {
                if (i + k > n) {
                    return -1;
                }
                nums[i] = 2;
                flipped ^= 1;
                res++;
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int MinKBitFlips(int[] nums, int k) {
        int n = nums.Length;
        int flipped = 0;
        int res = 0;

        for (int i = 0; i < n; i++) {
            if (i >= k && nums[i - k] == 2) {
                flipped ^= 1;
            }
            if ((nums[i] ^ flipped) == 0) {
                if (i + k > n) {
                    return -1;
                }
                nums[i] = 2;
                flipped ^= 1;
                res++;
            }
        }

        return res;
    }
}
```

```go
func minKBitFlips(nums []int, k int) int {
    n := len(nums)
    flipped, res := 0, 0

    for i := 0; i < n; i++ {
        if i >= k && nums[i-k] == 2 {
            flipped ^= 1
        }
        if (nums[i] ^ flipped) == 0 {
            if i+k > n {
                return -1
            }
            nums[i] = 2
            flipped ^= 1
            res++
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun minKBitFlips(nums: IntArray, k: Int): Int {
        val n = nums.size
        var flipped = 0
        var res = 0

        for (i in 0 until n) {
            if (i >= k && nums[i - k] == 2) {
                flipped = flipped xor 1
            }
            if ((nums[i] xor flipped) == 0) {
                if (i + k > n) {
                    return -1
                }
                nums[i] = 2
                flipped = flipped xor 1
                res++
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func minKBitFlips(_ nums: [Int], _ k: Int) -> Int {
        var nums = nums
        let n = nums.count
        var flipped = 0
        var res = 0

        for i in 0..<n {
            if i >= k && nums[i - k] == 2 {
                flipped ^= 1
            }
            if (nums[i] ^ flipped) == 0 {
                if i + k > n {
                    return -1
                }
                nums[i] = 2
                flipped ^= 1
                res += 1
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn min_k_bit_flips(nums: Vec<i32>, k: i32) -> i32 {
        let mut nums = nums;
        let n = nums.len();
        let k = k as usize;
        let mut flipped = 0;
        let mut res = 0;

        for i in 0..n {
            if i >= k && nums[i - k] == 2 {
                flipped ^= 1;
            }
            if (nums[i] ^ flipped) == 0 {
                if i + k > n {
                    return -1;
                }
                nums[i] = 2;
                flipped ^= 1;
                res += 1;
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
    minKBitFlips(nums: number[], k: number): number {
        const n = nums.length;
        let flipped = 0;
        let res = 0;

        for (let i = 0; i < n; i++) {
            if (i >= k && nums[i - k] === 2) {
                flipped ^= 1;
            }
            if ((nums[i] ^ flipped) === 0) {
                if (i + k > n) {
                    return -1;
                }
                nums[i] = 2;
                flipped ^= 1;
                res++;
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$ extra space when modifying `nums` in-place (note that value-type array parameters such as Swift's `[Int]` incur an $O(n)$ copy on mutation).

> Where $n$ is the length of `nums`.

---

## Common Pitfalls

### Simulating Each Flip Explicitly

Flipping all `k` elements inside a nested loop takes $O(n \cdot k)$ time, which easily exceeds the time limit when `n = 100000` and `k` is around `50000`. Always track active flips lazily using a queue, a difference array, or an in-place marker.

### Off-by-One Expiration or Boundary Checks

A flip starting at index `i` covers indices `i` through `i + k - 1`, so it expires at index `i + k` (not `i + k - 1`), and it is out of bounds when `i + k > n` (not `i + k >= n`). Also remember to check the remaining elements from `n - k + 1` to `n - 1` so any unfixable `0` near the end still returns `-1`.
