## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Queues (FIFO)** - Maintaining ordered waiting lines where the earliest-arriving (or smallest-index) person is served first
- **Simulation** - Stepping through discrete time events while tracking state transitions
- **Two Pointers** - Scanning sorted sequences in parallel without allocating auxiliary queue structures

---

## 1. Two Queues Simulation

### Intuition

At any second, people who have arrived are waiting either to **enter** (`state[i] == 0`) or to **exit** (`state[i] == 1`). Because `arrival` is already sorted in non-decreasing order and we iterate by increasing index `i`, appending each arriving person to the back of their direction's queue guarantees that the front of each queue always holds the eligible person with the smallest index.

Notice that the rules for "the door was unused in the previous second" and "the door was used for exiting in the previous second" have the exact same priority: exiting goes first. Therefore, we only need a single `prevState` flag (`1` for exit priority, `0` for enter priority). Whenever both queues are empty after enqueuing everyone up to `curTime`, the door will sit idle until the next person arrives, so we can immediately reset `prevState = 1` and jump `curTime` forward to `arrival[i]`.

### Algorithm

1. Initialize two queues `enterQueue` and `exitQueue`, an answer array `ans` of size `n`, `curTime = 0`, `prevState = 1`, and an index pointer `i = 0`.
2. While `i < n` or either queue is non-empty:
   - Enqueue every person `i` with `arrival[i] <= curTime` into `enterQueue` if `state[i] == 0`, or into `exitQueue` otherwise, advancing `i`.
   - If both queues are empty, reset `prevState = 1`, jump `curTime = arrival[i]`, and continue to the next iteration.
   - If `prevState == 1`:
     - If `exitQueue` is non-empty, pop its front person and record `curTime`.
     - Otherwise, pop from `enterQueue`, record `curTime`, and set `prevState = 0`.
   - Else (`prevState == 0`):
     - If `enterQueue` is non-empty, pop its front person and record `curTime`.
     - Otherwise, pop from `exitQueue`, record `curTime`, and set `prevState = 1`.
   - Increment `curTime` by `1`.
3. Return `ans`.

::tabs-start

```python
class Solution:
    def timeTaken(self, arrival: List[int], state: List[int]) -> List[int]:
        n = len(arrival)
        enter_q = deque()
        exit_q = deque()
        ans = [0] * n
        cur_time = 0
        prev_state = 1
        i = 0

        while i < n or enter_q or exit_q:
            while i < n and arrival[i] <= cur_time:
                if state[i] == 0:
                    enter_q.append(i)
                else:
                    exit_q.append(i)
                i += 1

            if not enter_q and not exit_q:
                prev_state = 1
                cur_time = arrival[i]
                continue

            if prev_state == 1:
                if exit_q:
                    ans[exit_q.popleft()] = cur_time
                else:
                    ans[enter_q.popleft()] = cur_time
                    prev_state = 0
            else:
                if enter_q:
                    ans[enter_q.popleft()] = cur_time
                else:
                    ans[exit_q.popleft()] = cur_time
                    prev_state = 1

            cur_time += 1

        return ans
```

```java
class Solution {
    public int[] timeTaken(int[] arrival, int[] state) {
        int n = arrival.length;
        Deque<Integer> enterQueue = new ArrayDeque<>();
        Deque<Integer> exitQueue = new ArrayDeque<>();
        int[] ans = new int[n];
        int curTime = 0;
        int prevState = 1;
        int i = 0;

        while (i < n || !enterQueue.isEmpty() || !exitQueue.isEmpty()) {
            while (i < n && arrival[i] <= curTime) {
                if (state[i] == 0) {
                    enterQueue.addLast(i);
                } else {
                    exitQueue.addLast(i);
                }
                i++;
            }

            if (enterQueue.isEmpty() && exitQueue.isEmpty()) {
                prevState = 1;
                curTime = arrival[i];
                continue;
            }

            if (prevState == 1) {
                if (!exitQueue.isEmpty()) {
                    ans[exitQueue.pollFirst()] = curTime;
                } else {
                    ans[enterQueue.pollFirst()] = curTime;
                    prevState = 0;
                }
            } else {
                if (!enterQueue.isEmpty()) {
                    ans[enterQueue.pollFirst()] = curTime;
                } else {
                    ans[exitQueue.pollFirst()] = curTime;
                    prevState = 1;
                }
            }

            curTime++;
        }

        return ans;
    }
}
```

```cpp
class Solution {
public:
    vector<int> timeTaken(vector<int>& arrival, vector<int>& state) {
        int n = arrival.size();
        queue<int> enterQueue, exitQueue;
        vector<int> ans(n, 0);
        int curTime = 0;
        int prevState = 1;
        int i = 0;

        while (i < n || !enterQueue.empty() || !exitQueue.empty()) {
            while (i < n && arrival[i] <= curTime) {
                if (state[i] == 0) {
                    enterQueue.push(i);
                } else {
                    exitQueue.push(i);
                }
                i++;
            }

            if (enterQueue.empty() && exitQueue.empty()) {
                prevState = 1;
                curTime = arrival[i];
                continue;
            }

            if (prevState == 1) {
                if (!exitQueue.empty()) {
                    ans[exitQueue.front()] = curTime;
                    exitQueue.pop();
                } else {
                    ans[enterQueue.front()] = curTime;
                    enterQueue.pop();
                    prevState = 0;
                }
            } else {
                if (!enterQueue.empty()) {
                    ans[enterQueue.front()] = curTime;
                    enterQueue.pop();
                } else {
                    ans[exitQueue.front()] = curTime;
                    exitQueue.pop();
                    prevState = 1;
                }
            }

            curTime++;
        }

        return ans;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} arrival
     * @param {number[]} state
     * @return {number[]}
     */
    timeTaken(arrival, state) {
        const n = arrival.length;
        const enterQueue = [];
        const exitQueue = [];
        let enterHead = 0;
        let exitHead = 0;
        const ans = new Array(n).fill(0);
        let curTime = 0;
        let prevState = 1;
        let i = 0;

        while (
            i < n ||
            enterHead < enterQueue.length ||
            exitHead < exitQueue.length
        ) {
            while (i < n && arrival[i] <= curTime) {
                if (state[i] === 0) {
                    enterQueue.push(i);
                } else {
                    exitQueue.push(i);
                }
                i++;
            }

            const hasEnter = enterHead < enterQueue.length;
            const hasExit = exitHead < exitQueue.length;

            if (!hasEnter && !hasExit) {
                prevState = 1;
                curTime = arrival[i];
                continue;
            }

            if (prevState === 1) {
                if (hasExit) {
                    ans[exitQueue[exitHead++]] = curTime;
                } else {
                    ans[enterQueue[enterHead++]] = curTime;
                    prevState = 0;
                }
            } else {
                if (hasEnter) {
                    ans[enterQueue[enterHead++]] = curTime;
                } else {
                    ans[exitQueue[exitHead++]] = curTime;
                    prevState = 1;
                }
            }

            curTime++;
        }

        return ans;
    }
}
```

```csharp
public class Solution {
    public int[] TimeTaken(int[] arrival, int[] state) {
        int n = arrival.Length;
        Queue<int> enterQueue = new Queue<int>();
        Queue<int> exitQueue = new Queue<int>();
        int[] ans = new int[n];
        int curTime = 0;
        int prevState = 1;
        int i = 0;

        while (i < n || enterQueue.Count > 0 || exitQueue.Count > 0) {
            while (i < n && arrival[i] <= curTime) {
                if (state[i] == 0) {
                    enterQueue.Enqueue(i);
                } else {
                    exitQueue.Enqueue(i);
                }
                i++;
            }

            if (enterQueue.Count == 0 && exitQueue.Count == 0) {
                prevState = 1;
                curTime = arrival[i];
                continue;
            }

            if (prevState == 1) {
                if (exitQueue.Count > 0) {
                    ans[exitQueue.Dequeue()] = curTime;
                } else {
                    ans[enterQueue.Dequeue()] = curTime;
                    prevState = 0;
                }
            } else {
                if (enterQueue.Count > 0) {
                    ans[enterQueue.Dequeue()] = curTime;
                } else {
                    ans[exitQueue.Dequeue()] = curTime;
                    prevState = 1;
                }
            }

            curTime++;
        }

        return ans;
    }
}
```

```go
func timeTaken(arrival []int, state []int) []int {
    n := len(arrival)
    enterQueue := make([]int, 0)
    exitQueue := make([]int, 0)
    ans := make([]int, n)
    curTime := 0
    prevState := 1
    i := 0

    for i < n || len(enterQueue) > 0 || len(exitQueue) > 0 {
        for i < n && arrival[i] <= curTime {
            if state[i] == 0 {
                enterQueue = append(enterQueue, i)
            } else {
                exitQueue = append(exitQueue, i)
            }
            i++
        }

        if len(enterQueue) == 0 && len(exitQueue) == 0 {
            prevState = 1
            curTime = arrival[i]
            continue
        }

        if prevState == 1 {
            if len(exitQueue) > 0 {
                ans[exitQueue[0]] = curTime
                exitQueue = exitQueue[1:]
            } else {
                ans[enterQueue[0]] = curTime
                enterQueue = enterQueue[1:]
                prevState = 0
            }
        } else {
            if len(enterQueue) > 0 {
                ans[enterQueue[0]] = curTime
                enterQueue = enterQueue[1:]
            } else {
                ans[exitQueue[0]] = curTime
                exitQueue = exitQueue[1:]
                prevState = 1
            }
        }

        curTime++
    }

    return ans
}
```

```kotlin
class Solution {
    fun timeTaken(arrival: IntArray, state: IntArray): IntArray {
        val n = arrival.size
        val enterQueue = kotlin.collections.ArrayDeque<Int>()
        val exitQueue = kotlin.collections.ArrayDeque<Int>()
        val ans = IntArray(n)
        var curTime = 0
        var prevState = 1
        var i = 0

        while (i < n || enterQueue.isNotEmpty() || exitQueue.isNotEmpty()) {
            while (i < n && arrival[i] <= curTime) {
                if (state[i] == 0) {
                    enterQueue.addLast(i)
                } else {
                    exitQueue.addLast(i)
                }
                i++
            }

            if (enterQueue.isEmpty() && exitQueue.isEmpty()) {
                prevState = 1
                curTime = arrival[i]
                continue
            }

            if (prevState == 1) {
                if (exitQueue.isNotEmpty()) {
                    ans[exitQueue.removeFirst()] = curTime
                } else {
                    ans[enterQueue.removeFirst()] = curTime
                    prevState = 0
                }
            } else {
                if (enterQueue.isNotEmpty()) {
                    ans[enterQueue.removeFirst()] = curTime
                } else {
                    ans[exitQueue.removeFirst()] = curTime
                    prevState = 1
                }
            }

            curTime++
        }

        return ans
    }
}
```

```swift
class Solution {
    func timeTaken(_ arrival: [Int], _ state: [Int]) -> [Int] {
        let n = arrival.count
        var enterQueue: [Int] = []
        var exitQueue: [Int] = []
        var enterHead = 0
        var exitHead = 0
        var ans = Array(repeating: 0, count: n)
        var curTime = 0
        var prevState = 1
        var i = 0

        while i < n || enterHead < enterQueue.count || exitHead < exitQueue.count {
            while i < n && arrival[i] <= curTime {
                if state[i] == 0 {
                    enterQueue.append(i)
                } else {
                    exitQueue.append(i)
                }
                i += 1
            }

            let hasEnter = enterHead < enterQueue.count
            let hasExit = exitHead < exitQueue.count

            if !hasEnter && !hasExit {
                prevState = 1
                curTime = arrival[i]
                continue
            }

            if prevState == 1 {
                if hasExit {
                    ans[exitQueue[exitHead]] = curTime
                    exitHead += 1
                } else {
                    ans[enterQueue[enterHead]] = curTime
                    enterHead += 1
                    prevState = 0
                }
            } else {
                if hasEnter {
                    ans[enterQueue[enterHead]] = curTime
                    enterHead += 1
                } else {
                    ans[exitQueue[exitHead]] = curTime
                    exitHead += 1
                    prevState = 1
                }
            }

            curTime += 1
        }

        return ans
    }
}
```

```rust
use std::collections::VecDeque;

impl Solution {
    pub fn time_taken(arrival: Vec<i32>, state: Vec<i32>) -> Vec<i32> {
        let n = arrival.len();
        let mut enter_queue: VecDeque<usize> = VecDeque::new();
        let mut exit_queue: VecDeque<usize> = VecDeque::new();
        let mut ans = vec![0; n];
        let mut cur_time = 0;
        let mut prev_state = 1;
        let mut i = 0;

        while i < n || !enter_queue.is_empty() || !exit_queue.is_empty() {
            while i < n && arrival[i] <= cur_time {
                if state[i] == 0 {
                    enter_queue.push_back(i);
                } else {
                    exit_queue.push_back(i);
                }
                i += 1;
            }

            if enter_queue.is_empty() && exit_queue.is_empty() {
                prev_state = 1;
                cur_time = arrival[i];
                continue;
            }

            if prev_state == 1 {
                if let Some(idx) = exit_queue.pop_front() {
                    ans[idx] = cur_time;
                } else if let Some(idx) = enter_queue.pop_front() {
                    ans[idx] = cur_time;
                    prev_state = 0;
                }
            } else {
                if let Some(idx) = enter_queue.pop_front() {
                    ans[idx] = cur_time;
                } else if let Some(idx) = exit_queue.pop_front() {
                    ans[idx] = cur_time;
                    prev_state = 1;
                }
            }

            cur_time += 1;
        }

        ans
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} arrival
     * @param {number[]} state
     * @return {number[]}
     */
    timeTaken(arrival: number[], state: number[]): number[] {
        const n = arrival.length;
        const enterQueue: number[] = [];
        const exitQueue: number[] = [];
        let enterHead = 0;
        let exitHead = 0;
        const ans: number[] = new Array(n).fill(0);
        let curTime = 0;
        let prevState = 1;
        let i = 0;

        while (
            i < n ||
            enterHead < enterQueue.length ||
            exitHead < exitQueue.length
        ) {
            while (i < n && arrival[i] <= curTime) {
                if (state[i] === 0) {
                    enterQueue.push(i);
                } else {
                    exitQueue.push(i);
                }
                i++;
            }

            const hasEnter = enterHead < enterQueue.length;
            const hasExit = exitHead < exitQueue.length;

            if (!hasEnter && !hasExit) {
                prevState = 1;
                curTime = arrival[i];
                continue;
            }

            if (prevState === 1) {
                if (hasExit) {
                    ans[exitQueue[exitHead++]] = curTime;
                } else {
                    ans[enterQueue[enterHead++]] = curTime;
                    prevState = 0;
                }
            } else {
                if (hasEnter) {
                    ans[enterQueue[enterHead++]] = curTime;
                } else {
                    ans[exitQueue[exitHead++]] = curTime;
                    prevState = 1;
                }
            }

            curTime++;
        }

        return ans;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the number of persons. Each person is enqueued and dequeued exactly once, and jumping `curTime` skips idle gaps in $O(1)$ time.

---

## 2. Two Pointers (Space-Optimized)

### Intuition

We do not need explicit queues to track waiting people. Because `arrival` is sorted in non-decreasing order and indices increase from `0` to `n - 1`, all people who want to enter are already ordered by `(arrival[i], i)` inside the input arrays, and the same holds for all people who want to exit.

Instead of storing indices in two queues, we maintain two pointers: `enterIdx` pointing to the next unprocessed person with `state == 0`, and `exitIdx` pointing to the next unprocessed person with `state == 1`. At any `curTime`, a direction has someone waiting if and only if its pointer is in bounds and has `arrival[ptr] <= curTime`. This eliminates the $O(n)$ queue memory while preserving $O(n)$ runtime.

### Algorithm

1. Initialize `enterIdx` to the first index with `state[enterIdx] == 0` (or `n` if none) and `exitIdx` to the first index with `state[exitIdx] == 1` (or `n` if none).
2. Set `curTime = 0`, `prevState = 1`, and allocate the answer array `ans` of size `n`.
3. While `enterIdx < n` or `exitIdx < n`:
   - Check `enterReady = enterIdx < n && arrival[enterIdx] <= curTime` and `exitReady = exitIdx < n && arrival[exitIdx] <= curTime`.
   - If neither is ready, reset `prevState = 1`, jump `curTime` to the earlier arrival among `enterIdx` and `exitIdx`, and continue.
   - Choose who crosses:
     - If `exitReady` and (`prevState == 1` or not `enterReady`):
       - Set `ans[exitIdx] = curTime` and `prevState = 1`.
       - Advance `exitIdx` to the next index with `state[exitIdx] == 1`.
     - Else:
       - Set `ans[enterIdx] = curTime` and `prevState = 0`.
       - Advance `enterIdx` to the next index with `state[enterIdx] == 0`.
   - Increment `curTime` by `1`.
4. Return `ans`.

::tabs-start

```python
class Solution:
    def timeTaken(self, arrival: List[int], state: List[int]) -> List[int]:
        n = len(arrival)
        ans = [0] * n
        enter_idx = 0
        while enter_idx < n and state[enter_idx] != 0:
            enter_idx += 1
        exit_idx = 0
        while exit_idx < n and state[exit_idx] != 1:
            exit_idx += 1

        cur_time = 0
        prev_state = 1

        while enter_idx < n or exit_idx < n:
            enter_ready = enter_idx < n and arrival[enter_idx] <= cur_time
            exit_ready = exit_idx < n and arrival[exit_idx] <= cur_time

            if not enter_ready and not exit_ready:
                prev_state = 1
                next_enter = arrival[enter_idx] if enter_idx < n else float('inf')
                next_exit = arrival[exit_idx] if exit_idx < n else float('inf')
                cur_time = min(next_enter, next_exit)
                continue

            if exit_ready and (prev_state == 1 or not enter_ready):
                ans[exit_idx] = cur_time
                prev_state = 1
                exit_idx += 1
                while exit_idx < n and state[exit_idx] != 1:
                    exit_idx += 1
            else:
                ans[enter_idx] = cur_time
                prev_state = 0
                enter_idx += 1
                while enter_idx < n and state[enter_idx] != 0:
                    enter_idx += 1

            cur_time += 1

        return ans
```

```java
class Solution {
    public int[] timeTaken(int[] arrival, int[] state) {
        int n = arrival.length;
        int[] ans = new int[n];
        int enterIdx = 0;
        while (enterIdx < n && state[enterIdx] != 0) enterIdx++;
        int exitIdx = 0;
        while (exitIdx < n && state[exitIdx] != 1) exitIdx++;

        int curTime = 0;
        int prevState = 1;

        while (enterIdx < n || exitIdx < n) {
            boolean enterReady = enterIdx < n && arrival[enterIdx] <= curTime;
            boolean exitReady = exitIdx < n && arrival[exitIdx] <= curTime;

            if (!enterReady && !exitReady) {
                prevState = 1;
                int nextEnter = enterIdx < n ? arrival[enterIdx] : Integer.MAX_VALUE;
                int nextExit = exitIdx < n ? arrival[exitIdx] : Integer.MAX_VALUE;
                curTime = Math.min(nextEnter, nextExit);
                continue;
            }

            if (exitReady && (prevState == 1 || !enterReady)) {
                ans[exitIdx] = curTime;
                prevState = 1;
                exitIdx++;
                while (exitIdx < n && state[exitIdx] != 1) exitIdx++;
            } else {
                ans[enterIdx] = curTime;
                prevState = 0;
                enterIdx++;
                while (enterIdx < n && state[enterIdx] != 0) enterIdx++;
            }

            curTime++;
        }

        return ans;
    }
}
```

```cpp
class Solution {
public:
    vector<int> timeTaken(vector<int>& arrival, vector<int>& state) {
        int n = arrival.size();
        vector<int> ans(n, 0);
        int enterIdx = 0;
        while (enterIdx < n && state[enterIdx] != 0) enterIdx++;
        int exitIdx = 0;
        while (exitIdx < n && state[exitIdx] != 1) exitIdx++;

        int curTime = 0;
        int prevState = 1;

        while (enterIdx < n || exitIdx < n) {
            bool enterReady = enterIdx < n && arrival[enterIdx] <= curTime;
            bool exitReady = exitIdx < n && arrival[exitIdx] <= curTime;

            if (!enterReady && !exitReady) {
                prevState = 1;
                int nextEnter = enterIdx < n ? arrival[enterIdx] : INT_MAX;
                int nextExit = exitIdx < n ? arrival[exitIdx] : INT_MAX;
                curTime = min(nextEnter, nextExit);
                continue;
            }

            if (exitReady && (prevState == 1 || !enterReady)) {
                ans[exitIdx] = curTime;
                prevState = 1;
                exitIdx++;
                while (exitIdx < n && state[exitIdx] != 1) exitIdx++;
            } else {
                ans[enterIdx] = curTime;
                prevState = 0;
                enterIdx++;
                while (enterIdx < n && state[enterIdx] != 0) enterIdx++;
            }

            curTime++;
        }

        return ans;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} arrival
     * @param {number[]} state
     * @return {number[]}
     */
    timeTaken(arrival, state) {
        const n = arrival.length;
        const ans = new Array(n).fill(0);
        let enterIdx = 0;
        while (enterIdx < n && state[enterIdx] !== 0) enterIdx++;
        let exitIdx = 0;
        while (exitIdx < n && state[exitIdx] !== 1) exitIdx++;

        let curTime = 0;
        let prevState = 1;

        while (enterIdx < n || exitIdx < n) {
            const enterReady = enterIdx < n && arrival[enterIdx] <= curTime;
            const exitReady = exitIdx < n && arrival[exitIdx] <= curTime;

            if (!enterReady && !exitReady) {
                prevState = 1;
                const nextEnter = enterIdx < n ? arrival[enterIdx] : Infinity;
                const nextExit = exitIdx < n ? arrival[exitIdx] : Infinity;
                curTime = Math.min(nextEnter, nextExit);
                continue;
            }

            if (exitReady && (prevState === 1 || !enterReady)) {
                ans[exitIdx] = curTime;
                prevState = 1;
                exitIdx++;
                while (exitIdx < n && state[exitIdx] !== 1) exitIdx++;
            } else {
                ans[enterIdx] = curTime;
                prevState = 0;
                enterIdx++;
                while (enterIdx < n && state[enterIdx] !== 0) enterIdx++;
            }

            curTime++;
        }

        return ans;
    }
}
```

```csharp
public class Solution {
    public int[] TimeTaken(int[] arrival, int[] state) {
        int n = arrival.Length;
        int[] ans = new int[n];
        int enterIdx = 0;
        while (enterIdx < n && state[enterIdx] != 0) enterIdx++;
        int exitIdx = 0;
        while (exitIdx < n && state[exitIdx] != 1) exitIdx++;

        int curTime = 0;
        int prevState = 1;

        while (enterIdx < n || exitIdx < n) {
            bool enterReady = enterIdx < n && arrival[enterIdx] <= curTime;
            bool exitReady = exitIdx < n && arrival[exitIdx] <= curTime;

            if (!enterReady && !exitReady) {
                prevState = 1;
                int nextEnter = enterIdx < n ? arrival[enterIdx] : int.MaxValue;
                int nextExit = exitIdx < n ? arrival[exitIdx] : int.MaxValue;
                curTime = Math.Min(nextEnter, nextExit);
                continue;
            }

            if (exitReady && (prevState == 1 || !enterReady)) {
                ans[exitIdx] = curTime;
                prevState = 1;
                exitIdx++;
                while (exitIdx < n && state[exitIdx] != 1) exitIdx++;
            } else {
                ans[enterIdx] = curTime;
                prevState = 0;
                enterIdx++;
                while (enterIdx < n && state[enterIdx] != 0) enterIdx++;
            }

            curTime++;
        }

        return ans;
    }
}
```

```go
func timeTaken(arrival []int, state []int) []int {
    n := len(arrival)
    ans := make([]int, n)
    enterIdx := 0
    for enterIdx < n && state[enterIdx] != 0 {
        enterIdx++
    }
    exitIdx := 0
    for exitIdx < n && state[exitIdx] != 1 {
        exitIdx++
    }

    curTime := 0
    prevState := 1

    for enterIdx < n || exitIdx < n {
        enterReady := enterIdx < n && arrival[enterIdx] <= curTime
        exitReady := exitIdx < n && arrival[exitIdx] <= curTime

        if !enterReady && !exitReady {
            prevState = 1
            if enterIdx == n {
                curTime = arrival[exitIdx]
            } else if exitIdx == n || arrival[enterIdx] < arrival[exitIdx] {
                curTime = arrival[enterIdx]
            } else {
                curTime = arrival[exitIdx]
            }
            continue
        }

        if exitReady && (prevState == 1 || !enterReady) {
            ans[exitIdx] = curTime
            prevState = 1
            exitIdx++
            for exitIdx < n && state[exitIdx] != 1 {
                exitIdx++
            }
        } else {
            ans[enterIdx] = curTime
            prevState = 0
            enterIdx++
            for enterIdx < n && state[enterIdx] != 0 {
                enterIdx++
            }
        }

        curTime++
    }

    return ans
}
```

```kotlin
class Solution {
    fun timeTaken(arrival: IntArray, state: IntArray): IntArray {
        val n = arrival.size
        val ans = IntArray(n)
        var enterIdx = 0
        while (enterIdx < n && state[enterIdx] != 0) enterIdx++
        var exitIdx = 0
        while (exitIdx < n && state[exitIdx] != 1) exitIdx++

        var curTime = 0
        var prevState = 1

        while (enterIdx < n || exitIdx < n) {
            val enterReady = enterIdx < n && arrival[enterIdx] <= curTime
            val exitReady = exitIdx < n && arrival[exitIdx] <= curTime

            if (!enterReady && !exitReady) {
                prevState = 1
                val nextEnter = if (enterIdx < n) arrival[enterIdx] else Int.MAX_VALUE
                val nextExit = if (exitIdx < n) arrival[exitIdx] else Int.MAX_VALUE
                curTime = minOf(nextEnter, nextExit)
                continue
            }

            if (exitReady && (prevState == 1 || !enterReady)) {
                ans[exitIdx] = curTime
                prevState = 1
                exitIdx++
                while (exitIdx < n && state[exitIdx] != 1) exitIdx++
            } else {
                ans[enterIdx] = curTime
                prevState = 0
                enterIdx++
                while (enterIdx < n && state[enterIdx] != 0) enterIdx++
            }

            curTime++
        }

        return ans
    }
}
```

```swift
class Solution {
    func timeTaken(_ arrival: [Int], _ state: [Int]) -> [Int] {
        let n = arrival.count
        var ans = Array(repeating: 0, count: n)
        var enterIdx = 0
        while enterIdx < n && state[enterIdx] != 0 { enterIdx += 1 }
        var exitIdx = 0
        while exitIdx < n && state[exitIdx] != 1 { exitIdx += 1 }

        var curTime = 0
        var prevState = 1

        while enterIdx < n || exitIdx < n {
            let enterReady = enterIdx < n && arrival[enterIdx] <= curTime
            let exitReady = exitIdx < n && arrival[exitIdx] <= curTime

            if !enterReady && !exitReady {
                prevState = 1
                let nextEnter = enterIdx < n ? arrival[enterIdx] : Int.max
                let nextExit = exitIdx < n ? arrival[exitIdx] : Int.max
                curTime = min(nextEnter, nextExit)
                continue
            }

            if exitReady && (prevState == 1 || !enterReady) {
                ans[exitIdx] = curTime
                prevState = 1
                exitIdx += 1
                while exitIdx < n && state[exitIdx] != 1 { exitIdx += 1 }
            } else {
                ans[enterIdx] = curTime
                prevState = 0
                enterIdx += 1
                while enterIdx < n && state[enterIdx] != 0 { enterIdx += 1 }
            }

            curTime += 1
        }

        return ans
    }
}
```

```rust
impl Solution {
    pub fn time_taken(arrival: Vec<i32>, state: Vec<i32>) -> Vec<i32> {
        let n = arrival.len();
        let mut ans = vec![0; n];
        let mut enter_idx = 0;
        while enter_idx < n && state[enter_idx] != 0 {
            enter_idx += 1;
        }
        let mut exit_idx = 0;
        while exit_idx < n && state[exit_idx] != 1 {
            exit_idx += 1;
        }

        let mut cur_time = 0;
        let mut prev_state = 1;

        while enter_idx < n || exit_idx < n {
            let enter_ready = enter_idx < n && arrival[enter_idx] <= cur_time;
            let exit_ready = exit_idx < n && arrival[exit_idx] <= cur_time;

            if !enter_ready && !exit_ready {
                prev_state = 1;
                let next_enter = if enter_idx < n { arrival[enter_idx] } else { i32::MAX };
                let next_exit = if exit_idx < n { arrival[exit_idx] } else { i32::MAX };
                cur_time = next_enter.min(next_exit);
                continue;
            }

            if exit_ready && (prev_state == 1 || !enter_ready) {
                ans[exit_idx] = cur_time;
                prev_state = 1;
                exit_idx += 1;
                while exit_idx < n && state[exit_idx] != 1 {
                    exit_idx += 1;
                }
            } else {
                ans[enter_idx] = cur_time;
                prev_state = 0;
                enter_idx += 1;
                while enter_idx < n && state[enter_idx] != 0 {
                    enter_idx += 1;
                }
            }

            cur_time += 1;
        }

        ans
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} arrival
     * @param {number[]} state
     * @return {number[]}
     */
    timeTaken(arrival: number[], state: number[]): number[] {
        const n = arrival.length;
        const ans: number[] = new Array(n).fill(0);
        let enterIdx = 0;
        while (enterIdx < n && state[enterIdx] !== 0) enterIdx++;
        let exitIdx = 0;
        while (exitIdx < n && state[exitIdx] !== 1) exitIdx++;

        let curTime = 0;
        let prevState = 1;

        while (enterIdx < n || exitIdx < n) {
            const enterReady = enterIdx < n && arrival[enterIdx] <= curTime;
            const exitReady = exitIdx < n && arrival[exitIdx] <= curTime;

            if (!enterReady && !exitReady) {
                prevState = 1;
                const nextEnter = enterIdx < n ? arrival[enterIdx] : Infinity;
                const nextExit = exitIdx < n ? arrival[exitIdx] : Infinity;
                curTime = Math.min(nextEnter, nextExit);
                continue;
            }

            if (exitReady && (prevState === 1 || !enterReady)) {
                ans[exitIdx] = curTime;
                prevState = 1;
                exitIdx++;
                while (exitIdx < n && state[exitIdx] !== 1) exitIdx++;
            } else {
                ans[enterIdx] = curTime;
                prevState = 0;
                enterIdx++;
                while (enterIdx < n && state[enterIdx] !== 0) enterIdx++;
            }

            curTime++;
        }

        return ans;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity:
    - $O(1)$ auxiliary space, excluding the output array.
    - $O(n)$ total space including the output array.

> Where $n$ is the number of persons. Each pointer scans the array once from `0` to `n`.

---

## Common Pitfalls

### Forgetting to Reset Priority After an Idle Gap

If the door was used for entering at `t = 0` (`prevState = 0`) and nobody arrives until `t = 2`, the door goes unused at `t = 1`. Jumping `curTime` directly to `2` without resetting `prevState = 1` will wrongly give priority to entering instead of exiting at `t = 2`.

### Using `Array.shift()` in JavaScript/TypeScript

Calling `shift()` on a standard JavaScript array takes $O(n)$ time per removal, which degrades the simulation to $O(n^2)$ when many people wait simultaneously. Always use a proper queue or maintain a moving head index so each dequeue runs in $O(1)$ time.
