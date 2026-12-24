## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Sliding Window** - Expanding and shrinking a window while maintaining validity conditions
- **Heaps (Priority Queues)** - Using max-heap and min-heap to track extreme values in a dynamic set
- **Monotonic Deques** - Maintaining increasing or decreasing order to efficiently track min/max in a sliding window
- **Balanced BST / Sorted Containers** - Using TreeMap, multiset, or SortedDict for ordered element storage

---

## 1. Brute Force

### Intuition

A subarray is valid if the **difference between its maximum and minimum** is at most `limit`.
Brute force tries every possible starting index `i`, then extends the subarray to the right (`j`) while tracking the current `min` and `max`.
The moment `max - min` becomes greater than `limit`, extending further will only keep it invalid (or worse), so we **break** and move to the next `i`.

### Algorithm

1. Initialize `res` = `1`.
2. For each starting index `i`:
    - Set `mini` = `maxi` = `nums[i]`.
    - For each `j` from `i+1` to `n-1`:
        - Update `mini` = `min(mini, nums[j])`
        - Update `maxi` = `max(maxi, nums[j])`
        - If `maxi` - `mini` > `limit`, break.
        - Otherwise update `res` = `max(res, j - i + 1)`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def longestSubarray(self, nums: List[int], limit: int) -> int:
        n = len(nums)
        res = 1

        for i in range(n):
            mini = maxi = nums[i]
            for j in range(i + 1, n):
                mini = min(mini, nums[j])
                maxi = max(maxi, nums[j])
                if maxi - mini > limit:
                    break
                res = max(res, j - i + 1)

        return res
```

```java
public class Solution {
    public int longestSubarray(int[] nums, int limit) {
        int n = nums.length;
        int res = 1;

        for (int i = 0; i < n; i++) {
            int mini = nums[i], maxi = nums[i];
            for (int j = i + 1; j < n; j++) {
                mini = Math.min(mini, nums[j]);
                maxi = Math.max(maxi, nums[j]);
                if (maxi - mini > limit) {
                    break;
                }
                res = Math.max(res, j - i + 1);
            }
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int longestSubarray(vector<int>& nums, int limit) {
        int n = nums.size();
        int res = 1;

        for (int i = 0; i < n; i++) {
            int mini = nums[i], maxi = nums[i];
            for (int j = i + 1; j < n; j++) {
                mini = min(mini, nums[j]);
                maxi = max(maxi, nums[j]);
                if (maxi - mini > limit) {
                    break;
                }
                res = max(res, j - i + 1);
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
     * @param {number} limit
     * @return {number}
     */
    longestSubarray(nums, limit) {
        const n = nums.length;
        let res = 1;

        for (let i = 0; i < n; i++) {
            let mini = nums[i],
                maxi = nums[i];
            for (let j = i + 1; j < n; j++) {
                mini = Math.min(mini, nums[j]);
                maxi = Math.max(maxi, nums[j]);
                if (maxi - mini > limit) {
                    break;
                }
                res = Math.max(res, j - i + 1);
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int LongestSubarray(int[] nums, int limit) {
        int n = nums.Length;
        int res = 1;

        for (int i = 0; i < n; i++) {
            int mini = nums[i], maxi = nums[i];
            for (int j = i + 1; j < n; j++) {
                mini = Math.Min(mini, nums[j]);
                maxi = Math.Max(maxi, nums[j]);
                if (maxi - mini > limit) {
                    break;
                }
                res = Math.Max(res, j - i + 1);
            }
        }

        return res;
    }
}
```

```go
func longestSubarray(nums []int, limit int) int {
    n := len(nums)
    res := 1

    for i := 0; i < n; i++ {
        mini, maxi := nums[i], nums[i]
        for j := i + 1; j < n; j++ {
            if nums[j] < mini {
                mini = nums[j]
            }
            if nums[j] > maxi {
                maxi = nums[j]
            }
            if maxi-mini > limit {
                break
            }
            if j-i+1 > res {
                res = j - i + 1
            }
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun longestSubarray(nums: IntArray, limit: Int): Int {
        val n = nums.size
        var res = 1

        for (i in 0 until n) {
            var mini = nums[i]
            var maxi = nums[i]
            for (j in i + 1 until n) {
                mini = minOf(mini, nums[j])
                maxi = maxOf(maxi, nums[j])
                if (maxi - mini > limit) {
                    break
                }
                res = maxOf(res, j - i + 1)
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func longestSubarray(_ nums: [Int], _ limit: Int) -> Int {
        let n = nums.count
        var res = 1

        for i in 0..<n {
            var mini = nums[i]
            var maxi = nums[i]
            for j in (i + 1)..<n {
                mini = min(mini, nums[j])
                maxi = max(maxi, nums[j])
                if maxi - mini > limit {
                    break
                }
                res = max(res, j - i + 1)
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn longest_subarray(nums: Vec<i32>, limit: i32) -> i32 {
        let n = nums.len();
        let mut res = 1i32;

        for i in 0..n {
            let mut mini = nums[i];
            let mut maxi = nums[i];
            for j in (i + 1)..n {
                mini = mini.min(nums[j]);
                maxi = maxi.max(nums[j]);
                if maxi - mini > limit {
                    break;
                }
                res = res.max((j - i + 1) as i32);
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
     * @param {number} limit
     * @return {number}
     */
    longestSubarray(nums: number[], limit: number): number {
        const n = nums.length;
        let res = 1;

        for (let i = 0; i < n; i++) {
            let mini = nums[i],
                maxi = nums[i];
            for (let j = i + 1; j < n; j++) {
                mini = Math.min(mini, nums[j]);
                maxi = Math.max(maxi, nums[j]);
                if (maxi - mini > limit) {
                    break;
                }
                res = Math.max(res, j - i + 1);
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n ^ 2)$
- Space complexity: $O(1)$

---

## 2. Heap

### Intuition

We want to find the longest continuous subarray where the difference between the maximum and minimum elements is less than or equal to the given limit.

A simple way would be to check all subarrays, but that would be too slow. Instead, we can use a **sliding window** approach where we expand the window to the right and shrink it from the left only when the condition becomes invalid.

The key challenge is to **quickly know the maximum and minimum values** in the current window. To handle this efficiently, we use:

- a **max heap** to track the maximum value
- a **min heap** to track the minimum value

Each heap also stores indices so we can remove elements that move out of the window.

### Algorithm

1. Initialize two heaps:
    - a max heap to store values (as negative for max behavior) along with their indices
    - a min heap to store values along with their indices
2. Use two pointers:
    - `i` for expanding the window to the right
    - `j` for shrinking the window from the left
3. For each element at index `i`:
    - Add it to both the max heap and the min heap
4. While the difference between the current maximum and minimum exceeds the limit:
    - Move the left pointer `j` forward
    - Remove elements from both heaps whose indices are less than `j` (they are outside the window)
5. After the window becomes valid again:
    - Update the result with the current window length `i` - `j` + `1`
6. Continue this process until all elements are processed
7. Return the maximum window length found.

::tabs-start

```python
class Solution:
    def longestSubarray(self, nums: List[int], limit: int) -> int:
        maxHeap = []
        minHeap = []
        j = 0
        res = 0

        for i, v in enumerate(nums):
            heapq.heappush(maxHeap, (-v, i))
            heapq.heappush(minHeap, (v, i))

            while -maxHeap[0][0] - minHeap[0][0] > limit:
                j += 1
                while maxHeap and maxHeap[0][1] < j:
                    heapq.heappop(maxHeap)
                while minHeap and minHeap[0][1] < j:
                    heapq.heappop(minHeap)

            res = max(res, i - j + 1)

        return res
```

```java
public class Solution {
    public int longestSubarray(int[] nums, int limit) {
        PriorityQueue<int[]> maxHeap = new PriorityQueue<>(
            (a,b) -> b[0] - a[0]
        );
        PriorityQueue<int[]> minHeap = new PriorityQueue<>(
            (a,b) -> a[0] - b[0]
        );
        int j = 0, res = 0;
        for (int i = 0; i < nums.length; ++i) {
            int v = nums[i];
            maxHeap.offer(new int[]{v, i});
            minHeap.offer(new int[]{v, i});

            while (maxHeap.peek()[0] - minHeap.peek()[0] > limit) {
                ++j;
                while (!maxHeap.isEmpty() && maxHeap.peek()[1] < j) {
                    maxHeap.poll();
                }
                while (!minHeap.isEmpty() && minHeap.peek()[1] < j) {
                    minHeap.poll();
                }
            }

            res = Math.max(res, i - j + 1);
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    int longestSubarray(vector<int>& nums, int limit) {
        priority_queue<pair<int,int>> maxHeap;
        priority_queue<
            pair<int,int>,
            vector<pair<int,int>>,
            greater<pair<int,int>>
        >   minHeap;

        int j = 0, res = 0;
        for (int i = 0; i < (int)nums.size(); ++i) {
            int v = nums[i];
            maxHeap.emplace(v, i);
            minHeap.emplace(v, i);

            while (maxHeap.top().first - minHeap.top().first > limit) {
                ++j;
                while (!maxHeap.empty() && maxHeap.top().second < j)
                    maxHeap.pop();
                while (!minHeap.empty() && minHeap.top().second < j)
                    minHeap.pop();
            }

            res = max(res, i - j + 1);
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number} limit
     * @return {number}
     */
    longestSubarray(nums, limit) {
        const maxHeap = new PriorityQueue((a, b) => b[0] - a[0]);
        const minHeap = new PriorityQueue((a, b) => a[0] - b[0]);
        let j = 0,
            res = 0;

        for (let i = 0; i < nums.length; ++i) {
            const v = nums[i];
            maxHeap.push([v, i]);
            minHeap.push([v, i]);

            while (maxHeap.front()[0] - minHeap.front()[0] > limit) {
                ++j;
                while (!maxHeap.isEmpty() && maxHeap.front()[1] < j)
                    maxHeap.pop();
                while (!minHeap.isEmpty() && minHeap.front()[1] < j)
                    minHeap.pop();
            }

            res = Math.max(res, i - j + 1);
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int LongestSubarray(int[] nums, int limit) {
        var maxHeap = new PriorityQueue<int[], int>();
        var minHeap = new PriorityQueue<int[], int>();

        int j = 0, res = 0;
        for (int i = 0; i < nums.Length; ++i) {
            int v = nums[i];
            maxHeap.Enqueue(new[]{v, i}, -v);
            minHeap.Enqueue(new[]{v, i}, v);

            while (maxHeap.Peek()[0] - minHeap.Peek()[0] > limit) {
                ++j;
                while (maxHeap.Count > 0 && maxHeap.Peek()[1] < j)
                    maxHeap.Dequeue();
                while (minHeap.Count > 0 && minHeap.Peek()[1] < j)
                    minHeap.Dequeue();
            }

            res = Math.Max(res, i - j + 1);
        }
        return res;
    }
}
```

```go
func longestSubarray(nums []int, limit int) int {
    maxHeap := &MaxHeap{}
    minHeap := &MinHeap{}
    heap.Init(maxHeap)
    heap.Init(minHeap)

    j, res := 0, 0
    for i, v := range nums {
        heap.Push(maxHeap, []int{v, i})
        heap.Push(minHeap, []int{v, i})

        for (*maxHeap)[0][0]-(*minHeap)[0][0] > limit {
            j++
            for maxHeap.Len() > 0 && (*maxHeap)[0][1] < j {
                heap.Pop(maxHeap)
            }
            for minHeap.Len() > 0 && (*minHeap)[0][1] < j {
                heap.Pop(minHeap)
            }
        }

        if i-j+1 > res {
            res = i - j + 1
        }
    }
    return res
}

type MaxHeap [][]int
func (h MaxHeap) Len() int           { return len(h) }
func (h MaxHeap) Less(i, j int) bool { return h[i][0] > h[j][0] }
func (h MaxHeap) Swap(i, j int)      { h[i], h[j] = h[j], h[i] }
func (h *MaxHeap) Push(x any)        { *h = append(*h, x.([]int)) }
func (h *MaxHeap) Pop() any {
    old := *h
    n := len(old)
    x := old[n-1]
    *h = old[0 : n-1]
    return x
}

type MinHeap [][]int
func (h MinHeap) Len() int           { return len(h) }
func (h MinHeap) Less(i, j int) bool { return h[i][0] < h[j][0] }
func (h MinHeap) Swap(i, j int)      { h[i], h[j] = h[j], h[i] }
func (h *MinHeap) Push(x any)        { *h = append(*h, x.([]int)) }
func (h *MinHeap) Pop() any {
    old := *h
    n := len(old)
    x := old[n-1]
    *h = old[0 : n-1]
    return x
}
```

```kotlin
class Solution {
    fun longestSubarray(nums: IntArray, limit: Int): Int {
        val maxHeap = PriorityQueue<IntArray> { a, b -> b[0] - a[0] }
        val minHeap = PriorityQueue<IntArray> { a, b -> a[0] - b[0] }

        var j = 0
        var res = 0
        for (i in nums.indices) {
            val v = nums[i]
            maxHeap.offer(intArrayOf(v, i))
            minHeap.offer(intArrayOf(v, i))

            while (maxHeap.peek()[0] - minHeap.peek()[0] > limit) {
                j++
                while (maxHeap.isNotEmpty() && maxHeap.peek()[1] < j) {
                    maxHeap.poll()
                }
                while (minHeap.isNotEmpty() && minHeap.peek()[1] < j) {
                    minHeap.poll()
                }
            }

            res = maxOf(res, i - j + 1)
        }
        return res
    }
}
```

```swift
class Solution {
    func longestSubarray(_ nums: [Int], _ limit: Int) -> Int {
        var maxHeap = Heap<Item>()
        var minHeap = Heap<Item>()

        var j = 0
        var res = 0
        for i in 0..<nums.count {
            let v = nums[i]
            maxHeap.insert(Item(num: v, index: i))
            minHeap.insert(Item(num: v, index: i))

            // Shrink the window until it is within the limit,
            // dropping values that have left it
            while maxHeap.max!.num - minHeap.min!.num > limit {
                j += 1
                while let top = maxHeap.max, top.index < j {
                    maxHeap.removeMax()
                }
                while let top = minHeap.min, top.index < j {
                    minHeap.removeMin()
                }
            }

            res = max(res, i - j + 1)
        }
        return res
    }
}

struct Item: Comparable {
    let num: Int
    let index: Int

    static func < (lhs: Item, rhs: Item) -> Bool {
        return lhs.num < rhs.num
    }
}
```

```rust
impl Solution {
    pub fn longest_subarray(nums: Vec<i32>, limit: i32) -> i32 {
        let mut max_heap = BinaryHeap::new();
        let mut min_heap = BinaryHeap::new();
        let mut j = 0usize;
        let mut res = 0i32;

        for i in 0..nums.len() {
            let v = nums[i];
            max_heap.push((v, i));
            min_heap.push((Reverse(v), i));

            while max_heap.peek().unwrap().0 - min_heap.peek().unwrap().0 .0 > limit {
                j += 1;
                while let Some(&(_, idx)) = max_heap.peek() {
                    if idx < j { max_heap.pop(); } else { break; }
                }
                while let Some(&(Reverse(_), idx)) = min_heap.peek() {
                    if idx < j { min_heap.pop(); } else { break; }
                }
            }

            res = res.max((i - j + 1) as i32);
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number} limit
     * @return {number}
     */
    longestSubarray(nums: number[], limit: number): number {
        const maxHeap = new PriorityQueue((a: number[], b: number[]) => b[0] - a[0]);
        const minHeap = new PriorityQueue((a: number[], b: number[]) => a[0] - b[0]);
        let j = 0,
            res = 0;

        for (let i = 0; i < nums.length; ++i) {
            const v = nums[i];
            maxHeap.push([v, i]);
            minHeap.push([v, i]);

            while (maxHeap.front()[0] - minHeap.front()[0] > limit) {
                ++j;
                while (!maxHeap.isEmpty() && maxHeap.front()[1] < j)
                    maxHeap.pop();
                while (!minHeap.isEmpty() && minHeap.front()[1] < j)
                    minHeap.pop();
            }

            res = Math.max(res, i - j + 1);
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n)$
- Space complexity: $O(n)$

---

## 3. Sorted Dict

### Intuition

We want the longest continuous subarray where the difference between the maximum and minimum elements is less than or equal to the given limit.

Using a sliding window helps us avoid checking all subarrays. As we expand the window to the right, we need a way to **always know the current minimum and maximum values** inside the window.

To do this efficiently, we use a **sorted data structure** that keeps all elements of the current window in order. This allows us to:

- get the minimum element from the beginning
- get the maximum element from the end

If the difference between these two values becomes greater than the limit, we shrink the window from the left until it becomes valid again.

### Algorithm

1. Initialize a sorted dictionary to store elements of the current window along with their frequencies.
2. Use two pointers:
    - `l` as the left boundary of the window
    - `r` as the right boundary of the window
3. For each element at index `r`:
    - Insert it into the sorted dictionary and increase its count
4. While the difference between the largest and smallest keys in the sorted dictionary exceeds the limit:
    - Remove the element at index `l` from the dictionary
    - Decrease its count and delete it if the count becomes zero
    - Move the left pointer `l` forward
5. Once the window is valid:
    - Update the result with the current window size `r` - `l` + `1`
6. Continue until all elements are processed
7. Return the maximum window length found.

::tabs-start

```python
from sortedcontainers import SortedDict


class Solution:
    def longestSubarray(self, nums: List[int], limit: int) -> int:
        tree = SortedDict()
        l = res = 0
        for r, x in enumerate(nums):
            tree[x] = tree.get(x, 0) + 1
            while tree.peekitem(-1)[0] - tree.peekitem(0)[0] > limit:
                y = nums[l]
                tree[y] -= 1
                if tree[y] == 0:
                    del tree[y]
                l += 1
            res = max(res, r - l + 1)
        return res
```

```java
public class Solution {
    public int longestSubarray(int[] nums, int limit) {
        TreeMap<Integer,Integer> map = new TreeMap<>();
        int l = 0, res = 0;
        for (int r = 0; r < nums.length; r++) {
            map.put(nums[r], map.getOrDefault(nums[r],0) + 1);
            while (map.lastKey() - map.firstKey() > limit) {
                int cnt = map.get(nums[l]);
                if (cnt == 1) map.remove(nums[l]);
                else map.put(nums[l], cnt - 1);
                l++;
            }
            res = Math.max(res, r - l + 1);
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    int longestSubarray(vector<int>& nums, int limit) {
        multiset<int> ms;
        int l = 0, res = 0;
        for (int r = 0; r < nums.size(); r++) {
            ms.insert(nums[r]);
            while (*ms.rbegin() - *ms.begin() > limit) {
                ms.erase(ms.find(nums[l]));
                l++;
            }
            res = max(res, r - l + 1);
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number} limit
     * @return {number}
     */
    longestSubarray(nums, limit) {
        // JavaScript has no built-in sorted dict, so it is modeled with a
        // count map plus an ascending array of the distinct values in the window.
        const counts = new Map();
        const keys = [];

        const lowerBound = (x) => {
            let l = 0,
                r = keys.length;
            while (l < r) {
                const m = (l + r) >> 1;
                if (keys[m] < x) l = m + 1;
                else r = m;
            }
            return l;
        };

        const put = (x) => {
            counts.set(x, (counts.get(x) || 0) + 1);
            if (counts.get(x) === 1) {
                keys.splice(lowerBound(x), 0, x);
            }
        };

        const remove = (x) => {
            counts.set(x, counts.get(x) - 1);
            if (counts.get(x) === 0) {
                counts.delete(x);
                keys.splice(lowerBound(x), 1);
            }
        };

        let l = 0,
            res = 0;
        for (let r = 0; r < nums.length; r++) {
            put(nums[r]);
            while (keys[keys.length - 1] - keys[0] > limit) {
                remove(nums[l]);
                l++;
            }
            res = Math.max(res, r - l + 1);
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int LongestSubarray(int[] nums, int limit) {
        var map = new SortedList<int,int>();
        int l = 0, res = 0;
        for (int r = 0; r < nums.Length; r++) {
            int x = nums[r];
            if (!map.ContainsKey(x)) map[x] = 0;
            map[x]++;

            while (map.Keys[map.Count - 1] - map.Keys[0] > limit) {
                int y = nums[l++];
                map[y]--;
                if (map[y] == 0) map.Remove(y);
            }

            res = Math.Max(res, r - l + 1);
        }
        return res;
    }
}
```

```go
func longestSubarray(nums []int, limit int) int {
    // Go has no ordered map in its standard library, so the sorted dict is
    // modeled with a count map plus a slice of the distinct values in the
    // window kept in ascending order (binary searched with sort.SearchInts).
    counts := make(map[int]int)
    keys := []int{}

    put := func(x int) {
        counts[x]++
        if counts[x] == 1 {
            i := sort.SearchInts(keys, x)
            keys = append(keys, 0)
            copy(keys[i+1:], keys[i:])
            keys[i] = x
        }
    }
    remove := func(x int) {
        counts[x]--
        if counts[x] == 0 {
            delete(counts, x)
            i := sort.SearchInts(keys, x)
            keys = append(keys[:i], keys[i+1:]...)
        }
    }

    l, res := 0, 0
    for r := 0; r < len(nums); r++ {
        put(nums[r])

        for len(keys) > 0 && keys[len(keys)-1]-keys[0] > limit {
            remove(nums[l])
            l++
        }

        if r-l+1 > res {
            res = r - l + 1
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun longestSubarray(nums: IntArray, limit: Int): Int {
        val map = TreeMap<Int, Int>()
        var l = 0
        var res = 0

        for (r in nums.indices) {
            map[nums[r]] = map.getOrDefault(nums[r], 0) + 1

            while (map.lastKey() - map.firstKey() > limit) {
                val cnt = map[nums[l]]!!
                if (cnt == 1) map.remove(nums[l])
                else map[nums[l]] = cnt - 1
                l++
            }

            res = maxOf(res, r - l + 1)
        }
        return res
    }
}
```

```swift
class Solution {
    func longestSubarray(_ nums: [Int], _ limit: Int) -> Int {
        var map = [Int: Int]()
        var sortedKeys = [Int]()
        var l = 0
        var res = 0

        for r in 0..<nums.count {
            let x = nums[r]
            if map[x] == nil {
                sortedKeys.append(x)
                sortedKeys.sort()
            }
            map[x, default: 0] += 1

            while let maxKey = sortedKeys.last, let minKey = sortedKeys.first,
                  maxKey - minKey > limit {
                let y = nums[l]
                l += 1
                map[y]! -= 1
                if map[y] == 0 {
                    map.removeValue(forKey: y)
                    if let idx = sortedKeys.firstIndex(of: y) {
                        sortedKeys.remove(at: idx)
                    }
                }
            }

            res = max(res, r - l + 1)
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn longest_subarray(nums: Vec<i32>, limit: i32) -> i32 {
        let mut map = BTreeMap::new();
        let mut l = 0;
        let mut res = 0;

        for r in 0..nums.len() {
            *map.entry(nums[r]).or_insert(0) += 1;
            while map.keys().next_back().unwrap() - map.keys().next().unwrap() > limit {
                let y = nums[l];
                l += 1;
                let cnt = map.get_mut(&y).unwrap();
                *cnt -= 1;
                if *cnt == 0 {
                    map.remove(&y);
                }
            }
            res = res.max((r - l + 1) as i32);
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number} limit
     * @return {number}
     */
    longestSubarray(nums: number[], limit: number): number {
        // TypeScript has no built-in sorted dict, so it is modeled with a
        // count map plus an ascending array of the distinct values in the window.
        const counts = new Map<number, number>();
        const keys: number[] = [];

        const lowerBound = (x: number): number => {
            let l = 0,
                r = keys.length;
            while (l < r) {
                const m = (l + r) >> 1;
                if (keys[m] < x) l = m + 1;
                else r = m;
            }
            return l;
        };

        const put = (x: number): void => {
            counts.set(x, (counts.get(x) || 0) + 1);
            if (counts.get(x) === 1) {
                keys.splice(lowerBound(x), 0, x);
            }
        };

        const remove = (x: number): void => {
            counts.set(x, counts.get(x)! - 1);
            if (counts.get(x) === 0) {
                counts.delete(x);
                keys.splice(lowerBound(x), 1);
            }
        };

        let l = 0,
            res = 0;
        for (let r = 0; r < nums.length; r++) {
            put(nums[r]);
            while (keys[keys.length - 1] - keys[0] > limit) {
                remove(nums[l]);
                l++;
            }
            res = Math.max(res, r - l + 1);
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n)$
- Space complexity: $O(n)$

---

## 4. Deque - I

### Intuition

We want to find the longest continuous subarray where the difference between the maximum and minimum elements does not exceed the given limit.

A sliding window is a natural choice here, but the main challenge is efficiently tracking the **current minimum and maximum** in the window as it moves.

To solve this, we use **two monotonic deques**:

- a **monotonically increasing deque** to keep track of the minimum values
- a **monotonically decreasing deque** to keep track of the maximum values

These deques are maintained in such a way that their front elements always represent the minimum and maximum of the current window.

### Algorithm

1. Initialize two deques:
    - `min_q` to store elements in increasing order (front is the minimum)
    - `max_q` to store elements in decreasing order (front is the maximum)
2. Use two pointers:
    - `l` for the left boundary of the window
    - `r` for expanding the window to the right
3. For each index `r`:
    - Remove elements from the back of `min_q` while the current value is smaller
    - Remove elements from the back of `max_q` while the current value is larger
    - Add the current value to both deques
4. While the difference between the front of `max_q` and `min_q` exceeds the limit:
    - If the element leaving the window equals the front of `max_q`, remove it
    - If the element leaving the window equals the front of `min_q`, remove it
    - Move the left pointer `l` forward
5. After the window becomes valid:
    - Update the result using the current window size `r` - `l` + `1`
6. Continue until all elements are processed
7. Return the maximum window length found

::tabs-start

```python
class Solution:
    def longestSubarray(self, nums: List[int], limit: int) -> int:
        min_q = deque()  # mono increasing
        max_q = deque()  # mono decreasing
        l = res = 0

        for r in range(len(nums)):
            while min_q and nums[r] < min_q[-1]:
                min_q.pop()
            while max_q and nums[r] > max_q[-1]:
                max_q.pop()

            min_q.append(nums[r])
            max_q.append(nums[r])

            while max_q[0] - min_q[0] > limit:
                if nums[l] == max_q[0]:
                    max_q.popleft()
                if nums[l] == min_q[0]:
                    min_q.popleft()
                l += 1
            res = max(res, r - l + 1)
        return res
```

```java
public class Solution {
    public int longestSubarray(int[] nums, int limit) {
        Deque<Integer> minQ = new ArrayDeque<>();
        Deque<Integer> maxQ = new ArrayDeque<>();
        int l = 0, res = 0;
        for (int r = 0; r < nums.length; r++) {
            while (!minQ.isEmpty() && nums[r] < minQ.peekLast()) {
                minQ.removeLast();
            }
            while (!maxQ.isEmpty() && nums[r] > maxQ.peekLast()) {
                maxQ.removeLast();
            }
            minQ.addLast(nums[r]);
            maxQ.addLast(nums[r]);
            while (maxQ.peekFirst() - minQ.peekFirst() > limit) {
                if (nums[l] == maxQ.peekFirst()) {
                    maxQ.removeFirst();
                }
                if (nums[l] == minQ.peekFirst()) {
                    minQ.removeFirst();
                }
                l++;
            }
            res = Math.max(res, r - l + 1);
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    int longestSubarray(vector<int>& nums, int limit) {
        deque<int> minQ, maxQ;
        int l = 0, res = 0;
        for (int r = 0; r < nums.size(); r++) {
            while (!minQ.empty() && nums[r] < minQ.back()) {
                minQ.pop_back();
            }
            while (!maxQ.empty() && nums[r] > maxQ.back()) {
                maxQ.pop_back();
            }
            minQ.push_back(nums[r]);
            maxQ.push_back(nums[r]);
            while (maxQ.front() - minQ.front() > limit) {
                if (nums[l] == maxQ.front()) {
                    maxQ.pop_front();
                }
                if (nums[l] == minQ.front()) {
                    minQ.pop_front();
                }
                l++;
            }
            res = max(res, r - l + 1);
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number} limit
     * @return {number}
     */
    longestSubarray(nums, limit) {
        const minQ = new Deque();
        const maxQ = new Deque();
        let l = 0,
            res = 0;
        for (let r = 0; r < nums.length; r++) {
            while (!minQ.isEmpty() && nums[r] < minQ.back()) {
                minQ.popBack();
            }
            while (!maxQ.isEmpty() && nums[r] > maxQ.back()) {
                maxQ.popBack();
            }

            minQ.pushBack(nums[r]);
            maxQ.pushBack(nums[r]);

            while (maxQ.front() - minQ.front() > limit) {
                if (nums[l] === maxQ.front()) {
                    maxQ.popFront();
                }
                if (nums[l] === minQ.front()) {
                    minQ.popFront();
                }
                l++;
            }

            res = Math.max(res, r - l + 1);
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int LongestSubarray(int[] nums, int limit) {
        var minQ = new LinkedList<int>();
        var maxQ = new LinkedList<int>();
        int l = 0, res = 0;
        for (int r = 0; r < nums.Length; r++) {
            while (minQ.Count > 0 && nums[r] < minQ.Last.Value) {
                minQ.RemoveLast();
            }
            while (maxQ.Count > 0 && nums[r] > maxQ.Last.Value) {
                maxQ.RemoveLast();
            }
            minQ.AddLast(nums[r]);
            maxQ.AddLast(nums[r]);
            while (maxQ.First.Value - minQ.First.Value > limit) {
                if (nums[l] == maxQ.First.Value) {
                    maxQ.RemoveFirst();
                }
                if (nums[l] == minQ.First.Value) {
                    minQ.RemoveFirst();
                }
                l++;
            }
            res = System.Math.Max(res, r - l + 1);
        }
        return res;
    }
}
```

```go
func longestSubarray(nums []int, limit int) int {
    minQ := []int{}
    maxQ := []int{}
    l, res := 0, 0

    for r := 0; r < len(nums); r++ {
        for len(minQ) > 0 && nums[r] < minQ[len(minQ)-1] {
            minQ = minQ[:len(minQ)-1]
        }
        for len(maxQ) > 0 && nums[r] > maxQ[len(maxQ)-1] {
            maxQ = maxQ[:len(maxQ)-1]
        }
        minQ = append(minQ, nums[r])
        maxQ = append(maxQ, nums[r])

        for maxQ[0]-minQ[0] > limit {
            if nums[l] == maxQ[0] {
                maxQ = maxQ[1:]
            }
            if nums[l] == minQ[0] {
                minQ = minQ[1:]
            }
            l++
        }
        if r-l+1 > res {
            res = r - l + 1
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun longestSubarray(nums: IntArray, limit: Int): Int {
        val minQ = ArrayDeque<Int>()
        val maxQ = ArrayDeque<Int>()
        var l = 0
        var res = 0

        for (r in nums.indices) {
            while (minQ.isNotEmpty() && nums[r] < minQ.peekLast()) {
                minQ.removeLast()
            }
            while (maxQ.isNotEmpty() && nums[r] > maxQ.peekLast()) {
                maxQ.removeLast()
            }
            minQ.addLast(nums[r])
            maxQ.addLast(nums[r])

            while (maxQ.first() - minQ.first() > limit) {
                if (nums[l] == maxQ.first()) {
                    maxQ.removeFirst()
                }
                if (nums[l] == minQ.first()) {
                    minQ.removeFirst()
                }
                l++
            }
            res = maxOf(res, r - l + 1)
        }
        return res
    }
}
```

```swift
class Solution {
    func longestSubarray(_ nums: [Int], _ limit: Int) -> Int {
        var minQ = [Int]()
        var maxQ = [Int]()
        var l = 0
        var res = 0

        for r in 0..<nums.count {
            while !minQ.isEmpty && nums[r] < minQ.last! {
                minQ.removeLast()
            }
            while !maxQ.isEmpty && nums[r] > maxQ.last! {
                maxQ.removeLast()
            }
            minQ.append(nums[r])
            maxQ.append(nums[r])

            while maxQ.first! - minQ.first! > limit {
                if nums[l] == maxQ.first! {
                    maxQ.removeFirst()
                }
                if nums[l] == minQ.first! {
                    minQ.removeFirst()
                }
                l += 1
            }
            res = max(res, r - l + 1)
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn longest_subarray(nums: Vec<i32>, limit: i32) -> i32 {
        let mut min_q: VecDeque<i32> = VecDeque::new();
        let mut max_q: VecDeque<i32> = VecDeque::new();
        let mut l = 0;
        let mut res = 0;

        for r in 0..nums.len() {
            while !min_q.is_empty() && nums[r] < *min_q.back().unwrap() {
                min_q.pop_back();
            }
            while !max_q.is_empty() && nums[r] > *max_q.back().unwrap() {
                max_q.pop_back();
            }
            min_q.push_back(nums[r]);
            max_q.push_back(nums[r]);

            while max_q.front().unwrap() - min_q.front().unwrap() > limit {
                if nums[l] == *max_q.front().unwrap() {
                    max_q.pop_front();
                }
                if nums[l] == *min_q.front().unwrap() {
                    min_q.pop_front();
                }
                l += 1;
            }
            res = res.max((r - l + 1) as i32);
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number} limit
     * @return {number}
     */
    longestSubarray(nums: number[], limit: number): number {
        const minQ = new Deque();
        const maxQ = new Deque();
        let l = 0,
            res = 0;
        for (let r = 0; r < nums.length; r++) {
            while (!minQ.isEmpty() && nums[r] < minQ.back()) {
                minQ.popBack();
            }
            while (!maxQ.isEmpty() && nums[r] > maxQ.back()) {
                maxQ.popBack();
            }

            minQ.pushBack(nums[r]);
            maxQ.pushBack(nums[r]);

            while (maxQ.front() - minQ.front() > limit) {
                if (nums[l] === maxQ.front()) {
                    maxQ.popFront();
                }
                if (nums[l] === minQ.front()) {
                    minQ.popFront();
                }
                l++;
            }

            res = Math.max(res, r - l + 1);
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

---

## 5. Deque - II

### Intuition

We want the longest continuous subarray where the difference between the maximum and minimum values is at most `limit`.

A sliding window works well because the subarray must be continuous. As we expand the window to the right, we need to always know the **current minimum and maximum** in the window.

To track them efficiently, we maintain two monotonic deques:

- `inc` (increasing deque): keeps possible minimum values in increasing order, so the front is the current minimum
- `dec` (decreasing deque): keeps possible maximum values in decreasing order, so the front is the current maximum

Whenever the window becomes invalid (`max` - `min` > `limit`), we shrink it from the left by moving `j` forward and removing the left element from the deques if it matches their front.

### Algorithm

1. Initialize two deques using the first element:
    - `inc` for minimum tracking (monotonic increasing)
    - `dec` for maximum tracking (monotonic decreasing)
2. Use two pointers:
    - `i` expands the window to the right
    - `j` shrinks the window from the left when needed
3. For each new element `nums[i]`:
    - Maintain `inc` by popping from the back while the back is greater than `nums[i]`
    - Maintain `dec` by popping from the back while the back is less than `nums[i]`
    - Append `nums[i]` to both deques
4. If the window becomes invalid (`dec[0]` - `inc[0]` > `limit`):
    - If the element leaving the window (`nums[j]`) equals the front of `dec`, pop it from `dec`
    - If it equals the front of `inc`, pop it from `inc`
    - Move `j` forward by `1` to shrink the window
5. After processing all elements, the valid window starts at `j` and ends at the last index, so its length is `len(nums)` - `j`
6. Return that length

::tabs-start

```python
class Solution:
    def longestSubarray(self, nums: List[int], limit: int) -> int:
        inc = deque([nums[0]])
        dec = deque([nums[0]])
        res = 1
        j = 0

        for i in range(1, len(nums)):
            while inc and inc[-1] > nums[i]:
                inc.pop()
            while dec and dec[-1] < nums[i]:
                dec.pop()

            inc.append(nums[i])
            dec.append(nums[i])
            if dec[0] - inc[0] > limit:
                if dec[0] == nums[j]:
                    dec.popleft()
                if inc[0] == nums[j]:
                    inc.popleft()
                j += 1

        return len(nums) - j
```

```java
public class Solution {
    public int longestSubarray(int[] nums, int limit) {
        Deque<Integer> inc = new ArrayDeque<>();
        Deque<Integer> dec = new ArrayDeque<>();
        inc.addLast(nums[0]);
        dec.addLast(nums[0]);
        int res = 1, j = 0;

        for (int i = 1; i < nums.length; i++) {
            while (!inc.isEmpty() && inc.peekLast() > nums[i]) {
                inc.removeLast();
            }
            while (!dec.isEmpty() && dec.peekLast() < nums[i]) {
                dec.removeLast();
            }

            inc.addLast(nums[i]);
            dec.addLast(nums[i]);
            if (dec.peekFirst() - inc.peekFirst() > limit) {
                if (dec.peekFirst().equals(nums[j])) {
                    dec.removeFirst();
                }
                if (inc.peekFirst().equals(nums[j])) {
                    inc.removeFirst();
                }
                j++;
            }
        }

        return nums.length - j;
    }
}
```

```cpp
class Solution {
public:
    int longestSubarray(vector<int>& nums, int limit) {
        deque<int> inc, dec;
        inc.push_back(nums[0]);
        dec.push_back(nums[0]);
        int res = 1, j = 0, n = nums.size();

        for (int i = 1; i < n; i++) {
            while (!inc.empty() && inc.back() > nums[i]) {
                inc.pop_back();
            }
            while (!dec.empty() && dec.back() < nums[i]) {
                dec.pop_back();
            }

            inc.push_back(nums[i]);
            dec.push_back(nums[i]);
            if (dec.front() - inc.front() > limit) {
                if (dec.front() == nums[j]) {
                    dec.pop_front();
                }
                if (inc.front() == nums[j]) {
                    inc.pop_front();
                }
                j++;
            }
        }

        return n - j;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number} limit
     * @return {number}
     */
    longestSubarray(nums, limit) {
        const inc = new Deque([nums[0]]);
        const dec = new Deque([nums[0]]);
        let res = 1,
            j = 0;

        for (let i = 1; i < nums.length; i++) {
            while (!inc.isEmpty() && inc.back() > nums[i]) {
                inc.popBack();
            }
            while (!dec.isEmpty() && dec.back() < nums[i]) {
                dec.popBack();
            }

            inc.pushBack(nums[i]);
            dec.pushBack(nums[i]);
            if (dec.front() - inc.front() > limit) {
                if (dec.front() === nums[j]) {
                    dec.popFront();
                }
                if (inc.front() === nums[j]) {
                    inc.popFront();
                }
                j++;
            }
        }

        return nums.length - j;
    }
}
```

```csharp
public class Solution {
    public int LongestSubarray(int[] nums, int limit) {
        var inc = new LinkedList<int>();
        var dec = new LinkedList<int>();
        inc.AddLast(nums[0]);
        dec.AddLast(nums[0]);
        int res = 1, j = 0;

        for (int i = 1; i < nums.Length; i++) {
            while (inc.Count > 0 && inc.Last.Value > nums[i]) {
                inc.RemoveLast();
            }
            while (dec.Count > 0 && dec.Last.Value < nums[i]) {
                dec.RemoveLast();
            }

            inc.AddLast(nums[i]);
            dec.AddLast(nums[i]);
            if (dec.First.Value - inc.First.Value > limit) {
                if (dec.First.Value == nums[j]) {
                    dec.RemoveFirst();
                }
                if (inc.First.Value == nums[j]) {
                    inc.RemoveFirst();
                }
                j++;
            }
        }

        return nums.Length - j;
    }
}
```

```go
func longestSubarray(nums []int, limit int) int {
    inc := []int{nums[0]}
    dec := []int{nums[0]}
    j := 0

    for i := 1; i < len(nums); i++ {
        for len(inc) > 0 && inc[len(inc)-1] > nums[i] {
            inc = inc[:len(inc)-1]
        }
        for len(dec) > 0 && dec[len(dec)-1] < nums[i] {
            dec = dec[:len(dec)-1]
        }

        inc = append(inc, nums[i])
        dec = append(dec, nums[i])

        if dec[0]-inc[0] > limit {
            if dec[0] == nums[j] {
                dec = dec[1:]
            }
            if inc[0] == nums[j] {
                inc = inc[1:]
            }
            j++
        }
    }

    return len(nums) - j
}
```

```kotlin
class Solution {
    fun longestSubarray(nums: IntArray, limit: Int): Int {
        val inc = ArrayDeque<Int>()
        val dec = ArrayDeque<Int>()
        inc.addLast(nums[0])
        dec.addLast(nums[0])
        var j = 0

        for (i in 1 until nums.size) {
            while (inc.isNotEmpty() && inc.peekLast() > nums[i]) {
                inc.removeLast()
            }
            while (dec.isNotEmpty() && dec.peekLast() < nums[i]) {
                dec.removeLast()
            }

            inc.addLast(nums[i])
            dec.addLast(nums[i])

            if (dec.first() - inc.first() > limit) {
                if (dec.first() == nums[j]) {
                    dec.removeFirst()
                }
                if (inc.first() == nums[j]) {
                    inc.removeFirst()
                }
                j++
            }
        }

        return nums.size - j
    }
}
```

```swift
class Solution {
    func longestSubarray(_ nums: [Int], _ limit: Int) -> Int {
        var inc = [nums[0]]
        var dec = [nums[0]]
        var j = 0

        for i in 1..<nums.count {
            while !inc.isEmpty && inc.last! > nums[i] {
                inc.removeLast()
            }
            while !dec.isEmpty && dec.last! < nums[i] {
                dec.removeLast()
            }

            inc.append(nums[i])
            dec.append(nums[i])

            if dec.first! - inc.first! > limit {
                if dec.first! == nums[j] {
                    dec.removeFirst()
                }
                if inc.first! == nums[j] {
                    inc.removeFirst()
                }
                j += 1
            }
        }

        return nums.count - j
    }
}
```

```rust
impl Solution {
    pub fn longest_subarray(nums: Vec<i32>, limit: i32) -> i32 {
        let mut inc: VecDeque<i32> = VecDeque::new();
        let mut dec: VecDeque<i32> = VecDeque::new();
        inc.push_back(nums[0]);
        dec.push_back(nums[0]);
        let mut j = 0usize;

        for i in 1..nums.len() {
            while !inc.is_empty() && *inc.back().unwrap() > nums[i] {
                inc.pop_back();
            }
            while !dec.is_empty() && *dec.back().unwrap() < nums[i] {
                dec.pop_back();
            }
            inc.push_back(nums[i]);
            dec.push_back(nums[i]);

            if dec.front().unwrap() - inc.front().unwrap() > limit {
                if *dec.front().unwrap() == nums[j] {
                    dec.pop_front();
                }
                if *inc.front().unwrap() == nums[j] {
                    inc.pop_front();
                }
                j += 1;
            }
        }

        (nums.len() - j) as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number} limit
     * @return {number}
     */
    longestSubarray(nums: number[], limit: number): number {
        const inc = new Deque([nums[0]]);
        const dec = new Deque([nums[0]]);
        let res = 1,
            j = 0;

        for (let i = 1; i < nums.length; i++) {
            while (!inc.isEmpty() && inc.back() > nums[i]) {
                inc.popBack();
            }
            while (!dec.isEmpty() && dec.back() < nums[i]) {
                dec.popBack();
            }

            inc.pushBack(nums[i]);
            dec.pushBack(nums[i]);
            if (dec.front() - inc.front() > limit) {
                if (dec.front() === nums[j]) {
                    dec.popFront();
                }
                if (inc.front() === nums[j]) {
                    inc.popFront();
                }
                j++;
            }
        }

        return nums.length - j;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

## Common Pitfalls

### Using Regular Queues Instead of Monotonic Deques

A common mistake is to use regular queues or simply track a single max and min value. When the window shrinks, you lose track of the next maximum or minimum. Monotonic deques maintain candidates in order so that the front always gives the current extreme value for the window.

### Removing the Wrong Element When Shrinking the Window

When the left pointer moves, you must only remove elements from the deques if they match the element leaving the window. A subtle bug occurs when you pop from the deque unconditionally, which can remove elements that are still inside the valid window.

### Not Maintaining Deque Invariants Correctly

For the min deque to work correctly, it must remain monotonically increasing from front to back. For the max deque, it must remain monotonically decreasing. Forgetting to pop elements that violate these invariants before adding a new element leads to incorrect min/max values.

### Comparing Indices Instead of Values

When using deques that store indices instead of values, a common mistake is to compare indices when you should compare values, or vice versa. Be consistent about what the deque stores and ensure comparisons use the appropriate array lookups.

### Off-by-One Errors in Window Size Calculation

The window size is `right - left + 1`, not `right - left`. Forgetting the `+1` when updating the result will undercount the longest valid subarray by one element.
