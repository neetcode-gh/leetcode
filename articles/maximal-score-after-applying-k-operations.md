## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Greedy Algorithms** - Making the locally optimal choice at each step to maximize a global score
- **Heaps / Priority Queues** - Efficiently extracting and updating the maximum element in logarithmic time
- **Sorting & Queues** - Exploiting monotonicity to maintain sorted candidates in linear time per step

---

## 1. Max-Heap

### Intuition

At each of the `k` operations, we want to add the largest currently available value to our score. Choosing a smaller value now cannot yield a larger total later, because replacing `x` with $\lceil x / 3 \rceil$ only shrinks it and never increases any other element.

A max-heap lets us repeatedly extract the largest element in $O(\log n)$ time, add it to the total score, and push back $\lceil x / 3 \rceil$. Using integer arithmetic, $\lceil x / 3 \rceil$ can be computed cleanly without floating-point precision issues as `(x + 2) / 3`.

### Algorithm

1. Build a max-heap containing all elements of `nums`.
2. Initialize `res = 0` as a 64-bit integer to avoid overflow.
3. Repeat `k` times:
    - Pop the largest value `val` from the max-heap.
    - Add `val` to `res`.
    - Push `(val + 2) // 3` back into the max-heap.
4. Return `res`.

::tabs-start

```python
class Solution:
    def maxKelements(self, nums: List[int], k: int) -> int:
        maxHeap = [-x for x in nums]
        heapq.heapify(maxHeap)

        res = 0
        for _ in range(k):
            val = -heapq.heappop(maxHeap)
            res += val
            heapq.heappush(maxHeap, -((val + 2) // 3))

        return res
```

```java
class Solution {
    public long maxKelements(int[] nums, int k) {
        PriorityQueue<Integer> maxHeap = new PriorityQueue<>(Collections.reverseOrder());
        for (int num : nums) {
            maxHeap.offer(num);
        }

        long res = 0;
        for (int i = 0; i < k; i++) {
            int val = maxHeap.poll();
            res += val;
            maxHeap.offer((val + 2) / 3);
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    long long maxKelements(vector<int>& nums, int k) {
        priority_queue<int> maxHeap(nums.begin(), nums.end());

        long long res = 0;
        for (int i = 0; i < k; i++) {
            int val = maxHeap.top();
            maxHeap.pop();
            res += val;
            maxHeap.push((val + 2) / 3);
        }

        return res;
    }
};
```

```javascript
/**
 * const { MaxPriorityQueue } = require('@datastructures-js/priority-queue');
 */

class Solution {
    /**
     * @param {number[]} nums
     * @param {number} k
     * @return {number}
     */
    maxKelements(nums, k) {
        const maxHeap = new MaxPriorityQueue();
        for (const num of nums) {
            maxHeap.enqueue(num);
        }

        let res = 0;
        for (let i = 0; i < k; i++) {
            const val = maxHeap.dequeue();
            res += val;
            maxHeap.enqueue(Math.floor((val + 2) / 3));
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public long MaxKelements(int[] nums, int k) {
        var maxHeap = new PriorityQueue<int, int>();
        foreach (int num in nums) {
            maxHeap.Enqueue(num, -num);
        }

        long res = 0;
        for (int i = 0; i < k; i++) {
            int val = maxHeap.Dequeue();
            res += val;
            int nextVal = (val + 2) / 3;
            maxHeap.Enqueue(nextVal, -nextVal);
        }

        return res;
    }
}
```

```go
type MaxHeap []int

func (h MaxHeap) Len() int            { return len(h) }
func (h MaxHeap) Less(i, j int) bool  { return h[i] > h[j] }
func (h MaxHeap) Swap(i, j int)       { h[i], h[j] = h[j], h[i] }
func (h *MaxHeap) Push(x interface{}) { *h = append(*h, x.(int)) }
func (h *MaxHeap) Pop() interface{} {
    old := *h
    n := len(old)
    x := old[n-1]
    *h = old[:n-1]
    return x
}

func maxKelements(nums []int, k int) int64 {
    h := make(MaxHeap, len(nums))
    copy(h, nums)
    heap.Init(&h)

    var res int64
    for i := 0; i < k; i++ {
        val := h[0]
        res += int64(val)
        h[0] = (val + 2) / 3
        heap.Fix(&h, 0)
    }

    return res
}
```

```kotlin
class Solution {
    fun maxKelements(nums: IntArray, k: Int): Long {
        val maxHeap = PriorityQueue<Int>(Collections.reverseOrder())
        for (num in nums) {
            maxHeap.offer(num)
        }

        var res = 0L
        repeat(k) {
            val valMax = maxHeap.poll()
            res += valMax
            maxHeap.offer((valMax + 2) / 3)
        }

        return res
    }
}
```

```swift
class Solution {
    func maxKelements(_ nums: [Int], _ k: Int) -> Int {
        var maxHeap = Heap(nums)
        var res = 0

        for _ in 0..<k {
            let val = maxHeap.popMax()!
            res += val
            maxHeap.insert((val + 2) / 3)
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn max_kelements(nums: Vec<i32>, k: i32) -> i64 {
        let mut max_heap = BinaryHeap::from(nums);
        let mut res = 0i64;

        for _ in 0..k {
            let val = max_heap.pop().unwrap();
            res += val as i64;
            max_heap.push((val + 2) / 3);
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
    maxKelements(nums: number[], k: number): number {
        const maxHeap = new MaxPriorityQueue();
        for (const num of nums) {
            maxHeap.enqueue(num);
        }

        let res = 0;
        for (let i = 0; i < k; i++) {
            const val: number = maxHeap.dequeue();
            res += val;
            maxHeap.enqueue(Math.floor((val + 2) / 3));
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n + k \log n)$ when using linear-time heap construction, or $O((n + k) \log n)$ when inserting elements one by one.
- Space complexity: $O(n)$

> Where $n$ is the length of `nums` and $k$ is the number of operations.

---

## 2. Sorting + Queue

### Intuition

Notice that the values we select across the `k` operations are always non-increasing: $v_1 \ge v_2 \ge \dots \ge v_k$. Because the function $f(x) = \lceil x / 3 \rceil$ is monotonically non-decreasing, the newly generated values pushed after each operation are also in non-increasing order.

If we sort `nums` in descending order once and place all newly reduced values into a FIFO queue, both `nums` and the queue stay sorted in descending order. At every step, the global maximum is simply the larger of the current front of `nums` and the front of the queue, reducing each of the `k` steps to $O(1)$ time.

### Algorithm

1. Sort `nums` in descending order and initialize an index `i = 0` along with an empty queue `q`.
2. Initialize `res = 0` as a 64-bit integer.
3. Repeat `k` times:
    - Compare `nums[i]` (if `i < n`) with the front of `q` (if `q` is non-empty).
    - Pick the larger value `val` and advance either `i` or the front of `q`.
    - Add `val` to `res` and enqueue `(val + 2) // 3` to the back of `q`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def maxKelements(self, nums: List[int], k: int) -> int:
        nums.sort(reverse=True)
        q = deque()
        i = 0
        n = len(nums)
        res = 0

        for _ in range(k):
            if i < n and (not q or nums[i] >= q[0]):
                val = nums[i]
                i += 1
            else:
                val = q.popleft()
            res += val
            q.append((val + 2) // 3)

        return res
```

```java
class Solution {
    public long maxKelements(int[] nums, int k) {
        Arrays.sort(nums);
        int i = nums.length - 1;
        ArrayDeque<Integer> q = new ArrayDeque<>();
        long res = 0;

        for (int step = 0; step < k; step++) {
            int val;
            if (i >= 0 && (q.isEmpty() || nums[i] >= q.peekFirst())) {
                val = nums[i--];
            } else {
                val = q.pollFirst();
            }
            res += val;
            q.offerLast((val + 2) / 3);
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    long long maxKelements(vector<int>& nums, int k) {
        sort(nums.begin(), nums.end(), greater<int>());
        queue<int> q;
        int i = 0, n = nums.size();
        long long res = 0;

        for (int step = 0; step < k; step++) {
            int val;
            if (i < n && (q.empty() || nums[i] >= q.front())) {
                val = nums[i++];
            } else {
                val = q.front();
                q.pop();
            }
            res += val;
            q.push((val + 2) / 3);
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
    maxKelements(nums, k) {
        nums.sort((a, b) => b - a);
        const q = [];
        let head = 0;
        let i = 0;
        let res = 0;

        for (let step = 0; step < k; step++) {
            let val;
            if (i < nums.length && (head === q.length || nums[i] >= q[head])) {
                val = nums[i++];
            } else {
                val = q[head++];
            }
            res += val;
            q.push(Math.floor((val + 2) / 3));
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public long MaxKelements(int[] nums, int k) {
        Array.Sort(nums);
        int i = nums.Length - 1;
        var q = new Queue<int>();
        long res = 0;

        for (int step = 0; step < k; step++) {
            int val;
            if (i >= 0 && (q.Count == 0 || nums[i] >= q.Peek())) {
                val = nums[i--];
            } else {
                val = q.Dequeue();
            }
            res += val;
            q.Enqueue((val + 2) / 3);
        }

        return res;
    }
}
```

```go
func maxKelements(nums []int, k int) int64 {
    sort.Ints(nums)
    i := len(nums) - 1
    q := make([]int, 0, k)
    head := 0
    var res int64

    for step := 0; step < k; step++ {
        var val int
        if i >= 0 && (head == len(q) || nums[i] >= q[head]) {
            val = nums[i]
            i--
        } else {
            val = q[head]
            head++
        }
        res += int64(val)
        q = append(q, (val+2)/3)
    }

    return res
}
```

```kotlin
class Solution {
    fun maxKelements(nums: IntArray, k: Int): Long {
        nums.sort()
        var i = nums.size - 1
        val q = ArrayDeque<Int>()
        var res = 0L

        repeat(k) {
            val valMax = if (i >= 0 && (q.isEmpty() || nums[i] >= q.first())) {
                nums[i--]
            } else {
                q.removeFirst()
            }
            res += valMax
            q.addLast((valMax + 2) / 3)
        }

        return res
    }
}
```

```swift
class Solution {
    func maxKelements(_ nums: [Int], _ k: Int) -> Int {
        let sortedNums = nums.sorted(by: >)
        var q = [Int]()
        q.reserveCapacity(k)
        var head = 0
        var i = 0
        var res = 0

        for _ in 0..<k {
            let val: Int
            if i < sortedNums.count && (head == q.count || sortedNums[i] >= q[head]) {
                val = sortedNums[i]
                i += 1
            } else {
                val = q[head]
                head += 1
            }
            res += val
            q.append((val + 2) / 3)
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn max_kelements(nums: Vec<i32>, k: i32) -> i64 {
        let mut nums = nums;
        nums.sort_unstable_by(|a, b| b.cmp(a));
        let mut q = VecDeque::new();
        let mut i = 0;
        let mut res = 0i64;

        for _ in 0..k {
            let val = if i < nums.len() && q.front().map_or(true, |&front| nums[i] >= front) {
                let v = nums[i];
                i += 1;
                v
            } else {
                q.pop_front().unwrap()
            };
            res += val as i64;
            q.push_back((val + 2) / 3);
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
    maxKelements(nums: number[], k: number): number {
        nums.sort((a, b) => b - a);
        const q: number[] = [];
        let head = 0;
        let i = 0;
        let res = 0;

        for (let step = 0; step < k; step++) {
            let val: number;
            if (i < nums.length && (head === q.length || nums[i] >= q[head])) {
                val = nums[i++];
            } else {
                val = q[head++];
            }
            res += val;
            q.push(Math.floor((val + 2) / 3));
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n + k)$
- Space complexity: $O(\min(n, k))$ for the queue (or $O(k)$ when using an array-backed queue without removing popped elements), plus $O(n)$ or $O(1)$ depending on the sorting algorithm.

> Where $n$ is the length of `nums` and $k$ is the number of operations.

---

## Common Pitfalls

### 32-Bit Integer Overflow

With `nums[i]` up to $10^9$ and `k` up to $10^5$, the total score can reach $10^{14}$, which exceeds the 32-bit signed integer limit ($2^{31} - 1 \approx 2.1 \times 10^9$). Always accumulate the result in a 64-bit integer type (`long`, `long long`, `int64`, `i64`).

### Floating-Point Precision in Ceiling Division

Using `ceil(val / 3.0)` can introduce floating-point rounding or casting mistakes in some languages. Integer arithmetic `(val + 2) / 3` (or `(val + 2) // 3` in Python) is exact for all positive integers up to $10^9$ without overflowing 32-bit integers.
