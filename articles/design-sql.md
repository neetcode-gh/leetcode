## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Hash Maps** - Indexing tables by name and rows by ID for fast lookups
- **Arrays & Dynamic Lists** - Direct 1-based to 0-based indexing and tombstone deletion
- **Ordered Maps / Insertion-Ordered Maps** - Iterating active rows in ascending ID order after deletions

---

## 1. Hash Map of Arrays (Tombstone Deletion)

### Intuition

Because successful inserts into a table receive consecutive IDs `1, 2, 3, ...` and deleted IDs are never reused, a table's rows naturally correspond to indices `0, 1, 2, ...` of a dynamic array.

To support deletion without shifting later row IDs, we replace a removed row with a tombstone (`null` / empty entry). That gives $O(1)$ `rmv` and $O(1)$ direct-indexed `sel`, while `exp` simply scans the array from start to finish and emits non-deleted rows—already in ascending row-ID order with no sorting required.

### Algorithm

1. In the constructor, map each `names[i]` to a table storing `colCount = columns[i]` and an empty list `rows`.
2. In `ins(name, row)`:
   - Look up the table for `name`. If it does not exist or `row.length != colCount`, return `false`.
   - Append a copy of `row` to `rows` and return `true`.
3. In `rmv(name, rowId)`:
   - If the table exists and `1 <= rowId <= rows.length`, clear `rows[rowId - 1]` (mark it as deleted).
4. In `sel(name, rowId, columnId)`:
   - If the table exists, `1 <= rowId <= rows.length`, `rows[rowId - 1]` is not deleted, and `1 <= columnId <= colCount`, return `rows[rowId - 1][columnId - 1]`; otherwise return `"<null>"`.
5. In `exp(name)`:
   - If the table does not exist, return an empty list.
   - Iterate `i` from `0` to `rows.length - 1`; for each non-deleted row, append `(i + 1) + "," + join(rows[i], ",")` to the result.

::tabs-start

```python
class SQL:

    def __init__(self, names: List[str], columns: List[int]):
        self.tables = {
            name: [col_count, []]
            for name, col_count in zip(names, columns)
        }

    def ins(self, name: str, row: List[str]) -> bool:
        table = self.tables.get(name)
        if table is None or len(row) != table[0]:
            return False
        table[1].append(list(row))
        return True

    def rmv(self, name: str, rowId: int) -> None:
        table = self.tables.get(name)
        if table is not None and 1 <= rowId <= len(table[1]):
            table[1][rowId - 1] = None

    def sel(self, name: str, rowId: int, columnId: int) -> str:
        table = self.tables.get(name)
        if table is None or not (1 <= rowId <= len(table[1])):
            return "<null>"
        row = table[1][rowId - 1]
        if row is None or not (1 <= columnId <= table[0]):
            return "<null>"
        return row[columnId - 1]

    def exp(self, name: str) -> List[str]:
        table = self.tables.get(name)
        if table is None:
            return []
        res = []
        for idx, row in enumerate(table[1], 1):
            if row is not None:
                res.append(f"{idx},{','.join(row)}")
        return res
```

```java
class SQL {
    private class Table {
        int colCount;
        List<List<String>> rows = new ArrayList<>();

        Table(int colCount) {
            this.colCount = colCount;
        }
    }

    private Map<String, Table> tables = new HashMap<>();

    public SQL(List<String> names, List<Integer> columns) {
        for (int i = 0; i < names.size(); i++) {
            tables.put(names.get(i), new Table(columns.get(i)));
        }
    }

    public boolean ins(String name, List<String> row) {
        Table table = tables.get(name);
        if (table == null || row.size() != table.colCount) {
            return false;
        }
        table.rows.add(new ArrayList<>(row));
        return true;
    }

    public void rmv(String name, int rowId) {
        Table table = tables.get(name);
        if (table != null && rowId >= 1 && rowId <= table.rows.size()) {
            table.rows.set(rowId - 1, null);
        }
    }

    public String sel(String name, int rowId, int columnId) {
        Table table = tables.get(name);
        if (table == null || rowId < 1 || rowId > table.rows.size()) {
            return "<null>";
        }
        List<String> row = table.rows.get(rowId - 1);
        if (row == null || columnId < 1 || columnId > table.colCount) {
            return "<null>";
        }
        return row.get(columnId - 1);
    }

    public List<String> exp(String name) {
        List<String> res = new ArrayList<>();
        Table table = tables.get(name);
        if (table == null) {
            return res;
        }
        for (int i = 0; i < table.rows.size(); i++) {
            List<String> row = table.rows.get(i);
            if (row != null) {
                res.add((i + 1) + "," + String.join(",", row));
            }
        }
        return res;
    }
}
```

```cpp
class SQL {
private:
    struct Table {
        int colCount;
        vector<vector<string>> rows;
    };

    unordered_map<string, Table> tables;

public:
    SQL(vector<string>& names, vector<int>& columns) {
        for (size_t i = 0; i < names.size(); i++) {
            tables[names[i]] = Table{columns[i], {}};
        }
    }

    bool ins(string name, vector<string> row) {
        auto it = tables.find(name);
        if (it == tables.end() || (int)row.size() != it->second.colCount) {
            return false;
        }
        it->second.rows.push_back(move(row));
        return true;
    }

    void rmv(string name, int rowId) {
        auto it = tables.find(name);
        if (it != tables.end() && rowId >= 1 && rowId <= (int)it->second.rows.size()) {
            it->second.rows[rowId - 1].clear();
        }
    }

    string sel(string name, int rowId, int columnId) {
        auto it = tables.find(name);
        if (it == tables.end() || rowId < 1 || rowId > (int)it->second.rows.size()) {
            return "<null>";
        }
        const auto& row = it->second.rows[rowId - 1];
        if (row.empty() || columnId < 1 || columnId > it->second.colCount) {
            return "<null>";
        }
        return row[columnId - 1];
    }

    vector<string> exp(string name) {
        vector<string> res;
        auto it = tables.find(name);
        if (it == tables.end()) {
            return res;
        }
        const auto& rows = it->second.rows;
        for (size_t i = 0; i < rows.size(); i++) {
            if (rows[i].empty()) {
                continue;
            }
            string line = to_string(i + 1);
            for (const string& cell : rows[i]) {
                line += ',';
                line += cell;
            }
            res.push_back(move(line));
        }
        return res;
    }
};
```

```javascript
class SQL {
    /**
     * @param {string[]} names
     * @param {number[]} columns
     */
    constructor(names, columns) {
        this.tables = new Map();
        for (let i = 0; i < names.length; i++) {
            this.tables.set(names[i], { colCount: columns[i], rows: [] });
        }
    }

    /**
     * @param {string} name
     * @param {string[]} row
     * @return {boolean}
     */
    ins(name, row) {
        const table = this.tables.get(name);
        if (!table || row.length !== table.colCount) {
            return false;
        }
        table.rows.push(row.slice());
        return true;
    }

    /**
     * @param {string} name
     * @param {number} rowId
     * @return {void}
     */
    rmv(name, rowId) {
        const table = this.tables.get(name);
        if (table && rowId >= 1 && rowId <= table.rows.length) {
            table.rows[rowId - 1] = null;
        }
    }

    /**
     * @param {string} name
     * @param {number} rowId
     * @param {number} columnId
     * @return {string}
     */
    sel(name, rowId, columnId) {
        const table = this.tables.get(name);
        if (!table || rowId < 1 || rowId > table.rows.length) {
            return '<null>';
        }
        const row = table.rows[rowId - 1];
        if (!row || columnId < 1 || columnId > table.colCount) {
            return '<null>';
        }
        return row[columnId - 1];
    }

    /**
     * @param {string} name
     * @return {string[]}
     */
    exp(name) {
        const table = this.tables.get(name);
        if (!table) {
            return [];
        }
        const res = [];
        for (let i = 0; i < table.rows.length; i++) {
            const row = table.rows[i];
            if (row !== null) {
                res.push(`${i + 1},${row.join(',')}`);
            }
        }
        return res;
    }
}
```

```csharp
public class SQL {
    private class Table {
        public int ColCount;
        public List<IList<string>> Rows = new List<IList<string>>();

        public Table(int colCount) {
            ColCount = colCount;
        }
    }

    private Dictionary<string, Table> tables = new Dictionary<string, Table>();

    public SQL(IList<string> names, IList<int> columns) {
        for (int i = 0; i < names.Count; i++) {
            tables[names[i]] = new Table(columns[i]);
        }
    }

    public bool Ins(string name, IList<string> row) {
        if (!tables.TryGetValue(name, out Table table) || row.Count != table.ColCount) {
            return false;
        }
        table.Rows.Add(new List<string>(row));
        return true;
    }

    public void Rmv(string name, int rowId) {
        if (tables.TryGetValue(name, out Table table) && rowId >= 1 && rowId <= table.Rows.Count) {
            table.Rows[rowId - 1] = null;
        }
    }

    public string Sel(string name, int rowId, int columnId) {
        if (!tables.TryGetValue(name, out Table table) || rowId < 1 || rowId > table.Rows.Count) {
            return "<null>";
        }
        IList<string> row = table.Rows[rowId - 1];
        if (row == null || columnId < 1 || columnId > table.ColCount) {
            return "<null>";
        }
        return row[columnId - 1];
    }

    public IList<string> Exp(string name) {
        List<string> res = new List<string>();
        if (!tables.TryGetValue(name, out Table table)) {
            return res;
        }
        for (int i = 0; i < table.Rows.Count; i++) {
            if (table.Rows[i] != null) {
                res.Add((i + 1) + "," + string.Join(",", table.Rows[i]));
            }
        }
        return res;
    }
}
```

```go
type sqlTable struct {
    colCount int
    rows     [][]string
}

type SQL struct {
    tables map[string]*sqlTable
}

func Constructor(names []string, columns []int) SQL {
    tables := make(map[string]*sqlTable, len(names))
    for i, name := range names {
        tables[name] = &sqlTable{colCount: columns[i]}
    }
    return SQL{tables: tables}
}

func (this *SQL) Ins(name string, row []string) bool {
    t, ok := this.tables[name]
    if !ok || len(row) != t.colCount {
        return false
    }
    t.rows = append(t.rows, append([]string(nil), row...))
    return true
}

func (this *SQL) Rmv(name string, rowId int) {
    t, ok := this.tables[name]
    if ok && rowId >= 1 && rowId <= len(t.rows) {
        t.rows[rowId-1] = nil
    }
}

func (this *SQL) Sel(name string, rowId int, columnId int) string {
    t, ok := this.tables[name]
    if !ok || rowId < 1 || rowId > len(t.rows) {
        return "<null>"
    }
    row := t.rows[rowId-1]
    if row == nil || columnId < 1 || columnId > t.colCount {
        return "<null>"
    }
    return row[columnId-1]
}

func (this *SQL) Exp(name string) []string {
    res := []string{}
    t, ok := this.tables[name]
    if !ok {
        return res
    }
    for i, row := range t.rows {
        if row != nil {
            res = append(res, strconv.Itoa(i+1)+","+strings.Join(row, ","))
        }
    }
    return res
}
```

```kotlin
class SQL(names: List<String>, columns: List<Int>) {
    private class Table(val colCount: Int) {
        val rows = mutableListOf<List<String>?>()
    }

    private val tables = HashMap<String, Table>()

    init {
        for (i in names.indices) {
            tables[names[i]] = Table(columns[i])
        }
    }

    fun ins(name: String, row: List<String>): Boolean {
        val table = tables[name] ?: return false
        if (row.size != table.colCount) {
            return false
        }
        table.rows.add(row.toList())
        return true
    }

    fun rmv(name: String, rowId: Int) {
        val table = tables[name] ?: return
        if (rowId in 1..table.rows.size) {
            table.rows[rowId - 1] = null
        }
    }

    fun sel(name: String, rowId: Int, columnId: Int): String {
        val table = tables[name] ?: return "<null>"
        if (rowId !in 1..table.rows.size) {
            return "<null>"
        }
        val row = table.rows[rowId - 1] ?: return "<null>"
        if (columnId !in 1..table.colCount) {
            return "<null>"
        }
        return row[columnId - 1]
    }

    fun exp(name: String): List<String> {
        val table = tables[name] ?: return emptyList()
        val res = mutableListOf<String>()
        for (i in table.rows.indices) {
            val row = table.rows[i]
            if (row != null) {
                res.add("${i + 1},${row.joinToString(",")}")
            }
        }
        return res
    }
}
```

```swift
class SQL {
    private struct Table {
        let colCount: Int
        var rows: [[String]?] = []
    }

    private var tables: [String: Table] = [:]

    init(_ names: [String], _ columns: [Int]) {
        for i in names.indices {
            tables[names[i]] = Table(colCount: columns[i])
        }
    }

    func ins(_ name: String, _ row: [String]) -> Bool {
        guard var table = tables[name], row.count == table.colCount else {
            return false
        }
        table.rows.append(row)
        tables[name] = table
        return true
    }

    func rmv(_ name: String, _ rowId: Int) {
        guard var table = tables[name], rowId >= 1, rowId <= table.rows.count else {
            return
        }
        table.rows[rowId - 1] = nil
        tables[name] = table
    }

    func sel(_ name: String, _ rowId: Int, _ columnId: Int) -> String {
        guard let table = tables[name],
              rowId >= 1, rowId <= table.rows.count,
              let row = table.rows[rowId - 1],
              columnId >= 1, columnId <= table.colCount else {
            return "<null>"
        }
        return row[columnId - 1]
    }

    func exp(_ name: String) -> [String] {
        guard let table = tables[name] else {
            return []
        }
        var res: [String] = []
        for (i, row) in table.rows.enumerated() {
            if let row = row {
                res.append("\(i + 1),\(row.joined(separator: ","))")
            }
        }
        return res
    }
}
```

```rust
use std::collections::HashMap;

struct Table {
    col_count: usize,
    rows: Vec<Option<Vec<String>>>,
}

struct SQL {
    tables: HashMap<String, Table>,
}

impl SQL {
    fn new(names: Vec<String>, columns: Vec<i32>) -> Self {
        let mut tables = HashMap::with_capacity(names.len());
        for (name, col) in names.into_iter().zip(columns) {
            tables.insert(
                name,
                Table {
                    col_count: col as usize,
                    rows: Vec::new(),
                },
            );
        }
        Self { tables }
    }

    fn ins(&mut self, name: String, row: Vec<String>) -> bool {
        if let Some(table) = self.tables.get_mut(&name) {
            if row.len() != table.col_count {
                return false;
            }
            table.rows.push(Some(row));
            true
        } else {
            false
        }
    }

    fn rmv(&mut self, name: String, row_id: i32) {
        if let Some(table) = self.tables.get_mut(&name) {
            if row_id >= 1 && (row_id as usize) <= table.rows.len() {
                table.rows[(row_id - 1) as usize] = None;
            }
        }
    }

    fn sel(&self, name: String, row_id: i32, column_id: i32) -> String {
        if let Some(table) = self.tables.get(&name) {
            if row_id >= 1 && (row_id as usize) <= table.rows.len() {
                if let Some(Some(row)) = table.rows.get((row_id - 1) as usize) {
                    if column_id >= 1 && (column_id as usize) <= table.col_count {
                        return row[(column_id - 1) as usize].clone();
                    }
                }
            }
        }
        "<null>".to_string()
    }

    fn exp(&self, name: String) -> Vec<String> {
        let mut res = Vec::new();
        if let Some(table) = self.tables.get(&name) {
            for (i, slot) in table.rows.iter().enumerate() {
                if let Some(row) = slot {
                    res.push(format!("{},{}", i + 1, row.join(",")));
                }
            }
        }
        res
    }
}
```

```typescript
class SQL {
    private tables: Map<string, { colCount: number; rows: (string[] | null)[] }>;

    /**
     * @param {string[]} names
     * @param {number[]} columns
     */
    constructor(names: string[], columns: number[]) {
        this.tables = new Map();
        for (let i = 0; i < names.length; i++) {
            this.tables.set(names[i], { colCount: columns[i], rows: [] });
        }
    }

    /**
     * @param {string} name
     * @param {string[]} row
     * @return {boolean}
     */
    ins(name: string, row: string[]): boolean {
        const table = this.tables.get(name);
        if (!table || row.length !== table.colCount) {
            return false;
        }
        table.rows.push(row.slice());
        return true;
    }

    /**
     * @param {string} name
     * @param {number} rowId
     * @return {void}
     */
    rmv(name: string, rowId: number): void {
        const table = this.tables.get(name);
        if (table && rowId >= 1 && rowId <= table.rows.length) {
            table.rows[rowId - 1] = null;
        }
    }

    /**
     * @param {string} name
     * @param {number} rowId
     * @param {number} columnId
     * @return {string}
     */
    sel(name: string, rowId: number, columnId: number): string {
        const table = this.tables.get(name);
        if (!table || rowId < 1 || rowId > table.rows.length) {
            return '<null>';
        }
        const row = table.rows[rowId - 1];
        if (!row || columnId < 1 || columnId > table.colCount) {
            return '<null>';
        }
        return row[columnId - 1];
    }

    /**
     * @param {string} name
     * @return {string[]}
     */
    exp(name: string): string[] {
        const table = this.tables.get(name);
        if (!table) {
            return [];
        }
        const res: string[] = [];
        for (let i = 0; i < table.rows.length; i++) {
            const row = table.rows[i];
            if (row !== null) {
                res.push(`${i + 1},${row.join(',')}`);
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(T)$ for the constructor, $O(c)$ for `ins`, $O(1)$ for `rmv` and `sel`, $O(I \cdot c)$ for `exp`
- Space complexity: $O(T + I_{\text{total}} \cdot c)$

> Where $T$ is the number of tables, $c$ is the column count of the queried table, $I$ is the total number of rows ever inserted into that table (including deleted ones), and $I_{\text{total}}$ is the total number of rows ever inserted across all tables.

---

## 2. Hash Map of Ordered Row Maps

### Intuition

When many rows are inserted and then removed, tombstone slots accumulate: memory for deleted indices is never reclaimed, and `exp` wastes time skipping empty slots.

To address the follow-up, each table can store only its currently active rows in a map keyed by `rowId`, alongside a monotonically increasing `nextId` counter. Calling `rmv` physically deletes the entry from the map. Even better, because new IDs are always inserted in strictly increasing order (`1, 2, 3, ...`) and never reinserted, insertion-ordered maps (Python `dict`, Java/Kotlin `LinkedHashMap`, JS/TS `Map`) iterate active rows in ascending `rowId` order in $O(R)$ time without any sorting, while balanced ordered maps (`std::map`, `SortedDictionary`, `BTreeMap`) maintain sorted order automatically.

### Algorithm

1. In the constructor, map each `names[i]` to a table holding `colCount = columns[i]`, `nextId = 1`, and an empty row map `rows`.
2. In `ins(name, row)`:
   - Look up the table. If missing or `row.length != colCount`, return `false`.
   - Store `rows[nextId] = copy(row)`, increment `nextId`, and return `true`.
3. In `rmv(name, rowId)`:
   - If the table exists, delete `rowId` from `rows`.
4. In `sel(name, rowId, columnId)`:
   - Look up `row = rows[rowId]`. If missing or `columnId` is outside `[1, colCount]`, return `"<null>"`; otherwise return `row[columnId - 1]`.
5. In `exp(name)`:
   - If the table does not exist, return an empty list.
   - Iterate only the remaining active entries in ascending `rowId` order and format each as `rowId + "," + join(row, ",")`.

::tabs-start

```python
class SQL:

    def __init__(self, names: List[str], columns: List[int]):
        self.tables = {
            name: [col_count, 1, {}]
            for name, col_count in zip(names, columns)
        }

    def ins(self, name: str, row: List[str]) -> bool:
        table = self.tables.get(name)
        if table is None or len(row) != table[0]:
            return False
        row_id = table[1]
        table[2][row_id] = list(row)
        table[1] = row_id + 1
        return True

    def rmv(self, name: str, rowId: int) -> None:
        table = self.tables.get(name)
        if table is not None:
            table[2].pop(rowId, None)

    def sel(self, name: str, rowId: int, columnId: int) -> str:
        table = self.tables.get(name)
        if table is None:
            return "<null>"
        row = table[2].get(rowId)
        if row is None or not (1 <= columnId <= table[0]):
            return "<null>"
        return row[columnId - 1]

    def exp(self, name: str) -> List[str]:
        table = self.tables.get(name)
        if table is None:
            return []
        return [
            f"{row_id},{','.join(row)}"
            for row_id, row in table[2].items()
        ]
```

```java
class SQL {
    private class Table {
        int colCount;
        int nextId = 1;
        Map<Integer, List<String>> rows = new LinkedHashMap<>();

        Table(int colCount) {
            this.colCount = colCount;
        }
    }

    private Map<String, Table> tables = new HashMap<>();

    public SQL(List<String> names, List<Integer> columns) {
        for (int i = 0; i < names.size(); i++) {
            tables.put(names.get(i), new Table(columns.get(i)));
        }
    }

    public boolean ins(String name, List<String> row) {
        Table table = tables.get(name);
        if (table == null || row.size() != table.colCount) {
            return false;
        }
        table.rows.put(table.nextId++, new ArrayList<>(row));
        return true;
    }

    public void rmv(String name, int rowId) {
        Table table = tables.get(name);
        if (table != null) {
            table.rows.remove(rowId);
        }
    }

    public String sel(String name, int rowId, int columnId) {
        Table table = tables.get(name);
        if (table == null) {
            return "<null>";
        }
        List<String> row = table.rows.get(rowId);
        if (row == null || columnId < 1 || columnId > table.colCount) {
            return "<null>";
        }
        return row.get(columnId - 1);
    }

    public List<String> exp(String name) {
        List<String> res = new ArrayList<>();
        Table table = tables.get(name);
        if (table == null) {
            return res;
        }
        for (Map.Entry<Integer, List<String>> entry : table.rows.entrySet()) {
            res.add(entry.getKey() + "," + String.join(",", entry.getValue()));
        }
        return res;
    }
}
```

```cpp
class SQL {
private:
    struct Table {
        int colCount;
        int nextId = 1;
        map<int, vector<string>> rows;
    };

    unordered_map<string, Table> tables;

public:
    SQL(vector<string>& names, vector<int>& columns) {
        for (size_t i = 0; i < names.size(); i++) {
            tables[names[i]] = Table{columns[i], 1, {}};
        }
    }

    bool ins(string name, vector<string> row) {
        auto it = tables.find(name);
        if (it == tables.end() || (int)row.size() != it->second.colCount) {
            return false;
        }
        it->second.rows[it->second.nextId++] = move(row);
        return true;
    }

    void rmv(string name, int rowId) {
        auto it = tables.find(name);
        if (it != tables.end()) {
            it->second.rows.erase(rowId);
        }
    }

    string sel(string name, int rowId, int columnId) {
        auto it = tables.find(name);
        if (it == tables.end()) {
            return "<null>";
        }
        auto rowIt = it->second.rows.find(rowId);
        if (rowIt == it->second.rows.end() || columnId < 1 || columnId > it->second.colCount) {
            return "<null>";
        }
        return rowIt->second[columnId - 1];
    }

    vector<string> exp(string name) {
        vector<string> res;
        auto it = tables.find(name);
        if (it == tables.end()) {
            return res;
        }
        for (const auto& [id, row] : it->second.rows) {
            string line = to_string(id);
            for (const string& cell : row) {
                line += ',';
                line += cell;
            }
            res.push_back(move(line));
        }
        return res;
    }
};
```

```javascript
class SQL {
    /**
     * @param {string[]} names
     * @param {number[]} columns
     */
    constructor(names, columns) {
        this.tables = new Map();
        for (let i = 0; i < names.length; i++) {
            this.tables.set(names[i], {
                colCount: columns[i],
                nextId: 1,
                rows: new Map(),
            });
        }
    }

    /**
     * @param {string} name
     * @param {string[]} row
     * @return {boolean}
     */
    ins(name, row) {
        const table = this.tables.get(name);
        if (!table || row.length !== table.colCount) {
            return false;
        }
        table.rows.set(table.nextId++, row.slice());
        return true;
    }

    /**
     * @param {string} name
     * @param {number} rowId
     * @return {void}
     */
    rmv(name, rowId) {
        const table = this.tables.get(name);
        if (table) {
            table.rows.delete(rowId);
        }
    }

    /**
     * @param {string} name
     * @param {number} rowId
     * @param {number} columnId
     * @return {string}
     */
    sel(name, rowId, columnId) {
        const table = this.tables.get(name);
        if (!table) {
            return '<null>';
        }
        const row = table.rows.get(rowId);
        if (!row || columnId < 1 || columnId > table.colCount) {
            return '<null>';
        }
        return row[columnId - 1];
    }

    /**
     * @param {string} name
     * @return {string[]}
     */
    exp(name) {
        const table = this.tables.get(name);
        if (!table) {
            return [];
        }
        const res = [];
        for (const [id, row] of table.rows) {
            res.push(`${id},${row.join(',')}`);
        }
        return res;
    }
}
```

```csharp
public class SQL {
    private class Table {
        public int ColCount;
        public int NextId = 1;
        public SortedDictionary<int, IList<string>> Rows = new SortedDictionary<int, IList<string>>();

        public Table(int colCount) {
            ColCount = colCount;
        }
    }

    private Dictionary<string, Table> tables = new Dictionary<string, Table>();

    public SQL(IList<string> names, IList<int> columns) {
        for (int i = 0; i < names.Count; i++) {
            tables[names[i]] = new Table(columns[i]);
        }
    }

    public bool Ins(string name, IList<string> row) {
        if (!tables.TryGetValue(name, out Table table) || row.Count != table.ColCount) {
            return false;
        }
        table.Rows[table.NextId++] = new List<string>(row);
        return true;
    }

    public void Rmv(string name, int rowId) {
        if (tables.TryGetValue(name, out Table table)) {
            table.Rows.Remove(rowId);
        }
    }

    public string Sel(string name, int rowId, int columnId) {
        if (!tables.TryGetValue(name, out Table table) ||
            !table.Rows.TryGetValue(rowId, out IList<string> row) ||
            columnId < 1 || columnId > table.ColCount) {
            return "<null>";
        }
        return row[columnId - 1];
    }

    public IList<string> Exp(string name) {
        List<string> res = new List<string>();
        if (!tables.TryGetValue(name, out Table table)) {
            return res;
        }
        foreach (var entry in table.Rows) {
            res.Add(entry.Key + "," + string.Join(",", entry.Value));
        }
        return res;
    }
}
```

```go
type sqlTable struct {
    colCount int
    nextId   int
    rows     map[int][]string
}

type SQL struct {
    tables map[string]*sqlTable
}

func Constructor(names []string, columns []int) SQL {
    tables := make(map[string]*sqlTable, len(names))
    for i, name := range names {
        tables[name] = &sqlTable{
            colCount: columns[i],
            nextId:   1,
            rows:     make(map[int][]string),
        }
    }
    return SQL{tables: tables}
}

func (this *SQL) Ins(name string, row []string) bool {
    t, ok := this.tables[name]
    if !ok || len(row) != t.colCount {
        return false
    }
    t.rows[t.nextId] = append([]string(nil), row...)
    t.nextId++
    return true
}

func (this *SQL) Rmv(name string, rowId int) {
    if t, ok := this.tables[name]; ok {
        delete(t.rows, rowId)
    }
}

func (this *SQL) Sel(name string, rowId int, columnId int) string {
    t, ok := this.tables[name]
    if !ok {
        return "<null>"
    }
    row, ok := t.rows[rowId]
    if !ok || columnId < 1 || columnId > t.colCount {
        return "<null>"
    }
    return row[columnId-1]
}

func (this *SQL) Exp(name string) []string {
    res := []string{}
    t, ok := this.tables[name]
    if !ok {
        return res
    }
    ids := make([]int, 0, len(t.rows))
    for id := range t.rows {
        ids = append(ids, id)
    }
    sort.Ints(ids)
    for _, id := range ids {
        res = append(res, strconv.Itoa(id)+","+strings.Join(t.rows[id], ","))
    }
    return res
}
```

```kotlin
class SQL(names: List<String>, columns: List<Int>) {
    private class Table(val colCount: Int) {
        var nextId = 1
        val rows = LinkedHashMap<Int, List<String>>()
    }

    private val tables = HashMap<String, Table>()

    init {
        for (i in names.indices) {
            tables[names[i]] = Table(columns[i])
        }
    }

    fun ins(name: String, row: List<String>): Boolean {
        val table = tables[name] ?: return false
        if (row.size != table.colCount) {
            return false
        }
        table.rows[table.nextId++] = row.toList()
        return true
    }

    fun rmv(name: String, rowId: Int) {
        tables[name]?.rows?.remove(rowId)
    }

    fun sel(name: String, rowId: Int, columnId: Int): String {
        val table = tables[name] ?: return "<null>"
        val row = table.rows[rowId] ?: return "<null>"
        if (columnId !in 1..table.colCount) {
            return "<null>"
        }
        return row[columnId - 1]
    }

    fun exp(name: String): List<String> {
        val table = tables[name] ?: return emptyList()
        val res = mutableListOf<String>()
        for ((id, row) in table.rows) {
            res.add("$id,${row.joinToString(",")}")
        }
        return res
    }
}
```

```swift
class SQL {
    private struct Table {
        let colCount: Int
        var nextId: Int = 1
        var rows: [Int: [String]] = [:]
    }

    private var tables: [String: Table] = [:]

    init(_ names: [String], _ columns: [Int]) {
        for i in names.indices {
            tables[names[i]] = Table(colCount: columns[i])
        }
    }

    func ins(_ name: String, _ row: [String]) -> Bool {
        guard var table = tables[name], row.count == table.colCount else {
            return false
        }
        let id = table.nextId
        table.rows[id] = row
        table.nextId = id + 1
        tables[name] = table
        return true
    }

    func rmv(_ name: String, _ rowId: Int) {
        tables[name]?.rows.removeValue(forKey: rowId)
    }

    func sel(_ name: String, _ rowId: Int, _ columnId: Int) -> String {
        guard let table = tables[name],
              let row = table.rows[rowId],
              columnId >= 1, columnId <= table.colCount else {
            return "<null>"
        }
        return row[columnId - 1]
    }

    func exp(_ name: String) -> [String] {
        guard let table = tables[name] else {
            return []
        }
        return table.rows.keys.sorted().map { id in
            "\(id),\(table.rows[id]!.joined(separator: ","))"
        }
    }
}
```

```rust
use std::collections::{BTreeMap, HashMap};

struct Table {
    col_count: usize,
    next_id: i32,
    rows: BTreeMap<i32, Vec<String>>,
}

struct SQL {
    tables: HashMap<String, Table>,
}

impl SQL {
    fn new(names: Vec<String>, columns: Vec<i32>) -> Self {
        let mut tables = HashMap::with_capacity(names.len());
        for (name, col) in names.into_iter().zip(columns) {
            tables.insert(
                name,
                Table {
                    col_count: col as usize,
                    next_id: 1,
                    rows: BTreeMap::new(),
                },
            );
        }
        Self { tables }
    }

    fn ins(&mut self, name: String, row: Vec<String>) -> bool {
        if let Some(table) = self.tables.get_mut(&name) {
            if row.len() != table.col_count {
                return false;
            }
            let id = table.next_id;
            table.rows.insert(id, row);
            table.next_id += 1;
            true
        } else {
            false
        }
    }

    fn rmv(&mut self, name: String, row_id: i32) {
        if let Some(table) = self.tables.get_mut(&name) {
            table.rows.remove(&row_id);
        }
    }

    fn sel(&self, name: String, row_id: i32, column_id: i32) -> String {
        if let Some(table) = self.tables.get(&name) {
            if let Some(row) = table.rows.get(&row_id) {
                if column_id >= 1 && (column_id as usize) <= table.col_count {
                    return row[(column_id - 1) as usize].clone();
                }
            }
        }
        "<null>".to_string()
    }

    fn exp(&self, name: String) -> Vec<String> {
        let mut res = Vec::new();
        if let Some(table) = self.tables.get(&name) {
            for (id, row) in &table.rows {
                res.push(format!("{},{}", id, row.join(",")));
            }
        }
        res
    }
}
```

```typescript
class SQL {
    private tables: Map<
        string,
        { colCount: number; nextId: number; rows: Map<number, string[]> }
    >;

    /**
     * @param {string[]} names
     * @param {number[]} columns
     */
    constructor(names: string[], columns: number[]) {
        this.tables = new Map();
        for (let i = 0; i < names.length; i++) {
            this.tables.set(names[i], {
                colCount: columns[i],
                nextId: 1,
                rows: new Map(),
            });
        }
    }

    /**
     * @param {string} name
     * @param {string[]} row
     * @return {boolean}
     */
    ins(name: string, row: string[]): boolean {
        const table = this.tables.get(name);
        if (!table || row.length !== table.colCount) {
            return false;
        }
        table.rows.set(table.nextId++, row.slice());
        return true;
    }

    /**
     * @param {string} name
     * @param {number} rowId
     * @return {void}
     */
    rmv(name: string, rowId: number): void {
        const table = this.tables.get(name);
        if (table) {
            table.rows.delete(rowId);
        }
    }

    /**
     * @param {string} name
     * @param {number} rowId
     * @param {number} columnId
     * @return {string}
     */
    sel(name: string, rowId: number, columnId: number): string {
        const table = this.tables.get(name);
        if (!table) {
            return '<null>';
        }
        const row = table.rows.get(rowId);
        if (!row || columnId < 1 || columnId > table.colCount) {
            return '<null>';
        }
        return row[columnId - 1];
    }

    /**
     * @param {string} name
     * @return {string[]}
     */
    exp(name: string): string[] {
        const table = this.tables.get(name);
        if (!table) {
            return [];
        }
        const res: string[] = [];
        for (const [id, row] of table.rows) {
            res.push(`${id},${row.join(',')}`);
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(T)$ for the constructor; with insertion-ordered maps (`dict`, `LinkedHashMap`, JS/TS `Map`), $O(c)$ for `ins`, $O(1)$ for `rmv` and `sel`, and $O(R \cdot c)$ for `exp` (with balanced ordered maps `std::map`/`SortedDictionary`/`BTreeMap`, `ins`/`rmv`/`sel` take $O(\log R)$; with unordered maps plus key sorting in Go/Swift, `exp` takes $O(R \log R + R \cdot c)$)
- Space complexity: $O(T + R_{\text{total}} \cdot c)$

> Where $T$ is the number of tables, $c$ is the column count of the queried table, $R$ is the number of currently active rows in that table, and $R_{\text{total}}$ is the total number of currently active rows across all tables.

---

## Common Pitfalls

### Consuming Row IDs on Failed Inserts or Reusing Deleted IDs

Failed `ins` calls (missing table or wrong column count) must **not** increment `nextId`, and `rmv` must **not** decrement `nextId` or compact existing IDs. If row 1 is inserted and then deleted, the next valid insert must still receive ID 2.

### Missing Bounds Checks on Non-Positive `rowId` or `columnId`

Queries can pass `0`, negative numbers, or out-of-range indices for `rowId` and `columnId` (for example, `sel("b", 0, 0)` or `sel("b", 1, -1)`). In languages like Python, negative indices silently wrap around to the end of a list instead of throwing an error, so always verify `1 <= columnId <= colCount` (and `1 <= rowId <= len(rows)` for array storage) before indexing.
