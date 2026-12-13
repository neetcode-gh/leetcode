## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Greedy Algorithms** - Making locally optimal exchange decisions that preserve global optimality
- **Heaps / Priority Queues** - Tracking and extracting the costliest previously taken negative transaction in $O(\log n)$ time
- **64-Bit Integer Arithmetic** - Preventing overflow when accumulating balances up to $10^{14}$

---

## 1. Greedy + Max-Heap (Maintain Non-Negative Balance)

### Intuition

Non-negative transactions (`t >= 0`) only increase or preserve our balance and add to the transaction count, so we should always take them. For a negative transaction with cost `cost = -t`, if our current balance can cover it (`balance >= cost`), we take it and record its cost in a max-heap.

If we cannot afford `cost`, taking it directly would make the balance negative. However, if we previously took a strictly more expensive negative transaction (the top of the max-heap has `top > cost`), we can swap out that old transaction for the current one: the total number of taken transactions stays the same, and our remaining balance strictly increases by `top - cost`, giving us more headroom for future transactions.

### Algorithm

1. Initialize a 64-bit `balance = 0`, `count = 0`, and a max-heap `maxHeap` to store the positive costs (`-t`) of accepted negative transactions.
2. For each transaction `t` in `transactions`:
   - If `t >= 0`, add `t` to `balance` and increment `count`.
   - Otherwise, let `cost = -t`:
     - If `balance >= cost`, subtract `cost` from `balance`, increment `count`, and push `cost` onto `maxHeap`.
     - Else if `maxHeap` is non-empty and `maxHeap.top() > cost`, pop the top cost `largest`, add `largest - cost` to `balance`, and push `cost` onto `maxHeap`.
3. Return `count`.

::tabs-start

```python
class Solution:
    def maxTransactions(self, transactions: List[int]) -> int:
        max_heap = []  # stores -cost to simulate a max-heap
        balance = 0
        count = 0

        for t in transactions:
            if t >= 0:
                balance += t
                count += 1
            else:
                cost = -t
                if balance >= cost:
                    balance -= cost
                    count += 1
                    heapq.heappush(max_heap, -cost)
                elif max_heap and -max_heap[0] > cost:
                    largest = -heapq.heappop(max_heap)
                    balance += largest - cost
                    heapq.heappush(max_heap, -cost)

        return count
```

```java
class Solution {
    public int maxTransactions(int[] transactions) {
        PriorityQueue<Long> maxHeap = new PriorityQueue<>(Collections.reverseOrder());
        long balance = 0;
        int count = 0;

        for (int t : transactions) {
            if (t >= 0) {
                balance += t;
                count++;
            } else {
                long cost = -(long) t;
                if (balance >= cost) {
                    balance -= cost;
                    count++;
                    maxHeap.offer(cost);
                } else if (!maxHeap.isEmpty() && maxHeap.peek() > cost) {
                    balance += maxHeap.poll() - cost;
                    maxHeap.offer(cost);
                }
            }
        }

        return count;
    }
}
```

```cpp
class Solution {
public:
    int maxTransactions(vector<int>& transactions) {
        priority_queue<long long> maxHeap;
        long long balance = 0;
        int count = 0;

        for (int t : transactions) {
            if (t >= 0) {
                balance += t;
                count++;
            } else {
                long long cost = -(long long)t;
                if (balance >= cost) {
                    balance -= cost;
                    count++;
                    maxHeap.push(cost);
                } else if (!maxHeap.empty() && maxHeap.top() > cost) {
                    balance += maxHeap.top() - cost;
                    maxHeap.pop();
                    maxHeap.push(cost);
                }
            }
        }

        return count;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} transactions
     * @return {number}
     */
    maxTransactions(transactions) {
        const maxHeap = new MaxPriorityQueue();
        let balance = 0;
        let count = 0;

        for (const t of transactions) {
            if (t >= 0) {
                balance += t;
                count++;
            } else {
                const cost = -t;
                if (balance >= cost) {
                    balance -= cost;
                    count++;
                    maxHeap.enqueue(cost);
                } else if (!maxHeap.isEmpty() && maxHeap.front() > cost) {
                    balance += maxHeap.dequeue() - cost;
                    maxHeap.enqueue(cost);
                }
            }
        }

        return count;
    }
}
```

```csharp
public class Solution {
    public int MaxTransactions(int[] transactions) {
        var maxHeap = new PriorityQueue<long, long>();
        long balance = 0;
        int count = 0;

        foreach (int t in transactions) {
            if (t >= 0) {
                balance += t;
                count++;
            } else {
                long cost = -(long)t;
                if (balance >= cost) {
                    balance -= cost;
                    count++;
                    maxHeap.Enqueue(cost, -cost);
                } else if (maxHeap.Count > 0 && maxHeap.Peek() > cost) {
                    balance += maxHeap.Dequeue() - cost;
                    maxHeap.Enqueue(cost, -cost);
                }
            }
        }

        return count;
    }
}
```

```go
type Int64MaxHeap []int64

func (h Int64MaxHeap) Len() int           { return len(h) }
func (h Int64MaxHeap) Less(i, j int) bool { return h[i] > h[j] }
func (h Int64MaxHeap) Swap(i, j int)      { h[i], h[j] = h[j], h[i] }
func (h *Int64MaxHeap) Push(x interface{}) {
    *h = append(*h, x.(int64))
}
func (h *Int64MaxHeap) Pop() interface{} {
    old := *h
    n := len(old)
    x := old[n-1]
    *h = old[:n-1]
    return x
}

func maxTransactions(transactions []int) int {
    maxHeap := &Int64MaxHeap{}
    heap.Init(maxHeap)
    var balance int64 = 0
    count := 0

    for _, t := range transactions {
        if t >= 0 {
            balance += int64(t)
            count++
        } else {
            cost := -int64(t)
            if balance >= cost {
                balance -= cost
                count++
                heap.Push(maxHeap, cost)
            } else if maxHeap.Len() > 0 && (*maxHeap)[0] > cost {
                largest := heap.Pop(maxHeap).(int64)
                balance += largest - cost
                heap.Push(maxHeap, cost)
            }
        }
    }

    return count
}
```

```kotlin
class Solution {
    fun maxTransactions(transactions: IntArray): Int {
        val maxHeap = PriorityQueue<Long>(compareByDescending { it })
        var balance = 0L
        var count = 0

        for (t in transactions) {
            if (t >= 0) {
                balance += t
                count++
            } else {
                val cost = -t.toLong()
                if (balance >= cost) {
                    balance -= cost
                    count++
                    maxHeap.offer(cost)
                } else if (maxHeap.isNotEmpty() && maxHeap.peek() > cost) {
                    balance += maxHeap.poll() - cost
                    maxHeap.offer(cost)
                }
            }
        }

        return count
    }
}
```

```swift
class Solution {
    func maxTransactions(_ transactions: [Int]) -> Int {
        var heap = [Int]()

        func push(_ val: Int) {
            heap.append(val)
            var i = heap.count - 1
            while i > 0 {
                let p = (i - 1) / 2
                if heap[p] >= heap[i] { break }
                heap.swapAt(p, i)
                i = p
            }
        }

        func pop() -> Int {
            let top = heap[0]
            let last = heap.removeLast()
            if !heap.isEmpty {
                heap[0] = last
                var i = 0
                while 2 * i + 1 < heap.count {
                    var j = 2 * i + 1
                    if j + 1 < heap.count && heap[j + 1] > heap[j] {
                        j += 1
                    }
                    if heap[i] >= heap[j] { break }
                    heap.swapAt(i, j)
                    i = j
                }
            }
            return top
        }

        var balance = 0
        var count = 0

        for t in transactions {
            if t >= 0 {
                balance += t
                count += 1
            } else {
                let cost = -t
                if balance >= cost {
                    balance -= cost
                    count += 1
                    push(cost)
                } else if !heap.isEmpty && heap[0] > cost {
                    balance += pop() - cost
                    push(cost)
                }
            }
        }

        return count
    }
}
```

```rust
use std::collections::BinaryHeap;

impl Solution {
    pub fn max_transactions(transactions: Vec<i32>) -> i32 {
        let mut max_heap: BinaryHeap<i64> = BinaryHeap::new();
        let mut balance: i64 = 0;
        let mut count = 0;

        for t in transactions {
            if t >= 0 {
                balance += t as i64;
                count += 1;
            } else {
                let cost = -(t as i64);
                if balance >= cost {
                    balance -= cost;
                    count += 1;
                    max_heap.push(cost);
                } else if let Some(&largest) = max_heap.peek() {
                    if largest > cost {
                        max_heap.pop();
                        balance += largest - cost;
                        max_heap.push(cost);
                    }
                }
            }
        }

        count
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} transactions
     * @return {number}
     */
    maxTransactions(transactions: number[]): number {
        const maxHeap = new MaxPriorityQueue<number>();
        let balance = 0;
        let count = 0;

        for (const t of transactions) {
            if (t >= 0) {
                balance += t;
                count++;
            } else {
                const cost = -t;
                if (balance >= cost) {
                    balance -= cost;
                    count++;
                    maxHeap.enqueue(cost);
                } else if (!maxHeap.isEmpty() && maxHeap.front() > cost) {
                    balance += maxHeap.dequeue() - cost;
                    maxHeap.enqueue(cost);
                }
            }
        }

        return count;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n)$
- Space complexity: $O(n)$

> Where $n$ is the length of `transactions`. Each transaction is pushed and popped from the heap at most once.

---

## 2. Greedy + Min-Heap (Tentative Take and Undo)

### Intuition

We can simplify the branching logic by tentatively accepting *every* transaction `t` in order. Whenever `t` is negative, we push `t` into a min-heap so that the most negative transaction accepted so far sits at the top.

If accepting `t` causes `balance` to drop below `0`, we must drop one previously accepted negative transaction to restore a non-negative balance while sacrificing only one transaction from our count. Removing the most negative transaction in the heap gives the maximum possible recovery to `balance`—and because `balance` was non-negative before `t` and `t` is now inside the heap, popping a single element is guaranteed to restore `balance >= 0`.

### Algorithm

1. Initialize a 64-bit `balance = 0`, `count = 0`, and a min-heap `minHeap` for negative transactions.
2. For each transaction `t` in `transactions`:
   - Add `t` to `balance` and increment `count`.
   - If `t < 0`, push `t` onto `minHeap`.
   - If `balance < 0`, pop the smallest (most negative) value from `minHeap`, subtract it from `balance`, and decrement `count`.
3. Return `count`.

::tabs-start

```python
class Solution:
    def maxTransactions(self, transactions: List[int]) -> int:
        min_heap = []
        balance = 0
        count = 0

        for t in transactions:
            balance += t
            count += 1
            if t < 0:
                heapq.heappush(min_heap, t)

            if balance < 0:
                balance -= heapq.heappop(min_heap)
                count -= 1

        return count
```

```java
class Solution {
    public int maxTransactions(int[] transactions) {
        PriorityQueue<Integer> minHeap = new PriorityQueue<>();
        long balance = 0;
        int count = 0;

        for (int t : transactions) {
            balance += t;
            count++;
            if (t < 0) {
                minHeap.offer(t);
            }

            if (balance < 0) {
                balance -= minHeap.poll();
                count--;
            }
        }

        return count;
    }
}
```

```cpp
class Solution {
public:
    int maxTransactions(vector<int>& transactions) {
        priority_queue<int, vector<int>, greater<int>> minHeap;
        long long balance = 0;
        int count = 0;

        for (int t : transactions) {
            balance += t;
            count++;
            if (t < 0) {
                minHeap.push(t);
            }

            if (balance < 0) {
                balance -= minHeap.top();
                minHeap.pop();
                count--;
            }
        }

        return count;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} transactions
     * @return {number}
     */
    maxTransactions(transactions) {
        const minHeap = new MinPriorityQueue();
        let balance = 0;
        let count = 0;

        for (const t of transactions) {
            balance += t;
            count++;
            if (t < 0) {
                minHeap.enqueue(t);
            }

            if (balance < 0) {
                balance -= minHeap.dequeue();
                count--;
            }
        }

        return count;
    }
}
```

```csharp
public class Solution {
    public int MaxTransactions(int[] transactions) {
        var minHeap = new PriorityQueue<long, long>();
        long balance = 0;
        int count = 0;

        foreach (int t in transactions) {
            balance += t;
            count++;
            if (t < 0) {
                minHeap.Enqueue(t, t);
            }

            if (balance < 0) {
                balance -= minHeap.Dequeue();
                count--;
            }
        }

        return count;
    }
}
```

```go
type IntMinHeap []int

func (h IntMinHeap) Len() int           { return len(h) }
func (h IntMinHeap) Less(i, j int) bool { return h[i] < h[j] }
func (h IntMinHeap) Swap(i, j int)      { h[i], h[j] = h[j], h[i] }
func (h *IntMinHeap) Push(x interface{}) {
    *h = append(*h, x.(int))
}
func (h *IntMinHeap) Pop() interface{} {
    old := *h
    n := len(old)
    x := old[n-1]
    *h = old[:n-1]
    return x
}

func maxTransactions(transactions []int) int {
    minHeap := &IntMinHeap{}
    heap.Init(minHeap)
    var balance int64 = 0
    count := 0

    for _, t := range transactions {
        balance += int64(t)
        count++
        if t < 0 {
            heap.Push(minHeap, t)
        }

        if balance < 0 {
            balance -= int64(heap.Pop(minHeap).(int))
            count--
        }
    }

    return count
}
```

```kotlin
class Solution {
    fun maxTransactions(transactions: IntArray): Int {
        val minHeap = PriorityQueue<Int>()
        var balance = 0L
        var count = 0

        for (t in transactions) {
            balance += t
            count++
            if (t < 0) {
                minHeap.offer(t)
            }

            if (balance < 0) {
                balance -= minHeap.poll()
                count--
            }
        }

        return count
    }
}
```

```swift
class Solution {
    func maxTransactions(_ transactions: [Int]) -> Int {
        var heap = [Int]()

        func push(_ val: Int) {
            heap.append(val)
            var i = heap.count - 1
            while i > 0 {
                let p = (i - 1) / 2
                if heap[p] <= heap[i] { break }
                heap.swapAt(p, i)
                i = p
            }
        }

        func pop() -> Int {
            let top = heap[0]
            let last = heap.removeLast()
            if !heap.isEmpty {
                heap[0] = last
                var i = 0
                while 2 * i + 1 < heap.count {
                    var j = 2 * i + 1
                    if j + 1 < heap.count && heap[j + 1] < heap[j] {
                        j += 1
                    }
                    if heap[i] <= heap[j] { break }
                    heap.swapAt(i, j)
                    i = j
                }
            }
            return top
        }

        var balance = 0
        var count = 0

        for t in transactions {
            balance += t
            count += 1
            if t < 0 {
                push(t)
            }

            if balance < 0 {
                balance -= pop()
                count -= 1
            }
        }

        return count
    }
}
```

```rust
use std::cmp::Reverse;
use std::collections::BinaryHeap;

impl Solution {
    pub fn max_transactions(transactions: Vec<i32>) -> i32 {
        let mut min_heap: BinaryHeap<Reverse<i32>> = BinaryHeap::new();
        let mut balance: i64 = 0;
        let mut count = 0;

        for t in transactions {
            balance += t as i64;
            count += 1;
            if t < 0 {
                min_heap.push(Reverse(t));
            }

            if balance < 0 {
                if let Some(Reverse(worst)) = min_heap.pop() {
                    balance -= worst as i64;
                    count -= 1;
                }
            }
        }

        count
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} transactions
     * @return {number}
     */
    maxTransactions(transactions: number[]): number {
        const minHeap = new MinPriorityQueue<number>();
        let balance = 0;
        let count = 0;

        for (const t of transactions) {
            balance += t;
            count++;
            if (t < 0) {
                minHeap.enqueue(t);
            }

            if (balance < 0) {
                balance -= minHeap.dequeue();
                count--;
            }
        }

        return count;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n)$
- Space complexity: $O(n)$

> Where $n$ is the length of `transactions`.

---

## Common Pitfalls

### 32-Bit Integer Overflow in `balance`

With up to $10^5$ transactions each as large as $10^9$, the running balance can reach $10^{14}$, which overflows a 32-bit signed integer. Always store `balance` in a 64-bit integer type (`long`, `long long`, `int64`, `i64`, `Long`).

### Greedily Skipping Every Unaffordable Negative Transaction Without Swapping

Simply taking a negative transaction when `balance + t >= 0` and skipping it otherwise fails on inputs like `[5, -4, -3, -2]`. Taking `-4` leaves balance `1`, causing both `-3` and `-2` to be skipped (count `2`), whereas swapping `-4` out for `-3` allows taking both `-3` and `-2` (count `3`).

### Pushing Non-Negative Transactions Into the Heap

Only negative transactions should be placed in the heap. Pushing positive or zero transactions could cause the algorithm to pop a non-negative transaction when `balance < 0`, which would reduce `balance` even further instead of recovering it.
