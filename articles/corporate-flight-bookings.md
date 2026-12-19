## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Arrays** - Storing one running total per flight and indexing flights from `1` while the array starts at `0`
- **Prefix Sum** - Turning an array of changes into an array of running totals with one pass
- **Difference Array** - Recording "add `x` to a whole range" as two point updates

---

## 1. Brute Force

### Intuition

Each booking `[first, last, seats]` adds `seats` to every flight from `first` to `last`. The most direct way to answer is to do exactly that: keep an answer array of `n` zeros and, for every booking, loop over its flights and add the seats one by one.

This is simple and correct, but one booking can span all `n` flights, so with many large bookings it does too much repeated work.

### Algorithm

1. Create `answer` of length `n` filled with `0`.
2. For each booking `[first, last, seats]`:
    - For each flight `f` from `first` to `last` (inclusive), add `seats` to `answer[f - 1]`.
3. Return `answer`.

::tabs-start

```python
class Solution:
    def corpFlightBookings(self, bookings: List[List[int]], n: int) -> List[int]:
        answer = [0] * n

        for first, last, seats in bookings:
            for f in range(first, last + 1):
                answer[f - 1] += seats

        return answer
```

```java
public class Solution {
    public int[] corpFlightBookings(int[][] bookings, int n) {
        int[] answer = new int[n];

        for (int[] booking : bookings) {
            for (int f = booking[0]; f <= booking[1]; f++) {
                answer[f - 1] += booking[2];
            }
        }

        return answer;
    }
}
```

```cpp
class Solution {
public:
    vector<int> corpFlightBookings(vector<vector<int>>& bookings, int n) {
        vector<int> answer(n, 0);

        for (auto& booking : bookings) {
            for (int f = booking[0]; f <= booking[1]; f++) {
                answer[f - 1] += booking[2];
            }
        }

        return answer;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} bookings
     * @param {number} n
     * @return {number[]}
     */
    corpFlightBookings(bookings, n) {
        const answer = new Array(n).fill(0);

        for (const [first, last, seats] of bookings) {
            for (let f = first; f <= last; f++) {
                answer[f - 1] += seats;
            }
        }

        return answer;
    }
}
```

```csharp
public class Solution {
    public int[] CorpFlightBookings(int[][] bookings, int n) {
        int[] answer = new int[n];

        foreach (int[] booking in bookings) {
            for (int f = booking[0]; f <= booking[1]; f++) {
                answer[f - 1] += booking[2];
            }
        }

        return answer;
    }
}
```

```go
func corpFlightBookings(bookings [][]int, n int) []int {
    answer := make([]int, n)

    for _, booking := range bookings {
        for f := booking[0]; f <= booking[1]; f++ {
            answer[f-1] += booking[2]
        }
    }

    return answer
}
```

```kotlin
class Solution {
    fun corpFlightBookings(bookings: Array<IntArray>, n: Int): IntArray {
        val answer = IntArray(n)

        for (booking in bookings) {
            for (f in booking[0]..booking[1]) {
                answer[f - 1] += booking[2]
            }
        }

        return answer
    }
}
```

```swift
class Solution {
    func corpFlightBookings(_ bookings: [[Int]], _ n: Int) -> [Int] {
        var answer = [Int](repeating: 0, count: n)

        for booking in bookings {
            for f in booking[0]...booking[1] {
                answer[f - 1] += booking[2]
            }
        }

        return answer
    }
}
```

```rust
impl Solution {
    pub fn corp_flight_bookings(bookings: Vec<Vec<i32>>, n: i32) -> Vec<i32> {
        let mut answer = vec![0; n as usize];

        for booking in &bookings {
            for f in booking[0]..=booking[1] {
                answer[(f - 1) as usize] += booking[2];
            }
        }

        answer
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} bookings
     * @param {number} n
     * @return {number[]}
     */
    corpFlightBookings(bookings: number[][], n: number): number[] {
        const answer: number[] = new Array(n).fill(0);

        for (const [first, last, seats] of bookings) {
            for (let f = first; f <= last; f++) {
                answer[f - 1] += seats;
            }
        }

        return answer;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot m)$
- Space complexity: $O(1)$ extra space, not counting the output array.

> Where $n$ is the number of flights and $m$ is the length of `bookings`.

---

## 2. Difference Array

### Intuition

Instead of touching every flight in a booking, record only where the booking **starts** and where it **stops** counting. We keep a `diff` array where `diff[i]` is how much the seat total changes from position `i - 1` to position `i` (0-indexed), taking the total before position `0` as `0`.

A booking `[first, last, seats]` adds `seats` starting at flight `first`, so we add `seats` to `diff[first - 1]`. It stops applying after flight `last`, so we subtract `seats` at the position right after it, `diff[last]` (if that position exists). Each booking now costs $O(1)$.

At the end, a running sum over `diff` gives the total seats for each flight: the total on flight `i` is the sum of all changes at positions up to `i`.

### Algorithm

1. Create `diff` of length `n + 1` filled with `0` (the extra slot absorbs bookings ending at flight `n`).
2. For each booking `[first, last, seats]`:
    - Add `seats` to `diff[first - 1]`.
    - Subtract `seats` from `diff[last]`.
3. Build `answer` of length `n`: keep a running total `cur`, and for each `i` from `0` to `n - 1`, add `diff[i]` to `cur` and set `answer[i] = cur`.
4. Return `answer`.

::tabs-start

```python
class Solution:
    def corpFlightBookings(self, bookings: List[List[int]], n: int) -> List[int]:
        diff = [0] * (n + 1)

        for first, last, seats in bookings:
            diff[first - 1] += seats
            diff[last] -= seats

        answer = [0] * n
        cur = 0
        for i in range(n):
            cur += diff[i]
            answer[i] = cur

        return answer
```

```java
public class Solution {
    public int[] corpFlightBookings(int[][] bookings, int n) {
        int[] diff = new int[n + 1];

        for (int[] booking : bookings) {
            diff[booking[0] - 1] += booking[2];
            diff[booking[1]] -= booking[2];
        }

        int[] answer = new int[n];
        int cur = 0;
        for (int i = 0; i < n; i++) {
            cur += diff[i];
            answer[i] = cur;
        }

        return answer;
    }
}
```

```cpp
class Solution {
public:
    vector<int> corpFlightBookings(vector<vector<int>>& bookings, int n) {
        vector<int> diff(n + 1, 0);

        for (auto& booking : bookings) {
            diff[booking[0] - 1] += booking[2];
            diff[booking[1]] -= booking[2];
        }

        vector<int> answer(n);
        int cur = 0;
        for (int i = 0; i < n; i++) {
            cur += diff[i];
            answer[i] = cur;
        }

        return answer;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} bookings
     * @param {number} n
     * @return {number[]}
     */
    corpFlightBookings(bookings, n) {
        const diff = new Array(n + 1).fill(0);

        for (const [first, last, seats] of bookings) {
            diff[first - 1] += seats;
            diff[last] -= seats;
        }

        const answer = new Array(n);
        let cur = 0;
        for (let i = 0; i < n; i++) {
            cur += diff[i];
            answer[i] = cur;
        }

        return answer;
    }
}
```

```csharp
public class Solution {
    public int[] CorpFlightBookings(int[][] bookings, int n) {
        int[] diff = new int[n + 1];

        foreach (int[] booking in bookings) {
            diff[booking[0] - 1] += booking[2];
            diff[booking[1]] -= booking[2];
        }

        int[] answer = new int[n];
        int cur = 0;
        for (int i = 0; i < n; i++) {
            cur += diff[i];
            answer[i] = cur;
        }

        return answer;
    }
}
```

```go
func corpFlightBookings(bookings [][]int, n int) []int {
    diff := make([]int, n+1)

    for _, booking := range bookings {
        diff[booking[0]-1] += booking[2]
        diff[booking[1]] -= booking[2]
    }

    answer := make([]int, n)
    cur := 0
    for i := 0; i < n; i++ {
        cur += diff[i]
        answer[i] = cur
    }

    return answer
}
```

```kotlin
class Solution {
    fun corpFlightBookings(bookings: Array<IntArray>, n: Int): IntArray {
        val diff = IntArray(n + 1)

        for (booking in bookings) {
            diff[booking[0] - 1] += booking[2]
            diff[booking[1]] -= booking[2]
        }

        val answer = IntArray(n)
        var cur = 0
        for (i in 0 until n) {
            cur += diff[i]
            answer[i] = cur
        }

        return answer
    }
}
```

```swift
class Solution {
    func corpFlightBookings(_ bookings: [[Int]], _ n: Int) -> [Int] {
        var diff = [Int](repeating: 0, count: n + 1)

        for booking in bookings {
            diff[booking[0] - 1] += booking[2]
            diff[booking[1]] -= booking[2]
        }

        var answer = [Int](repeating: 0, count: n)
        var cur = 0
        for i in 0..<n {
            cur += diff[i]
            answer[i] = cur
        }

        return answer
    }
}
```

```rust
impl Solution {
    pub fn corp_flight_bookings(bookings: Vec<Vec<i32>>, n: i32) -> Vec<i32> {
        let n = n as usize;
        let mut diff = vec![0; n + 1];

        for booking in &bookings {
            diff[(booking[0] - 1) as usize] += booking[2];
            diff[booking[1] as usize] -= booking[2];
        }

        let mut answer = vec![0; n];
        let mut cur = 0;
        for i in 0..n {
            cur += diff[i];
            answer[i] = cur;
        }

        answer
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} bookings
     * @param {number} n
     * @return {number[]}
     */
    corpFlightBookings(bookings: number[][], n: number): number[] {
        const diff: number[] = new Array(n + 1).fill(0);

        for (const [first, last, seats] of bookings) {
            diff[first - 1] += seats;
            diff[last] -= seats;
        }

        const answer: number[] = new Array(n);
        let cur = 0;
        for (let i = 0; i < n; i++) {
            cur += diff[i];
            answer[i] = cur;
        }

        return answer;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n + m)$
- Space complexity: $O(n)$

> Where $n$ is the number of flights and $m$ is the length of `bookings`.

---

## Common Pitfalls

### Mixing Up 1-Indexed Flights and 0-Indexed Arrays

Flights are numbered from `1`, but arrays start at `0`. The start of a booking goes to `diff[first - 1]` and the stop marker goes to `diff[last]` (which is `last + 1` in flight numbering, minus one). Shifting both by the wrong amount makes every answer off by one flight.

### Forgetting the Extra Slot for Bookings That End at Flight `n`

When `last == n`, the stop marker is written at index `n`. If `diff` has only `n` entries, this crashes or is silently dropped. Allocate `n + 1` entries (or skip the write when `last == n`).

### Forgetting to Take the Running Sum

The `diff` array only stores where totals change, not the totals themselves. Returning it directly gives wrong values for every flight inside a booking except the first. Accumulate `diff` from left to right to get the seat count for each flight.
