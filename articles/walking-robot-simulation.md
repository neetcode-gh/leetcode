## Prerequisites

Before attempting this problem, you should be comfortable with:

- **2D Grid Simulation** - Tracking position and orientation on a coordinate plane using direction vectors
- **Hash Sets** - Storing and querying 2D coordinates in $O(1)$ average time
- **Binary Search** - Finding the nearest element strictly greater than or less than a target in a sorted list

---

## 1. Binary Search

### Intuition

When the robot moves forward along a straight horizontal or vertical line, only obstacles sharing its current `x`-coordinate (when moving north or south) or `y`-coordinate (when moving east or west) can block its path. By grouping obstacles by column (`x`) and by row (`y`) and sorting each group, we can binary search for the closest obstacle ahead of the robot and jump directly to the final position of each move command in logarithmic time.

Because squared Euclidean distance $x^2 + y^2$ is convex along any axis-aligned line segment, its maximum along a move always occurs at one of the segment's endpoints. Since the starting endpoint was already checked, we only need to update the maximum distance once at the end of each move command.

### Algorithm

1. Group obstacle `y`-coordinates into a map keyed by `x` (`colMap`) and obstacle `x`-coordinates into a map keyed by `y` (`rowMap`), then sort every list in both maps.
2. Define four clockwise direction states: north (`0`), east (`1`), south (`2`), and west (`3`). Initialize `x = 0`, `y = 0`, `d = 0`, and `res = 0`.
3. For each `cmd` in `commands`:
    - If `cmd == -2`, turn left: `d = (d + 3) % 4`.
    - Else if `cmd == -1`, turn right: `d = (d + 1) % 4`.
    - Else, move `cmd` units along direction `d`:
        - For north (`d == 0`), binary search `colMap[x]` for the first obstacle strictly above `y` (`upperBound`), and clamp `y + cmd` to `obsY - 1` if blocked.
        - For south (`d == 2`), binary search `colMap[x]` for the last obstacle strictly below `y` (`lowerBound - 1`), and clamp `y - cmd` to `obsY + 1` if blocked.
        - For east (`d == 1`) and west (`d == 3`), perform the analogous search in `rowMap[y]` to clamp `x`.
        - Update `res = max(res, x * x + y * y)`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def robotSim(self, commands: List[int], obstacles: List[List[int]]) -> int:
        colMap = defaultdict(list)
        rowMap = defaultdict(list)
        for ox, oy in obstacles:
            colMap[ox].append(oy)
            rowMap[oy].append(ox)

        for arr in colMap.values():
            arr.sort()
        for arr in rowMap.values():
            arr.sort()

        def lowerBound(arr: List[int], target: int) -> int:
            l, r = 0, len(arr)
            while l < r:
                m = (l + r) // 2
                if arr[m] < target:
                    l = m + 1
                else:
                    r = m
            return l

        def upperBound(arr: List[int], target: int) -> int:
            l, r = 0, len(arr)
            while l < r:
                m = (l + r) // 2
                if arr[m] <= target:
                    l = m + 1
                else:
                    r = m
            return l

        x = y = d = res = 0
        for cmd in commands:
            if cmd == -2:
                d = (d + 3) % 4
            elif cmd == -1:
                d = (d + 1) % 4
            else:
                if d == 0:
                    ny = y + cmd
                    if x in colMap:
                        arr = colMap[x]
                        idx = upperBound(arr, y)
                        if idx < len(arr) and arr[idx] <= ny:
                            ny = arr[idx] - 1
                    y = ny
                elif d == 1:
                    nx = x + cmd
                    if y in rowMap:
                        arr = rowMap[y]
                        idx = upperBound(arr, x)
                        if idx < len(arr) and arr[idx] <= nx:
                            nx = arr[idx] - 1
                    x = nx
                elif d == 2:
                    ny = y - cmd
                    if x in colMap:
                        arr = colMap[x]
                        idx = lowerBound(arr, y)
                        if idx > 0 and arr[idx - 1] >= ny:
                            ny = arr[idx - 1] + 1
                    y = ny
                else:
                    nx = x - cmd
                    if y in rowMap:
                        arr = rowMap[y]
                        idx = lowerBound(arr, x)
                        if idx > 0 and arr[idx - 1] >= nx:
                            nx = arr[idx - 1] + 1
                    x = nx
                res = max(res, x * x + y * y)
        return res
```

```java
public class Solution {
    public int robotSim(int[] commands, int[][] obstacles) {
        Map<Integer, List<Integer>> colMap = new HashMap<>();
        Map<Integer, List<Integer>> rowMap = new HashMap<>();
        for (int[] obs : obstacles) {
            colMap.computeIfAbsent(obs[0], k -> new ArrayList<>()).add(obs[1]);
            rowMap.computeIfAbsent(obs[1], k -> new ArrayList<>()).add(obs[0]);
        }
        for (List<Integer> list : colMap.values()) Collections.sort(list);
        for (List<Integer> list : rowMap.values()) Collections.sort(list);

        int x = 0, y = 0, d = 0, res = 0;
        for (int cmd : commands) {
            if (cmd == -2) {
                d = (d + 3) % 4;
            } else if (cmd == -1) {
                d = (d + 1) % 4;
            } else {
                if (d == 0) {
                    int ny = y + cmd;
                    List<Integer> list = colMap.get(x);
                    if (list != null) {
                        int idx = upperBound(list, y);
                        if (idx < list.size() && list.get(idx) <= ny) {
                            ny = list.get(idx) - 1;
                        }
                    }
                    y = ny;
                } else if (d == 1) {
                    int nx = x + cmd;
                    List<Integer> list = rowMap.get(y);
                    if (list != null) {
                        int idx = upperBound(list, x);
                        if (idx < list.size() && list.get(idx) <= nx) {
                            nx = list.get(idx) - 1;
                        }
                    }
                    x = nx;
                } else if (d == 2) {
                    int ny = y - cmd;
                    List<Integer> list = colMap.get(x);
                    if (list != null) {
                        int idx = lowerBound(list, y);
                        if (idx > 0 && list.get(idx - 1) >= ny) {
                            ny = list.get(idx - 1) + 1;
                        }
                    }
                    y = ny;
                } else {
                    int nx = x - cmd;
                    List<Integer> list = rowMap.get(y);
                    if (list != null) {
                        int idx = lowerBound(list, x);
                        if (idx > 0 && list.get(idx - 1) >= nx) {
                            nx = list.get(idx - 1) + 1;
                        }
                    }
                    x = nx;
                }
                res = Math.max(res, x * x + y * y);
            }
        }
        return res;
    }

    private int lowerBound(List<Integer> list, int target) {
        int l = 0, r = list.size();
        while (l < r) {
            int m = l + (r - l) / 2;
            if (list.get(m) < target) l = m + 1;
            else r = m;
        }
        return l;
    }

    private int upperBound(List<Integer> list, int target) {
        int l = 0, r = list.size();
        while (l < r) {
            int m = l + (r - l) / 2;
            if (list.get(m) <= target) l = m + 1;
            else r = m;
        }
        return l;
    }
}
```

```cpp
class Solution {
public:
    int robotSim(vector<int>& commands, vector<vector<int>>& obstacles) {
        unordered_map<int, vector<int>> colMap, rowMap;
        for (const auto& obs : obstacles) {
            colMap[obs[0]].push_back(obs[1]);
            rowMap[obs[1]].push_back(obs[0]);
        }
        for (auto& [k, v] : colMap) sort(v.begin(), v.end());
        for (auto& [k, v] : rowMap) sort(v.begin(), v.end());

        int x = 0, y = 0, d = 0, res = 0;
        for (int cmd : commands) {
            if (cmd == -2) {
                d = (d + 3) % 4;
            } else if (cmd == -1) {
                d = (d + 1) % 4;
            } else {
                if (d == 0) {
                    int ny = y + cmd;
                    auto it = colMap.find(x);
                    if (it != colMap.end()) {
                        const auto& arr = it->second;
                        auto ub = upper_bound(arr.begin(), arr.end(), y);
                        if (ub != arr.end() && *ub <= ny) ny = *ub - 1;
                    }
                    y = ny;
                } else if (d == 1) {
                    int nx = x + cmd;
                    auto it = rowMap.find(y);
                    if (it != rowMap.end()) {
                        const auto& arr = it->second;
                        auto ub = upper_bound(arr.begin(), arr.end(), x);
                        if (ub != arr.end() && *ub <= nx) nx = *ub - 1;
                    }
                    x = nx;
                } else if (d == 2) {
                    int ny = y - cmd;
                    auto it = colMap.find(x);
                    if (it != colMap.end()) {
                        const auto& arr = it->second;
                        auto lb = lower_bound(arr.begin(), arr.end(), y);
                        if (lb != arr.begin() && *(lb - 1) >= ny) ny = *(lb - 1) + 1;
                    }
                    y = ny;
                } else {
                    int nx = x - cmd;
                    auto it = rowMap.find(y);
                    if (it != rowMap.end()) {
                        const auto& arr = it->second;
                        auto lb = lower_bound(arr.begin(), arr.end(), x);
                        if (lb != arr.begin() && *(lb - 1) >= nx) nx = *(lb - 1) + 1;
                    }
                    x = nx;
                }
                res = max(res, x * x + y * y);
            }
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} commands
     * @param {number[][]} obstacles
     * @return {number}
     */
    robotSim(commands, obstacles) {
        const colMap = new Map();
        const rowMap = new Map();
        for (const [ox, oy] of obstacles) {
            if (!colMap.has(ox)) colMap.set(ox, []);
            colMap.get(ox).push(oy);
            if (!rowMap.has(oy)) rowMap.set(oy, []);
            rowMap.get(oy).push(ox);
        }
        for (const arr of colMap.values()) arr.sort((a, b) => a - b);
        for (const arr of rowMap.values()) arr.sort((a, b) => a - b);

        const lowerBound = (arr, target) => {
            let l = 0,
                r = arr.length;
            while (l < r) {
                const m = (l + r) >> 1;
                if (arr[m] < target) l = m + 1;
                else r = m;
            }
            return l;
        };

        const upperBound = (arr, target) => {
            let l = 0,
                r = arr.length;
            while (l < r) {
                const m = (l + r) >> 1;
                if (arr[m] <= target) l = m + 1;
                else r = m;
            }
            return l;
        };

        let x = 0,
            y = 0,
            d = 0,
            res = 0;
        for (const cmd of commands) {
            if (cmd === -2) {
                d = (d + 3) % 4;
            } else if (cmd === -1) {
                d = (d + 1) % 4;
            } else {
                if (d === 0) {
                    let ny = y + cmd;
                    const arr = colMap.get(x);
                    if (arr) {
                        const idx = upperBound(arr, y);
                        if (idx < arr.length && arr[idx] <= ny) {
                            ny = arr[idx] - 1;
                        }
                    }
                    y = ny;
                } else if (d === 1) {
                    let nx = x + cmd;
                    const arr = rowMap.get(y);
                    if (arr) {
                        const idx = upperBound(arr, x);
                        if (idx < arr.length && arr[idx] <= nx) {
                            nx = arr[idx] - 1;
                        }
                    }
                    x = nx;
                } else if (d === 2) {
                    let ny = y - cmd;
                    const arr = colMap.get(x);
                    if (arr) {
                        const idx = lowerBound(arr, y);
                        if (idx > 0 && arr[idx - 1] >= ny) {
                            ny = arr[idx - 1] + 1;
                        }
                    }
                    y = ny;
                } else {
                    let nx = x - cmd;
                    const arr = rowMap.get(y);
                    if (arr) {
                        const idx = lowerBound(arr, x);
                        if (idx > 0 && arr[idx - 1] >= nx) {
                            nx = arr[idx - 1] + 1;
                        }
                    }
                    x = nx;
                }
                res = Math.max(res, x * x + y * y);
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int RobotSim(int[] commands, int[][] obstacles) {
        var colMap = new Dictionary<int, List<int>>();
        var rowMap = new Dictionary<int, List<int>>();
        foreach (var obs in obstacles) {
            if (!colMap.ContainsKey(obs[0])) colMap[obs[0]] = new List<int>();
            colMap[obs[0]].Add(obs[1]);
            if (!rowMap.ContainsKey(obs[1])) rowMap[obs[1]] = new List<int>();
            rowMap[obs[1]].Add(obs[0]);
        }
        foreach (var list in colMap.Values) list.Sort();
        foreach (var list in rowMap.Values) list.Sort();

        int x = 0, y = 0, d = 0, res = 0;
        foreach (int cmd in commands) {
            if (cmd == -2) {
                d = (d + 3) % 4;
            } else if (cmd == -1) {
                d = (d + 1) % 4;
            } else {
                if (d == 0) {
                    int ny = y + cmd;
                    if (colMap.TryGetValue(x, out var list)) {
                        int idx = UpperBound(list, y);
                        if (idx < list.Count && list[idx] <= ny) {
                            ny = list[idx] - 1;
                        }
                    }
                    y = ny;
                } else if (d == 1) {
                    int nx = x + cmd;
                    if (rowMap.TryGetValue(y, out var list)) {
                        int idx = UpperBound(list, x);
                        if (idx < list.Count && list[idx] <= nx) {
                            nx = list[idx] - 1;
                        }
                    }
                    x = nx;
                } else if (d == 2) {
                    int ny = y - cmd;
                    if (colMap.TryGetValue(x, out var list)) {
                        int idx = LowerBound(list, y);
                        if (idx > 0 && list[idx - 1] >= ny) {
                            ny = list[idx - 1] + 1;
                        }
                    }
                    y = ny;
                } else {
                    int nx = x - cmd;
                    if (rowMap.TryGetValue(y, out var list)) {
                        int idx = LowerBound(list, x);
                        if (idx > 0 && list[idx - 1] >= nx) {
                            nx = list[idx - 1] + 1;
                        }
                    }
                    x = nx;
                }
                res = Math.Max(res, x * x + y * y);
            }
        }
        return res;
    }

    private int LowerBound(List<int> list, int target) {
        int l = 0, r = list.Count;
        while (l < r) {
            int m = l + (r - l) / 2;
            if (list[m] < target) l = m + 1;
            else r = m;
        }
        return l;
    }

    private int UpperBound(List<int> list, int target) {
        int l = 0, r = list.Count;
        while (l < r) {
            int m = l + (r - l) / 2;
            if (list[m] <= target) l = m + 1;
            else r = m;
        }
        return l;
    }
}
```

```go
func robotSim(commands []int, obstacles [][]int) int {
    colMap := make(map[int][]int)
    rowMap := make(map[int][]int)
    for _, obs := range obstacles {
        colMap[obs[0]] = append(colMap[obs[0]], obs[1])
        rowMap[obs[1]] = append(rowMap[obs[1]], obs[0])
    }
    for _, arr := range colMap {
        sort.Ints(arr)
    }
    for _, arr := range rowMap {
        sort.Ints(arr)
    }

    x, y, d, res := 0, 0, 0, 0
    for _, cmd := range commands {
        if cmd == -2 {
            d = (d + 3) % 4
        } else if cmd == -1 {
            d = (d + 1) % 4
        } else {
            if d == 0 {
                ny := y + cmd
                if arr, ok := colMap[x]; ok {
                    idx := sort.Search(len(arr), func(i int) bool { return arr[i] > y })
                    if idx < len(arr) && arr[idx] <= ny {
                        ny = arr[idx] - 1
                    }
                }
                y = ny
            } else if d == 1 {
                nx := x + cmd
                if arr, ok := rowMap[y]; ok {
                    idx := sort.Search(len(arr), func(i int) bool { return arr[i] > x })
                    if idx < len(arr) && arr[idx] <= nx {
                        nx = arr[idx] - 1
                    }
                }
                x = nx
            } else if d == 2 {
                ny := y - cmd
                if arr, ok := colMap[x]; ok {
                    idx := sort.SearchInts(arr, y)
                    if idx > 0 && arr[idx-1] >= ny {
                        ny = arr[idx-1] + 1
                    }
                }
                y = ny
            } else {
                nx := x - cmd
                if arr, ok := rowMap[y]; ok {
                    idx := sort.SearchInts(arr, x)
                    if idx > 0 && arr[idx-1] >= nx {
                        nx = arr[idx-1] + 1
                    }
                }
                x = nx
            }
            if x*x+y*y > res {
                res = x*x + y*y
            }
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun robotSim(commands: IntArray, obstacles: Array<IntArray>): Int {
        val colMap = HashMap<Int, MutableList<Int>>()
        val rowMap = HashMap<Int, MutableList<Int>>()
        for (obs in obstacles) {
            colMap.getOrPut(obs[0]) { mutableListOf() }.add(obs[1])
            rowMap.getOrPut(obs[1]) { mutableListOf() }.add(obs[0])
        }
        for (list in colMap.values) list.sort()
        for (list in rowMap.values) list.sort()

        fun lowerBound(list: List<Int>, target: Int): Int {
            var l = 0
            var r = list.size
            while (l < r) {
                val m = (l + r) ushr 1
                if (list[m] < target) l = m + 1 else r = m
            }
            return l
        }

        fun upperBound(list: List<Int>, target: Int): Int {
            var l = 0
            var r = list.size
            while (l < r) {
                val m = (l + r) ushr 1
                if (list[m] <= target) l = m + 1 else r = m
            }
            return l
        }

        var x = 0
        var y = 0
        var d = 0
        var res = 0
        for (cmd in commands) {
            if (cmd == -2) {
                d = (d + 3) % 4
            } else if (cmd == -1) {
                d = (d + 1) % 4
            } else {
                if (d == 0) {
                    var ny = y + cmd
                    colMap[x]?.let { list ->
                        val idx = upperBound(list, y)
                        if (idx < list.size && list[idx] <= ny) ny = list[idx] - 1
                    }
                    y = ny
                } else if (d == 1) {
                    var nx = x + cmd
                    rowMap[y]?.let { list ->
                        val idx = upperBound(list, x)
                        if (idx < list.size && list[idx] <= nx) nx = list[idx] - 1
                    }
                    x = nx
                } else if (d == 2) {
                    var ny = y - cmd
                    colMap[x]?.let { list ->
                        val idx = lowerBound(list, y)
                        if (idx > 0 && list[idx - 1] >= ny) ny = list[idx - 1] + 1
                    }
                    y = ny
                } else {
                    var nx = x - cmd
                    rowMap[y]?.let { list ->
                        val idx = lowerBound(list, x)
                        if (idx > 0 && list[idx - 1] >= nx) nx = list[idx - 1] + 1
                    }
                    x = nx
                }
                res = maxOf(res, x * x + y * y)
            }
        }
        return res
    }
}
```

```swift
class Solution {
    func robotSim(_ commands: [Int], _ obstacles: [[Int]]) -> Int {
        var colMap = [Int: [Int]]()
        var rowMap = [Int: [Int]]()
        for obs in obstacles {
            colMap[obs[0], default: []].append(obs[1])
            rowMap[obs[1], default: []].append(obs[0])
        }
        for key in colMap.keys { colMap[key]?.sort() }
        for key in rowMap.keys { rowMap[key]?.sort() }

        func lowerBound(_ arr: [Int], _ target: Int) -> Int {
            var l = 0, r = arr.count
            while l < r {
                let m = (l + r) / 2
                if arr[m] < target { l = m + 1 } else { r = m }
            }
            return l
        }

        func upperBound(_ arr: [Int], _ target: Int) -> Int {
            var l = 0, r = arr.count
            while l < r {
                let m = (l + r) / 2
                if arr[m] <= target { l = m + 1 } else { r = m }
            }
            return l
        }

        var x = 0, y = 0, d = 0, res = 0
        for cmd in commands {
            if cmd == -2 {
                d = (d + 3) % 4
            } else if cmd == -1 {
                d = (d + 1) % 4
            } else {
                if d == 0 {
                    var ny = y + cmd
                    if let arr = colMap[x] {
                        let idx = upperBound(arr, y)
                        if idx < arr.count && arr[idx] <= ny { ny = arr[idx] - 1 }
                    }
                    y = ny
                } else if d == 1 {
                    var nx = x + cmd
                    if let arr = rowMap[y] {
                        let idx = upperBound(arr, x)
                        if idx < arr.count && arr[idx] <= nx { nx = arr[idx] - 1 }
                    }
                    x = nx
                } else if d == 2 {
                    var ny = y - cmd
                    if let arr = colMap[x] {
                        let idx = lowerBound(arr, y)
                        if idx > 0 && arr[idx - 1] >= ny { ny = arr[idx - 1] + 1 }
                    }
                    y = ny
                } else {
                    var nx = x - cmd
                    if let arr = rowMap[y] {
                        let idx = lowerBound(arr, x)
                        if idx > 0 && arr[idx - 1] >= nx { nx = arr[idx - 1] + 1 }
                    }
                    x = nx
                }
                res = max(res, x * x + y * y)
            }
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn robot_sim(commands: Vec<i32>, obstacles: Vec<Vec<i32>>) -> i32 {
        let mut col_map: HashMap<i32, Vec<i32>> = HashMap::new();
        let mut row_map: HashMap<i32, Vec<i32>> = HashMap::new();
        for obs in &obstacles {
            col_map.entry(obs[0]).or_default().push(obs[1]);
            row_map.entry(obs[1]).or_default().push(obs[0]);
        }
        for arr in col_map.values_mut() {
            arr.sort_unstable();
        }
        for arr in row_map.values_mut() {
            arr.sort_unstable();
        }

        let (mut x, mut y, mut d, mut res) = (0, 0, 0, 0);
        for cmd in commands {
            if cmd == -2 {
                d = (d + 3) % 4;
            } else if cmd == -1 {
                d = (d + 1) % 4;
            } else {
                if d == 0 {
                    let mut ny = y + cmd;
                    if let Some(arr) = col_map.get(&x) {
                        let idx = arr.partition_point(|&v| v <= y);
                        if idx < arr.len() && arr[idx] <= ny {
                            ny = arr[idx] - 1;
                        }
                    }
                    y = ny;
                } else if d == 1 {
                    let mut nx = x + cmd;
                    if let Some(arr) = row_map.get(&y) {
                        let idx = arr.partition_point(|&v| v <= x);
                        if idx < arr.len() && arr[idx] <= nx {
                            nx = arr[idx] - 1;
                        }
                    }
                    x = nx;
                } else if d == 2 {
                    let mut ny = y - cmd;
                    if let Some(arr) = col_map.get(&x) {
                        let idx = arr.partition_point(|&v| v < y);
                        if idx > 0 && arr[idx - 1] >= ny {
                            ny = arr[idx - 1] + 1;
                        }
                    }
                    y = ny;
                } else {
                    let mut nx = x - cmd;
                    if let Some(arr) = row_map.get(&y) {
                        let idx = arr.partition_point(|&v| v < x);
                        if idx > 0 && arr[idx - 1] >= nx {
                            nx = arr[idx - 1] + 1;
                        }
                    }
                    x = nx;
                }
                res = res.max(x * x + y * y);
            }
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} commands
     * @param {number[][]} obstacles
     * @return {number}
     */
    robotSim(commands: number[], obstacles: number[][]): number {
        const colMap = new Map<number, number[]>();
        const rowMap = new Map<number, number[]>();
        for (const [ox, oy] of obstacles) {
            if (!colMap.has(ox)) colMap.set(ox, []);
            colMap.get(ox)!.push(oy);
            if (!rowMap.has(oy)) rowMap.set(oy, []);
            rowMap.get(oy)!.push(ox);
        }
        for (const arr of colMap.values()) arr.sort((a, b) => a - b);
        for (const arr of rowMap.values()) arr.sort((a, b) => a - b);

        const lowerBound = (arr: number[], target: number): number => {
            let l = 0,
                r = arr.length;
            while (l < r) {
                const m = (l + r) >> 1;
                if (arr[m] < target) l = m + 1;
                else r = m;
            }
            return l;
        };

        const upperBound = (arr: number[], target: number): number => {
            let l = 0,
                r = arr.length;
            while (l < r) {
                const m = (l + r) >> 1;
                if (arr[m] <= target) l = m + 1;
                else r = m;
            }
            return l;
        };

        let x = 0,
            y = 0,
            d = 0,
            res = 0;
        for (const cmd of commands) {
            if (cmd === -2) {
                d = (d + 3) % 4;
            } else if (cmd === -1) {
                d = (d + 1) % 4;
            } else {
                if (d === 0) {
                    let ny = y + cmd;
                    const arr = colMap.get(x);
                    if (arr) {
                        const idx = upperBound(arr, y);
                        if (idx < arr.length && arr[idx] <= ny) {
                            ny = arr[idx] - 1;
                        }
                    }
                    y = ny;
                } else if (d === 1) {
                    let nx = x + cmd;
                    const arr = rowMap.get(y);
                    if (arr) {
                        const idx = upperBound(arr, x);
                        if (idx < arr.length && arr[idx] <= nx) {
                            nx = arr[idx] - 1;
                        }
                    }
                    x = nx;
                } else if (d === 2) {
                    let ny = y - cmd;
                    const arr = colMap.get(x);
                    if (arr) {
                        const idx = lowerBound(arr, y);
                        if (idx > 0 && arr[idx - 1] >= ny) {
                            ny = arr[idx - 1] + 1;
                        }
                    }
                    y = ny;
                } else {
                    let nx = x - cmd;
                    const arr = rowMap.get(y);
                    if (arr) {
                        const idx = lowerBound(arr, x);
                        if (idx > 0 && arr[idx - 1] >= nx) {
                            nx = arr[idx - 1] + 1;
                        }
                    }
                    x = nx;
                }
                res = Math.max(res, x * x + y * y);
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O((n + m) \log m)$
- Space complexity: $O(m)$

> Where $n$ is the length of `commands` and $m$ is the length of `obstacles`.

---

## 2. Simulation with Hash Set

### Intuition

Since each forward command moves the robot at most `9` unit steps, we do not need to sort obstacles or perform binary search. Instead, we can store all obstacle coordinates in a hash set for $O(1)$ average-time lookup and simulate the robot one unit step at a time.

If the next coordinate `(x + dx, y + dy)` is in the hash set, we stop the current movement command immediately and move on to the next command. Because we only check the next cell rather than the starting position `(0, 0)`, an obstacle at the origin naturally allows the robot to leave `(0, 0)` while blocking it from returning.

### Algorithm

1. Insert every obstacle `(ox, oy)` into a hash set `blocked` (using coordinate tuples/arrays or a collision-free 64-bit integer encoding `(x + 100000) * 200001 + (y + 100000)`).
2. Define clockwise direction offsets `dx = [0, 1, 0, -1]` and `dy = [1, 0, -1, 0]` for north, east, south, and west. Initialize `x = 0`, `y = 0`, `d = 0`, and `res = 0`.
3. For each `cmd` in `commands`:
    - If `cmd == -2`, turn left: `d = (d + 3) % 4`.
    - Else if `cmd == -1`, turn right: `d = (d + 1) % 4`.
    - Else, repeat `cmd` times:
        - Compute `nx = x + dx[d]` and `ny = y + dy[d]`.
        - If `(nx, ny)` is in `blocked`, break out of the inner loop.
        - Update `x = nx`, `y = ny`, and `res = max(res, x * x + y * y)`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def robotSim(self, commands: List[int], obstacles: List[List[int]]) -> int:
        blocked = set(map(tuple, obstacles))
        directions = [(0, 1), (1, 0), (0, -1), (-1, 0)]
        x = y = d = res = 0

        for cmd in commands:
            if cmd == -2:
                d = (d + 3) % 4
            elif cmd == -1:
                d = (d + 1) % 4
            else:
                dx, dy = directions[d]
                for _ in range(cmd):
                    if (x + dx, y + dy) in blocked:
                        break
                    x += dx
                    y += dy
                    res = max(res, x * x + y * y)
        return res
```

```java
public class Solution {
    public int robotSim(int[] commands, int[][] obstacles) {
        Set<Long> blocked = new HashSet<>();
        for (int[] obs : obstacles) {
            blocked.add(encode(obs[0], obs[1]));
        }

        int[] dx = {0, 1, 0, -1};
        int[] dy = {1, 0, -1, 0};
        int x = 0, y = 0, d = 0, res = 0;

        for (int cmd : commands) {
            if (cmd == -2) {
                d = (d + 3) % 4;
            } else if (cmd == -1) {
                d = (d + 1) % 4;
            } else {
                for (int i = 0; i < cmd; i++) {
                    int nx = x + dx[d], ny = y + dy[d];
                    if (blocked.contains(encode(nx, ny))) {
                        break;
                    }
                    x = nx;
                    y = ny;
                    res = Math.max(res, x * x + y * y);
                }
            }
        }
        return res;
    }

    private long encode(int x, int y) {
        return (x + 100000L) * 200001L + (y + 100000L);
    }
}
```

```cpp
class Solution {
public:
    int robotSim(vector<int>& commands, vector<vector<int>>& obstacles) {
        auto encode = [](int x, int y) -> long long {
            return (x + 100000LL) * 200001LL + (y + 100000LL);
        };

        unordered_set<long long> blocked;
        for (const auto& obs : obstacles) {
            blocked.insert(encode(obs[0], obs[1]));
        }

        int dx[4] = {0, 1, 0, -1};
        int dy[4] = {1, 0, -1, 0};
        int x = 0, y = 0, d = 0, res = 0;

        for (int cmd : commands) {
            if (cmd == -2) {
                d = (d + 3) % 4;
            } else if (cmd == -1) {
                d = (d + 1) % 4;
            } else {
                for (int i = 0; i < cmd; i++) {
                    int nx = x + dx[d], ny = y + dy[d];
                    if (blocked.count(encode(nx, ny))) {
                        break;
                    }
                    x = nx;
                    y = ny;
                    res = max(res, x * x + y * y);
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
     * @param {number[]} commands
     * @param {number[][]} obstacles
     * @return {number}
     */
    robotSim(commands, obstacles) {
        const encode = (x, y) => (x + 100000) * 200001 + (y + 100000);
        const blocked = new Set();
        for (const [ox, oy] of obstacles) {
            blocked.add(encode(ox, oy));
        }

        const dx = [0, 1, 0, -1];
        const dy = [1, 0, -1, 0];
        let x = 0,
            y = 0,
            d = 0,
            res = 0;

        for (const cmd of commands) {
            if (cmd === -2) {
                d = (d + 3) % 4;
            } else if (cmd === -1) {
                d = (d + 1) % 4;
            } else {
                for (let i = 0; i < cmd; i++) {
                    const nx = x + dx[d];
                    const ny = y + dy[d];
                    if (blocked.has(encode(nx, ny))) {
                        break;
                    }
                    x = nx;
                    y = ny;
                    res = Math.max(res, x * x + y * y);
                }
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int RobotSim(int[] commands, int[][] obstacles) {
        var blocked = new HashSet<long>();
        foreach (var obs in obstacles) {
            blocked.Add(Encode(obs[0], obs[1]));
        }

        int[] dx = { 0, 1, 0, -1 };
        int[] dy = { 1, 0, -1, 0 };
        int x = 0, y = 0, d = 0, res = 0;

        foreach (int cmd in commands) {
            if (cmd == -2) {
                d = (d + 3) % 4;
            } else if (cmd == -1) {
                d = (d + 1) % 4;
            } else {
                for (int i = 0; i < cmd; i++) {
                    int nx = x + dx[d], ny = y + dy[d];
                    if (blocked.Contains(Encode(nx, ny))) {
                        break;
                    }
                    x = nx;
                    y = ny;
                    res = Math.Max(res, x * x + y * y);
                }
            }
        }
        return res;
    }

    private long Encode(int x, int y) {
        return (x + 100000L) * 200001L + (y + 100000L);
    }
}
```

```go
func robotSim(commands []int, obstacles [][]int) int {
    blocked := make(map[[2]int]bool, len(obstacles))
    for _, obs := range obstacles {
        blocked[[2]int{obs[0], obs[1]}] = true
    }

    dx := [4]int{0, 1, 0, -1}
    dy := [4]int{1, 0, -1, 0}
    x, y, d, res := 0, 0, 0, 0

    for _, cmd := range commands {
        if cmd == -2 {
            d = (d + 3) % 4
        } else if cmd == -1 {
            d = (d + 1) % 4
        } else {
            for i := 0; i < cmd; i++ {
                nx, ny := x+dx[d], y+dy[d]
                if blocked[[2]int{nx, ny}] {
                    break
                }
                x, y = nx, ny
                if x*x+y*y > res {
                    res = x*x + y*y
                }
            }
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun robotSim(commands: IntArray, obstacles: Array<IntArray>): Int {
        fun encode(x: Int, y: Int): Long = (x + 100000L) * 200001L + (y + 100000L)

        val blocked = HashSet<Long>(obstacles.size * 2)
        for (obs in obstacles) {
            blocked.add(encode(obs[0], obs[1]))
        }

        val dx = intArrayOf(0, 1, 0, -1)
        val dy = intArrayOf(1, 0, -1, 0)
        var x = 0
        var y = 0
        var d = 0
        var res = 0

        for (cmd in commands) {
            if (cmd == -2) {
                d = (d + 3) % 4
            } else if (cmd == -1) {
                d = (d + 1) % 4
            } else {
                for (i in 0 until cmd) {
                    val nx = x + dx[d]
                    val ny = y + dy[d]
                    if (encode(nx, ny) in blocked) {
                        break
                    }
                    x = nx
                    y = ny
                    res = maxOf(res, x * x + y * y)
                }
            }
        }
        return res
    }
}
```

```swift
class Solution {
    func robotSim(_ commands: [Int], _ obstacles: [[Int]]) -> Int {
        func encode(_ x: Int, _ y: Int) -> Int64 {
            return Int64(x + 100000) * 200001 + Int64(y + 100000)
        }

        var blocked = Set<Int64>()
        for obs in obstacles {
            blocked.insert(encode(obs[0], obs[1]))
        }

        let dx = [0, 1, 0, -1]
        let dy = [1, 0, -1, 0]
        var x = 0, y = 0, d = 0, res = 0

        for cmd in commands {
            if cmd == -2 {
                d = (d + 3) % 4
            } else if cmd == -1 {
                d = (d + 1) % 4
            } else {
                for _ in 0..<cmd {
                    let nx = x + dx[d]
                    let ny = y + dy[d]
                    if blocked.contains(encode(nx, ny)) {
                        break
                    }
                    x = nx
                    y = ny
                    res = max(res, x * x + y * y)
                }
            }
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn robot_sim(commands: Vec<i32>, obstacles: Vec<Vec<i32>>) -> i32 {
        let blocked: HashSet<(i32, i32)> = obstacles.iter().map(|obs| (obs[0], obs[1])).collect();
        let dx = [0, 1, 0, -1];
        let dy = [1, 0, -1, 0];
        let (mut x, mut y, mut d, mut res) = (0, 0, 0usize, 0);

        for cmd in commands {
            if cmd == -2 {
                d = (d + 3) % 4;
            } else if cmd == -1 {
                d = (d + 1) % 4;
            } else {
                for _ in 0..cmd {
                    let (nx, ny) = (x + dx[d], y + dy[d]);
                    if blocked.contains(&(nx, ny)) {
                        break;
                    }
                    x = nx;
                    y = ny;
                    res = res.max(x * x + y * y);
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
     * @param {number[]} commands
     * @param {number[][]} obstacles
     * @return {number}
     */
    robotSim(commands: number[], obstacles: number[][]): number {
        const encode = (x: number, y: number): number =>
            (x + 100000) * 200001 + (y + 100000);
        const blocked = new Set<number>();
        for (const [ox, oy] of obstacles) {
            blocked.add(encode(ox, oy));
        }

        const dx = [0, 1, 0, -1];
        const dy = [1, 0, -1, 0];
        let x = 0,
            y = 0,
            d = 0,
            res = 0;

        for (const cmd of commands) {
            if (cmd === -2) {
                d = (d + 3) % 4;
            } else if (cmd === -1) {
                d = (d + 1) % 4;
            } else {
                for (let i = 0; i < cmd; i++) {
                    const nx = x + dx[d];
                    const ny = y + dy[d];
                    if (blocked.has(encode(nx, ny))) {
                        break;
                    }
                    x = nx;
                    y = ny;
                    res = Math.max(res, x * x + y * y);
                }
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n + m)$
- Space complexity: $O(m)$

> Where $n$ is the length of `commands` and $m$ is the length of `obstacles`. Each movement command executes at most $9$ unit steps, making the simulation linear in $n$.

---

## Common Pitfalls

### Returning Only the Final Position's Distance

The problem asks for the maximum squared Euclidean distance reached at **any point** along the robot's path, not just at the end of all commands. Updating `res` only after the loop finishes misses peaks reached before turning back toward the origin.

### Coordinate Encoding Collisions

Although obstacle coordinates lie in `[-30000, 30000]`, the robot can travel as far as `±90000` along either axis. Packing `(x, y)` with a multiplier like `60001` without bounds checking can map a distant robot coordinate onto an obstacle's hash key, causing false collisions; use a multiplier larger than `200000` (such as `200001`) or store coordinate pairs directly.

### Blocking the Robot at the Starting Origin

An obstacle at `(0, 0)` does not prevent the robot from starting there and moving away, though it does stop the robot from re-entering `(0, 0)` later. Always check whether the **next** cell `(x + dx, y + dy)` is blocked rather than checking `(x, y)` before stepping.
