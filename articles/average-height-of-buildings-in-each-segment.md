## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Sweep Line Algorithm** - Processing interval start and end points in sorted coordinate order
- **Difference Arrays / Maps** - Recording incremental changes at interval boundaries instead of updating every coordinate
- **Interval Merging** - Combining adjacent segments that share the same computed value without merging across gaps

---

## 1. Sweep Line (Difference Map)

### Intuition

Coordinates can be as large as $10^8$, so iterating over every integer position on the street is impossible. However, the set of active buildings—and therefore the average height—can only change at the `start` or `end` coordinate of some building.

We can record the net change `(deltaHeight, deltaCount)` at each building's endpoints in a map: at `start`, add `(+height, +1)`, and at `end`, add `(-height, -1)`. Sweeping through all distinct event coordinates in ascending order, every consecutive pair `[prev, x)` has a constant active height sum `total` and building count `count`. Whenever `count > 0`, we compute `avg = total // count` and either extend the previous output segment (if it ends at `prev` and has the same `avg`) or append a new segment `[prev, x, avg]`.

### Algorithm

1. Build a map `events` from coordinate `x` to `[deltaHeight, deltaCount]`:
    - For each `[start, end, height]` in `buildings`, add `(+height, +1)` at `start` and `(-height, -1)` at `end`.
2. Initialize `total = 0` (64-bit integer to avoid overflow), `count = 0`, `prev = 0`, and an empty list `res`.
3. Iterate over the coordinates `x` in `events` in ascending order:
    - If `count > 0` and `prev < x`:
        - Compute `avg = total // count`.
        - If `res` is non-empty and `res[-1][1] == prev` and `res[-1][2] == avg`, update `res[-1][1] = x`.
        - Otherwise, append `[prev, x, avg]` to `res`.
    - Add `events[x]`'s height and count deltas to `total` and `count`, and set `prev = x`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def averageHeightOfBuildings(self, buildings: List[List[int]]) -> List[List[int]]:
        events = defaultdict(lambda: [0, 0])
        for start, end, height in buildings:
            events[start][0] += height
            events[start][1] += 1
            events[end][0] -= height
            events[end][1] -= 1

        res = []
        total = count = prev = 0
        for x in sorted(events):
            if count > 0 and prev < x:
                avg = total // count
                if res and res[-1][1] == prev and res[-1][2] == avg:
                    res[-1][1] = x
                else:
                    res.append([prev, x, avg])
            total += events[x][0]
            count += events[x][1]
            prev = x

        return res
```

```java
public class Solution {
    public int[][] averageHeightOfBuildings(int[][] buildings) {
        TreeMap<Integer, long[]> events = new TreeMap<>();
        for (int[] b : buildings) {
            long[] startEvent = events.computeIfAbsent(b[0], k -> new long[2]);
            startEvent[0] += b[2];
            startEvent[1] += 1;

            long[] endEvent = events.computeIfAbsent(b[1], k -> new long[2]);
            endEvent[0] -= b[2];
            endEvent[1] -= 1;
        }

        List<int[]> res = new ArrayList<>();
        long total = 0;
        long count = 0;
        int prev = 0;

        for (Map.Entry<Integer, long[]> entry : events.entrySet()) {
            int x = entry.getKey();
            if (count > 0 && prev < x) {
                int avg = (int) (total / count);
                if (!res.isEmpty() && res.get(res.size() - 1)[1] == prev && res.get(res.size() - 1)[2] == avg) {
                    res.get(res.size() - 1)[1] = x;
                } else {
                    res.add(new int[] {prev, x, avg});
                }
            }
            total += entry.getValue()[0];
            count += entry.getValue()[1];
            prev = x;
        }

        return res.toArray(new int[0][]);
    }
}
```

```cpp
class Solution {
public:
    vector<vector<int>> averageHeightOfBuildings(vector<vector<int>>& buildings) {
        map<int, pair<long long, int>> events;
        for (const auto& b : buildings) {
            events[b[0]].first += b[2];
            events[b[0]].second += 1;
            events[b[1]].first -= b[2];
            events[b[1]].second -= 1;
        }

        vector<vector<int>> res;
        long long total = 0;
        int count = 0;
        int prev = 0;

        for (const auto& [x, delta] : events) {
            if (count > 0 && prev < x) {
                int avg = total / count;
                if (!res.empty() && res.back()[1] == prev && res.back()[2] == avg) {
                    res.back()[1] = x;
                } else {
                    res.push_back({prev, x, avg});
                }
            }
            total += delta.first;
            count += delta.second;
            prev = x;
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} buildings
     * @return {number[][]}
     */
    averageHeightOfBuildings(buildings) {
        const events = new Map();
        for (const [start, end, height] of buildings) {
            if (!events.has(start)) events.set(start, [0, 0]);
            if (!events.has(end)) events.set(end, [0, 0]);
            events.get(start)[0] += height;
            events.get(start)[1] += 1;
            events.get(end)[0] -= height;
            events.get(end)[1] -= 1;
        }

        const coords = [...events.keys()].sort((a, b) => a - b);
        const res = [];
        let total = 0;
        let count = 0;
        let prev = 0;

        for (const x of coords) {
            if (count > 0 && prev < x) {
                const avg = Math.floor(total / count);
                const last = res[res.length - 1];
                if (last && last[1] === prev && last[2] === avg) {
                    last[1] = x;
                } else {
                    res.push([prev, x, avg]);
                }
            }
            const delta = events.get(x);
            total += delta[0];
            count += delta[1];
            prev = x;
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int[][] AverageHeightOfBuildings(int[][] buildings) {
        var events = new SortedDictionary<int, long[]>();
        foreach (var b in buildings) {
            if (!events.ContainsKey(b[0])) {
                events[b[0]] = new long[2];
            }
            if (!events.ContainsKey(b[1])) {
                events[b[1]] = new long[2];
            }
            events[b[0]][0] += b[2];
            events[b[0]][1] += 1;
            events[b[1]][0] -= b[2];
            events[b[1]][1] -= 1;
        }

        var res = new List<int[]>();
        long total = 0;
        long count = 0;
        int prev = 0;

        foreach (var entry in events) {
            int x = entry.Key;
            if (count > 0 && prev < x) {
                int avg = (int)(total / count);
                if (res.Count > 0 && res[res.Count - 1][1] == prev && res[res.Count - 1][2] == avg) {
                    res[res.Count - 1][1] = x;
                } else {
                    res.Add(new int[] { prev, x, avg });
                }
            }
            total += entry.Value[0];
            count += entry.Value[1];
            prev = x;
        }

        return res.ToArray();
    }
}
```

```go
func averageHeightOfBuildings(buildings [][]int) [][]int {
    events := make(map[int][2]int64)
    for _, b := range buildings {
        s := events[b[0]]
        s[0] += int64(b[2])
        s[1]++
        events[b[0]] = s

        e := events[b[1]]
        e[0] -= int64(b[2])
        e[1]--
        events[b[1]] = e
    }

    coords := make([]int, 0, len(events))
    for x := range events {
        coords = append(coords, x)
    }
    sort.Ints(coords)

    res := [][]int{}
    var total, count int64
    prev := 0

    for _, x := range coords {
        if count > 0 && prev < x {
            avg := int(total / count)
            if len(res) > 0 && res[len(res)-1][1] == prev && res[len(res)-1][2] == avg {
                res[len(res)-1][1] = x
            } else {
                res = append(res, []int{prev, x, avg})
            }
        }
        delta := events[x]
        total += delta[0]
        count += delta[1]
        prev = x
    }

    return res
}
```

```kotlin
class Solution {
    fun averageHeightOfBuildings(buildings: Array<IntArray>): Array<IntArray> {
        val events = TreeMap<Int, LongArray>()
        for (b in buildings) {
            val startEvent = events.getOrPut(b[0]) { LongArray(2) }
            startEvent[0] += b[2].toLong()
            startEvent[1] += 1L

            val endEvent = events.getOrPut(b[1]) { LongArray(2) }
            endEvent[0] -= b[2].toLong()
            endEvent[1] -= 1L
        }

        val res = mutableListOf<IntArray>()
        var total = 0L
        var count = 0L
        var prev = 0

        for ((x, delta) in events) {
            if (count > 0 && prev < x) {
                val avg = (total / count).toInt()
                val last = res.lastOrNull()
                if (last != null && last[1] == prev && last[2] == avg) {
                    last[1] = x
                } else {
                    res.add(intArrayOf(prev, x, avg))
                }
            }
            total += delta[0]
            count += delta[1]
            prev = x
        }

        return res.toTypedArray()
    }
}
```

```swift
class Solution {
    func averageHeightOfBuildings(_ buildings: [[Int]]) -> [[Int]] {
        var events = [Int: [Int]]()
        for b in buildings {
            var s = events[b[0], default: [0, 0]]
            s[0] += b[2]
            s[1] += 1
            events[b[0]] = s

            var e = events[b[1], default: [0, 0]]
            e[0] -= b[2]
            e[1] -= 1
            events[b[1]] = e
        }

        var res = [[Int]]()
        var total = 0
        var count = 0
        var prev = 0

        for x in events.keys.sorted() {
            if count > 0 && prev < x {
                let avg = total / count
                if let last = res.last, last[1] == prev && last[2] == avg {
                    res[res.count - 1][1] = x
                } else {
                    res.append([prev, x, avg])
                }
            }
            let delta = events[x]!
            total += delta[0]
            count += delta[1]
            prev = x
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn average_height_of_buildings(buildings: Vec<Vec<i32>>) -> Vec<Vec<i32>> {
        let mut events: BTreeMap<i32, (i64, i32)> = BTreeMap::new();
        for b in buildings {
            let start = events.entry(b[0]).or_default();
            start.0 += b[2] as i64;
            start.1 += 1;

            let end = events.entry(b[1]).or_default();
            end.0 -= b[2] as i64;
            end.1 -= 1;
        }

        let mut res: Vec<Vec<i32>> = Vec::new();
        let (mut total, mut count, mut prev) = (0i64, 0i32, 0i32);

        for (x, (dh, dc)) in events {
            if count > 0 && prev < x {
                let avg = (total / count as i64) as i32;
                if let Some(last) = res.last_mut() {
                    if last[1] == prev && last[2] == avg {
                        last[1] = x;
                    } else {
                        res.push(vec![prev, x, avg]);
                    }
                } else {
                    res.push(vec![prev, x, avg]);
                }
            }
            total += dh;
            count += dc;
            prev = x;
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} buildings
     * @return {number[][]}
     */
    averageHeightOfBuildings(buildings: number[][]): number[][] {
        const events = new Map<number, [number, number]>();
        for (const [start, end, height] of buildings) {
            if (!events.has(start)) events.set(start, [0, 0]);
            if (!events.has(end)) events.set(end, [0, 0]);
            events.get(start)![0] += height;
            events.get(start)![1] += 1;
            events.get(end)![0] -= height;
            events.get(end)![1] -= 1;
        }

        const coords = [...events.keys()].sort((a, b) => a - b);
        const res: number[][] = [];
        let total = 0;
        let count = 0;
        let prev = 0;

        for (const x of coords) {
            if (count > 0 && prev < x) {
                const avg = Math.floor(total / count);
                const last = res[res.length - 1];
                if (last && last[1] === prev && last[2] === avg) {
                    last[1] = x;
                } else {
                    res.push([prev, x, avg]);
                }
            }
            const delta = events.get(x)!;
            total += delta[0];
            count += delta[1];
            prev = x;
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n)$
- Space complexity: $O(n)$

> Where $n$ is the number of buildings in `buildings`.

---

## 2. Sweep Line (Sorting Events)

### Intuition

Instead of storing deltas inside a tree map or hash map, we can append two lightweight events per building—`(start, +height)` and `(end, -height)`—into a flat array and sort it by coordinate. Because every building has a positive height (`height >= 1`), the sign of the height delta uniquely identifies whether a building is starting (`+1` to count) or ending (`-1` to count).

Even when multiple events share the same coordinate `x`, we do not need an inner grouping loop or custom tie-breaking: the check `if count > 0 and prev < x` triggers only on the **first** event at a new coordinate `x` (before applying any events at `x`, and after all events at `prev` have finished). Subsequent events at the same `x` satisfy `prev == x`, so they simply accumulate into `total` and `count` without emitting zero-length segments.

### Algorithm

1. Create an array `events` of size $2n$. For each `[start, end, height]` in `buildings`, add `(start, height)` and `(end, -height)`.
2. Sort `events` in ascending order by coordinate `x`.
3. Initialize `total = 0` (64-bit integer), `count = 0`, `prev = 0`, and an empty result list `res`.
4. For each `(x, delta)` in `events`:
    - If `count > 0` and `prev < x`:
        - Compute `avg = total // count`.
        - If `res` is non-empty and `res[-1][1] == prev` and `res[-1][2] == avg`, extend `res[-1][1] = x`.
        - Otherwise, append `[prev, x, avg]` to `res`.
    - Add `delta` to `total`, increment `count` if `delta > 0` else decrement `count`, and set `prev = x`.
5. Return `res`.

::tabs-start

```python
class Solution:
    def averageHeightOfBuildings(self, buildings: List[List[int]]) -> List[List[int]]:
        events = []
        for start, end, height in buildings:
            events.append((start, height))
            events.append((end, -height))
        events.sort(key=lambda e: e[0])

        res = []
        total = count = prev = 0
        for x, delta in events:
            if count > 0 and prev < x:
                avg = total // count
                if res and res[-1][1] == prev and res[-1][2] == avg:
                    res[-1][1] = x
                else:
                    res.append([prev, x, avg])
            total += delta
            count += 1 if delta > 0 else -1
            prev = x

        return res
```

```java
public class Solution {
    public int[][] averageHeightOfBuildings(int[][] buildings) {
        int n = buildings.length;
        int[][] events = new int[2 * n][2];
        for (int i = 0; i < n; i++) {
            events[2 * i][0] = buildings[i][0];
            events[2 * i][1] = buildings[i][2];
            events[2 * i + 1][0] = buildings[i][1];
            events[2 * i + 1][1] = -buildings[i][2];
        }
        Arrays.sort(events, (a, b) -> Integer.compare(a[0], b[0]));

        List<int[]> res = new ArrayList<>();
        long total = 0;
        int count = 0;
        int prev = 0;

        for (int[] e : events) {
            int x = e[0];
            int delta = e[1];
            if (count > 0 && prev < x) {
                int avg = (int) (total / count);
                if (!res.isEmpty() && res.get(res.size() - 1)[1] == prev && res.get(res.size() - 1)[2] == avg) {
                    res.get(res.size() - 1)[1] = x;
                } else {
                    res.add(new int[] {prev, x, avg});
                }
            }
            total += delta;
            count += delta > 0 ? 1 : -1;
            prev = x;
        }

        return res.toArray(new int[0][]);
    }
}
```

```cpp
class Solution {
public:
    vector<vector<int>> averageHeightOfBuildings(vector<vector<int>>& buildings) {
        vector<pair<int, int>> events;
        events.reserve(buildings.size() * 2);
        for (const auto& b : buildings) {
            events.push_back({b[0], b[2]});
            events.push_back({b[1], -b[2]});
        }
        sort(events.begin(), events.end(), [](const auto& a, const auto& b) {
            return a.first < b.first;
        });

        vector<vector<int>> res;
        long long total = 0;
        int count = 0;
        int prev = 0;

        for (const auto& [x, delta] : events) {
            if (count > 0 && prev < x) {
                int avg = total / count;
                if (!res.empty() && res.back()[1] == prev && res.back()[2] == avg) {
                    res.back()[1] = x;
                } else {
                    res.push_back({prev, x, avg});
                }
            }
            total += delta;
            count += delta > 0 ? 1 : -1;
            prev = x;
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} buildings
     * @return {number[][]}
     */
    averageHeightOfBuildings(buildings) {
        const events = [];
        for (const [start, end, height] of buildings) {
            events.push([start, height]);
            events.push([end, -height]);
        }
        events.sort((a, b) => a[0] - b[0]);

        const res = [];
        let total = 0;
        let count = 0;
        let prev = 0;

        for (const [x, delta] of events) {
            if (count > 0 && prev < x) {
                const avg = Math.floor(total / count);
                const last = res[res.length - 1];
                if (last && last[1] === prev && last[2] === avg) {
                    last[1] = x;
                } else {
                    res.push([prev, x, avg]);
                }
            }
            total += delta;
            count += delta > 0 ? 1 : -1;
            prev = x;
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int[][] AverageHeightOfBuildings(int[][] buildings) {
        int n = buildings.Length;
        int[][] events = new int[2 * n][];
        for (int i = 0; i < n; i++) {
            events[2 * i] = new int[] { buildings[i][0], buildings[i][2] };
            events[2 * i + 1] = new int[] { buildings[i][1], -buildings[i][2] };
        }
        Array.Sort(events, (a, b) => a[0].CompareTo(b[0]));

        var res = new List<int[]>();
        long total = 0;
        int count = 0;
        int prev = 0;

        foreach (var e in events) {
            int x = e[0];
            int delta = e[1];
            if (count > 0 && prev < x) {
                int avg = (int)(total / count);
                if (res.Count > 0 && res[res.Count - 1][1] == prev && res[res.Count - 1][2] == avg) {
                    res[res.Count - 1][1] = x;
                } else {
                    res.Add(new int[] { prev, x, avg });
                }
            }
            total += delta;
            count += delta > 0 ? 1 : -1;
            prev = x;
        }

        return res.ToArray();
    }
}
```

```go
func averageHeightOfBuildings(buildings [][]int) [][]int {
    events := make([][2]int, 0, len(buildings)*2)
    for _, b := range buildings {
        events = append(events, [2]int{b[0], b[2]})
        events = append(events, [2]int{b[1], -b[2]})
    }
    sort.Slice(events, func(i, j int) bool {
        return events[i][0] < events[j][0]
    })

    res := [][]int{}
    var total int64
    count, prev := 0, 0

    for _, e := range events {
        x, delta := e[0], e[1]
        if count > 0 && prev < x {
            avg := int(total / int64(count))
            if len(res) > 0 && res[len(res)-1][1] == prev && res[len(res)-1][2] == avg {
                res[len(res)-1][1] = x
            } else {
                res = append(res, []int{prev, x, avg})
            }
        }
        total += int64(delta)
        if delta > 0 {
            count++
        } else {
            count--
        }
        prev = x
    }

    return res
}
```

```kotlin
class Solution {
    fun averageHeightOfBuildings(buildings: Array<IntArray>): Array<IntArray> {
        val n = buildings.size
        val events = Array(2 * n) { IntArray(2) }
        for (i in 0 until n) {
            events[2 * i][0] = buildings[i][0]
            events[2 * i][1] = buildings[i][2]
            events[2 * i + 1][0] = buildings[i][1]
            events[2 * i + 1][1] = -buildings[i][2]
        }
        events.sortBy { it[0] }

        val res = mutableListOf<IntArray>()
        var total = 0L
        var count = 0
        var prev = 0

        for (e in events) {
            val x = e[0]
            val delta = e[1]
            if (count > 0 && prev < x) {
                val avg = (total / count).toInt()
                val last = res.lastOrNull()
                if (last != null && last[1] == prev && last[2] == avg) {
                    last[1] = x
                } else {
                    res.add(intArrayOf(prev, x, avg))
                }
            }
            total += delta.toLong()
            count += if (delta > 0) 1 else -1
            prev = x
        }

        return res.toTypedArray()
    }
}
```

```swift
class Solution {
    func averageHeightOfBuildings(_ buildings: [[Int]]) -> [[Int]] {
        var events = [(Int, Int)]()
        events.reserveCapacity(buildings.count * 2)
        for b in buildings {
            events.append((b[0], b[2]))
            events.append((b[1], -b[2]))
        }
        events.sort { $0.0 < $1.0 }

        var res = [[Int]]()
        var total = 0
        var count = 0
        var prev = 0

        for (x, delta) in events {
            if count > 0 && prev < x {
                let avg = total / count
                if let last = res.last, last[1] == prev && last[2] == avg {
                    res[res.count - 1][1] = x
                } else {
                    res.append([prev, x, avg])
                }
            }
            total += delta
            count += delta > 0 ? 1 : -1
            prev = x
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn average_height_of_buildings(buildings: Vec<Vec<i32>>) -> Vec<Vec<i32>> {
        let mut events: Vec<(i32, i32)> = Vec::with_capacity(buildings.len() * 2);
        for b in buildings {
            events.push((b[0], b[2]));
            events.push((b[1], -b[2]));
        }
        events.sort_unstable_by_key(|e| e.0);

        let mut res: Vec<Vec<i32>> = Vec::new();
        let (mut total, mut count, mut prev) = (0i64, 0i32, 0i32);

        for (x, delta) in events {
            if count > 0 && prev < x {
                let avg = (total / count as i64) as i32;
                if let Some(last) = res.last_mut() {
                    if last[1] == prev && last[2] == avg {
                        last[1] = x;
                    } else {
                        res.push(vec![prev, x, avg]);
                    }
                } else {
                    res.push(vec![prev, x, avg]);
                }
            }
            total += delta as i64;
            count += if delta > 0 { 1 } else { -1 };
            prev = x;
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} buildings
     * @return {number[][]}
     */
    averageHeightOfBuildings(buildings: number[][]): number[][] {
        const events: [number, number][] = [];
        for (const [start, end, height] of buildings) {
            events.push([start, height]);
            events.push([end, -height]);
        }
        events.sort((a, b) => a[0] - b[0]);

        const res: number[][] = [];
        let total = 0;
        let count = 0;
        let prev = 0;

        for (const [x, delta] of events) {
            if (count > 0 && prev < x) {
                const avg = Math.floor(total / count);
                const last = res[res.length - 1];
                if (last && last[1] === prev && last[2] === avg) {
                    last[1] = x;
                } else {
                    res.push([prev, x, avg]);
                }
            }
            total += delta;
            count += delta > 0 ? 1 : -1;
            prev = x;
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n)$
- Space complexity: $O(n)$

> Where $n$ is the number of buildings in `buildings`.

---

## Common Pitfalls

### 32-Bit Integer Overflow on `total` Height

There can be up to $10^5$ overlapping buildings each with height up to $10^5$, so the running height sum can reach $10^{10}$, overflowing a 32-bit signed integer. Always accumulate `total` in a 64-bit integer (`long`, `long long`, `int64`, `Long`, or `i64`).

### Merging Segments Across Uncovered Gaps

Checking only `res[-1][2] == avg` merges two segments with the same average even when there is an empty gap between them (for example, `[[1, 2, 1], [5, 6, 1]]` would wrongly merge into `[[1, 6, 1]]`). Always verify **both** contiguity (`res[-1][1] == prev`) and equal average (`res[-1][2] == avg`) before merging.

### Emitting Segments Between Identical Coordinates

When multiple buildings start or end at the same coordinate `x`, emitting a segment for every event produces zero-length segments `[x, x, avg]` or evaluates an intermediate sum before all simultaneous events at `x` have been applied. Ensure you only emit when `prev < x` (and `count > 0`), or batch all deltas at each unique coordinate first.
