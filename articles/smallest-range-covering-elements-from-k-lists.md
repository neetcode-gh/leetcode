## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Sliding Window** - Expanding and shrinking a contiguous window over sorted data while maintaining validity invariants
- **Hash Maps / Frequency Counting** - Tracking how many elements from each list are currently inside a window
- **Min-Heap (Priority Queue)** - Efficiently retrieving and updating the minimum element across $k$ sorted sequences

---

## 1. Sorting + Sliding Window

### Intuition

If we flatten all elements from the $k$ lists into a single list of `(value, listIndex)` pairs and sort them by `value`, the problem reduces to finding the shortest contiguous subarray that contains at least one element from every list. Because the pairs are sorted by value, any contiguous window `[left, right]` spans the interval `[items[left].val, items[right].val]`.

We can expand `right` to include new values until all $k$ lists are represented (`covered == k`). Once the window is valid, we record the range if it improves on our best answer, then shrink `left` as far as possible while keeping all $k$ lists covered to minimize the interval width.

### Algorithm

1. Collect all `(value, listIndex)` pairs from `nums` into a single array `items` and sort `items` by `value` in ascending order.
2. Initialize an array `counts` of size $k$ with zeros, `covered = 0`, `left = 0`, and the best range `[bestL, bestR]` to `[items[0].val, items[N - 1].val]`.
3. Iterate through each `(value, group)` in `items`:
    - If `counts[group]` is `0`, increment `covered`.
    - Increment `counts[group]`.
    - While `covered == k`:
        - Let `(low, oldGroup)` be `items[left]`.
        - If `value - low < bestR - bestL` (or `value - low == bestR - bestL` and `low < bestL`), update `[bestL, bestR] = [low, value]`.
        - Decrement `counts[oldGroup]`; if it reaches `0`, decrement `covered`.
        - Increment `left`.
4. Return `[bestL, bestR]`.

::tabs-start

```python
class Solution:
    def smallestRange(self, nums: List[List[int]]) -> List[int]:
        items = []
        for i, row in enumerate(nums):
            for val in row:
                items.append((val, i))
        items.sort()

        k = len(nums)
        counts = [0] * k
        covered = 0
        left = 0
        bestL, bestR = items[0][0], items[-1][0]

        for val, group in items:
            if counts[group] == 0:
                covered += 1
            counts[group] += 1

            while covered == k:
                low, oldGroup = items[left]
                if val - low < bestR - bestL or (
                    val - low == bestR - bestL and low < bestL
                ):
                    bestL, bestR = low, val
                counts[oldGroup] -= 1
                if counts[oldGroup] == 0:
                    covered -= 1
                left += 1

        return [bestL, bestR]
```

```java
class Solution {
    public int[] smallestRange(int[][] nums) {
        List<int[]> items = new ArrayList<>();
        for (int i = 0; i < nums.length; i++) {
            for (int val : nums[i]) {
                items.add(new int[]{val, i});
            }
        }
        items.sort((a, b) -> Integer.compare(a[0], b[0]));

        int k = nums.length;
        int[] counts = new int[k];
        int covered = 0, left = 0;
        int bestL = items.get(0)[0];
        int bestR = items.get(items.size() - 1)[0];

        for (int[] item : items) {
            int val = item[0], group = item[1];
            if (counts[group] == 0) {
                covered++;
            }
            counts[group]++;

            while (covered == k) {
                int low = items.get(left)[0];
                int oldGroup = items.get(left)[1];
                if (val - low < bestR - bestL ||
                    (val - low == bestR - bestL && low < bestL)) {
                    bestL = low;
                    bestR = val;
                }
                counts[oldGroup]--;
                if (counts[oldGroup] == 0) {
                    covered--;
                }
                left++;
            }
        }

        return new int[]{bestL, bestR};
    }
}
```

```cpp
class Solution {
public:
    vector<int> smallestRange(vector<vector<int>>& nums) {
        vector<pair<int, int>> items;
        for (int i = 0; i < (int)nums.size(); i++) {
            for (int val : nums[i]) {
                items.push_back({val, i});
            }
        }
        sort(items.begin(), items.end());

        int k = nums.size();
        vector<int> counts(k, 0);
        int covered = 0, left = 0;
        int bestL = items.front().first;
        int bestR = items.back().first;

        for (const auto& [val, group] : items) {
            if (counts[group] == 0) {
                covered++;
            }
            counts[group]++;

            while (covered == k) {
                auto [low, oldGroup] = items[left];
                if (val - low < bestR - bestL ||
                    (val - low == bestR - bestL && low < bestL)) {
                    bestL = low;
                    bestR = val;
                }
                counts[oldGroup]--;
                if (counts[oldGroup] == 0) {
                    covered--;
                }
                left++;
            }
        }

        return {bestL, bestR};
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} nums
     * @return {number[]}
     */
    smallestRange(nums) {
        const items = [];
        for (let i = 0; i < nums.length; i++) {
            for (const val of nums[i]) {
                items.push([val, i]);
            }
        }
        items.sort((a, b) => a[0] - b[0]);

        const k = nums.length;
        const counts = new Array(k).fill(0);
        let covered = 0;
        let left = 0;
        let bestL = items[0][0];
        let bestR = items[items.length - 1][0];

        for (const [val, group] of items) {
            if (counts[group] === 0) {
                covered++;
            }
            counts[group]++;

            while (covered === k) {
                const [low, oldGroup] = items[left];
                if (
                    val - low < bestR - bestL ||
                    (val - low === bestR - bestL && low < bestL)
                ) {
                    bestL = low;
                    bestR = val;
                }
                counts[oldGroup]--;
                if (counts[oldGroup] === 0) {
                    covered--;
                }
                left++;
            }
        }

        return [bestL, bestR];
    }
}
```

```csharp
public class Solution {
    public int[] SmallestRange(int[][] nums) {
        var items = new List<int[]>();
        for (int i = 0; i < nums.Length; i++) {
            foreach (int val in nums[i]) {
                items.Add(new int[] { val, i });
            }
        }
        items.Sort((a, b) => a[0].CompareTo(b[0]));

        int k = nums.Length;
        int[] counts = new int[k];
        int covered = 0, left = 0;
        int bestL = items[0][0];
        int bestR = items[items.Count - 1][0];

        foreach (var item in items) {
            int val = item[0], group = item[1];
            if (counts[group] == 0) {
                covered++;
            }
            counts[group]++;

            while (covered == k) {
                int low = items[left][0];
                int oldGroup = items[left][1];
                if (val - low < bestR - bestL ||
                    (val - low == bestR - bestL && low < bestL)) {
                    bestL = low;
                    bestR = val;
                }
                counts[oldGroup]--;
                if (counts[oldGroup] == 0) {
                    covered--;
                }
                left++;
            }
        }

        return new int[] { bestL, bestR };
    }
}
```

```go
func smallestRange(nums [][]int) []int {
    items := make([][2]int, 0)
    for i, row := range nums {
        for _, val := range row {
            items = append(items, [2]int{val, i})
        }
    }
    sort.Slice(items, func(i, j int) bool {
        return items[i][0] < items[j][0]
    })

    k := len(nums)
    counts := make([]int, k)
    covered, left := 0, 0
    bestL, bestR := items[0][0], items[len(items)-1][0]

    for _, item := range items {
        val, group := item[0], item[1]
        if counts[group] == 0 {
            covered++
        }
        counts[group]++

        for covered == k {
            low, oldGroup := items[left][0], items[left][1]
            if val-low < bestR-bestL ||
                (val-low == bestR-bestL && low < bestL) {
                bestL, bestR = low, val
            }
            counts[oldGroup]--
            if counts[oldGroup] == 0 {
                covered--
            }
            left++
        }
    }

    return []int{bestL, bestR}
}
```

```kotlin
class Solution {
    fun smallestRange(nums: Array<IntArray>): IntArray {
        val items = ArrayList<IntArray>()
        for (i in nums.indices) {
            for (v in nums[i]) {
                items.add(intArrayOf(v, i))
            }
        }
        items.sortBy { it[0] }

        val k = nums.size
        val counts = IntArray(k)
        var covered = 0
        var left = 0
        var bestL = items.first()[0]
        var bestR = items.last()[0]

        for (item in items) {
            val v = item[0]
            val group = item[1]
            if (counts[group] == 0) {
                covered++
            }
            counts[group]++

            while (covered == k) {
                val low = items[left][0]
                val oldGroup = items[left][1]
                if (v - low < bestR - bestL ||
                    (v - low == bestR - bestL && low < bestL)) {
                    bestL = low
                    bestR = v
                }
                counts[oldGroup]--
                if (counts[oldGroup] == 0) {
                    covered--
                }
                left++
            }
        }

        return intArrayOf(bestL, bestR)
    }
}
```

```swift
class Solution {
    func smallestRange(_ nums: [[Int]]) -> [Int] {
        var items = [(Int, Int)]()
        for (i, row) in nums.enumerated() {
            for val in row {
                items.append((val, i))
            }
        }
        items.sort { $0.0 < $1.0 }

        let k = nums.count
        var counts = Array(repeating: 0, count: k)
        var covered = 0
        var left = 0
        var bestL = items[0].0
        var bestR = items[items.count - 1].0

        for (val, group) in items {
            if counts[group] == 0 {
                covered += 1
            }
            counts[group] += 1

            while covered == k {
                let (low, oldGroup) = items[left]
                if val - low < bestR - bestL ||
                    (val - low == bestR - bestL && low < bestL) {
                    bestL = low
                    bestR = val
                }
                counts[oldGroup] -= 1
                if counts[oldGroup] == 0 {
                    covered -= 1
                }
                left += 1
            }
        }

        return [bestL, bestR]
    }
}
```

```rust
impl Solution {
    pub fn smallest_range(nums: Vec<Vec<i32>>) -> Vec<i32> {
        let mut items = Vec::new();
        for (i, row) in nums.iter().enumerate() {
            for &val in row {
                items.push((val, i));
            }
        }
        items.sort_unstable_by_key(|&(val, _)| val);

        let k = nums.len();
        let mut counts = vec![0; k];
        let mut covered = 0;
        let mut left = 0;
        let mut best_l = items[0].0;
        let mut best_r = items[items.len() - 1].0;

        for &(val, group) in &items {
            if counts[group] == 0 {
                covered += 1;
            }
            counts[group] += 1;

            while covered == k {
                let (low, old_group) = items[left];
                if val - low < best_r - best_l
                    || (val - low == best_r - best_l && low < best_l)
                {
                    best_l = low;
                    best_r = val;
                }
                counts[old_group] -= 1;
                if counts[old_group] == 0 {
                    covered -= 1;
                }
                left += 1;
            }
        }

        vec![best_l, best_r]
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} nums
     * @return {number[]}
     */
    smallestRange(nums: number[][]): number[] {
        const items: [number, number][] = [];
        for (let i = 0; i < nums.length; i++) {
            for (const val of nums[i]) {
                items.push([val, i]);
            }
        }
        items.sort((a, b) => a[0] - b[0]);

        const k = nums.length;
        const counts = new Array(k).fill(0);
        let covered = 0;
        let left = 0;
        let bestL = items[0][0];
        let bestR = items[items.length - 1][0];

        for (const [val, group] of items) {
            if (counts[group] === 0) {
                covered++;
            }
            counts[group]++;

            while (covered === k) {
                const [low, oldGroup] = items[left];
                if (
                    val - low < bestR - bestL ||
                    (val - low === bestR - bestL && low < bestL)
                ) {
                    bestL = low;
                    bestR = val;
                }
                counts[oldGroup]--;
                if (counts[oldGroup] === 0) {
                    covered--;
                }
                left++;
            }
        }

        return [bestL, bestR];
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n)$
- Space complexity: $O(n)$

> Where $n$ is the total number of elements across all $k$ lists.

---

## 2. Min-Heap (Priority Queue)

### Intuition

Sorting all $n$ elements ignores the fact that each of the $k$ input lists is already sorted. Instead, we can maintain exactly one active element from each list inside a min-heap of size $k$, while tracking their maximum in a single variable `curMax`.

At any point, the active elements form a valid covering range `[curMin, curMax]`, where `curMin` is at the top of the min-heap. To try shrinking this interval, we must advance the pointer of the list holding `curMin` — advancing any other list would leave `curMin` unchanged while potentially increasing `curMax`. As soon as that list runs out of elements, no further valid covering range can exist, and we stop.

### Algorithm

1. Initialize a min-heap storing tuples `(value, listIdx, elemIdx)` and set `curMax = nums[0][0]` and `curMin = nums[0][0]`.
2. Push `(nums[i][0], i, 0)` for every list `i` from `0` to $k - 1$, updating `curMin` and `curMax`.
3. Set `bestL = curMin` and `bestR = curMax`.
4. Loop indefinitely:
    - Pop the smallest entry `(val, listIdx, elemIdx)` from the min-heap.
    - If `curMax - val < bestR - bestL` (or `curMax - val == bestR - bestL` and `val < bestL`), update `[bestL, bestR] = [val, curMax]`.
    - If `elemIdx + 1 == len(nums[listIdx])`, break because this list is exhausted.
    - Let `nextVal = nums[listIdx][elemIdx + 1]`. Push `(nextVal, listIdx, elemIdx + 1)` into the min-heap and update `curMax = max(curMax, nextVal)`.
5. Return `[bestL, bestR]`.

::tabs-start

```python
import heapq

class Solution:
    def smallestRange(self, nums: List[List[int]]) -> List[int]:
        minHeap = []
        curMax = nums[0][0]
        curMin = nums[0][0]

        for i, row in enumerate(nums):
            val = row[0]
            heapq.heappush(minHeap, (val, i, 0))
            if val > curMax:
                curMax = val
            if val < curMin:
                curMin = val

        bestL, bestR = curMin, curMax

        while True:
            val, listIdx, elemIdx = heapq.heappop(minHeap)
            if curMax - val < bestR - bestL or (
                curMax - val == bestR - bestL and val < bestL
            ):
                bestL, bestR = val, curMax

            if elemIdx + 1 == len(nums[listIdx]):
                break

            nextVal = nums[listIdx][elemIdx + 1]
            heapq.heappush(minHeap, (nextVal, listIdx, elemIdx + 1))
            if nextVal > curMax:
                curMax = nextVal

        return [bestL, bestR]
```

```java
class Solution {
    public int[] smallestRange(int[][] nums) {
        PriorityQueue<int[]> minHeap = new PriorityQueue<>(
            (a, b) -> Integer.compare(a[0], b[0])
        );
        int curMax = nums[0][0];
        int curMin = nums[0][0];

        for (int i = 0; i < nums.length; i++) {
            int val = nums[i][0];
            minHeap.offer(new int[]{val, i, 0});
            curMax = Math.max(curMax, val);
            curMin = Math.min(curMin, val);
        }

        int bestL = curMin, bestR = curMax;

        while (true) {
            int[] top = minHeap.poll();
            int val = top[0], listIdx = top[1], elemIdx = top[2];

            if (curMax - val < bestR - bestL ||
                (curMax - val == bestR - bestL && val < bestL)) {
                bestL = val;
                bestR = curMax;
            }

            if (elemIdx + 1 == nums[listIdx].length) {
                break;
            }

            int nextVal = nums[listIdx][elemIdx + 1];
            minHeap.offer(new int[]{nextVal, listIdx, elemIdx + 1});
            curMax = Math.max(curMax, nextVal);
        }

        return new int[]{bestL, bestR};
    }
}
```

```cpp
class Solution {
public:
    vector<int> smallestRange(vector<vector<int>>& nums) {
        using Entry = array<int, 3>;
        priority_queue<Entry, vector<Entry>, greater<Entry>> minHeap;
        int curMax = nums[0][0];
        int curMin = nums[0][0];

        for (int i = 0; i < (int)nums.size(); i++) {
            int val = nums[i][0];
            minHeap.push({val, i, 0});
            curMax = max(curMax, val);
            curMin = min(curMin, val);
        }

        int bestL = curMin, bestR = curMax;

        while (true) {
            auto [val, listIdx, elemIdx] = minHeap.top();
            minHeap.pop();

            if (curMax - val < bestR - bestL ||
                (curMax - val == bestR - bestL && val < bestL)) {
                bestL = val;
                bestR = curMax;
            }

            if (elemIdx + 1 == (int)nums[listIdx].size()) {
                break;
            }

            int nextVal = nums[listIdx][elemIdx + 1];
            minHeap.push({nextVal, listIdx, elemIdx + 1});
            curMax = max(curMax, nextVal);
        }

        return {bestL, bestR};
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} nums
     * @return {number[]}
     */
    smallestRange(nums) {
        const heap = [];
        const push = item => {
            heap.push(item);
            let idx = heap.length - 1;
            while (idx > 0) {
                const parent = (idx - 1) >> 1;
                if (heap[parent][0] <= heap[idx][0]) break;
                [heap[parent], heap[idx]] = [heap[idx], heap[parent]];
                idx = parent;
            }
        };
        const pop = () => {
            const top = heap[0];
            const last = heap.pop();
            if (heap.length > 0) {
                heap[0] = last;
                let idx = 0;
                while (true) {
                    let smallest = idx;
                    const left = 2 * idx + 1;
                    const right = 2 * idx + 2;
                    if (left < heap.length && heap[left][0] < heap[smallest][0]) {
                        smallest = left;
                    }
                    if (right < heap.length && heap[right][0] < heap[smallest][0]) {
                        smallest = right;
                    }
                    if (smallest === idx) break;
                    [heap[idx], heap[smallest]] = [heap[smallest], heap[idx]];
                    idx = smallest;
                }
            }
            return top;
        };

        let curMax = nums[0][0];
        let curMin = nums[0][0];
        for (let i = 0; i < nums.length; i++) {
            const val = nums[i][0];
            push([val, i, 0]);
            if (val > curMax) curMax = val;
            if (val < curMin) curMin = val;
        }

        let bestL = curMin;
        let bestR = curMax;

        while (true) {
            const [val, listIdx, elemIdx] = pop();
            if (
                curMax - val < bestR - bestL ||
                (curMax - val === bestR - bestL && val < bestL)
            ) {
                bestL = val;
                bestR = curMax;
            }

            if (elemIdx + 1 === nums[listIdx].length) {
                break;
            }

            const nextVal = nums[listIdx][elemIdx + 1];
            push([nextVal, listIdx, elemIdx + 1]);
            if (nextVal > curMax) curMax = nextVal;
        }

        return [bestL, bestR];
    }
}
```

```csharp
public class Solution {
    public int[] SmallestRange(int[][] nums) {
        var minHeap = new PriorityQueue<int[], int>();
        int curMax = nums[0][0];
        int curMin = nums[0][0];

        for (int i = 0; i < nums.Length; i++) {
            int val = nums[i][0];
            minHeap.Enqueue(new int[] { val, i, 0 }, val);
            curMax = Math.Max(curMax, val);
            curMin = Math.Min(curMin, val);
        }

        int bestL = curMin, bestR = curMax;

        while (true) {
            int[] top = minHeap.Dequeue();
            int val = top[0], listIdx = top[1], elemIdx = top[2];

            if (curMax - val < bestR - bestL ||
                (curMax - val == bestR - bestL && val < bestL)) {
                bestL = val;
                bestR = curMax;
            }

            if (elemIdx + 1 == nums[listIdx].Length) {
                break;
            }

            int nextVal = nums[listIdx][elemIdx + 1];
            minHeap.Enqueue(new int[] { nextVal, listIdx, elemIdx + 1 }, nextVal);
            curMax = Math.Max(curMax, nextVal);
        }

        return new int[] { bestL, bestR };
    }
}
```

```go
func smallestRange(nums [][]int) []int {
    heap := make([][3]int, len(nums))
    for i, row := range nums {
        heap[i] = [3]int{row[0], i, 0}
    }
    sort.Slice(heap, func(i, j int) bool {
        return heap[i][0] < heap[j][0]
    })

    push := func(item [3]int) {
        heap = append(heap, item)
        idx := len(heap) - 1
        for idx > 0 {
            parent := (idx - 1) / 2
            if heap[parent][0] <= heap[idx][0] {
                break
            }
            heap[parent], heap[idx] = heap[idx], heap[parent]
            idx = parent
        }
    }
    pop := func() [3]int {
        top := heap[0]
        last := heap[len(heap)-1]
        heap = heap[:len(heap)-1]
        if len(heap) > 0 {
            heap[0] = last
            idx := 0
            for {
                smallest := idx
                left, right := 2*idx+1, 2*idx+2
                if left < len(heap) && heap[left][0] < heap[smallest][0] {
                    smallest = left
                }
                if right < len(heap) && heap[right][0] < heap[smallest][0] {
                    smallest = right
                }
                if smallest == idx {
                    break
                }
                heap[idx], heap[smallest] = heap[smallest], heap[idx]
                idx = smallest
            }
        }
        return top
    }

    curMax := heap[len(heap)-1][0]
    bestL, bestR := heap[0][0], curMax

    for {
        top := pop()
        val, listIdx, elemIdx := top[0], top[1], top[2]

        if curMax-val < bestR-bestL ||
            (curMax-val == bestR-bestL && val < bestL) {
            bestL, bestR = val, curMax
        }

        if elemIdx+1 == len(nums[listIdx]) {
            break
        }

        nextVal := nums[listIdx][elemIdx+1]
        push([3]int{nextVal, listIdx, elemIdx + 1})
        if nextVal > curMax {
            curMax = nextVal
        }
    }

    return []int{bestL, bestR}
}
```

```kotlin
class Solution {
    fun smallestRange(nums: Array<IntArray>): IntArray {
        val minHeap = java.util.PriorityQueue<IntArray>(compareBy { it[0] })
        var curMax = nums[0][0]
        var curMin = nums[0][0]

        for (i in nums.indices) {
            val v = nums[i][0]
            minHeap.offer(intArrayOf(v, i, 0))
            curMax = maxOf(curMax, v)
            curMin = minOf(curMin, v)
        }

        var bestL = curMin
        var bestR = curMax

        while (true) {
            val top = minHeap.poll()
            val v = top[0]
            val listIdx = top[1]
            val elemIdx = top[2]

            if (curMax - v < bestR - bestL ||
                (curMax - v == bestR - bestL && v < bestL)) {
                bestL = v
                bestR = curMax
            }

            if (elemIdx + 1 == nums[listIdx].size) {
                break
            }

            val nextVal = nums[listIdx][elemIdx + 1]
            minHeap.offer(intArrayOf(nextVal, listIdx, elemIdx + 1))
            curMax = maxOf(curMax, nextVal)
        }

        return intArrayOf(bestL, bestR)
    }
}
```

```swift
class Solution {
    func smallestRange(_ nums: [[Int]]) -> [Int] {
        var heap = [(Int, Int, Int)]()
        func push(_ item: (Int, Int, Int)) {
            heap.append(item)
            var idx = heap.count - 1
            while idx > 0 {
                let parent = (idx - 1) / 2
                if heap[parent].0 <= heap[idx].0 { break }
                heap.swapAt(parent, idx)
                idx = parent
            }
        }
        func pop() -> (Int, Int, Int) {
            let top = heap[0]
            let last = heap.removeLast()
            if !heap.isEmpty {
                heap[0] = last
                var idx = 0
                while true {
                    var smallest = idx
                    let left = 2 * idx + 1
                    let right = 2 * idx + 2
                    if left < heap.count && heap[left].0 < heap[smallest].0 {
                        smallest = left
                    }
                    if right < heap.count && heap[right].0 < heap[smallest].0 {
                        smallest = right
                    }
                    if smallest == idx { break }
                    heap.swapAt(idx, smallest)
                    idx = smallest
                }
            }
            return top
        }

        var curMax = nums[0][0]
        var curMin = nums[0][0]
        for i in 0..<nums.count {
            let val = nums[i][0]
            push((val, i, 0))
            curMax = max(curMax, val)
            curMin = min(curMin, val)
        }

        var bestL = curMin
        var bestR = curMax

        while true {
            let (val, listIdx, elemIdx) = pop()
            if curMax - val < bestR - bestL ||
                (curMax - val == bestR - bestL && val < bestL) {
                bestL = val
                bestR = curMax
            }

            if elemIdx + 1 == nums[listIdx].count {
                break
            }

            let nextVal = nums[listIdx][elemIdx + 1]
            push((nextVal, listIdx, elemIdx + 1))
            curMax = max(curMax, nextVal)
        }

        return [bestL, bestR]
    }
}
```

```rust
impl Solution {
    pub fn smallest_range(nums: Vec<Vec<i32>>) -> Vec<i32> {
        use std::cmp::Reverse;
        let mut min_heap = BinaryHeap::new();
        let mut cur_max = nums[0][0];
        let mut cur_min = nums[0][0];

        for (i, row) in nums.iter().enumerate() {
            let val = row[0];
            min_heap.push(Reverse((val, i, 0)));
            cur_max = cur_max.max(val);
            cur_min = cur_min.min(val);
        }

        let mut best_l = cur_min;
        let mut best_r = cur_max;

        while let Some(Reverse((val, list_idx, elem_idx))) = min_heap.pop() {
            if cur_max - val < best_r - best_l
                || (cur_max - val == best_r - best_l && val < best_l)
            {
                best_l = val;
                best_r = cur_max;
            }

            if elem_idx + 1 == nums[list_idx].len() {
                break;
            }

            let next_val = nums[list_idx][elem_idx + 1];
            min_heap.push(Reverse((next_val, list_idx, elem_idx + 1)));
            cur_max = cur_max.max(next_val);
        }

        vec![best_l, best_r]
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} nums
     * @return {number[]}
     */
    smallestRange(nums: number[][]): number[] {
        const heap: [number, number, number][] = [];
        const push = (item: [number, number, number]) => {
            heap.push(item);
            let idx = heap.length - 1;
            while (idx > 0) {
                const parent = (idx - 1) >> 1;
                if (heap[parent][0] <= heap[idx][0]) break;
                [heap[parent], heap[idx]] = [heap[idx], heap[parent]];
                idx = parent;
            }
        };
        const pop = (): [number, number, number] => {
            const top = heap[0];
            const last = heap.pop()!;
            if (heap.length > 0) {
                heap[0] = last;
                let idx = 0;
                while (true) {
                    let smallest = idx;
                    const left = 2 * idx + 1;
                    const right = 2 * idx + 2;
                    if (left < heap.length && heap[left][0] < heap[smallest][0]) {
                        smallest = left;
                    }
                    if (right < heap.length && heap[right][0] < heap[smallest][0]) {
                        smallest = right;
                    }
                    if (smallest === idx) break;
                    [heap[idx], heap[smallest]] = [heap[smallest], heap[idx]];
                    idx = smallest;
                }
            }
            return top;
        };

        let curMax = nums[0][0];
        let curMin = nums[0][0];
        for (let i = 0; i < nums.length; i++) {
            const val = nums[i][0];
            push([val, i, 0]);
            if (val > curMax) curMax = val;
            if (val < curMin) curMin = val;
        }

        let bestL = curMin;
        let bestR = curMax;

        while (true) {
            const [val, listIdx, elemIdx] = pop();
            if (
                curMax - val < bestR - bestL ||
                (curMax - val === bestR - bestL && val < bestL)
            ) {
                bestL = val;
                bestR = curMax;
            }

            if (elemIdx + 1 === nums[listIdx].length) {
                break;
            }

            const nextVal = nums[listIdx][elemIdx + 1];
            push([nextVal, listIdx, elemIdx + 1]);
            if (nextVal > curMax) curMax = nextVal;
        }

        return [bestL, bestR];
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log k)$
- Space complexity: $O(k)$

> Where $n$ is the total number of elements across all lists and $k$ is the number of lists.

---

## Common Pitfalls

### Overflowing When Initializing the Best Range

Initializing `[bestL, bestR]` to sentinel values like `[INT_MIN, INT_MAX]` causes signed integer overflow when computing `bestR - bestL` in languages with fixed-width 32-bit integers such as Java, C++, C#, Kotlin, and Rust. Always initialize `[bestL, bestR]` from an actual valid covering interval (for example, the initial `[curMin, curMax]` in the min-heap or `[items[0].val, items[N - 1].val]` after sorting).

### Continuing After a List Is Exhausted

In the min-heap approach, once the list containing the current minimum has no remaining elements, you must terminate immediately. Continuing to pop elements from the heap leaves that list uncovered and produces invalid intervals that only cover a subset of the $k$ lists.

### Mishandling Tie-Breaking or Duplicate Values

When two valid intervals have the same width `b - a`, the problem requires choosing the interval with the smaller left endpoint `a`. Also, individual lists can contain duplicate values, so the sliding window approach must track frequency counts per list rather than booleans — decrementing a list's count should only reduce `covered` when the count drops to `0`.
