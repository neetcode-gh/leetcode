## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Hash Maps** - Storing referenced cell multiplicities for each formula cell
- **Directed Acyclic Graphs (DAGs)** - Modeling cell-to-cell formula dependencies with no cycles
- **Depth-First Search & Memoization** - Evaluating recursive formula dependencies without recomputing shared subproblems
- **Topological Sort** - Propagating value updates through dependent cells in valid dependency order

---

## 1. Lazy Evaluation (DFS with Memoization)

### Intuition

Each cell in the spreadsheet holds either a plain integer value or a sum formula referencing other cells. Because a single cell can be included multiple times across `numbers` (for example, `["A1", "A1:B2"]` counts `A1` twice), we parse each formula into a frequency map `{cellId -> count}` where `cellId = r * cols + c` uniquely identifies a 0-indexed cell `(r, c)`.

In a lazy (pull-based) design, `set` simply stores the raw value and clears any existing formula at that cell in $O(1)$ time, without touching any dependent cells. Whenever `get` (or `sum`) needs a cell's value, we recursively evaluate its formula dependencies. Since the problem guarantees no circular references, the dependency graph is a DAG; adding a local memoization table per `get` call prevents exponential blowup on diamond-shaped dependency chains (where multiple paths lead to the same ancestor cell).

### Algorithm

1. Represent the sheet of dimensions `rows = height` and `cols = width - 'A' + 1` using:
   - `vals`: an array of size `rows * cols` initialized to `0`.
   - `formulas`: an array of size `rows * cols` where each entry is either empty (plain value) or a map from referenced `cellId` to its multiplicity.
2. **`set(row, column, val)`**:
   - Compute `id = (row - 1) * cols + (column - 'A')`.
   - Clear `formulas[id]` and set `vals[id] = val`.
3. **`get(row, column)`**:
   - Allocate a local memo table and call `eval(id, memo)`:
     - If `id` is already in `memo`, return its cached value.
     - If `formulas[id]` is empty, return `vals[id]`.
     - Otherwise, sum `eval(depId, memo) * count` over all `(depId, count)` in `formulas[id]`, store the result in `memo[id]`, and return it.
4. **`sum(row, column, numbers)`**:
   - Parse every string in `numbers` (either `"ColRow"` or `"ColRow1:ColRow2"`) into a frequency map `cells`.
   - Assign `formulas[id] = cells` and return `get(row, column)`.

::tabs-start

```python
class Excel:

    def __init__(self, height: int, width: str):
        self.rows = height
        self.cols = ord(width) - ord('A') + 1
        total = self.rows * self.cols
        self.vals = [0] * total
        self.formulas = [None] * total

    def _cell_id(self, row: int, column: str) -> int:
        return (row - 1) * self.cols + (ord(column) - ord('A'))

    def _parse(self, numbers: List[str]) -> dict:
        cells = {}
        for item in numbers:
            if ':' not in item:
                cid = self._cell_id(int(item[1:]), item[0])
                cells[cid] = cells.get(cid, 0) + 1
            else:
                left, right = item.split(':')
                r1, r2 = int(left[1:]), int(right[1:])
                c1, c2 = ord(left[0]) - ord('A'), ord(right[0]) - ord('A')
                for r in range(r1, r2 + 1):
                    for c in range(c1, c2 + 1):
                        cid = (r - 1) * self.cols + c
                        cells[cid] = cells.get(cid, 0) + 1
        return cells

    def _eval(self, cid: int, memo: dict) -> int:
        if cid in memo:
            return memo[cid]
        if self.formulas[cid] is None:
            return self.vals[cid]
        total = 0
        for dep, count in self.formulas[cid].items():
            total += self._eval(dep, memo) * count
        memo[cid] = total
        return total

    def set(self, row: int, column: str, val: int) -> None:
        cid = self._cell_id(row, column)
        self.formulas[cid] = None
        self.vals[cid] = val

    def get(self, row: int, column: str) -> int:
        return self._eval(self._cell_id(row, column), {})

    def sum(self, row: int, column: str, numbers: List[str]) -> int:
        cid = self._cell_id(row, column)
        self.formulas[cid] = self._parse(numbers)
        return self.get(row, column)
```

```java
class Excel {
    private final int cols;
    private final int[] vals;
    private final List<Map<Integer, Integer>> formulas;

    public Excel(int height, char width) {
        this.cols = width - 'A' + 1;
        int total = height * this.cols;
        this.vals = new int[total];
        this.formulas = new ArrayList<>(total);
        for (int i = 0; i < total; i++) {
            this.formulas.add(null);
        }
    }

    private int cellId(int row, char column) {
        return (row - 1) * cols + (column - 'A');
    }

    private Map<Integer, Integer> parse(String[] numbers) {
        Map<Integer, Integer> cells = new HashMap<>();
        for (String item : numbers) {
            int colon = item.indexOf(':');
            if (colon < 0) {
                int id = cellId(Integer.parseInt(item.substring(1)), item.charAt(0));
                cells.put(id, cells.getOrDefault(id, 0) + 1);
            } else {
                String left = item.substring(0, colon);
                String right = item.substring(colon + 1);
                int r1 = Integer.parseInt(left.substring(1));
                int r2 = Integer.parseInt(right.substring(1));
                int c1 = left.charAt(0) - 'A';
                int c2 = right.charAt(0) - 'A';
                for (int r = r1; r <= r2; r++) {
                    for (int c = c1; c <= c2; c++) {
                        int id = (r - 1) * cols + c;
                        cells.put(id, cells.getOrDefault(id, 0) + 1);
                    }
                }
            }
        }
        return cells;
    }

    private int eval(int id, Map<Integer, Integer> memo) {
        if (memo.containsKey(id)) return memo.get(id);
        Map<Integer, Integer> f = formulas.get(id);
        if (f == null) return vals[id];
        int total = 0;
        for (Map.Entry<Integer, Integer> entry : f.entrySet()) {
            total += eval(entry.getKey(), memo) * entry.getValue();
        }
        memo.put(id, total);
        return total;
    }

    public void set(int row, char column, int val) {
        int id = cellId(row, column);
        formulas.set(id, null);
        vals[id] = val;
    }

    public int get(int row, char column) {
        return eval(cellId(row, column), new HashMap<>());
    }

    public int sum(int row, char column, String[] numbers) {
        int id = cellId(row, column);
        formulas.set(id, parse(numbers));
        return get(row, column);
    }
}
```

```cpp
class Excel {
private:
    int cols;
    vector<int> vals;
    vector<unordered_map<int, int>> formulas;
    vector<bool> hasFormula;

    int cellId(int row, char column) const {
        return (row - 1) * cols + (column - 'A');
    }

    unordered_map<int, int> parse(const vector<string>& numbers) const {
        unordered_map<int, int> cells;
        for (const string& item : numbers) {
            size_t colon = item.find(':');
            if (colon == string::npos) {
                int id = cellId(stoi(item.substr(1)), item[0]);
                cells[id]++;
            } else {
                string left = item.substr(0, colon);
                string right = item.substr(colon + 1);
                int r1 = stoi(left.substr(1));
                int r2 = stoi(right.substr(1));
                int c1 = left[0] - 'A';
                int c2 = right[0] - 'A';
                for (int r = r1; r <= r2; r++) {
                    for (int c = c1; c <= c2; c++) {
                        cells[(r - 1) * cols + c]++;
                    }
                }
            }
        }
        return cells;
    }

    int eval(int id, unordered_map<int, int>& memo) const {
        auto it = memo.find(id);
        if (it != memo.end()) return it->second;
        if (!hasFormula[id]) return vals[id];
        int total = 0;
        for (const auto& [dep, count] : formulas[id]) {
            total += eval(dep, memo) * count;
        }
        return memo[id] = total;
    }

public:
    Excel(int height, char width) {
        cols = width - 'A' + 1;
        int total = height * cols;
        vals.assign(total, 0);
        formulas.resize(total);
        hasFormula.assign(total, false);
    }

    void set(int row, char column, int val) {
        int id = cellId(row, column);
        formulas[id].clear();
        hasFormula[id] = false;
        vals[id] = val;
    }

    int get(int row, char column) {
        unordered_map<int, int> memo;
        return eval(cellId(row, column), memo);
    }

    int sum(int row, char column, vector<string> numbers) {
        int id = cellId(row, column);
        formulas[id] = parse(numbers);
        hasFormula[id] = true;
        return get(row, column);
    }
};
```

```javascript
class Excel {
    /**
     * @param {number} height
     * @param {character} width
     */
    constructor(height, width) {
        this.cols = width.charCodeAt(0) - 65 + 1;
        const total = height * this.cols;
        this.vals = new Array(total).fill(0);
        this.formulas = new Array(total).fill(null);
    }

    cellId(row, column) {
        return (row - 1) * this.cols + (column.charCodeAt(0) - 65);
    }

    parse(numbers) {
        const cells = new Map();
        for (const item of numbers) {
            const colon = item.indexOf(':');
            if (colon === -1) {
                const id = this.cellId(parseInt(item.slice(1), 10), item[0]);
                cells.set(id, (cells.get(id) || 0) + 1);
            } else {
                const left = item.slice(0, colon);
                const right = item.slice(colon + 1);
                const r1 = parseInt(left.slice(1), 10);
                const r2 = parseInt(right.slice(1), 10);
                const c1 = left.charCodeAt(0) - 65;
                const c2 = right.charCodeAt(0) - 65;
                for (let r = r1; r <= r2; r++) {
                    for (let c = c1; c <= c2; c++) {
                        const id = (r - 1) * this.cols + c;
                        cells.set(id, (cells.get(id) || 0) + 1);
                    }
                }
            }
        }
        return cells;
    }

    evalCell(id, memo) {
        if (memo.has(id)) return memo.get(id);
        const f = this.formulas[id];
        if (f === null) return this.vals[id];
        let total = 0;
        for (const [dep, count] of f) {
            total += this.evalCell(dep, memo) * count;
        }
        memo.set(id, total);
        return total;
    }

    /**
     * @param {number} row
     * @param {character} column
     * @param {number} val
     * @return {void}
     */
    set(row, column, val) {
        const id = this.cellId(row, column);
        this.formulas[id] = null;
        this.vals[id] = val;
    }

    /**
     * @param {number} row
     * @param {character} column
     * @return {number}
     */
    get(row, column) {
        return this.evalCell(this.cellId(row, column), new Map());
    }

    /**
     * @param {number} row
     * @param {character} column
     * @param {string[]} numbers
     * @return {number}
     */
    sum(row, column, numbers) {
        const id = this.cellId(row, column);
        this.formulas[id] = this.parse(numbers);
        return this.get(row, column);
    }
}
```

```csharp
public class Excel {
    private readonly int cols;
    private readonly int[] vals;
    private readonly Dictionary<int, int>[] formulas;

    public Excel(int height, char width) {
        cols = width - 'A' + 1;
        int total = height * cols;
        vals = new int[total];
        formulas = new Dictionary<int, int>[total];
    }

    private int CellId(int row, char column) {
        return (row - 1) * cols + (column - 'A');
    }

    private Dictionary<int, int> Parse(string[] numbers) {
        var cells = new Dictionary<int, int>();
        foreach (string item in numbers) {
            int colon = item.IndexOf(':');
            if (colon < 0) {
                int id = CellId(int.Parse(item.Substring(1)), item[0]);
                cells.TryGetValue(id, out int cur);
                cells[id] = cur + 1;
            } else {
                string left = item.Substring(0, colon);
                string right = item.Substring(colon + 1);
                int r1 = int.Parse(left.Substring(1));
                int r2 = int.Parse(right.Substring(1));
                int c1 = left[0] - 'A';
                int c2 = right[0] - 'A';
                for (int r = r1; r <= r2; r++) {
                    for (int c = c1; c <= c2; c++) {
                        int id = (r - 1) * cols + c;
                        cells.TryGetValue(id, out int cur);
                        cells[id] = cur + 1;
                    }
                }
            }
        }
        return cells;
    }

    private int Eval(int id, Dictionary<int, int> memo) {
        if (memo.TryGetValue(id, out int cached)) return cached;
        if (formulas[id] == null) return vals[id];
        int total = 0;
        foreach (var kv in formulas[id]) {
            total += Eval(kv.Key, memo) * kv.Value;
        }
        memo[id] = total;
        return total;
    }

    public void Set(int row, char column, int val) {
        int id = CellId(row, column);
        formulas[id] = null;
        vals[id] = val;
    }

    public int Get(int row, char column) {
        return Eval(CellId(row, column), new Dictionary<int, int>());
    }

    public int Sum(int row, char column, string[] numbers) {
        int id = CellId(row, column);
        formulas[id] = Parse(numbers);
        return Get(row, column);
    }
}
```

```go
type Excel struct {
    cols     int
    vals     []int
    formulas []map[int]int
}

func Constructor(height int, width byte) Excel {
    cols := int(width-'A') + 1
    total := height * cols
    return Excel{
        cols:     cols,
        vals:     make([]int, total),
        formulas: make([]map[int]int, total),
    }
}

func (this *Excel) cellId(row int, column byte) int {
    return (row-1)*this.cols + int(column-'A')
}

func (this *Excel) parse(numbers []string) map[int]int {
    cells := make(map[int]int)
    for _, item := range numbers {
        colon := strings.IndexByte(item, ':')
        if colon < 0 {
            r, _ := strconv.Atoi(item[1:])
            id := this.cellId(r, item[0])
            cells[id]++
        } else {
            left, right := item[:colon], item[colon+1:]
            r1, _ := strconv.Atoi(left[1:])
            r2, _ := strconv.Atoi(right[1:])
            c1, c2 := int(left[0]-'A'), int(right[0]-'A')
            for r := r1; r <= r2; r++ {
                for c := c1; c <= c2; c++ {
                    cells[(r-1)*this.cols+c]++
                }
            }
        }
    }
    return cells
}

func (this *Excel) eval(id int, memo map[int]int) int {
    if v, ok := memo[id]; ok {
        return v
    }
    if this.formulas[id] == nil {
        return this.vals[id]
    }
    total := 0
    for dep, count := range this.formulas[id] {
        total += this.eval(dep, memo) * count
    }
    memo[id] = total
    return total
}

func (this *Excel) Set(row int, column byte, val int) {
    id := this.cellId(row, column)
    this.formulas[id] = nil
    this.vals[id] = val
}

func (this *Excel) Get(row int, column byte) int {
    return this.eval(this.cellId(row, column), make(map[int]int))
}

func (this *Excel) Sum(row int, column byte, numbers []string) int {
    id := this.cellId(row, column)
    this.formulas[id] = this.parse(numbers)
    return this.Get(row, column)
}
```

```kotlin
class Excel(height: Int, width: Char) {
    private val cols = width - 'A' + 1
    private val vals = IntArray(height * cols)
    private val formulas = arrayOfNulls<Map<Int, Int>>(height * cols)

    private fun cellId(row: Int, column: Char): Int {
        return (row - 1) * cols + (column - 'A')
    }

    private fun parse(numbers: Array<String>): Map<Int, Int> {
        val cells = HashMap<Int, Int>()
        for (item in numbers) {
            val colon = item.indexOf(':')
            if (colon < 0) {
                val id = cellId(item.substring(1).toInt(), item[0])
                cells[id] = (cells[id] ?: 0) + 1
            } else {
                val left = item.substring(0, colon)
                val right = item.substring(colon + 1)
                val r1 = left.substring(1).toInt()
                val r2 = right.substring(1).toInt()
                val c1 = left[0] - 'A'
                val c2 = right[0] - 'A'
                for (r in r1..r2) {
                    for (c in c1..c2) {
                        val id = (r - 1) * cols + c
                        cells[id] = (cells[id] ?: 0) + 1
                    }
                }
            }
        }
        return cells
    }

    private fun eval(id: Int, memo: MutableMap<Int, Int>): Int {
        memo[id]?.let { return it }
        val f = formulas[id] ?: return vals[id]
        var total = 0
        for ((dep, count) in f) {
            total += eval(dep, memo) * count
        }
        memo[id] = total
        return total
    }

    fun set(row: Int, column: Char, value: Int) {
        val id = cellId(row, column)
        formulas[id] = null
        vals[id] = value
    }

    fun get(row: Int, column: Char): Int {
        return eval(cellId(row, column), HashMap())
    }

    fun sum(row: Int, column: Char, numbers: Array<String>): Int {
        val id = cellId(row, column)
        formulas[id] = parse(numbers)
        return get(row, column)
    }
}
```

```swift
class Excel {
    private let cols: Int
    private var vals: [Int]
    private var formulas: [[Int: Int]?]

    init(_ height: Int, _ width: Character) {
        self.cols = Int(width.asciiValue! - 65) + 1
        let total = height * self.cols
        self.vals = Array(repeating: 0, count: total)
        self.formulas = Array(repeating: nil, count: total)
    }

    private func cellId(_ row: Int, _ column: Character) -> Int {
        return (row - 1) * cols + Int(column.asciiValue! - 65)
    }

    private func parse(_ numbers: [String]) -> [Int: Int] {
        var cells: [Int: Int] = [:]
        for item in numbers {
            if let colon = item.firstIndex(of: ":") {
                let left = String(item[..<colon])
                let right = String(item[item.index(after: colon)...])
                let r1 = Int(left.dropFirst())!
                let r2 = Int(right.dropFirst())!
                let c1 = Int(left.first!.asciiValue! - 65)
                let c2 = Int(right.first!.asciiValue! - 65)
                for r in r1...r2 {
                    for c in c1...c2 {
                        let id = (r - 1) * cols + c
                        cells[id, default: 0] += 1
                    }
                }
            } else {
                let id = cellId(Int(item.dropFirst())!, item.first!)
                cells[id, default: 0] += 1
            }
        }
        return cells
    }

    private func eval(_ id: Int, _ memo: inout [Int: Int]) -> Int {
        if let cached = memo[id] { return cached }
        guard let f = formulas[id] else { return vals[id] }
        var total = 0
        for (dep, count) in f {
            total += eval(dep, &memo) * count
        }
        memo[id] = total
        return total
    }

    func set(_ row: Int, _ column: Character, _ val: Int) {
        let id = cellId(row, column)
        formulas[id] = nil
        vals[id] = val
    }

    func get(_ row: Int, _ column: Character) -> Int {
        var memo: [Int: Int] = [:]
        return eval(cellId(row, column), &memo)
    }

    func sum(_ row: Int, _ column: Character, _ numbers: [String]) -> Int {
        let id = cellId(row, column)
        formulas[id] = parse(numbers)
        return get(row, column)
    }
}
```

```rust
use std::collections::HashMap;

struct Excel {
    cols: usize,
    vals: Vec<i32>,
    formulas: Vec<Option<HashMap<usize, i32>>>,
}

impl Excel {
    pub fn new(height: i32, width: char) -> Self {
        let cols = (width as u8 - b'A' + 1) as usize;
        let total = height as usize * cols;
        Excel {
            cols,
            vals: vec![0; total],
            formulas: vec![None; total],
        }
    }

    fn cell_id(&self, row: i32, column: char) -> usize {
        (row - 1) as usize * self.cols + (column as u8 - b'A') as usize
    }

    fn parse(&self, numbers: &[String]) -> HashMap<usize, i32> {
        let mut cells = HashMap::new();
        for item in numbers {
            if let Some((left, right)) = item.split_once(':') {
                let r1: usize = left[1..].parse().unwrap();
                let r2: usize = right[1..].parse().unwrap();
                let c1 = (left.as_bytes()[0] - b'A') as usize;
                let c2 = (right.as_bytes()[0] - b'A') as usize;
                for r in r1..=r2 {
                    for c in c1..=c2 {
                        *cells.entry((r - 1) * self.cols + c).or_insert(0) += 1;
                    }
                }
            } else {
                let r: i32 = item[1..].parse().unwrap();
                let c = item.as_bytes()[0] as char;
                *cells.entry(self.cell_id(r, c)).or_insert(0) += 1;
            }
        }
        cells
    }

    fn eval(&self, id: usize, memo: &mut HashMap<usize, i32>) -> i32 {
        if let Some(&cached) = memo.get(&id) {
            return cached;
        }
        let Some(ref f) = self.formulas[id] else {
            return self.vals[id];
        };
        let mut total = 0;
        for (&dep, &count) in f {
            total += self.eval(dep, memo) * count;
        }
        memo.insert(id, total);
        total
    }

    pub fn set(&mut self, row: i32, column: char, val: i32) {
        let id = self.cell_id(row, column);
        self.formulas[id] = None;
        self.vals[id] = val;
    }

    pub fn get(&self, row: i32, column: char) -> i32 {
        let mut memo = HashMap::new();
        self.eval(self.cell_id(row, column), &mut memo)
    }

    pub fn sum(&mut self, row: i32, column: char, numbers: Vec<String>) -> i32 {
        let id = self.cell_id(row, column);
        self.formulas[id] = Some(self.parse(&numbers));
        self.get(row, column)
    }
}
```

```typescript
class Excel {
    private cols: number;
    private vals: number[];
    private formulas: (Map<number, number> | null)[];

    /**
     * @param {number} height
     * @param {string} width
     */
    constructor(height: number, width: string) {
        this.cols = width.charCodeAt(0) - 65 + 1;
        const total = height * this.cols;
        this.vals = new Array(total).fill(0);
        this.formulas = new Array(total).fill(null);
    }

    private cellId(row: number, column: string): number {
        return (row - 1) * this.cols + (column.charCodeAt(0) - 65);
    }

    private parse(numbers: string[]): Map<number, number> {
        const cells = new Map<number, number>();
        for (const item of numbers) {
            const colon = item.indexOf(':');
            if (colon === -1) {
                const id = this.cellId(parseInt(item.slice(1), 10), item[0]);
                cells.set(id, (cells.get(id) || 0) + 1);
            } else {
                const left = item.slice(0, colon);
                const right = item.slice(colon + 1);
                const r1 = parseInt(left.slice(1), 10);
                const r2 = parseInt(right.slice(1), 10);
                const c1 = left.charCodeAt(0) - 65;
                const c2 = right.charCodeAt(0) - 65;
                for (let r = r1; r <= r2; r++) {
                    for (let c = c1; c <= c2; c++) {
                        const id = (r - 1) * this.cols + c;
                        cells.set(id, (cells.get(id) || 0) + 1);
                    }
                }
            }
        }
        return cells;
    }

    private evalCell(id: number, memo: Map<number, number>): number {
        if (memo.has(id)) return memo.get(id)!;
        const f = this.formulas[id];
        if (f === null) return this.vals[id];
        let total = 0;
        for (const [dep, count] of f) {
            total += this.evalCell(dep, memo) * count;
        }
        memo.set(id, total);
        return total;
    }

    /**
     * @param {number} row
     * @param {string} column
     * @param {number} val
     * @return {void}
     */
    set(row: number, column: string, val: number): void {
        const id = this.cellId(row, column);
        this.formulas[id] = null;
        this.vals[id] = val;
    }

    /**
     * @param {number} row
     * @param {string} column
     * @return {number}
     */
    get(row: number, column: string): number {
        return this.evalCell(this.cellId(row, column), new Map());
    }

    /**
     * @param {number} row
     * @param {string} column
     * @param {string[]} numbers
     * @return {number}
     */
    sum(row: number, column: string, numbers: string[]): number {
        const id = this.cellId(row, column);
        this.formulas[id] = this.parse(numbers);
        return this.get(row, column);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity:
    - `Excel`: $O(H \cdot W)$
    - `set`: $O(1)$
    - `get`: $O(V + E)$
    - `sum`: $O(K \cdot H \cdot W + V + E)$
- Space complexity: $O(H \cdot W + E)$

> Where $H$ is `height`, $W$ is the number of columns (`width - 'A' + 1`), $K$ is `numbers.length`, $V \le H \cdot W$ is the number of cells, and $E$ is the total number of dependency entries across all active formulas.

---

## 2. Eager Propagation (Topological Sort)

### Intuition

If `get` is called far more frequently than `set` or `sum`, we can keep every cell's cached value up to date at all times so `get` runs in $O(1)$.

When a cell `u` is updated by `set` or `sum`, every cell that directly or transitively depends on `u` must be recomputed. Crucially, if cell `C` depends on both `A` and `B`, and `B` depends on `A`, we must recalculate `B` before recalculating `C`. Running a DFS post-order traversal from `u` over downstream dependents (with a `visited` array so each dependent is processed once) produces the reverse topological order; iterating through that list in reverse updates every dependent cell after all of its inputs are already fresh.

### Algorithm

1. Maintain `vals` (current integer value of every cell) and `formulas` (frequency map of dependencies for formula cells, or empty/`null` for plain cells).
2. **`get(row, column)`**:
   - Return `vals[cellId(row, column)]` in $O(1)$ time.
3. **`propagate(startId)`**:
   - Run DFS starting at `startId` with a `visited` array: for each unvisited cell `v` whose formula contains the current cell `u`, recurse on `v`, then append `u` to `order`.
   - Iterate `order` in reverse (skipping `startId`): for each cell `v` that has a formula, recompute `vals[v]` as the weighted sum of `vals[dep] * count`.
4. **`set(row, column, val)`**:
   - Clear `formulas[id]`, set `vals[id] = val`, and call `propagate(id)`.
5. **`sum(row, column, numbers)`**:
   - Parse `numbers` into `cells`, set `formulas[id] = cells`, compute `vals[id]` directly from current `vals`, call `propagate(id)`, and return `vals[id]`.

::tabs-start

```python
class Excel:

    def __init__(self, height: int, width: str):
        self.cols = ord(width) - ord('A') + 1
        total = height * self.cols
        self.vals = [0] * total
        self.formulas = [None] * total

    def _cell_id(self, row: int, column: str) -> int:
        return (row - 1) * self.cols + (ord(column) - ord('A'))

    def _parse(self, numbers: List[str]) -> dict:
        cells = {}
        for item in numbers:
            if ':' not in item:
                cid = self._cell_id(int(item[1:]), item[0])
                cells[cid] = cells.get(cid, 0) + 1
            else:
                left, right = item.split(':')
                r1, r2 = int(left[1:]), int(right[1:])
                c1, c2 = ord(left[0]) - ord('A'), ord(right[0]) - ord('A')
                for r in range(r1, r2 + 1):
                    for c in range(c1, c2 + 1):
                        cid = (r - 1) * self.cols + c
                        cells[cid] = cells.get(cid, 0) + 1
        return cells

    def _recompute(self, cid: int) -> int:
        total = 0
        for dep, count in self.formulas[cid].items():
            total += self.vals[dep] * count
        self.vals[cid] = total
        return total

    def _propagate(self, start_id: int) -> None:
        n = len(self.vals)
        visited = [False] * n
        order = []

        def dfs(u: int) -> None:
            visited[u] = True
            for v in range(n):
                if not visited[v] and self.formulas[v] is not None and u in self.formulas[v]:
                    dfs(v)
            order.append(u)

        dfs(start_id)
        for u in reversed(order[:-1]):
            if self.formulas[u] is not None:
                self._recompute(u)

    def set(self, row: int, column: str, val: int) -> None:
        cid = self._cell_id(row, column)
        self.formulas[cid] = None
        self.vals[cid] = val
        self._propagate(cid)

    def get(self, row: int, column: str) -> int:
        return self.vals[self._cell_id(row, column)]

    def sum(self, row: int, column: str, numbers: List[str]) -> int:
        cid = self._cell_id(row, column)
        self.formulas[cid] = self._parse(numbers)
        res = self._recompute(cid)
        self._propagate(cid)
        return res
```

```java
class Excel {
    private final int cols;
    private final int[] vals;
    private final List<Map<Integer, Integer>> formulas;

    public Excel(int height, char width) {
        this.cols = width - 'A' + 1;
        int total = height * this.cols;
        this.vals = new int[total];
        this.formulas = new ArrayList<>(total);
        for (int i = 0; i < total; i++) {
            this.formulas.add(null);
        }
    }

    private int cellId(int row, char column) {
        return (row - 1) * cols + (column - 'A');
    }

    private Map<Integer, Integer> parse(String[] numbers) {
        Map<Integer, Integer> cells = new HashMap<>();
        for (String item : numbers) {
            int colon = item.indexOf(':');
            if (colon < 0) {
                int id = cellId(Integer.parseInt(item.substring(1)), item.charAt(0));
                cells.put(id, cells.getOrDefault(id, 0) + 1);
            } else {
                String left = item.substring(0, colon);
                String right = item.substring(colon + 1);
                int r1 = Integer.parseInt(left.substring(1));
                int r2 = Integer.parseInt(right.substring(1));
                int c1 = left.charAt(0) - 'A';
                int c2 = right.charAt(0) - 'A';
                for (int r = r1; r <= r2; r++) {
                    for (int c = c1; c <= c2; c++) {
                        int id = (r - 1) * cols + c;
                        cells.put(id, cells.getOrDefault(id, 0) + 1);
                    }
                }
            }
        }
        return cells;
    }

    private int recompute(int id) {
        int total = 0;
        for (Map.Entry<Integer, Integer> entry : formulas.get(id).entrySet()) {
            total += vals[entry.getKey()] * entry.getValue();
        }
        vals[id] = total;
        return total;
    }

    private void dfs(int u, boolean[] visited, List<Integer> order) {
        visited[u] = true;
        for (int v = 0; v < vals.length; v++) {
            if (!visited[v] && formulas.get(v) != null && formulas.get(v).containsKey(u)) {
                dfs(v, visited, order);
            }
        }
        order.add(u);
    }

    private void propagate(int startId) {
        boolean[] visited = new boolean[vals.length];
        List<Integer> order = new ArrayList<>();
        dfs(startId, visited, order);
        for (int i = order.size() - 2; i >= 0; i--) {
            int u = order.get(i);
            if (formulas.get(u) != null) {
                recompute(u);
            }
        }
    }

    public void set(int row, char column, int val) {
        int id = cellId(row, column);
        formulas.set(id, null);
        vals[id] = val;
        propagate(id);
    }

    public int get(int row, char column) {
        return vals[cellId(row, column)];
    }

    public int sum(int row, char column, String[] numbers) {
        int id = cellId(row, column);
        formulas.set(id, parse(numbers));
        int res = recompute(id);
        propagate(id);
        return res;
    }
}
```

```cpp
class Excel {
private:
    int cols;
    vector<int> vals;
    vector<unordered_map<int, int>> formulas;
    vector<bool> hasFormula;

    int cellId(int row, char column) const {
        return (row - 1) * cols + (column - 'A');
    }

    unordered_map<int, int> parse(const vector<string>& numbers) const {
        unordered_map<int, int> cells;
        for (const string& item : numbers) {
            size_t colon = item.find(':');
            if (colon == string::npos) {
                int id = cellId(stoi(item.substr(1)), item[0]);
                cells[id]++;
            } else {
                string left = item.substr(0, colon);
                string right = item.substr(colon + 1);
                int r1 = stoi(left.substr(1));
                int r2 = stoi(right.substr(1));
                int c1 = left[0] - 'A';
                int c2 = right[0] - 'A';
                for (int r = r1; r <= r2; r++) {
                    for (int c = c1; c <= c2; c++) {
                        cells[(r - 1) * cols + c]++;
                    }
                }
            }
        }
        return cells;
    }

    int recompute(int id) {
        int total = 0;
        for (const auto& [dep, count] : formulas[id]) {
            total += vals[dep] * count;
        }
        vals[id] = total;
        return total;
    }

    void dfs(int u, vector<bool>& visited, vector<int>& order) const {
        visited[u] = true;
        int n = vals.size();
        for (int v = 0; v < n; v++) {
            if (!visited[v] && hasFormula[v] && formulas[v].count(u)) {
                dfs(v, visited, order);
            }
        }
        order.push_back(u);
    }

    void propagate(int startId) {
        vector<bool> visited(vals.size(), false);
        vector<int> order;
        dfs(startId, visited, order);
        for (int i = (int)order.size() - 2; i >= 0; i--) {
            int u = order[i];
            if (hasFormula[u]) {
                recompute(u);
            }
        }
    }

public:
    Excel(int height, char width) {
        cols = width - 'A' + 1;
        int total = height * cols;
        vals.assign(total, 0);
        formulas.resize(total);
        hasFormula.assign(total, false);
    }

    void set(int row, char column, int val) {
        int id = cellId(row, column);
        formulas[id].clear();
        hasFormula[id] = false;
        vals[id] = val;
        propagate(id);
    }

    int get(int row, char column) {
        return vals[cellId(row, column)];
    }

    int sum(int row, char column, vector<string> numbers) {
        int id = cellId(row, column);
        formulas[id] = parse(numbers);
        hasFormula[id] = true;
        int res = recompute(id);
        propagate(id);
        return res;
    }
};
```

```javascript
class Excel {
    /**
     * @param {number} height
     * @param {character} width
     */
    constructor(height, width) {
        this.cols = width.charCodeAt(0) - 65 + 1;
        const total = height * this.cols;
        this.vals = new Array(total).fill(0);
        this.formulas = new Array(total).fill(null);
    }

    cellId(row, column) {
        return (row - 1) * this.cols + (column.charCodeAt(0) - 65);
    }

    parse(numbers) {
        const cells = new Map();
        for (const item of numbers) {
            const colon = item.indexOf(':');
            if (colon === -1) {
                const id = this.cellId(parseInt(item.slice(1), 10), item[0]);
                cells.set(id, (cells.get(id) || 0) + 1);
            } else {
                const left = item.slice(0, colon);
                const right = item.slice(colon + 1);
                const r1 = parseInt(left.slice(1), 10);
                const r2 = parseInt(right.slice(1), 10);
                const c1 = left.charCodeAt(0) - 65;
                const c2 = right.charCodeAt(0) - 65;
                for (let r = r1; r <= r2; r++) {
                    for (let c = c1; c <= c2; c++) {
                        const id = (r - 1) * this.cols + c;
                        cells.set(id, (cells.get(id) || 0) + 1);
                    }
                }
            }
        }
        return cells;
    }

    recompute(id) {
        let total = 0;
        for (const [dep, count] of this.formulas[id]) {
            total += this.vals[dep] * count;
        }
        this.vals[id] = total;
        return total;
    }

    propagate(startId) {
        const n = this.vals.length;
        const visited = new Array(n).fill(false);
        const order = [];
        const dfs = u => {
            visited[u] = true;
            for (let v = 0; v < n; v++) {
                if (!visited[v] && this.formulas[v] !== null && this.formulas[v].has(u)) {
                    dfs(v);
                }
            }
            order.push(u);
        };
        dfs(startId);
        for (let i = order.length - 2; i >= 0; i--) {
            const u = order[i];
            if (this.formulas[u] !== null) {
                this.recompute(u);
            }
        }
    }

    /**
     * @param {number} row
     * @param {character} column
     * @param {number} val
     * @return {void}
     */
    set(row, column, val) {
        const id = this.cellId(row, column);
        this.formulas[id] = null;
        this.vals[id] = val;
        this.propagate(id);
    }

    /**
     * @param {number} row
     * @param {character} column
     * @return {number}
     */
    get(row, column) {
        return this.vals[this.cellId(row, column)];
    }

    /**
     * @param {number} row
     * @param {character} column
     * @param {string[]} numbers
     * @return {number}
     */
    sum(row, column, numbers) {
        const id = this.cellId(row, column);
        this.formulas[id] = this.parse(numbers);
        const res = this.recompute(id);
        this.propagate(id);
        return res;
    }
}
```

```csharp
public class Excel {
    private readonly int cols;
    private readonly int[] vals;
    private readonly Dictionary<int, int>[] formulas;

    public Excel(int height, char width) {
        cols = width - 'A' + 1;
        int total = height * cols;
        vals = new int[total];
        formulas = new Dictionary<int, int>[total];
    }

    private int CellId(int row, char column) {
        return (row - 1) * cols + (column - 'A');
    }

    private Dictionary<int, int> Parse(string[] numbers) {
        var cells = new Dictionary<int, int>();
        foreach (string item in numbers) {
            int colon = item.IndexOf(':');
            if (colon < 0) {
                int id = CellId(int.Parse(item.Substring(1)), item[0]);
                cells.TryGetValue(id, out int cur);
                cells[id] = cur + 1;
            } else {
                string left = item.Substring(0, colon);
                string right = item.Substring(colon + 1);
                int r1 = int.Parse(left.Substring(1));
                int r2 = int.Parse(right.Substring(1));
                int c1 = left[0] - 'A';
                int c2 = right[0] - 'A';
                for (int r = r1; r <= r2; r++) {
                    for (int c = c1; c <= c2; c++) {
                        int id = (r - 1) * cols + c;
                        cells.TryGetValue(id, out int cur);
                        cells[id] = cur + 1;
                    }
                }
            }
        }
        return cells;
    }

    private int Recompute(int id) {
        int total = 0;
        foreach (var kv in formulas[id]) {
            total += vals[kv.Key] * kv.Value;
        }
        vals[id] = total;
        return total;
    }

    private void Dfs(int u, bool[] visited, List<int> order) {
        visited[u] = true;
        for (int v = 0; v < vals.Length; v++) {
            if (!visited[v] && formulas[v] != null && formulas[v].ContainsKey(u)) {
                Dfs(v, visited, order);
            }
        }
        order.Add(u);
    }

    private void Propagate(int startId) {
        bool[] visited = new bool[vals.Length];
        var order = new List<int>();
        Dfs(startId, visited, order);
        for (int i = order.Count - 2; i >= 0; i--) {
            int u = order[i];
            if (formulas[u] != null) {
                Recompute(u);
            }
        }
    }

    public void Set(int row, char column, int val) {
        int id = CellId(row, column);
        formulas[id] = null;
        vals[id] = val;
        Propagate(id);
    }

    public int Get(int row, char column) {
        return vals[CellId(row, column)];
    }

    public int Sum(int row, char column, string[] numbers) {
        int id = CellId(row, column);
        formulas[id] = Parse(numbers);
        int res = Recompute(id);
        Propagate(id);
        return res;
    }
}
```

```go
type Excel struct {
    cols     int
    vals     []int
    formulas []map[int]int
}

func Constructor(height int, width byte) Excel {
    cols := int(width-'A') + 1
    total := height * cols
    return Excel{
        cols:     cols,
        vals:     make([]int, total),
        formulas: make([]map[int]int, total),
    }
}

func (this *Excel) cellId(row int, column byte) int {
    return (row-1)*this.cols + int(column-'A')
}

func (this *Excel) parse(numbers []string) map[int]int {
    cells := make(map[int]int)
    for _, item := range numbers {
        colon := strings.IndexByte(item, ':')
        if colon < 0 {
            r, _ := strconv.Atoi(item[1:])
            id := this.cellId(r, item[0])
            cells[id]++
        } else {
            left, right := item[:colon], item[colon+1:]
            r1, _ := strconv.Atoi(left[1:])
            r2, _ := strconv.Atoi(right[1:])
            c1, c2 := int(left[0]-'A'), int(right[0]-'A')
            for r := r1; r <= r2; r++ {
                for c := c1; c <= c2; c++ {
                    cells[(r-1)*this.cols+c]++
                }
            }
        }
    }
    return cells
}

func (this *Excel) recompute(id int) int {
    total := 0
    for dep, count := range this.formulas[id] {
        total += this.vals[dep] * count
    }
    this.vals[id] = total
    return total
}

func (this *Excel) propagate(startId int) {
    n := len(this.vals)
    visited := make([]bool, n)
    order := make([]int, 0)
    var dfs func(int)
    dfs = func(u int) {
        visited[u] = true
        for v := 0; v < n; v++ {
            if !visited[v] && this.formulas[v] != nil {
                if _, ok := this.formulas[v][u]; ok {
                    dfs(v)
                }
            }
        }
        order = append(order, u)
    }
    dfs(startId)
    for i := len(order) - 2; i >= 0; i-- {
        u := order[i]
        if this.formulas[u] != nil {
            this.recompute(u)
        }
    }
}

func (this *Excel) Set(row int, column byte, val int) {
    id := this.cellId(row, column)
    this.formulas[id] = nil
    this.vals[id] = val
    this.propagate(id)
}

func (this *Excel) Get(row int, column byte) int {
    return this.vals[this.cellId(row, column)]
}

func (this *Excel) Sum(row int, column byte, numbers []string) int {
    id := this.cellId(row, column)
    this.formulas[id] = this.parse(numbers)
    res := this.recompute(id)
    this.propagate(id)
    return res
}
```

```kotlin
class Excel(height: Int, width: Char) {
    private val cols = width - 'A' + 1
    private val vals = IntArray(height * cols)
    private val formulas = arrayOfNulls<Map<Int, Int>>(height * cols)

    private fun cellId(row: Int, column: Char): Int {
        return (row - 1) * cols + (column - 'A')
    }

    private fun parse(numbers: Array<String>): Map<Int, Int> {
        val cells = HashMap<Int, Int>()
        for (item in numbers) {
            val colon = item.indexOf(':')
            if (colon < 0) {
                val id = cellId(item.substring(1).toInt(), item[0])
                cells[id] = (cells[id] ?: 0) + 1
            } else {
                val left = item.substring(0, colon)
                val right = item.substring(colon + 1)
                val r1 = left.substring(1).toInt()
                val r2 = right.substring(1).toInt()
                val c1 = left[0] - 'A'
                val c2 = right[0] - 'A'
                for (r in r1..r2) {
                    for (c in c1..c2) {
                        val id = (r - 1) * cols + c
                        cells[id] = (cells[id] ?: 0) + 1
                    }
                }
            }
        }
        return cells
    }

    private fun recompute(id: Int): Int {
        var total = 0
        for ((dep, count) in formulas[id]!!) {
            total += vals[dep] * count
        }
        vals[id] = total
        return total
    }

    private fun dfs(u: Int, visited: BooleanArray, order: MutableList<Int>) {
        visited[u] = true
        for (v in vals.indices) {
            if (!visited[v] && formulas[v]?.containsKey(u) == true) {
                dfs(v, visited, order)
            }
        }
        order.add(u)
    }

    private fun propagate(startId: Int) {
        val visited = BooleanArray(vals.size)
        val order = ArrayList<Int>()
        dfs(startId, visited, order)
        for (i in order.size - 2 downTo 0) {
            val u = order[i]
            if (formulas[u] != null) {
                recompute(u)
            }
        }
    }

    fun set(row: Int, column: Char, value: Int) {
        val id = cellId(row, column)
        formulas[id] = null
        vals[id] = value
        propagate(id)
    }

    fun get(row: Int, column: Char): Int {
        return vals[cellId(row, column)]
    }

    fun sum(row: Int, column: Char, numbers: Array<String>): Int {
        val id = cellId(row, column)
        formulas[id] = parse(numbers)
        val res = recompute(id)
        propagate(id)
        return res
    }
}
```

```swift
class Excel {
    private let cols: Int
    private var vals: [Int]
    private var formulas: [[Int: Int]?]

    init(_ height: Int, _ width: Character) {
        self.cols = Int(width.asciiValue! - 65) + 1
        let total = height * self.cols
        self.vals = Array(repeating: 0, count: total)
        self.formulas = Array(repeating: nil, count: total)
    }

    private func cellId(_ row: Int, _ column: Character) -> Int {
        return (row - 1) * cols + Int(column.asciiValue! - 65)
    }

    private func parse(_ numbers: [String]) -> [Int: Int] {
        var cells: [Int: Int] = [:]
        for item in numbers {
            if let colon = item.firstIndex(of: ":") {
                let left = String(item[..<colon])
                let right = String(item[item.index(after: colon)...])
                let r1 = Int(left.dropFirst())!
                let r2 = Int(right.dropFirst())!
                let c1 = Int(left.first!.asciiValue! - 65)
                let c2 = Int(right.first!.asciiValue! - 65)
                for r in r1...r2 {
                    for c in c1...c2 {
                        let id = (r - 1) * cols + c
                        cells[id, default: 0] += 1
                    }
                }
            } else {
                let id = cellId(Int(item.dropFirst())!, item.first!)
                cells[id, default: 0] += 1
            }
        }
        return cells
    }

    private func recompute(_ id: Int) -> Int {
        var total = 0
        if let f = formulas[id] {
            for (dep, count) in f {
                total += vals[dep] * count
            }
        }
        vals[id] = total
        return total
    }

    private func dfs(_ u: Int, _ visited: inout [Bool], _ order: inout [Int]) {
        visited[u] = true
        for v in 0..<vals.count {
            if !visited[v], let f = formulas[v], f[u] != nil {
                dfs(v, &visited, &order)
            }
        }
        order.append(u)
    }

    private func propagate(_ startId: Int) {
        var visited = Array(repeating: false, count: vals.count)
        var order: [Int] = []
        dfs(startId, &visited, &order)
        if order.count >= 2 {
            for i in stride(from: order.count - 2, through: 0, by: -1) {
                let u = order[i]
                if formulas[u] != nil {
                    _ = recompute(u)
                }
            }
        }
    }

    func set(_ row: Int, _ column: Character, _ val: Int) {
        let id = cellId(row, column)
        formulas[id] = nil
        vals[id] = val
        propagate(id)
    }

    func get(_ row: Int, _ column: Character) -> Int {
        return vals[cellId(row, column)]
    }

    func sum(_ row: Int, _ column: Character, _ numbers: [String]) -> Int {
        let id = cellId(row, column)
        formulas[id] = parse(numbers)
        let res = recompute(id)
        propagate(id)
        return res
    }
}
```

```rust
use std::collections::HashMap;

struct Excel {
    cols: usize,
    vals: Vec<i32>,
    formulas: Vec<Option<HashMap<usize, i32>>>,
}

impl Excel {
    pub fn new(height: i32, width: char) -> Self {
        let cols = (width as u8 - b'A' + 1) as usize;
        let total = height as usize * cols;
        Excel {
            cols,
            vals: vec![0; total],
            formulas: vec![None; total],
        }
    }

    fn cell_id(&self, row: i32, column: char) -> usize {
        (row - 1) as usize * self.cols + (column as u8 - b'A') as usize
    }

    fn parse(&self, numbers: &[String]) -> HashMap<usize, i32> {
        let mut cells = HashMap::new();
        for item in numbers {
            if let Some((left, right)) = item.split_once(':') {
                let r1: usize = left[1..].parse().unwrap();
                let r2: usize = right[1..].parse().unwrap();
                let c1 = (left.as_bytes()[0] - b'A') as usize;
                let c2 = (right.as_bytes()[0] - b'A') as usize;
                for r in r1..=r2 {
                    for c in c1..=c2 {
                        *cells.entry((r - 1) * self.cols + c).or_insert(0) += 1;
                    }
                }
            } else {
                let r: i32 = item[1..].parse().unwrap();
                let c = item.as_bytes()[0] as char;
                *cells.entry(self.cell_id(r, c)).or_insert(0) += 1;
            }
        }
        cells
    }

    fn recompute(&mut self, id: usize) -> i32 {
        let mut total = 0;
        if let Some(ref f) = self.formulas[id] {
            for (&dep, &count) in f {
                total += self.vals[dep] * count;
            }
        }
        self.vals[id] = total;
        total
    }

    fn dfs(&self, u: usize, visited: &mut [bool], order: &mut Vec<usize>) {
        visited[u] = true;
        for v in 0..self.vals.len() {
            if !visited[v] {
                if let Some(ref f) = self.formulas[v] {
                    if f.contains_key(&u) {
                        self.dfs(v, visited, order);
                    }
                }
            }
        }
        order.push(u);
    }

    fn propagate(&mut self, start_id: usize) {
        let mut visited = vec![false; self.vals.len()];
        let mut order = Vec::new();
        self.dfs(start_id, &mut visited, &mut order);
        if order.len() >= 2 {
            for &u in order[..order.len() - 1].iter().rev() {
                if self.formulas[u].is_some() {
                    self.recompute(u);
                }
            }
        }
    }

    pub fn set(&mut self, row: i32, column: char, val: i32) {
        let id = self.cell_id(row, column);
        self.formulas[id] = None;
        self.vals[id] = val;
        self.propagate(id);
    }

    pub fn get(&self, row: i32, column: char) -> i32 {
        self.vals[self.cell_id(row, column)]
    }

    pub fn sum(&mut self, row: i32, column: char, numbers: Vec<String>) -> i32 {
        let id = self.cell_id(row, column);
        self.formulas[id] = Some(self.parse(&numbers));
        let res = self.recompute(id);
        self.propagate(id);
        res
    }
}
```

```typescript
class Excel {
    private cols: number;
    private vals: number[];
    private formulas: (Map<number, number> | null)[];

    /**
     * @param {number} height
     * @param {string} width
     */
    constructor(height: number, width: string) {
        this.cols = width.charCodeAt(0) - 65 + 1;
        const total = height * this.cols;
        this.vals = new Array(total).fill(0);
        this.formulas = new Array(total).fill(null);
    }

    private cellId(row: number, column: string): number {
        return (row - 1) * this.cols + (column.charCodeAt(0) - 65);
    }

    private parse(numbers: string[]): Map<number, number> {
        const cells = new Map<number, number>();
        for (const item of numbers) {
            const colon = item.indexOf(':');
            if (colon === -1) {
                const id = this.cellId(parseInt(item.slice(1), 10), item[0]);
                cells.set(id, (cells.get(id) || 0) + 1);
            } else {
                const left = item.slice(0, colon);
                const right = item.slice(colon + 1);
                const r1 = parseInt(left.slice(1), 10);
                const r2 = parseInt(right.slice(1), 10);
                const c1 = left.charCodeAt(0) - 65;
                const c2 = right.charCodeAt(0) - 65;
                for (let r = r1; r <= r2; r++) {
                    for (let c = c1; c <= c2; c++) {
                        const id = (r - 1) * this.cols + c;
                        cells.set(id, (cells.get(id) || 0) + 1);
                    }
                }
            }
        }
        return cells;
    }

    private recompute(id: number): number {
        let total = 0;
        const f = this.formulas[id]!;
        for (const [dep, count] of f) {
            total += this.vals[dep] * count;
        }
        this.vals[id] = total;
        return total;
    }

    private propagate(startId: number): void {
        const n = this.vals.length;
        const visited: boolean[] = new Array(n).fill(false);
        const order: number[] = [];
        const dfs = (u: number) => {
            visited[u] = true;
            for (let v = 0; v < n; v++) {
                if (!visited[v] && this.formulas[v] !== null && this.formulas[v]!.has(u)) {
                    dfs(v);
                }
            }
            order.push(u);
        };
        dfs(startId);
        for (let i = order.length - 2; i >= 0; i--) {
            const u = order[i];
            if (this.formulas[u] !== null) {
                this.recompute(u);
            }
        }
    }

    /**
     * @param {number} row
     * @param {string} column
     * @param {number} val
     * @return {void}
     */
    set(row: number, column: string, val: number): void {
        const id = this.cellId(row, column);
        this.formulas[id] = null;
        this.vals[id] = val;
        this.propagate(id);
    }

    /**
     * @param {number} row
     * @param {string} column
     * @return {number}
     */
    get(row: number, column: string): number {
        return this.vals[this.cellId(row, column)];
    }

    /**
     * @param {number} row
     * @param {string} column
     * @param {string[]} numbers
     * @return {number}
     */
    sum(row: number, column: string, numbers: string[]): number {
        const id = this.cellId(row, column);
        this.formulas[id] = this.parse(numbers);
        const res = this.recompute(id);
        this.propagate(id);
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity:
    - `Excel`: $O(H \cdot W)$
    - `get`: $O(1)$
    - `set`: $O(V^2 + E)$
    - `sum`: $O(K \cdot H \cdot W + V^2 + E)$
- Space complexity: $O(H \cdot W + E)$

> Where $H$ is `height`, $W$ is the number of columns, $V = H \cdot W$ is the total number of cells, $K$ is `numbers.length`, and $E$ is the total number of dependency entries across all formulas.

---

## Common Pitfalls

### Storing Formula Dependencies as a Set Instead of a Frequency Map

A range list like `["A1", "A1:B2"]` or `["A1", "A1"]` references `A1` more than once, and each occurrence must be summed. Using a set deduplicates repeated cell references and produces the wrong sum whenever ranges overlap.

### Forgetting to Clear a Cell's Formula on `set`

When `set(row, column, val)` is called on a cell that previously held a `sum` formula, the formula must be removed so future updates to its old inputs do not overwrite `val`. In eager propagation, you must also still propagate `val` to any downstream cells that depend on `(row, column)`.

### Updating Dependents Without Topological Ordering or Visited Tracking

If cell `C` depends on both `A` and `B`, and `B` depends on `A`, updating `C` before `B` leaves `C` with a stale value. Furthermore, omitting a `visited` array during DFS over a diamond-shaped dependency graph can cause exponential recomputation.
