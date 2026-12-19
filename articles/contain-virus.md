## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Depth First Search (DFS)** - Used to collect every cell of a connected infected region on the grid
- **Graph Traversal on Grids** - Treating a 2D grid as a graph where 4-directionally adjacent cells are connected
- **Hash Sets** - Counting the distinct healthy cells a region threatens while still counting every wall separately
- **Simulation** - Repeating the day and night steps exactly as the statement describes them

---

## 1. Simulation with DFS

### Intuition

The statement tells us exactly what happens each day, so we simulate it.

Each day we need to know, for every region, two different numbers. The number of **distinct healthy cells** it threatens decides which region is the most dangerous. The number of **walls** it needs counts every shared edge with a healthy cell, so a healthy cell bordered on several sides counts once for the threat and several times for the walls.

A DFS from every unvisited infected cell gives us the cells of each region. While we walk through it, every healthy neighbor goes into a set (the threatened cells) and increments a wall counter (one per edge).

After we pick the region with the largest set, we add its walls and mark its cells as `-1`. Cells with value `-1` are neither healthy nor infected, so no later DFS or spread touches them. Every other region then infects the cells in its set. When no region threatens any healthy cell, the process ends.

### Algorithm

1. Initialize `walls = 0`.
2. Repeat the following day until it stops:
    - Scan the grid. Starting a DFS at every infected cell not yet visited today, collect the region's cells, the set of healthy cells it threatens, and the number of walls it needs (one for each edge between a region cell and a healthy cell).
    - If there are no regions, or the region with the largest threatened set threatens nothing, stop.
    - Add the walls of that region to `walls` and mark its cells as `-1`.
    - For every other region, set all the cells in its threatened set to `1`.
3. Return `walls`.

::tabs-start

```python
class Solution:
    def containVirus(self, isInfected: List[List[int]]) -> int:
        ROWS, COLS = len(isInfected), len(isInfected[0])
        directions = [(1, 0), (-1, 0), (0, 1), (0, -1)]
        walls = 0

        while True:
            visit = set()
            regions, frontiers, needs = [], [], []

            for r in range(ROWS):
                for c in range(COLS):
                    if isInfected[r][c] != 1 or (r, c) in visit:
                        continue

                    region, frontier, need = [], set(), 0
                    visit.add((r, c))
                    stack = [(r, c)]

                    while stack:
                        cr, cc = stack.pop()
                        region.append((cr, cc))
                        for dr, dc in directions:
                            nr, nc = cr + dr, cc + dc
                            if not (0 <= nr < ROWS and 0 <= nc < COLS):
                                continue
                            if isInfected[nr][nc] == 0:
                                frontier.add((nr, nc))
                                need += 1
                            elif isInfected[nr][nc] == 1 and (nr, nc) not in visit:
                                visit.add((nr, nc))
                                stack.append((nr, nc))

                    regions.append(region)
                    frontiers.append(frontier)
                    needs.append(need)

            if not regions:
                break
            worst = max(range(len(regions)), key=lambda i: len(frontiers[i]))
            if not frontiers[worst]:
                break

            walls += needs[worst]
            for r, c in regions[worst]:
                isInfected[r][c] = -1
            for i, frontier in enumerate(frontiers):
                if i != worst:
                    for r, c in frontier:
                        isInfected[r][c] = 1

        return walls
```

```java
public class Solution {
    public int containVirus(int[][] isInfected) {
        int rows = isInfected.length, cols = isInfected[0].length;
        int[][] directions = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
        int walls = 0;

        while (true) {
            boolean[][] visit = new boolean[rows][cols];
            List<List<Integer>> regions = new ArrayList<>();
            List<Set<Integer>> frontiers = new ArrayList<>();
            List<Integer> needs = new ArrayList<>();

            for (int r = 0; r < rows; r++) {
                for (int c = 0; c < cols; c++) {
                    if (isInfected[r][c] != 1 || visit[r][c]) {
                        continue;
                    }

                    List<Integer> region = new ArrayList<>();
                    Set<Integer> frontier = new HashSet<>();
                    int need = 0;
                    visit[r][c] = true;
                    Deque<Integer> stack = new ArrayDeque<>();
                    stack.push(r * cols + c);

                    while (!stack.isEmpty()) {
                        int cell = stack.pop();
                        region.add(cell);
                        int cr = cell / cols, cc = cell % cols;
                        for (int[] d : directions) {
                            int nr = cr + d[0], nc = cc + d[1];
                            if (nr < 0 || nr >= rows || nc < 0 || nc >= cols) {
                                continue;
                            }
                            if (isInfected[nr][nc] == 0) {
                                frontier.add(nr * cols + nc);
                                need++;
                            } else if (isInfected[nr][nc] == 1 && !visit[nr][nc]) {
                                visit[nr][nc] = true;
                                stack.push(nr * cols + nc);
                            }
                        }
                    }

                    regions.add(region);
                    frontiers.add(frontier);
                    needs.add(need);
                }
            }

            if (regions.isEmpty()) {
                break;
            }
            int worst = 0;
            for (int i = 1; i < regions.size(); i++) {
                if (frontiers.get(i).size() > frontiers.get(worst).size()) {
                    worst = i;
                }
            }
            if (frontiers.get(worst).isEmpty()) {
                break;
            }

            walls += needs.get(worst);
            for (int cell : regions.get(worst)) {
                isInfected[cell / cols][cell % cols] = -1;
            }
            for (int i = 0; i < regions.size(); i++) {
                if (i == worst) {
                    continue;
                }
                for (int cell : frontiers.get(i)) {
                    isInfected[cell / cols][cell % cols] = 1;
                }
            }
        }

        return walls;
    }
}
```

```cpp
class Solution {
public:
    int containVirus(vector<vector<int>>& isInfected) {
        int rows = isInfected.size(), cols = isInfected[0].size();
        int directions[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
        int walls = 0;

        while (true) {
            vector<vector<bool>> visit(rows, vector<bool>(cols, false));
            vector<vector<int>> regions;
            vector<unordered_set<int>> frontiers;
            vector<int> needs;

            for (int r = 0; r < rows; r++) {
                for (int c = 0; c < cols; c++) {
                    if (isInfected[r][c] != 1 || visit[r][c]) {
                        continue;
                    }

                    vector<int> region;
                    unordered_set<int> frontier;
                    int need = 0;
                    visit[r][c] = true;
                    vector<int> stack = {r * cols + c};

                    while (!stack.empty()) {
                        int cell = stack.back();
                        stack.pop_back();
                        region.push_back(cell);
                        int cr = cell / cols, cc = cell % cols;
                        for (auto& d : directions) {
                            int nr = cr + d[0], nc = cc + d[1];
                            if (nr < 0 || nr >= rows || nc < 0 || nc >= cols) {
                                continue;
                            }
                            if (isInfected[nr][nc] == 0) {
                                frontier.insert(nr * cols + nc);
                                need++;
                            } else if (isInfected[nr][nc] == 1 && !visit[nr][nc]) {
                                visit[nr][nc] = true;
                                stack.push_back(nr * cols + nc);
                            }
                        }
                    }

                    regions.push_back(region);
                    frontiers.push_back(frontier);
                    needs.push_back(need);
                }
            }

            if (regions.empty()) {
                break;
            }
            int worst = 0;
            for (int i = 1; i < (int)regions.size(); i++) {
                if (frontiers[i].size() > frontiers[worst].size()) {
                    worst = i;
                }
            }
            if (frontiers[worst].empty()) {
                break;
            }

            walls += needs[worst];
            for (int cell : regions[worst]) {
                isInfected[cell / cols][cell % cols] = -1;
            }
            for (int i = 0; i < (int)regions.size(); i++) {
                if (i == worst) {
                    continue;
                }
                for (int cell : frontiers[i]) {
                    isInfected[cell / cols][cell % cols] = 1;
                }
            }
        }

        return walls;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} isInfected
     * @return {number}
     */
    containVirus(isInfected) {
        const rows = isInfected.length, cols = isInfected[0].length;
        const directions = [[1, 0], [-1, 0], [0, 1], [0, -1]];
        let walls = 0;

        while (true) {
            const visit = Array.from({ length: rows }, () => new Array(cols).fill(false));
            const regions = [], frontiers = [], needs = [];

            for (let r = 0; r < rows; r++) {
                for (let c = 0; c < cols; c++) {
                    if (isInfected[r][c] !== 1 || visit[r][c]) {
                        continue;
                    }

                    const region = [];
                    const frontier = new Set();
                    let need = 0;
                    visit[r][c] = true;
                    const stack = [r * cols + c];

                    while (stack.length) {
                        const cell = stack.pop();
                        region.push(cell);
                        const cr = Math.floor(cell / cols), cc = cell % cols;
                        for (const [dr, dc] of directions) {
                            const nr = cr + dr, nc = cc + dc;
                            if (nr < 0 || nr >= rows || nc < 0 || nc >= cols) {
                                continue;
                            }
                            if (isInfected[nr][nc] === 0) {
                                frontier.add(nr * cols + nc);
                                need++;
                            } else if (isInfected[nr][nc] === 1 && !visit[nr][nc]) {
                                visit[nr][nc] = true;
                                stack.push(nr * cols + nc);
                            }
                        }
                    }

                    regions.push(region);
                    frontiers.push(frontier);
                    needs.push(need);
                }
            }

            if (regions.length === 0) {
                break;
            }
            let worst = 0;
            for (let i = 1; i < regions.length; i++) {
                if (frontiers[i].size > frontiers[worst].size) {
                    worst = i;
                }
            }
            if (frontiers[worst].size === 0) {
                break;
            }

            walls += needs[worst];
            for (const cell of regions[worst]) {
                isInfected[Math.floor(cell / cols)][cell % cols] = -1;
            }
            for (let i = 0; i < regions.length; i++) {
                if (i === worst) {
                    continue;
                }
                for (const cell of frontiers[i]) {
                    isInfected[Math.floor(cell / cols)][cell % cols] = 1;
                }
            }
        }

        return walls;
    }
}
```

```csharp
public class Solution {
    public int ContainVirus(int[][] isInfected) {
        int rows = isInfected.Length, cols = isInfected[0].Length;
        int[][] directions = { new[] {1, 0}, new[] {-1, 0}, new[] {0, 1}, new[] {0, -1} };
        int walls = 0;

        while (true) {
            bool[,] visit = new bool[rows, cols];
            var regions = new List<List<int>>();
            var frontiers = new List<HashSet<int>>();
            var needs = new List<int>();

            for (int r = 0; r < rows; r++) {
                for (int c = 0; c < cols; c++) {
                    if (isInfected[r][c] != 1 || visit[r, c]) {
                        continue;
                    }

                    var region = new List<int>();
                    var frontier = new HashSet<int>();
                    int need = 0;
                    visit[r, c] = true;
                    var stack = new Stack<int>();
                    stack.Push(r * cols + c);

                    while (stack.Count > 0) {
                        int cell = stack.Pop();
                        region.Add(cell);
                        int cr = cell / cols, cc = cell % cols;
                        foreach (var d in directions) {
                            int nr = cr + d[0], nc = cc + d[1];
                            if (nr < 0 || nr >= rows || nc < 0 || nc >= cols) {
                                continue;
                            }
                            if (isInfected[nr][nc] == 0) {
                                frontier.Add(nr * cols + nc);
                                need++;
                            } else if (isInfected[nr][nc] == 1 && !visit[nr, nc]) {
                                visit[nr, nc] = true;
                                stack.Push(nr * cols + nc);
                            }
                        }
                    }

                    regions.Add(region);
                    frontiers.Add(frontier);
                    needs.Add(need);
                }
            }

            if (regions.Count == 0) {
                break;
            }
            int worst = 0;
            for (int i = 1; i < regions.Count; i++) {
                if (frontiers[i].Count > frontiers[worst].Count) {
                    worst = i;
                }
            }
            if (frontiers[worst].Count == 0) {
                break;
            }

            walls += needs[worst];
            foreach (int cell in regions[worst]) {
                isInfected[cell / cols][cell % cols] = -1;
            }
            for (int i = 0; i < regions.Count; i++) {
                if (i == worst) {
                    continue;
                }
                foreach (int cell in frontiers[i]) {
                    isInfected[cell / cols][cell % cols] = 1;
                }
            }
        }

        return walls;
    }
}
```

```go
func containVirus(isInfected [][]int) int {
    rows, cols := len(isInfected), len(isInfected[0])
    directions := [][2]int{{1, 0}, {-1, 0}, {0, 1}, {0, -1}}
    walls := 0

    for {
        visit := make([][]bool, rows)
        for r := range visit {
            visit[r] = make([]bool, cols)
        }
        regions := [][]int{}
        frontiers := []map[int]bool{}
        needs := []int{}

        for r := 0; r < rows; r++ {
            for c := 0; c < cols; c++ {
                if isInfected[r][c] != 1 || visit[r][c] {
                    continue
                }

                region := []int{}
                frontier := map[int]bool{}
                need := 0
                visit[r][c] = true
                stack := []int{r*cols + c}

                for len(stack) > 0 {
                    cell := stack[len(stack)-1]
                    stack = stack[:len(stack)-1]
                    region = append(region, cell)
                    cr, cc := cell/cols, cell%cols
                    for _, d := range directions {
                        nr, nc := cr+d[0], cc+d[1]
                        if nr < 0 || nr >= rows || nc < 0 || nc >= cols {
                            continue
                        }
                        if isInfected[nr][nc] == 0 {
                            frontier[nr*cols+nc] = true
                            need++
                        } else if isInfected[nr][nc] == 1 && !visit[nr][nc] {
                            visit[nr][nc] = true
                            stack = append(stack, nr*cols+nc)
                        }
                    }
                }

                regions = append(regions, region)
                frontiers = append(frontiers, frontier)
                needs = append(needs, need)
            }
        }

        if len(regions) == 0 {
            break
        }
        worst := 0
        for i := 1; i < len(regions); i++ {
            if len(frontiers[i]) > len(frontiers[worst]) {
                worst = i
            }
        }
        if len(frontiers[worst]) == 0 {
            break
        }

        walls += needs[worst]
        for _, cell := range regions[worst] {
            isInfected[cell/cols][cell%cols] = -1
        }
        for i := range regions {
            if i == worst {
                continue
            }
            for cell := range frontiers[i] {
                isInfected[cell/cols][cell%cols] = 1
            }
        }
    }

    return walls
}
```

```kotlin
class Solution {
    fun containVirus(isInfected: Array<IntArray>): Int {
        val rows = isInfected.size
        val cols = isInfected[0].size
        val directions = arrayOf(intArrayOf(1, 0), intArrayOf(-1, 0), intArrayOf(0, 1), intArrayOf(0, -1))
        var walls = 0

        while (true) {
            val visit = Array(rows) { BooleanArray(cols) }
            val regions = mutableListOf<List<Int>>()
            val frontiers = mutableListOf<Set<Int>>()
            val needs = mutableListOf<Int>()

            for (r in 0 until rows) {
                for (c in 0 until cols) {
                    if (isInfected[r][c] != 1 || visit[r][c]) {
                        continue
                    }

                    val region = mutableListOf<Int>()
                    val frontier = mutableSetOf<Int>()
                    var need = 0
                    visit[r][c] = true
                    val stack = ArrayDeque<Int>()
                    stack.addLast(r * cols + c)

                    while (stack.isNotEmpty()) {
                        val cell = stack.removeLast()
                        region.add(cell)
                        val cr = cell / cols
                        val cc = cell % cols
                        for (d in directions) {
                            val nr = cr + d[0]
                            val nc = cc + d[1]
                            if (nr < 0 || nr >= rows || nc < 0 || nc >= cols) {
                                continue
                            }
                            if (isInfected[nr][nc] == 0) {
                                frontier.add(nr * cols + nc)
                                need++
                            } else if (isInfected[nr][nc] == 1 && !visit[nr][nc]) {
                                visit[nr][nc] = true
                                stack.addLast(nr * cols + nc)
                            }
                        }
                    }

                    regions.add(region)
                    frontiers.add(frontier)
                    needs.add(need)
                }
            }

            if (regions.isEmpty()) {
                break
            }
            var worst = 0
            for (i in 1 until regions.size) {
                if (frontiers[i].size > frontiers[worst].size) {
                    worst = i
                }
            }
            if (frontiers[worst].isEmpty()) {
                break
            }

            walls += needs[worst]
            for (cell in regions[worst]) {
                isInfected[cell / cols][cell % cols] = -1
            }
            for (i in regions.indices) {
                if (i == worst) {
                    continue
                }
                for (cell in frontiers[i]) {
                    isInfected[cell / cols][cell % cols] = 1
                }
            }
        }

        return walls
    }
}
```

```swift
class Solution {
    func containVirus(_ isInfected: [[Int]]) -> Int {
        var grid = isInfected
        let rows = grid.count
        let cols = grid[0].count
        let directions = [(1, 0), (-1, 0), (0, 1), (0, -1)]
        var walls = 0

        while true {
            var visit = Array(repeating: Array(repeating: false, count: cols), count: rows)
            var regions = [[Int]]()
            var frontiers = [Set<Int>]()
            var needs = [Int]()

            for r in 0..<rows {
                for c in 0..<cols {
                    if grid[r][c] != 1 || visit[r][c] {
                        continue
                    }

                    var region = [Int]()
                    var frontier = Set<Int>()
                    var need = 0
                    visit[r][c] = true
                    var stack = [r * cols + c]

                    while let cell = stack.popLast() {
                        region.append(cell)
                        let cr = cell / cols
                        let cc = cell % cols
                        for (dr, dc) in directions {
                            let nr = cr + dr
                            let nc = cc + dc
                            if nr < 0 || nr >= rows || nc < 0 || nc >= cols {
                                continue
                            }
                            if grid[nr][nc] == 0 {
                                frontier.insert(nr * cols + nc)
                                need += 1
                            } else if grid[nr][nc] == 1 && !visit[nr][nc] {
                                visit[nr][nc] = true
                                stack.append(nr * cols + nc)
                            }
                        }
                    }

                    regions.append(region)
                    frontiers.append(frontier)
                    needs.append(need)
                }
            }

            if regions.isEmpty {
                break
            }
            var worst = 0
            for i in 1..<regions.count where frontiers[i].count > frontiers[worst].count {
                worst = i
            }
            if frontiers[worst].isEmpty {
                break
            }

            walls += needs[worst]
            for cell in regions[worst] {
                grid[cell / cols][cell % cols] = -1
            }
            for i in 0..<regions.count where i != worst {
                for cell in frontiers[i] {
                    grid[cell / cols][cell % cols] = 1
                }
            }
        }

        return walls
    }
}
```

```rust
use std::collections::HashSet;

impl Solution {
    pub fn contain_virus(mut is_infected: Vec<Vec<i32>>) -> i32 {
        let rows = is_infected.len();
        let cols = is_infected[0].len();
        let directions = [(1, 0), (-1, 0), (0, 1), (0, -1)];
        let mut walls = 0;

        loop {
            let mut visit = vec![vec![false; cols]; rows];
            let mut regions: Vec<Vec<usize>> = Vec::new();
            let mut frontiers: Vec<HashSet<usize>> = Vec::new();
            let mut needs: Vec<i32> = Vec::new();

            for r in 0..rows {
                for c in 0..cols {
                    if is_infected[r][c] != 1 || visit[r][c] {
                        continue;
                    }

                    let mut region = Vec::new();
                    let mut frontier = HashSet::new();
                    let mut need = 0;
                    visit[r][c] = true;
                    let mut stack = vec![r * cols + c];

                    while let Some(cell) = stack.pop() {
                        region.push(cell);
                        let cr = (cell / cols) as i32;
                        let cc = (cell % cols) as i32;
                        for (dr, dc) in directions {
                            let nr = cr + dr;
                            let nc = cc + dc;
                            if nr < 0 || nr >= rows as i32 || nc < 0 || nc >= cols as i32 {
                                continue;
                            }
                            let (nr, nc) = (nr as usize, nc as usize);
                            if is_infected[nr][nc] == 0 {
                                frontier.insert(nr * cols + nc);
                                need += 1;
                            } else if is_infected[nr][nc] == 1 && !visit[nr][nc] {
                                visit[nr][nc] = true;
                                stack.push(nr * cols + nc);
                            }
                        }
                    }

                    regions.push(region);
                    frontiers.push(frontier);
                    needs.push(need);
                }
            }

            if regions.is_empty() {
                break;
            }
            let mut worst = 0;
            for i in 1..regions.len() {
                if frontiers[i].len() > frontiers[worst].len() {
                    worst = i;
                }
            }
            if frontiers[worst].is_empty() {
                break;
            }

            walls += needs[worst];
            for &cell in &regions[worst] {
                is_infected[cell / cols][cell % cols] = -1;
            }
            for i in 0..regions.len() {
                if i == worst {
                    continue;
                }
                for &cell in &frontiers[i] {
                    is_infected[cell / cols][cell % cols] = 1;
                }
            }
        }

        walls
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} isInfected
     * @return {number}
     */
    containVirus(isInfected: number[][]): number {
        const rows = isInfected.length, cols = isInfected[0].length;
        const directions = [[1, 0], [-1, 0], [0, 1], [0, -1]];
        let walls = 0;

        while (true) {
            const visit: boolean[][] = Array.from({ length: rows }, () => new Array(cols).fill(false));
            const regions: number[][] = [];
            const frontiers: Set<number>[] = [];
            const needs: number[] = [];

            for (let r = 0; r < rows; r++) {
                for (let c = 0; c < cols; c++) {
                    if (isInfected[r][c] !== 1 || visit[r][c]) {
                        continue;
                    }

                    const region: number[] = [];
                    const frontier = new Set<number>();
                    let need = 0;
                    visit[r][c] = true;
                    const stack: number[] = [r * cols + c];

                    while (stack.length) {
                        const cell = stack.pop()!;
                        region.push(cell);
                        const cr = Math.floor(cell / cols), cc = cell % cols;
                        for (const [dr, dc] of directions) {
                            const nr = cr + dr, nc = cc + dc;
                            if (nr < 0 || nr >= rows || nc < 0 || nc >= cols) {
                                continue;
                            }
                            if (isInfected[nr][nc] === 0) {
                                frontier.add(nr * cols + nc);
                                need++;
                            } else if (isInfected[nr][nc] === 1 && !visit[nr][nc]) {
                                visit[nr][nc] = true;
                                stack.push(nr * cols + nc);
                            }
                        }
                    }

                    regions.push(region);
                    frontiers.push(frontier);
                    needs.push(need);
                }
            }

            if (regions.length === 0) {
                break;
            }
            let worst = 0;
            for (let i = 1; i < regions.length; i++) {
                if (frontiers[i].size > frontiers[worst].size) {
                    worst = i;
                }
            }
            if (frontiers[worst].size === 0) {
                break;
            }

            walls += needs[worst];
            for (const cell of regions[worst]) {
                isInfected[Math.floor(cell / cols)][cell % cols] = -1;
            }
            for (let i = 0; i < regions.length; i++) {
                if (i === worst) {
                    continue;
                }
                for (const cell of frontiers[i]) {
                    isInfected[Math.floor(cell / cols)][cell % cols] = 1;
                }
            }
        }

        return walls;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O((m * n)^2)$
- Space complexity: $O(m * n)$

> Where $m$ is the number of rows and $n$ is the number of columns of `isInfected`.

---

## Common Pitfalls

### Counting Walls Instead of Threatened Cells to Pick the Region

The region to quarantine is the one that threatens the most **distinct** healthy cells, not the one that needs the most walls. A region that surrounds a single healthy cell on four sides needs four walls but only threatens one cell. Keep a set of threatened cells for choosing the region and a separate counter that increases once per edge for the answer.

### Counting a Shared Healthy Cell Only Once for Walls

Adding a threatened cell to a set is not enough to count walls, because a healthy cell that touches the region on several sides needs a wall on each of them. Increment the wall counter every time a region cell sees a healthy neighbor, even when that neighbor is already in the set.

### Letting Quarantined Regions Spread or Be Counted Again

Once a region is walled off, its cells must stop being treated as infected. If they stay `1`, the next day's scan finds them again, counts their walls a second time and lets them spread. Marking them with a third value such as `-1` removes them from every later scan and also keeps them from being infected again.

### Spreading Before Choosing the Region

All regions must be measured on the same grid state. If the other regions infect their threatened cells while you are still scanning, regions merge and the threatened sets change before you can pick the worst one. Finish scanning, choose and quarantine one region, and only then spread the others.
