## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Greedy Algorithms** - Recognizing that removing from the largest pile always removes the most stones
- **Heap / Priority Queue** - Repeatedly extracting the maximum and inserting an updated value in logarithmic time
- **Counting Sort / Bucket Counting** - Grouping values by size when the value range is small

---

## 1. Max-Heap

### Intuition

A move on a pile of `p` stones removes `floor(p / 2)` stones, which grows with `p`. So every move should be spent on the **largest** pile: no other pile can lose more stones at that moment. After the move, that pile holds `p - floor(p / 2)` stones, and it may still be the largest one, so we must be able to find the current maximum again quickly.

A max-heap does exactly that. We start with the total number of stones, and for each of the `k` moves we pop the largest pile, subtract `floor(p / 2)` from the total, and push the smaller pile back.

For example, with `piles = [7,3,10]` and `k = 2`, the first move takes `5` from the pile of `10` (leaving `5`), and the second takes `3` from the pile of `7` (leaving `4`). The total goes from `20` to `15` to `12`.

### Algorithm

1. Compute `total`, the sum of all piles, and build a max-heap containing every pile.
2. Repeat `k` times:
    - Pop the largest pile `p` from the heap.
    - Subtract `p / 2` (integer division) from `total`.
    - Push `p - p / 2` back into the heap.
3. Return `total`.

::tabs-start

```python
class Solution:
    def minStoneSum(self, piles: List[int], k: int) -> int:
        max_heap = [-p for p in piles]
        heapq.heapify(max_heap)
        total = sum(piles)

        for _ in range(k):
            largest = -heapq.heappop(max_heap)
            total -= largest // 2
            heapq.heappush(max_heap, -(largest - largest // 2))

        return total
```

```java
public class Solution {
    public int minStoneSum(int[] piles, int k) {
        PriorityQueue<Integer> maxHeap = new PriorityQueue<>(Collections.reverseOrder());
        int total = 0;
        for (int p : piles) {
            maxHeap.offer(p);
            total += p;
        }

        for (int i = 0; i < k; i++) {
            int largest = maxHeap.poll();
            total -= largest / 2;
            maxHeap.offer(largest - largest / 2);
        }

        return total;
    }
}
```

```cpp
class Solution {
public:
    int minStoneSum(vector<int>& piles, int k) {
        priority_queue<int> maxHeap(piles.begin(), piles.end());
        int total = 0;
        for (int p : piles) {
            total += p;
        }

        for (int i = 0; i < k; i++) {
            int largest = maxHeap.top();
            maxHeap.pop();
            total -= largest / 2;
            maxHeap.push(largest - largest / 2);
        }

        return total;
    }
};
```

```javascript
/**
 * const { MaxPriorityQueue } = require('@datastructures-js/priority-queue');
 */

class Solution {
    /**
     * @param {number[]} piles
     * @param {number} k
     * @return {number}
     */
    minStoneSum(piles, k) {
        const maxHeap = new MaxPriorityQueue();
        let total = 0;
        for (const p of piles) {
            maxHeap.enqueue(p);
            total += p;
        }

        for (let i = 0; i < k; i++) {
            const largest = maxHeap.dequeue();
            const removed = Math.floor(largest / 2);
            total -= removed;
            maxHeap.enqueue(largest - removed);
        }

        return total;
    }
}
```

```csharp
public class Solution {
    public int MinStoneSum(int[] piles, int k) {
        PriorityQueue<int, int> maxHeap = new PriorityQueue<int, int>();
        int total = 0;
        foreach (int p in piles) {
            maxHeap.Enqueue(p, -p);
            total += p;
        }

        for (int i = 0; i < k; i++) {
            int largest = maxHeap.Dequeue();
            total -= largest / 2;
            int rest = largest - largest / 2;
            maxHeap.Enqueue(rest, -rest);
        }

        return total;
    }
}
```

```go
type maxHeap []int

func (h maxHeap) Len() int           { return len(h) }
func (h maxHeap) Less(i, j int) bool { return h[i] > h[j] }
func (h maxHeap) Swap(i, j int)      { h[i], h[j] = h[j], h[i] }
func (h *maxHeap) Push(x interface{}) { *h = append(*h, x.(int)) }
func (h *maxHeap) Pop() interface{} {
    old := *h
    n := len(old)
    x := old[n-1]
    *h = old[:n-1]
    return x
}

func minStoneSum(piles []int, k int) int {
    h := &maxHeap{}
    total := 0
    for _, p := range piles {
        *h = append(*h, p)
        total += p
    }
    heap.Init(h)

    for i := 0; i < k; i++ {
        largest := (*h)[0]
        total -= largest / 2
        (*h)[0] = largest - largest/2
        heap.Fix(h, 0)
    }

    return total
}
```

```kotlin
class Solution {
    fun minStoneSum(piles: IntArray, k: Int): Int {
        val maxHeap = PriorityQueue<Int>(compareByDescending { it })
        var total = 0
        for (p in piles) {
            maxHeap.offer(p)
            total += p
        }

        repeat(k) {
            val largest = maxHeap.poll()
            total -= largest / 2
            maxHeap.offer(largest - largest / 2)
        }

        return total
    }
}
```

```swift
class Solution {
    func minStoneSum(_ piles: [Int], _ k: Int) -> Int {
        var maxHeap = Heap(piles)
        var total = piles.reduce(0, +)

        for _ in 0..<k {
            let largest = maxHeap.removeMax()
            total -= largest / 2
            maxHeap.insert(largest - largest / 2)
        }

        return total
    }
}
```

```rust
use std::collections::BinaryHeap;

impl Solution {
    pub fn min_stone_sum(piles: Vec<i32>, k: i32) -> i32 {
        let mut total: i32 = piles.iter().sum();
        let mut max_heap = BinaryHeap::from(piles);

        for _ in 0..k {
            let largest = max_heap.pop().unwrap();
            total -= largest / 2;
            max_heap.push(largest - largest / 2);
        }

        total
    }
}
```

```typescript
/**
 * const { MaxPriorityQueue } = require('@datastructures-js/priority-queue');
 */

class Solution {
    /**
     * @param {number[]} piles
     * @param {number} k
     * @return {number}
     */
    minStoneSum(piles: number[], k: number): number {
        const maxHeap = new MaxPriorityQueue<number>();
        let total = 0;
        for (const p of piles) {
            maxHeap.enqueue(p);
            total += p;
        }

        for (let i = 0; i < k; i++) {
            const largest = maxHeap.dequeue() as number;
            const removed = Math.floor(largest / 2);
            total -= removed;
            maxHeap.enqueue(largest - removed);
        }

        return total;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n + k \log n)$ with linear-time heap construction, or $O((n + k) \log n)$ when inserting the piles one by one
- Space complexity: $O(n)$

> Where $n$ is the length of `piles` and $k$ is the number of moves.

---

## 2. Counting by Pile Size

### Intuition

Pile sizes are at most `10^4`, so there are at most `10^4` distinct values. Instead of a heap, we can keep `count[v]`, the number of piles that currently hold exactly `v` stones, and always work on the largest `v` that still has piles.

A move on a pile of `v` stones turns it into a pile of `v - v / 2`, which is strictly smaller than `v` whenever `v >= 2`. So once we handle size `v`, no pile ever returns to a size above `v`. That lets us sweep `v` downward exactly once. At size `v` we spend `min(count[v], k)` moves, each removing `v / 2` stones, and move that many piles into the bucket `v - v / 2`.

We stop at size `1`, since `floor(1 / 2) = 0` means further moves change nothing, and we also stop as soon as no moves remain.

### Algorithm

1. Let `maxPile` be the largest pile. Build `count` of size `maxPile + 1`, and compute `total`, the sum of all piles.
2. For `v` from `maxPile` down to `2`:
    - If `k == 0`, stop.
    - Let `moves = min(count[v], k)` and subtract `moves` from `k`.
    - Subtract `moves * (v / 2)` from `total`.
    - Add `moves` to `count[v - v / 2]`.
3. Return `total`.

::tabs-start

```python
class Solution:
    def minStoneSum(self, piles: List[int], k: int) -> int:
        count = [0] * (max(piles) + 1)
        total = 0
        for p in piles:
            count[p] += 1
            total += p

        for v in range(len(count) - 1, 1, -1):
            if k == 0:
                break
            moves = min(count[v], k)
            k -= moves
            total -= moves * (v // 2)
            count[v - v // 2] += moves

        return total
```

```java
public class Solution {
    public int minStoneSum(int[] piles, int k) {
        int maxPile = 0;
        int total = 0;
        for (int p : piles) {
            maxPile = Math.max(maxPile, p);
            total += p;
        }

        int[] count = new int[maxPile + 1];
        for (int p : piles) {
            count[p]++;
        }

        for (int v = maxPile; v >= 2 && k > 0; v--) {
            int moves = Math.min(count[v], k);
            k -= moves;
            total -= moves * (v / 2);
            count[v - v / 2] += moves;
        }

        return total;
    }
}
```

```cpp
class Solution {
public:
    int minStoneSum(vector<int>& piles, int k) {
        int maxPile = *max_element(piles.begin(), piles.end());
        vector<int> count(maxPile + 1, 0);
        int total = 0;
        for (int p : piles) {
            count[p]++;
            total += p;
        }

        for (int v = maxPile; v >= 2 && k > 0; v--) {
            int moves = min(count[v], k);
            k -= moves;
            total -= moves * (v / 2);
            count[v - v / 2] += moves;
        }

        return total;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} piles
     * @param {number} k
     * @return {number}
     */
    minStoneSum(piles, k) {
        let maxPile = 0;
        let total = 0;
        for (const p of piles) {
            maxPile = Math.max(maxPile, p);
            total += p;
        }

        const count = new Array(maxPile + 1).fill(0);
        for (const p of piles) {
            count[p]++;
        }

        for (let v = maxPile; v >= 2 && k > 0; v--) {
            const moves = Math.min(count[v], k);
            k -= moves;
            total -= moves * Math.floor(v / 2);
            count[v - Math.floor(v / 2)] += moves;
        }

        return total;
    }
}
```

```csharp
public class Solution {
    public int MinStoneSum(int[] piles, int k) {
        int maxPile = 0;
        int total = 0;
        foreach (int p in piles) {
            maxPile = Math.Max(maxPile, p);
            total += p;
        }

        int[] count = new int[maxPile + 1];
        foreach (int p in piles) {
            count[p]++;
        }

        for (int v = maxPile; v >= 2 && k > 0; v--) {
            int moves = Math.Min(count[v], k);
            k -= moves;
            total -= moves * (v / 2);
            count[v - v / 2] += moves;
        }

        return total;
    }
}
```

```go
func minStoneSum(piles []int, k int) int {
    maxPile := 0
    total := 0
    for _, p := range piles {
        if p > maxPile {
            maxPile = p
        }
        total += p
    }

    count := make([]int, maxPile+1)
    for _, p := range piles {
        count[p]++
    }

    for v := maxPile; v >= 2 && k > 0; v-- {
        moves := count[v]
        if k < moves {
            moves = k
        }
        k -= moves
        total -= moves * (v / 2)
        count[v-v/2] += moves
    }

    return total
}
```

```kotlin
class Solution {
    fun minStoneSum(piles: IntArray, k: Int): Int {
        val maxPile = piles.max()
        val count = IntArray(maxPile + 1)
        var total = 0
        for (p in piles) {
            count[p]++
            total += p
        }

        var movesLeft = k
        var v = maxPile
        while (v >= 2 && movesLeft > 0) {
            val moves = minOf(count[v], movesLeft)
            movesLeft -= moves
            total -= moves * (v / 2)
            count[v - v / 2] += moves
            v--
        }

        return total
    }
}
```

```swift
class Solution {
    func minStoneSum(_ piles: [Int], _ k: Int) -> Int {
        let maxPile = piles.max()!
        var count = [Int](repeating: 0, count: maxPile + 1)
        var total = 0
        for p in piles {
            count[p] += 1
            total += p
        }

        var movesLeft = k
        var v = maxPile
        while v >= 2 && movesLeft > 0 {
            let moves = min(count[v], movesLeft)
            movesLeft -= moves
            total -= moves * (v / 2)
            count[v - v / 2] += moves
            v -= 1
        }

        return total
    }
}
```

```rust
impl Solution {
    pub fn min_stone_sum(piles: Vec<i32>, k: i32) -> i32 {
        let max_pile = *piles.iter().max().unwrap() as usize;
        let mut count = vec![0i32; max_pile + 1];
        let mut total = 0;
        for &p in &piles {
            count[p as usize] += 1;
            total += p;
        }

        let mut moves_left = k;
        let mut v = max_pile;
        while v >= 2 && moves_left > 0 {
            let moves = count[v].min(moves_left);
            moves_left -= moves;
            total -= moves * (v as i32 / 2);
            count[v - v / 2] += moves;
            v -= 1;
        }

        total
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} piles
     * @param {number} k
     * @return {number}
     */
    minStoneSum(piles: number[], k: number): number {
        let maxPile = 0;
        let total = 0;
        for (const p of piles) {
            maxPile = Math.max(maxPile, p);
            total += p;
        }

        const count: number[] = new Array(maxPile + 1).fill(0);
        for (const p of piles) {
            count[p]++;
        }

        for (let v = maxPile; v >= 2 && k > 0; v--) {
            const moves = Math.min(count[v], k);
            k -= moves;
            total -= moves * Math.floor(v / 2);
            count[v - Math.floor(v / 2)] += moves;
        }

        return total;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n + m)$
- Space complexity: $O(m)$

> Where $n$ is the length of `piles` and $m$ is the largest pile size.

---

## Common Pitfalls

### Rounding the Wrong Way

A pile of `p` stones keeps `p - floor(p / 2)`, which is `ceil(p / 2)`, not `floor(p / 2)`. For an odd pile such as `9`, the move removes `4` and leaves `5`. Pushing back `p / 2` instead of `p - p / 2` makes the piles shrink too fast and gives a total that is too small.

### Not Re-Inserting the Pile After a Move

A pile can be chosen again after it shrinks, and it is often still the largest. Popping the maximum without pushing the reduced pile back means each pile is used at most once. In `piles = [9]` with `k = 3`, the answer `2` needs the same pile to be halved three times.

### Using a Min-Heap Instead of a Max-Heap

The default priority queue in Python (`heapq`), Java, Kotlin and C# pops the smallest element. Without negating the values or passing a reverse comparator, every move halves the smallest pile. For `piles = [7,3,10]` and `k = 2`, that halves `3` and then `2`, leaving a total of `18` instead of `12`.
