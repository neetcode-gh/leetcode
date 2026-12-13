## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Depth-First Search (DFS) / Backtracking** - Recursively building valid numbers one digit at a time while pruning out-of-bounds branches
- **Breadth-First Search (BFS)** - Exploring candidates level by level using a queue so results are visited in sorted order
- **64-Bit Integer Arithmetic** - Preventing 32-bit signed integer overflow when appending a decimal digit to numbers near $2 \times 10^9$

---

## 1. Depth-First Search (Backtracking)

### Intuition

Iterating through every integer from `low` to `high` is far too slow when `high` reaches $2 \times 10^9$. Instead, we can construct stepping numbers directly digit by digit.

Every valid multi-digit stepping number starts with a nonzero digit from `1` to `9` (while `0` is handled separately as a single-digit case). From any current stepping number `num` whose last digit is `lastDigit`, the next digit can only be `lastDigit - 1` (if `lastDigit > 0`) or `lastDigit + 1` (if `lastDigit < 9`). Because `num` grows by a factor of `10` at each step, we prune immediately whenever `num > high`, exploring only the few thousand stepping numbers up to $2 \times 10^9$. Since DFS visits numbers in tree-branching order rather than ascending numeric order, we sort the collected results at the end.

### Algorithm

1. Initialize an empty result list `res`. If `low == 0`, add `0` to `res`.
2. Define a recursive helper `dfs(num)` using a 64-bit integer to avoid overflow:
    - If `num > high`, return immediately.
    - If `num >= low`, append `num` to `res`.
    - Let `lastDigit = num % 10`.
    - If `lastDigit > 0`, recurse with `num * 10 + (lastDigit - 1)`.
    - If `lastDigit < 9`, recurse with `num * 10 + (lastDigit + 1)`.
3. Start `dfs(d)` for every starting digit `d` from `1` to `9`.
4. Sort `res` in ascending order and return it.

::tabs-start

```python
class Solution:
    def countSteppingNumbers(self, low: int, high: int) -> List[int]:
        res = [0] if low == 0 else []

        def dfs(num: int) -> None:
            if num > high:
                return
            if num >= low:
                res.append(num)
            last_digit = num % 10
            if last_digit > 0:
                dfs(num * 10 + last_digit - 1)
            if last_digit < 9:
                dfs(num * 10 + last_digit + 1)

        for digit in range(1, 10):
            dfs(digit)

        res.sort()
        return res
```

```java
public class Solution {
    public List<Integer> countSteppingNumbers(int low, int high) {
        List<Integer> res = new ArrayList<>();
        if (low == 0) {
            res.add(0);
        }
        for (long digit = 1; digit <= 9; digit++) {
            dfs(digit, low, high, res);
        }
        Collections.sort(res);
        return res;
    }

    private void dfs(long num, int low, int high, List<Integer> res) {
        if (num > high) {
            return;
        }
        if (num >= low) {
            res.add((int) num);
        }
        long lastDigit = num % 10;
        if (lastDigit > 0) {
            dfs(num * 10 + lastDigit - 1, low, high, res);
        }
        if (lastDigit < 9) {
            dfs(num * 10 + lastDigit + 1, low, high, res);
        }
    }
}
```

```cpp
class Solution {
public:
    vector<int> countSteppingNumbers(int low, int high) {
        vector<int> res;
        if (low == 0) {
            res.push_back(0);
        }
        for (long long digit = 1; digit <= 9; digit++) {
            dfs(digit, low, high, res);
        }
        sort(res.begin(), res.end());
        return res;
    }

private:
    void dfs(long long num, int low, int high, vector<int>& res) {
        if (num > high) {
            return;
        }
        if (num >= low) {
            res.push_back(static_cast<int>(num));
        }
        long long lastDigit = num % 10;
        if (lastDigit > 0) {
            dfs(num * 10 + lastDigit - 1, low, high, res);
        }
        if (lastDigit < 9) {
            dfs(num * 10 + lastDigit + 1, low, high, res);
        }
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} low
     * @param {number} high
     * @return {number[]}
     */
    countSteppingNumbers(low, high) {
        const res = low === 0 ? [0] : [];

        const dfs = (num) => {
            if (num > high) {
                return;
            }
            if (num >= low) {
                res.push(num);
            }
            const lastDigit = num % 10;
            if (lastDigit > 0) {
                dfs(num * 10 + lastDigit - 1);
            }
            if (lastDigit < 9) {
                dfs(num * 10 + lastDigit + 1);
            }
        };

        for (let digit = 1; digit <= 9; digit++) {
            dfs(digit);
        }

        res.sort((a, b) => a - b);
        return res;
    }
}
```

```csharp
public class Solution {
    public List<int> CountSteppingNumbers(int low, int high) {
        var res = new List<int>();
        if (low == 0) {
            res.Add(0);
        }
        for (long digit = 1; digit <= 9; digit++) {
            Dfs(digit, low, high, res);
        }
        res.Sort();
        return res;
    }

    private void Dfs(long num, int low, int high, List<int> res) {
        if (num > high) {
            return;
        }
        if (num >= low) {
            res.Add((int)num);
        }
        long lastDigit = num % 10;
        if (lastDigit > 0) {
            Dfs(num * 10 + lastDigit - 1, low, high, res);
        }
        if (lastDigit < 9) {
            Dfs(num * 10 + lastDigit + 1, low, high, res);
        }
    }
}
```

```go
func countSteppingNumbers(low int, high int) []int {
	res := []int{}
	if low == 0 {
		res = append(res, 0)
	}

	var dfs func(num int64)
	dfs = func(num int64) {
		if num > int64(high) {
			return
		}
		if num >= int64(low) {
			res = append(res, int(num))
		}
		lastDigit := num % 10
		if lastDigit > 0 {
			dfs(num*10 + lastDigit - 1)
		}
		if lastDigit < 9 {
			dfs(num*10 + lastDigit + 1)
		}
	}

	for digit := int64(1); digit <= 9; digit++ {
		dfs(digit)
	}

	sort.Ints(res)
	return res
}
```

```kotlin
class Solution {
    fun countSteppingNumbers(low: Int, high: Int): List<Int> {
        val res = mutableListOf<Int>()
        if (low == 0) {
            res.add(0)
        }

        fun dfs(num: Long) {
            if (num > high) {
                return
            }
            if (num >= low) {
                res.add(num.toInt())
            }
            val lastDigit = num % 10
            if (lastDigit > 0) {
                dfs(num * 10 + lastDigit - 1)
            }
            if (lastDigit < 9) {
                dfs(num * 10 + lastDigit + 1)
            }
        }

        for (digit in 1L..9L) {
            dfs(digit)
        }

        res.sort()
        return res
    }
}
```

```swift
class Solution {
    func countSteppingNumbers(_ low: Int, _ high: Int) -> [Int] {
        var res = low == 0 ? [0] : []

        func dfs(_ num: Int) {
            if num > high {
                return
            }
            if num >= low {
                res.append(num)
            }
            let lastDigit = num % 10
            if lastDigit > 0 {
                dfs(num * 10 + lastDigit - 1)
            }
            if lastDigit < 9 {
                dfs(num * 10 + lastDigit + 1)
            }
        }

        for digit in 1...9 {
            dfs(digit)
        }

        res.sort()
        return res
    }
}
```

```rust
impl Solution {
    pub fn count_stepping_numbers(low: i32, high: i32) -> Vec<i32> {
        fn dfs(num: i64, low: i64, high: i64, res: &mut Vec<i32>) {
            if num > high {
                return;
            }
            if num >= low {
                res.push(num as i32);
            }
            let last_digit = num % 10;
            if last_digit > 0 {
                dfs(num * 10 + last_digit - 1, low, high, res);
            }
            if last_digit < 9 {
                dfs(num * 10 + last_digit + 1, low, high, res);
            }
        }

        let mut res = Vec::new();
        if low == 0 {
            res.push(0);
        }
        for digit in 1..=9 {
            dfs(digit, low as i64, high as i64, &mut res);
        }
        res.sort_unstable();
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} low
     * @param {number} high
     * @return {number[]}
     */
    countSteppingNumbers(low: number, high: number): number[] {
        const res: number[] = low === 0 ? [0] : [];

        const dfs = (num: number): void => {
            if (num > high) {
                return;
            }
            if (num >= low) {
                res.push(num);
            }
            const lastDigit = num % 10;
            if (lastDigit > 0) {
                dfs(num * 10 + lastDigit - 1);
            }
            if (lastDigit < 9) {
                dfs(num * 10 + lastDigit + 1);
            }
        };

        for (let digit = 1; digit <= 9; digit++) {
            dfs(digit);
        }

        res.sort((a, b) => a - b);
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(D \cdot 2^D)$
- Space complexity: $O(D)$ auxiliary space for the recursion stack, excluding the output list of size $O(2^D)$.

> Where $D = \lfloor \log_{10}(\text{high}) \rfloor + 1$ is the number of decimal digits in `high`. At most $O(2^D)$ stepping numbers are generated, and sorting up to $K = O(2^D)$ results takes $O(K \log K) = O(D \cdot 2^D)$ time.

---

## 2. Breadth-First Search (Queue)

### Intuition

We can eliminate the sorting step by generating stepping numbers level by level using Breadth-First Search.

Start the queue with `1, 2, ..., 9` in increasing order (after adding `0` if `low == 0`). When expanding a number `num`, we always enqueue `num * 10 + (lastDigit - 1)` before `num * 10 + (lastDigit + 1)`. By induction on digit length, every level of the queue is strictly increasing, and all $d$-digit numbers precede all $(d + 1)$-digit numbers because there are no leading zeros. Therefore, every stepping number is dequeued in strictly ascending order.

### Algorithm

1. Initialize an empty result list `res`. If `low == 0`, add `0` to `res`.
2. If `high == 0`, return `res` immediately.
3. Initialize a queue with 64-bit integers `1` through `9`.
4. While the queue is not empty:
    - Pop the front number `num`.
    - If `num > high`, skip it (no children can be within `high`).
    - If `num >= low`, append `num` to `res`.
    - Let `lastDigit = num % 10`.
    - If `lastDigit > 0` and `num * 10 + lastDigit - 1 <= high`, push `num * 10 + lastDigit - 1` into the queue.
    - If `lastDigit < 9` and `num * 10 + lastDigit + 1 <= high`, push `num * 10 + lastDigit + 1` into the queue.
5. Return `res`, which is already sorted.

::tabs-start

```python
class Solution:
    def countSteppingNumbers(self, low: int, high: int) -> List[int]:
        res = [0] if low == 0 else []
        if high == 0:
            return res

        q = deque(range(1, 10))
        while q:
            num = q.popleft()
            if num > high:
                continue
            if num >= low:
                res.append(num)
            last_digit = num % 10
            if last_digit > 0:
                nxt = num * 10 + last_digit - 1
                if nxt <= high:
                    q.append(nxt)
            if last_digit < 9:
                nxt = num * 10 + last_digit + 1
                if nxt <= high:
                    q.append(nxt)

        return res
```

```java
public class Solution {
    public List<Integer> countSteppingNumbers(int low, int high) {
        List<Integer> res = new ArrayList<>();
        if (low == 0) {
            res.add(0);
        }
        if (high == 0) {
            return res;
        }

        Queue<Long> q = new ArrayDeque<>();
        for (long digit = 1; digit <= 9; digit++) {
            q.offer(digit);
        }

        while (!q.isEmpty()) {
            long num = q.poll();
            if (num > high) {
                continue;
            }
            if (num >= low) {
                res.add((int) num);
            }
            long lastDigit = num % 10;
            if (lastDigit > 0) {
                long nxt = num * 10 + lastDigit - 1;
                if (nxt <= high) {
                    q.offer(nxt);
                }
            }
            if (lastDigit < 9) {
                long nxt = num * 10 + lastDigit + 1;
                if (nxt <= high) {
                    q.offer(nxt);
                }
            }
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<int> countSteppingNumbers(int low, int high) {
        vector<int> res;
        if (low == 0) {
            res.push_back(0);
        }
        if (high == 0) {
            return res;
        }

        queue<long long> q;
        for (long long digit = 1; digit <= 9; digit++) {
            q.push(digit);
        }

        while (!q.empty()) {
            long long num = q.front();
            q.pop();
            if (num > high) {
                continue;
            }
            if (num >= low) {
                res.push_back(static_cast<int>(num));
            }
            long long lastDigit = num % 10;
            if (lastDigit > 0) {
                long long nxt = num * 10 + lastDigit - 1;
                if (nxt <= high) {
                    q.push(nxt);
                }
            }
            if (lastDigit < 9) {
                long long nxt = num * 10 + lastDigit + 1;
                if (nxt <= high) {
                    q.push(nxt);
                }
            }
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} low
     * @param {number} high
     * @return {number[]}
     */
    countSteppingNumbers(low, high) {
        const res = low === 0 ? [0] : [];
        if (high === 0) {
            return res;
        }

        const q = [1, 2, 3, 4, 5, 6, 7, 8, 9];
        for (let head = 0; head < q.length; head++) {
            const num = q[head];
            if (num > high) {
                continue;
            }
            if (num >= low) {
                res.push(num);
            }
            const lastDigit = num % 10;
            if (lastDigit > 0) {
                const nxt = num * 10 + lastDigit - 1;
                if (nxt <= high) {
                    q.push(nxt);
                }
            }
            if (lastDigit < 9) {
                const nxt = num * 10 + lastDigit + 1;
                if (nxt <= high) {
                    q.push(nxt);
                }
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public List<int> CountSteppingNumbers(int low, int high) {
        var res = new List<int>();
        if (low == 0) {
            res.Add(0);
        }
        if (high == 0) {
            return res;
        }

        var q = new Queue<long>();
        for (long digit = 1; digit <= 9; digit++) {
            q.Enqueue(digit);
        }

        while (q.Count > 0) {
            long num = q.Dequeue();
            if (num > high) {
                continue;
            }
            if (num >= low) {
                res.Add((int)num);
            }
            long lastDigit = num % 10;
            if (lastDigit > 0) {
                long nxt = num * 10 + lastDigit - 1;
                if (nxt <= high) {
                    q.Enqueue(nxt);
                }
            }
            if (lastDigit < 9) {
                long nxt = num * 10 + lastDigit + 1;
                if (nxt <= high) {
                    q.Enqueue(nxt);
                }
            }
        }

        return res;
    }
}
```

```go
func countSteppingNumbers(low int, high int) []int {
	res := []int{}
	if low == 0 {
		res = append(res, 0)
	}
	if high == 0 {
		return res
	}

	q := []int64{1, 2, 3, 4, 5, 6, 7, 8, 9}
	for head := 0; head < len(q); head++ {
		num := q[head]
		if num > int64(high) {
			continue
		}
		if num >= int64(low) {
			res = append(res, int(num))
		}
		lastDigit := num % 10
		if lastDigit > 0 {
			nxt := num*10 + lastDigit - 1
			if nxt <= int64(high) {
				q = append(q, nxt)
			}
		}
		if lastDigit < 9 {
			nxt := num*10 + lastDigit + 1
			if nxt <= int64(high) {
				q = append(q, nxt)
			}
		}
	}

	return res
}
```

```kotlin
class Solution {
    fun countSteppingNumbers(low: Int, high: Int): List<Int> {
        val res = mutableListOf<Int>()
        if (low == 0) {
            res.add(0)
        }
        if (high == 0) {
            return res
        }

        val q = java.util.ArrayDeque<Long>()
        for (digit in 1L..9L) {
            q.add(digit)
        }

        while (q.isNotEmpty()) {
            val num = q.removeFirst()
            if (num > high) {
                continue
            }
            if (num >= low) {
                res.add(num.toInt())
            }
            val lastDigit = num % 10
            if (lastDigit > 0) {
                val nxt = num * 10 + lastDigit - 1
                if (nxt <= high) {
                    q.add(nxt)
                }
            }
            if (lastDigit < 9) {
                val nxt = num * 10 + lastDigit + 1
                if (nxt <= high) {
                    q.add(nxt)
                }
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func countSteppingNumbers(_ low: Int, _ high: Int) -> [Int] {
        var res = low == 0 ? [0] : []
        if high == 0 {
            return res
        }

        var q = Array(1...9)
        var head = 0
        while head < q.count {
            let num = q[head]
            head += 1
            if num > high {
                continue
            }
            if num >= low {
                res.append(num)
            }
            let lastDigit = num % 10
            if lastDigit > 0 {
                let nxt = num * 10 + lastDigit - 1
                if nxt <= high {
                    q.append(nxt)
                }
            }
            if lastDigit < 9 {
                let nxt = num * 10 + lastDigit + 1
                if nxt <= high {
                    q.append(nxt)
                }
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn count_stepping_numbers(low: i32, high: i32) -> Vec<i32> {
        use std::collections::VecDeque;

        let mut res = Vec::new();
        if low == 0 {
            res.push(0);
        }
        if high == 0 {
            return res;
        }

        let low = low as i64;
        let high = high as i64;
        let mut q: VecDeque<i64> = (1..=9).collect();

        while let Some(num) = q.pop_front() {
            if num > high {
                continue;
            }
            if num >= low {
                res.push(num as i32);
            }
            let last_digit = num % 10;
            if last_digit > 0 {
                let nxt = num * 10 + last_digit - 1;
                if nxt <= high {
                    q.push_back(nxt);
                }
            }
            if last_digit < 9 {
                let nxt = num * 10 + last_digit + 1;
                if nxt <= high {
                    q.push_back(nxt);
                }
            }
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} low
     * @param {number} high
     * @return {number[]}
     */
    countSteppingNumbers(low: number, high: number): number[] {
        const res: number[] = low === 0 ? [0] : [];
        if (high === 0) {
            return res;
        }

        const q: number[] = [1, 2, 3, 4, 5, 6, 7, 8, 9];
        for (let head = 0; head < q.length; head++) {
            const num = q[head];
            if (num > high) {
                continue;
            }
            if (num >= low) {
                res.push(num);
            }
            const lastDigit = num % 10;
            if (lastDigit > 0) {
                const nxt = num * 10 + lastDigit - 1;
                if (nxt <= high) {
                    q.push(nxt);
                }
            }
            if (lastDigit < 9) {
                const nxt = num * 10 + lastDigit + 1;
                if (nxt <= high) {
                    q.push(nxt);
                }
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(2^D)$
- Space complexity: $O(2^D)$ for the BFS queue and output list.

> Where $D = \lfloor \log_{10}(\text{high}) \rfloor + 1$ is the number of decimal digits in `high`. Each stepping number is enqueued and dequeued once in strictly ascending order, avoiding the $O(K \log K)$ sort.

---

## Common Pitfalls

### 32-Bit Integer Overflow When Appending Digits

When `high` is close to $2 \times 10^9$, computing `num * 10 + nextDigit` in a 32-bit signed integer overflows `INT_MAX` ($2,147,483,647$) and can wrap into a negative value that falsely passes `nxt <= high`. Always perform the multiplication and comparison using 64-bit integers (`long`, `long long`, `int64`, `i64`).

### Generating Numbers With Leading Zeros From `0`

If you push `0` into the BFS queue or start DFS from `0` the same way as `1` through `9`, appending `0 + 1 = 1` regenerates `1`, producing duplicate results and infinite recursion if `0 -> 1 -> 0` cycles are not avoided. Always handle `0` as a standalone case when `low == 0` and only expand starting digits `1` through `9`.

### Enqueuing `lastDigit + 1` Before `lastDigit - 1` in BFS

The sorted property of BFS depends on pushing `num * 10 + lastDigit - 1` before `num * 10 + lastDigit + 1`. Reversing that order breaks the ascending order within each digit-length level and produces unsorted output unless you sort afterward.
