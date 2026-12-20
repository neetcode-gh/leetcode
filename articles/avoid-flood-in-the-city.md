## Prerequisites

- **Greedy Algorithms** - Assign a limited resource to requests in order of their deadlines.
- **Hash Maps** - Track the last day each lake received rain.
- **Disjoint Sets** - Use parent pointers and path compression to skip unavailable days.

---

## 1. Greedy Scheduling With a Disjoint Set

### Intuition

When a lake receives rain for a second time, we know exactly what had to happen between its two rainy days. One dry day in that interval must be assigned to this lake. We can leave dry days unassigned until we discover which lake needs them.

Take `rains = [7,0,4,0,7,4]`. On day `4`, lake `7` needs either day `1` or day `3`. Using day `3` would leave lake `4` without a usable day, since it filled on day `2`. Choosing day `1` leaves day `3` available and gives `[-1,7,-1,4,-1,-1]`.

**Why take the earliest available day?** Imagine a feasible schedule agreeing with our earlier assignments that uses a later day for the current lake. Move that assignment to the earliest available day. If a future request was using the earlier day, move it to the later one. That request had already started by the earlier day, and its deadline comes after the current rain. Both assignments still fit. This exchange shows that choosing the earliest day preserves feasibility.

To find that day efficiently, give each index a pointer that initially points to itself. A rainy day or an assigned dry day points forward to the next index. Following the pointers skips unavailable days. As we search, we shorten the paths so later searches can skip multiple indices at once.

### Algorithm

1. Initialize each answer entry to `1`, a valid choice for any unused dry day. Create an empty map `last` and pointers `free[i] = i` for indices `0` through `n`. Index `n` marks the end.
2. Process days in order. Leave a dry day available. For each rainy day `day`, record `-1` in the answer and set `free[day] = day + 1`.
3. If the lake has received rain before, start at `last[lake] + 1`. Follow the pointers until an index points to itself. At each step, redirect the current pointer to its grandparent to shorten the path.
4. If the resulting index is at least `day`, return `[]`. Otherwise write the lake number at that dry day and point it to the next index.
5. Update `last[lake]` to `day`. Return the schedule once every rainy day has been processed.

::tabs-start

```python
class Solution:
    def avoidFlood(self, rains: List[int]) -> List[int]:
        n = len(rains)
        answer = [1] * n
        last = {}
        free = list(range(n + 1))

        for day, lake in enumerate(rains):
            if lake == 0:
                continue
            answer[day] = -1
            free[day] = day + 1

            if lake in last:
                # Find the first unused dry day after this lake filled.
                slot = last[lake] + 1
                while free[slot] != slot:
                    free[slot] = free[free[slot]]
                    slot = free[slot]
                if slot >= day:
                    return []
                answer[slot] = lake
                free[slot] = slot + 1
            last[lake] = day
        return answer
```

```java
class Solution {
    public int[] avoidFlood(int[] rains) {
        int n = rains.length;
        int[] answer = new int[n];
        Arrays.fill(answer, 1);
        Map<Integer, Integer> last = new HashMap<>();
        int[] free = new int[n + 1];
        for (int i = 0; i <= n; i++) free[i] = i;

        for (int day = 0; day < n; day++) {
            int lake = rains[day];
            if (lake == 0) continue;
            answer[day] = -1;
            free[day] = day + 1;

            if (last.containsKey(lake)) {
                int slot = last.get(lake) + 1;
                while (free[slot] != slot) {
                    free[slot] = free[free[slot]];
                    slot = free[slot];
                }
                if (slot >= day) return new int[0];
                answer[slot] = lake;
                free[slot] = slot + 1;
            }
            last.put(lake, day);
        }
        return answer;
    }
}
```

```cpp
class Solution {
public:
    vector<int> avoidFlood(vector<int>& rains) {
        int n = rains.size();
        vector<int> answer(n, 1);
        unordered_map<int, int> last;
        vector<int> available(n + 1);
        iota(available.begin(), available.end(), 0);

        for (int day = 0; day < n; day++) {
            int lake = rains[day];
            if (lake == 0) continue;
            answer[day] = -1;
            available[day] = day + 1;

            if (last.count(lake)) {
                int slot = last[lake] + 1;
                while (available[slot] != slot) {
                    available[slot] = available[available[slot]];
                    slot = available[slot];
                }
                if (slot >= day) return {};
                answer[slot] = lake;
                available[slot] = slot + 1;
            }
            last[lake] = day;
        }
        return answer;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} rains
     * @return {number[]}
     */
    avoidFlood(rains) {
        const n = rains.length;
        const answer = new Array(n).fill(1);
        const last = new Map();
        const free = Array.from({ length: n + 1 }, (_, i) => i);

        for (let day = 0; day < n; day++) {
            const lake = rains[day];
            if (lake === 0) continue;
            answer[day] = -1;
            free[day] = day + 1;

            if (last.has(lake)) {
                let slot = last.get(lake) + 1;
                while (free[slot] !== slot) {
                    free[slot] = free[free[slot]];
                    slot = free[slot];
                }
                if (slot >= day) return [];
                answer[slot] = lake;
                free[slot] = slot + 1;
            }
            last.set(lake, day);
        }
        return answer;
    }
}
```

```csharp
public class Solution {
    public int[] AvoidFlood(int[] rains) {
        int n = rains.Length;
        int[] answer = Enumerable.Repeat(1, n).ToArray();
        var last = new Dictionary<int, int>();
        int[] free = Enumerable.Range(0, n + 1).ToArray();

        for (int day = 0; day < n; day++) {
            int lake = rains[day];
            if (lake == 0) continue;
            answer[day] = -1;
            free[day] = day + 1;

            if (last.TryGetValue(lake, out int previous)) {
                int slot = previous + 1;
                while (free[slot] != slot) {
                    free[slot] = free[free[slot]];
                    slot = free[slot];
                }
                if (slot >= day) return new int[0];
                answer[slot] = lake;
                free[slot] = slot + 1;
            }
            last[lake] = day;
        }
        return answer;
    }
}
```

```go
func avoidFlood(rains []int) []int {
    n := len(rains)
    answer := make([]int, n)
    last := make(map[int]int)
    free := make([]int, n+1)
    for i := range free {
        free[i] = i
    }

    for day, lake := range rains {
        if lake == 0 {
            answer[day] = 1
            continue
        }
        answer[day] = -1
        free[day] = day + 1

        if previous, ok := last[lake]; ok {
            slot := previous + 1
            for free[slot] != slot {
                free[slot] = free[free[slot]]
                slot = free[slot]
            }
            if slot >= day {
                return []int{}
            }
            answer[slot] = lake
            free[slot] = slot + 1
        }
        last[lake] = day
    }
    return answer
}
```

```kotlin
class Solution {
    fun avoidFlood(rains: IntArray): IntArray {
        val n = rains.size
        val answer = IntArray(n) { 1 }
        val last = HashMap<Int, Int>()
        val free = IntArray(n + 1) { it }

        for (day in rains.indices) {
            val lake = rains[day]
            if (lake == 0) continue
            answer[day] = -1
            free[day] = day + 1

            val previous = last[lake]
            if (previous != null) {
                var slot = previous + 1
                while (free[slot] != slot) {
                    free[slot] = free[free[slot]]
                    slot = free[slot]
                }
                if (slot >= day) return intArrayOf()
                answer[slot] = lake
                free[slot] = slot + 1
            }
            last[lake] = day
        }
        return answer
    }
}
```

```swift
class Solution {
    func avoidFlood(_ rains: [Int]) -> [Int] {
        let n = rains.count
        var answer = Array(repeating: 1, count: n)
        var last = [Int: Int]()
        var free = Array(0...n)

        for (day, lake) in rains.enumerated() {
            if lake == 0 { continue }
            answer[day] = -1
            free[day] = day + 1

            if let previous = last[lake] {
                var slot = previous + 1
                while free[slot] != slot {
                    free[slot] = free[free[slot]]
                    slot = free[slot]
                }
                if slot >= day { return [] }
                answer[slot] = lake
                free[slot] = slot + 1
            }
            last[lake] = day
        }
        return answer
    }
}
```

```rust
impl Solution {
    pub fn avoid_flood(rains: Vec<i32>) -> Vec<i32> {
        let n = rains.len();
        let mut answer = vec![1; n];
        let mut last = HashMap::<i32, usize>::new();
        let mut free: Vec<usize> = (0..=n).collect();

        for (day, &lake) in rains.iter().enumerate() {
            if lake == 0 {
                continue;
            }
            answer[day] = -1;
            free[day] = day + 1;

            if let Some(&previous) = last.get(&lake) {
                let mut slot = previous + 1;
                while free[slot] != slot {
                    free[slot] = free[free[slot]];
                    slot = free[slot];
                }
                if slot >= day {
                    return vec![];
                }
                answer[slot] = lake;
                free[slot] = slot + 1;
            }
            last.insert(lake, day);
        }
        answer
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} rains
     * @return {number[]}
     */
    avoidFlood(rains: number[]): number[] {
        const n = rains.length;
        const answer = new Array(n).fill(1);
        const last = new Map();
        const free = Array.from({ length: n + 1 }, (_, i) => i);

        for (let day = 0; day < n; day++) {
            const lake = rains[day];
            if (lake === 0) continue;
            answer[day] = -1;
            free[day] = day + 1;

            if (last.has(lake)) {
                let slot = last.get(lake) + 1;
                while (free[slot] !== slot) {
                    free[slot] = free[free[slot]];
                    slot = free[slot];
                }
                if (slot >= day) return [];
                answer[slot] = lake;
                free[slot] = slot + 1;
            }
            last.set(lake, day);
        }
        return answer;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity is $O(n \log n)$ amortized with path compression and forward links, assuming expected constant-time hash map operations.
- Space complexity is $O(n)$ for the pointers and the map.

> Here $n$ is the number of days. The direction of each link matters because the representative must be the next available day.

---

## Common Pitfalls

### Using a Day Before the Lake Filled

In `[0,5,5]`, the first day is dry, but emptying lake `5` then cannot prevent a flood on the final day. Start each search strictly after the preceding rain on that lake.

### Reusing a Dry Day

After assigning a dry day, point it forward immediately. Otherwise both lakes in `[2,5,0,2,5]` could claim the same day and the algorithm would incorrectly report success.
