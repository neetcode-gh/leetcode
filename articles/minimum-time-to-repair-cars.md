## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Binary Search on the Answer** - Searching over a monotonic range of candidate answers using a feasibility check
- **Integer Square Roots** - Computing $\lfloor \sqrt{t / r} \rfloor$ without precision or overflow issues
- **Frequency Counting** - Grouping elements by value when the input domain is small and bounded

---

## 1. Binary Search

### Intuition

Notice the monotonicity of the problem: if the mechanics can repair at least `cars` cars within `t` minutes, they can also repair at least `cars` cars in any time greater than `t`. Conversely, if they cannot finish in `t` minutes, no smaller time will work either.

This monotonic property lets us binary search over the elapsed time. For any candidate time `mid`, a mechanic with rank `r` can repair `x` cars as long as `r * x * x <= mid`, meaning they can repair at most $\lfloor \sqrt{\text{mid} / r} \rfloor$ cars in parallel. Summing this capacity across all mechanics tells us whether `mid` minutes is enough.

### Algorithm

1. Find the minimum rank `minRank` in `ranks`. The fastest mechanic alone could repair all cars in `minRank * cars * cars` minutes, so set the search bounds to `l = 1` and `r = minRank * cars * cars`.
2. While `l < r`:
    - Compute `mid = l + (r - l) // 2`.
    - Calculate `repaired`, the total number of cars all mechanics can repair in `mid` minutes, by summing $\lfloor \sqrt{\text{mid} / \text{rank}} \rfloor$ for each `rank` in `ranks`. Stop early if `repaired >= cars`.
    - If `repaired >= cars`, `mid` is feasible, so shrink the upper bound: `r = mid`.
    - Otherwise, `mid` is too small, so raise the lower bound: `l = mid + 1`.
3. Return `l`.

::tabs-start

```python
class Solution:
    def repairCars(self, ranks: List[int], cars: int) -> int:
        l, r = 1, min(ranks) * cars * cars

        while l < r:
            mid = (l + r) // 2
            repaired = 0
            for rank in ranks:
                repaired += math.isqrt(mid // rank)
                if repaired >= cars:
                    break

            if repaired >= cars:
                r = mid
            else:
                l = mid + 1

        return l
```

```java
public class Solution {
    public long repairCars(int[] ranks, int cars) {
        int minRank = ranks[0];
        for (int rank : ranks) {
            minRank = Math.min(minRank, rank);
        }

        long l = 1;
        long r = (long) minRank * cars * cars;

        while (l < r) {
            long mid = l + (r - l) / 2;
            long repaired = 0;
            for (int rank : ranks) {
                repaired += (long) Math.sqrt(mid / rank);
                if (repaired >= cars) {
                    break;
                }
            }

            if (repaired >= cars) {
                r = mid;
            } else {
                l = mid + 1;
            }
        }

        return l;
    }
}
```

```cpp
class Solution {
public:
    long long repairCars(vector<int>& ranks, int cars) {
        int minRank = *min_element(ranks.begin(), ranks.end());
        long long l = 1;
        long long r = 1LL * minRank * cars * cars;

        while (l < r) {
            long long mid = l + (r - l) / 2;
            long long repaired = 0;
            for (int rank : ranks) {
                repaired += (long long)sqrt((double)(mid / rank));
                if (repaired >= cars) {
                    break;
                }
            }

            if (repaired >= cars) {
                r = mid;
            } else {
                l = mid + 1;
            }
        }

        return l;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} ranks
     * @param {number} cars
     * @return {number}
     */
    repairCars(ranks, cars) {
        let minRank = ranks[0];
        for (const rank of ranks) {
            if (rank < minRank) {
                minRank = rank;
            }
        }

        let l = 1;
        let r = minRank * cars * cars;

        while (l < r) {
            const mid = Math.floor((l + r) / 2);
            let repaired = 0;
            for (const rank of ranks) {
                repaired += Math.floor(Math.sqrt(Math.floor(mid / rank)));
                if (repaired >= cars) {
                    break;
                }
            }

            if (repaired >= cars) {
                r = mid;
            } else {
                l = mid + 1;
            }
        }

        return l;
    }
}
```

```csharp
public class Solution {
    public long RepairCars(int[] ranks, int cars) {
        int minRank = ranks[0];
        foreach (int rank in ranks) {
            if (rank < minRank) {
                minRank = rank;
            }
        }

        long l = 1;
        long r = (long)minRank * cars * cars;

        while (l < r) {
            long mid = l + (r - l) / 2;
            long repaired = 0;
            foreach (int rank in ranks) {
                repaired += (long)Math.Sqrt(mid / rank);
                if (repaired >= cars) {
                    break;
                }
            }

            if (repaired >= cars) {
                r = mid;
            } else {
                l = mid + 1;
            }
        }

        return l;
    }
}
```

```go
func repairCars(ranks []int, cars int) int64 {
    minRank := ranks[0]
    for _, rank := range ranks {
        if rank < minRank {
            minRank = rank
        }
    }

    cars64 := int64(cars)
    l := int64(1)
    r := int64(minRank) * cars64 * cars64

    for l < r {
        mid := l + (r-l)/2
        var repaired int64 = 0
        for _, rank := range ranks {
            repaired += int64(math.Sqrt(float64(mid / int64(rank))))
            if repaired >= cars64 {
                break
            }
        }

        if repaired >= cars64 {
            r = mid
        } else {
            l = mid + 1
        }
    }

    return l
}
```

```kotlin
class Solution {
    fun repairCars(ranks: IntArray, cars: Int): Long {
        var minRank = ranks[0]
        for (rank in ranks) {
            if (rank < minRank) {
                minRank = rank
            }
        }

        var l = 1L
        var r = minRank.toLong() * cars * cars

        while (l < r) {
            val mid = l + (r - l) / 2
            var repaired = 0L
            for (rank in ranks) {
                repaired += sqrt((mid / rank).toDouble()).toLong()
                if (repaired >= cars) {
                    break
                }
            }

            if (repaired >= cars) {
                r = mid
            } else {
                l = mid + 1
            }
        }

        return l
    }
}
```

```swift
class Solution {
    func repairCars(_ ranks: [Int], _ cars: Int) -> Int {
        var minRank = ranks[0]
        for rank in ranks {
            if rank < minRank {
                minRank = rank
            }
        }

        var l = 1
        var r = minRank * cars * cars

        while l < r {
            let mid = l + (r - l) / 2
            var repaired = 0
            for rank in ranks {
                repaired += Int(Double(mid / rank).squareRoot())
                if repaired >= cars {
                    break
                }
            }

            if repaired >= cars {
                r = mid
            } else {
                l = mid + 1
            }
        }

        return l
    }
}
```

```rust
impl Solution {
    pub fn repair_cars(ranks: Vec<i32>, cars: i32) -> i64 {
        let cars = cars as i64;
        let min_rank = *ranks.iter().min().unwrap() as i64;
        let mut l: i64 = 1;
        let mut r: i64 = min_rank * cars * cars;

        while l < r {
            let mid = l + (r - l) / 2;
            let mut repaired: i64 = 0;
            for &rank in &ranks {
                repaired += ((mid / rank as i64) as f64).sqrt() as i64;
                if repaired >= cars {
                    break;
                }
            }

            if repaired >= cars {
                r = mid;
            } else {
                l = mid + 1;
            }
        }

        l
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} ranks
     * @param {number} cars
     * @return {number}
     */
    repairCars(ranks: number[], cars: number): number {
        let minRank = ranks[0];
        for (const rank of ranks) {
            if (rank < minRank) {
                minRank = rank;
            }
        }

        let l = 1;
        let r = minRank * cars * cars;

        while (l < r) {
            const mid = Math.floor((l + r) / 2);
            let repaired = 0;
            for (const rank of ranks) {
                repaired += Math.floor(Math.sqrt(Math.floor(mid / rank)));
                if (repaired >= cars) {
                    break;
                }
            }

            if (repaired >= cars) {
                r = mid;
            } else {
                l = mid + 1;
            }
        }

        return l;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log(m \cdot c^2))$
- Space complexity: $O(1)$

> Where $n$ is the number of mechanics, $m$ is the minimum rank in `ranks`, and $c$ is the number of cars.

---

## 2. Binary Search + Frequency Counting

### Intuition

The constraints tell us that `ranks.length` can be up to `100,000`, while each individual rank is at most `100`. Mechanics with the same rank repair the exact same number of cars in any given time `mid`.

Instead of scanning all $n$ mechanics on every binary search step, we can precompute a frequency table `count[rank]` for ranks `1` through `100`. Each feasibility check then performs at most `100` square root computations instead of `100,000`.

### Algorithm

1. Create a frequency array `count` of size `101` initialized to `0`, and track `minRank` and `maxRank` while populating `count[rank]` for every `rank` in `ranks`.
2. Set the binary search range to `l = 1` and `r = minRank * cars * cars`.
3. While `l < r`:
    - Compute `mid = l + (r - l) // 2` and initialize `repaired = 0`.
    - Loop `rank` from `minRank` to `maxRank`. If `count[rank] > 0`, add `count[rank] * floor(sqrt(mid / rank))` to `repaired`, breaking early if `repaired >= cars`.
    - If `repaired >= cars`, set `r = mid`; otherwise set `l = mid + 1`.
4. Return `l`.

::tabs-start

```python
class Solution:
    def repairCars(self, ranks: List[int], cars: int) -> int:
        count = [0] * 101
        min_rank, max_rank = 100, 1
        for rank in ranks:
            count[rank] += 1
            if rank < min_rank:
                min_rank = rank
            if rank > max_rank:
                max_rank = rank

        l, r = 1, min_rank * cars * cars
        while l < r:
            mid = (l + r) // 2
            repaired = 0
            for rank in range(min_rank, max_rank + 1):
                if count[rank] == 0:
                    continue
                repaired += count[rank] * math.isqrt(mid // rank)
                if repaired >= cars:
                    break

            if repaired >= cars:
                r = mid
            else:
                l = mid + 1

        return l
```

```java
public class Solution {
    public long repairCars(int[] ranks, int cars) {
        int[] count = new int[101];
        int minRank = 100, maxRank = 1;
        for (int rank : ranks) {
            count[rank]++;
            minRank = Math.min(minRank, rank);
            maxRank = Math.max(maxRank, rank);
        }

        long l = 1;
        long r = (long) minRank * cars * cars;

        while (l < r) {
            long mid = l + (r - l) / 2;
            long repaired = 0;
            for (int rank = minRank; rank <= maxRank; rank++) {
                if (count[rank] == 0) {
                    continue;
                }
                repaired += (long) count[rank] * (long) Math.sqrt(mid / rank);
                if (repaired >= cars) {
                    break;
                }
            }

            if (repaired >= cars) {
                r = mid;
            } else {
                l = mid + 1;
            }
        }

        return l;
    }
}
```

```cpp
class Solution {
public:
    long long repairCars(vector<int>& ranks, int cars) {
        int count[101] = {0};
        int minRank = 100, maxRank = 1;
        for (int rank : ranks) {
            count[rank]++;
            minRank = min(minRank, rank);
            maxRank = max(maxRank, rank);
        }

        long long l = 1;
        long long r = 1LL * minRank * cars * cars;

        while (l < r) {
            long long mid = l + (r - l) / 2;
            long long repaired = 0;
            for (int rank = minRank; rank <= maxRank; rank++) {
                if (count[rank] == 0) {
                    continue;
                }
                repaired += 1LL * count[rank] * (long long)sqrt((double)(mid / rank));
                if (repaired >= cars) {
                    break;
                }
            }

            if (repaired >= cars) {
                r = mid;
            } else {
                l = mid + 1;
            }
        }

        return l;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} ranks
     * @param {number} cars
     * @return {number}
     */
    repairCars(ranks, cars) {
        const count = new Array(101).fill(0);
        let minRank = 100;
        let maxRank = 1;
        for (const rank of ranks) {
            count[rank]++;
            if (rank < minRank) minRank = rank;
            if (rank > maxRank) maxRank = rank;
        }

        let l = 1;
        let r = minRank * cars * cars;

        while (l < r) {
            const mid = Math.floor((l + r) / 2);
            let repaired = 0;
            for (let rank = minRank; rank <= maxRank; rank++) {
                if (count[rank] === 0) {
                    continue;
                }
                repaired += count[rank] * Math.floor(Math.sqrt(Math.floor(mid / rank)));
                if (repaired >= cars) {
                    break;
                }
            }

            if (repaired >= cars) {
                r = mid;
            } else {
                l = mid + 1;
            }
        }

        return l;
    }
}
```

```csharp
public class Solution {
    public long RepairCars(int[] ranks, int cars) {
        int[] count = new int[101];
        int minRank = 100, maxRank = 1;
        foreach (int rank in ranks) {
            count[rank]++;
            if (rank < minRank) minRank = rank;
            if (rank > maxRank) maxRank = rank;
        }

        long l = 1;
        long r = (long)minRank * cars * cars;

        while (l < r) {
            long mid = l + (r - l) / 2;
            long repaired = 0;
            for (int rank = minRank; rank <= maxRank; rank++) {
                if (count[rank] == 0) {
                    continue;
                }
                repaired += (long)count[rank] * (long)Math.Sqrt(mid / rank);
                if (repaired >= cars) {
                    break;
                }
            }

            if (repaired >= cars) {
                r = mid;
            } else {
                l = mid + 1;
            }
        }

        return l;
    }
}
```

```go
func repairCars(ranks []int, cars int) int64 {
    var count [101]int64
    minRank, maxRank := 100, 1
    for _, rank := range ranks {
        count[rank]++
        if rank < minRank {
            minRank = rank
        }
        if rank > maxRank {
            maxRank = rank
        }
    }

    cars64 := int64(cars)
    l := int64(1)
    r := int64(minRank) * cars64 * cars64

    for l < r {
        mid := l + (r-l)/2
        var repaired int64 = 0
        for rank := minRank; rank <= maxRank; rank++ {
            if count[rank] == 0 {
                continue
            }
            repaired += count[rank] * int64(math.Sqrt(float64(mid/int64(rank))))
            if repaired >= cars64 {
                break
            }
        }

        if repaired >= cars64 {
            r = mid
        } else {
            l = mid + 1
        }
    }

    return l
}
```

```kotlin
class Solution {
    fun repairCars(ranks: IntArray, cars: Int): Long {
        val count = LongArray(101)
        var minRank = 100
        var maxRank = 1
        for (rank in ranks) {
            count[rank]++
            if (rank < minRank) minRank = rank
            if (rank > maxRank) maxRank = rank
        }

        var l = 1L
        var r = minRank.toLong() * cars * cars

        while (l < r) {
            val mid = l + (r - l) / 2
            var repaired = 0L
            for (rank in minRank..maxRank) {
                if (count[rank] == 0L) {
                    continue
                }
                repaired += count[rank] * sqrt((mid / rank).toDouble()).toLong()
                if (repaired >= cars) {
                    break
                }
            }

            if (repaired >= cars) {
                r = mid
            } else {
                l = mid + 1
            }
        }

        return l
    }
}
```

```swift
class Solution {
    func repairCars(_ ranks: [Int], _ cars: Int) -> Int {
        var count = Array(repeating: 0, count: 101)
        var minRank = 100
        var maxRank = 1
        for rank in ranks {
            count[rank] += 1
            if rank < minRank { minRank = rank }
            if rank > maxRank { maxRank = rank }
        }

        var l = 1
        var r = minRank * cars * cars

        while l < r {
            let mid = l + (r - l) / 2
            var repaired = 0
            for rank in minRank...maxRank {
                if count[rank] == 0 {
                    continue
                }
                repaired += count[rank] * Int(Double(mid / rank).squareRoot())
                if repaired >= cars {
                    break
                }
            }

            if repaired >= cars {
                r = mid
            } else {
                l = mid + 1
            }
        }

        return l
    }
}
```

```rust
impl Solution {
    pub fn repair_cars(ranks: Vec<i32>, cars: i32) -> i64 {
        let cars = cars as i64;
        let mut count = [0i64; 101];
        let mut min_rank = 100usize;
        let mut max_rank = 1usize;
        for rank in ranks {
            let r_idx = rank as usize;
            count[r_idx] += 1;
            min_rank = min_rank.min(r_idx);
            max_rank = max_rank.max(r_idx);
        }

        let mut l: i64 = 1;
        let mut r: i64 = min_rank as i64 * cars * cars;

        while l < r {
            let mid = l + (r - l) / 2;
            let mut repaired: i64 = 0;
            for rank in min_rank..=max_rank {
                if count[rank] == 0 {
                    continue;
                }
                repaired += count[rank] * ((mid / rank as i64) as f64).sqrt() as i64;
                if repaired >= cars {
                    break;
                }
            }

            if repaired >= cars {
                r = mid;
            } else {
                l = mid + 1;
            }
        }

        l
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} ranks
     * @param {number} cars
     * @return {number}
     */
    repairCars(ranks: number[], cars: number): number {
        const count = new Array(101).fill(0);
        let minRank = 100;
        let maxRank = 1;
        for (const rank of ranks) {
            count[rank]++;
            if (rank < minRank) minRank = rank;
            if (rank > maxRank) maxRank = rank;
        }

        let l = 1;
        let r = minRank * cars * cars;

        while (l < r) {
            const mid = Math.floor((l + r) / 2);
            let repaired = 0;
            for (let rank = minRank; rank <= maxRank; rank++) {
                if (count[rank] === 0) {
                    continue;
                }
                repaired += count[rank] * Math.floor(Math.sqrt(Math.floor(mid / rank)));
                if (repaired >= cars) {
                    break;
                }
            }

            if (repaired >= cars) {
                r = mid;
            } else {
                l = mid + 1;
            }
        }

        return l;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n + M \log(m \cdot c^2))$
- Space complexity: $O(M)$

> Where $n$ is the number of mechanics, $M$ is the maximum rank (at most $100$, so $O(1)$ space), $m$ is the minimum rank, and $c$ is the number of cars.

---

## Common Pitfalls

### 32-Bit Integer Overflow When Computing the Upper Bound

With `ranks[i] <= 100` and `cars <= 10^6`, the maximum required time can reach `100 * 10^6 * 10^6 = 10^14`, which far exceeds the 32-bit signed integer limit (`~2.1 * 10^9`). Always promote operands to 64-bit integers (`long`, `long long`, `int64`, `i64`) before multiplying `minRank * cars * cars` and when accumulating `repaired`.

### Using Bitwise Shift for Midpoint in JavaScript or TypeScript

In JavaScript and TypeScript, bitwise operators such as `(l + r) >> 1` or `(l + r) >>> 1` truncate numbers to 32-bit integers, corrupting midpoints whenever `l + r` exceeds `2^31 - 1`. Use `Math.floor((l + r) / 2)` instead, since IEEE 754 doubles represent integers up to `2^53 - 1` (`~9 * 10^15`) exactly.

### Not Breaking Early When Counting Repaired Cars

When accumulating `repaired` across mechanics with large `count[rank]`, continuing after `repaired >= cars` wastes work and can even risk overflow if `mid` is very large. Break out of the inner loop as soon as `repaired >= cars`.
