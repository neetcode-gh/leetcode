## Prerequisites

Before attempting this problem, you should be comfortable with:

- **String Manipulation** - Slicing and comparing fixed-width formatted strings lexicographically
- **Hash Maps** - Mapping granularity names to prefix lengths in $O(1)$ time
- **Binary Search / Ordered Maps** - Performing range queries over sorted timestamps in logarithmic time

---

## 1. Linear Scan with Prefix Truncation

### Intuition

Every timestamp follows the fixed-width, zero-padded format `YYYY:MM:DD:HH:MM:SS` (19 characters total). Because each component has a constant width and leading zeros, lexicographical string comparison matches chronological order exactly.

When a query specifies a `granularity`, any fields finer than that granularity are irrelevant. Truncating `start`, `end`, and each stored timestamp to the prefix length corresponding to `granularity` lets us test inclusion with a single string range check `s <= ts[:L] <= e`.

### Algorithm

1. Map each granularity name to its prefix length: `"Year" -> 4`, `"Month" -> 7`, `"Day" -> 10`, `"Hour" -> 13`, `"Minute" -> 16`, `"Second" -> 19`.
2. In `put(id, timestamp)`, append `(timestamp, id)` to a list.
3. In `retrieve(start, end, granularity)`:
   - Look up prefix length `length` for `granularity`.
   - Slice `s = start[:length]` and `e = end[:length]`.
   - Scan all stored logs and collect every `id` whose truncated timestamp `ts[:length]` satisfies `s <= ts[:length] <= e`.
4. Return the collected IDs.

::tabs-start

```python
class LogSystem:

    def __init__(self):
        self.logs = []
        self.granularity_len = {
            "Year": 4,
            "Month": 7,
            "Day": 10,
            "Hour": 13,
            "Minute": 16,
            "Second": 19,
        }

    def put(self, id: int, timestamp: str) -> None:
        self.logs.append((timestamp, id))

    def retrieve(self, start: str, end: str, granularity: str) -> List[int]:
        length = self.granularity_len[granularity]
        s = start[:length]
        e = end[:length]
        return [log_id for ts, log_id in self.logs if s <= ts[:length] <= e]
```

```java
public class LogSystem {
    private List<String[]> logs;
    private Map<String, Integer> granularityLen;

    public LogSystem() {
        logs = new ArrayList<>();
        granularityLen = new HashMap<>();
        granularityLen.put("Year", 4);
        granularityLen.put("Month", 7);
        granularityLen.put("Day", 10);
        granularityLen.put("Hour", 13);
        granularityLen.put("Minute", 16);
        granularityLen.put("Second", 19);
    }

    public void put(int id, String timestamp) {
        logs.add(new String[]{timestamp, String.valueOf(id)});
    }

    public List<Integer> retrieve(String start, String end, String granularity) {
        int len = granularityLen.get(granularity);
        String s = start.substring(0, len);
        String e = end.substring(0, len);
        List<Integer> res = new ArrayList<>();

        for (String[] log : logs) {
            String ts = log[0].substring(0, len);
            if (ts.compareTo(s) >= 0 && ts.compareTo(e) <= 0) {
                res.add(Integer.parseInt(log[1]));
            }
        }
        return res;
    }
}
```

```cpp
class LogSystem {
private:
    vector<pair<string, int>> logs;
    unordered_map<string, int> granularityLen = {
        {"Year", 4}, {"Month", 7}, {"Day", 10},
        {"Hour", 13}, {"Minute", 16}, {"Second", 19}
    };

public:
    LogSystem() {}

    void put(int id, string timestamp) {
        logs.push_back({timestamp, id});
    }

    vector<int> retrieve(string start, string end, string granularity) {
        int len = granularityLen[granularity];
        string s = start.substr(0, len);
        string e = end.substr(0, len);
        vector<int> res;

        for (const auto& [ts, id] : logs) {
            string prefix = ts.substr(0, len);
            if (prefix >= s && prefix <= e) {
                res.push_back(id);
            }
        }
        return res;
    }
};
```

```javascript
class LogSystem {
    constructor() {
        this.logs = [];
        this.granularityLen = {
            Year: 4,
            Month: 7,
            Day: 10,
            Hour: 13,
            Minute: 16,
            Second: 19,
        };
    }

    /**
     * @param {number} id
     * @param {string} timestamp
     * @return {void}
     */
    put(id, timestamp) {
        this.logs.push([timestamp, id]);
    }

    /**
     * @param {string} start
     * @param {string} end
     * @param {string} granularity
     * @return {number[]}
     */
    retrieve(start, end, granularity) {
        const len = this.granularityLen[granularity];
        const s = start.slice(0, len);
        const e = end.slice(0, len);
        const res = [];

        for (const [ts, id] of this.logs) {
            const prefix = ts.slice(0, len);
            if (prefix >= s && prefix <= e) {
                res.push(id);
            }
        }
        return res;
    }
}
```

```csharp
public class LogSystem {
    private List<(string ts, int id)> logs;
    private Dictionary<string, int> granularityLen;

    public LogSystem() {
        logs = new List<(string, int)>();
        granularityLen = new Dictionary<string, int> {
            { "Year", 4 },
            { "Month", 7 },
            { "Day", 10 },
            { "Hour", 13 },
            { "Minute", 16 },
            { "Second", 19 }
        };
    }

    public void Put(int id, string timestamp) {
        logs.Add((timestamp, id));
    }

    public List<int> Retrieve(string start, string end, string granularity) {
        int len = granularityLen[granularity];
        string s = start.Substring(0, len);
        string e = end.Substring(0, len);
        List<int> res = new List<int>();

        foreach (var (ts, id) in logs) {
            string prefix = ts.Substring(0, len);
            if (string.CompareOrdinal(prefix, s) >= 0 && string.CompareOrdinal(prefix, e) <= 0) {
                res.Add(id);
            }
        }
        return res;
    }
}
```

```go
type logEntry struct {
    ts string
    id int
}

type LogSystem struct {
    logs           []logEntry
    granularityLen map[string]int
}

func Constructor() LogSystem {
    return LogSystem{
        logs: []logEntry{},
        granularityLen: map[string]int{
            "Year":   4,
            "Month":  7,
            "Day":    10,
            "Hour":   13,
            "Minute": 16,
            "Second": 19,
        },
    }
}

func (this *LogSystem) Put(id int, timestamp string) {
    this.logs = append(this.logs, logEntry{ts: timestamp, id: id})
}

func (this *LogSystem) Retrieve(start string, end string, granularity string) []int {
    length := this.granularityLen[granularity]
    s := start[:length]
    e := end[:length]
    res := []int{}

    for _, entry := range this.logs {
        prefix := entry.ts[:length]
        if prefix >= s && prefix <= e {
            res = append(res, entry.id)
        }
    }
    return res
}
```

```kotlin
class LogSystem() {
    private val logs = mutableListOf<Pair<String, Int>>()
    private val granularityLen = mapOf(
        "Year" to 4,
        "Month" to 7,
        "Day" to 10,
        "Hour" to 13,
        "Minute" to 16,
        "Second" to 19
    )

    fun put(id: Int, timestamp: String) {
        logs.add(Pair(timestamp, id))
    }

    fun retrieve(start: String, end: String, granularity: String): List<Int> {
        val len = granularityLen[granularity]!!
        val s = start.substring(0, len)
        val e = end.substring(0, len)
        val res = mutableListOf<Int>()

        for ((ts, id) in logs) {
            val prefix = ts.substring(0, len)
            if (prefix >= s && prefix <= e) {
                res.add(id)
            }
        }
        return res
    }
}
```

```swift
class LogSystem {
    private var logs: [(String, Int)] = []
    private let granularityLen: [String: Int] = [
        "Year": 4,
        "Month": 7,
        "Day": 10,
        "Hour": 13,
        "Minute": 16,
        "Second": 19
    ]

    init() {}

    func put(_ id: Int, _ timestamp: String) {
        logs.append((timestamp, id))
    }

    func retrieve(_ start: String, _ end: String, _ granularity: String) -> [Int] {
        let len = granularityLen[granularity]!
        let s = String(start.prefix(len))
        let e = String(end.prefix(len))
        var res: [Int] = []

        for (ts, id) in logs {
            let prefix = String(ts.prefix(len))
            if prefix >= s && prefix <= e {
                res.append(id)
            }
        }
        return res
    }
}
```

```rust
struct LogSystem {
    logs: Vec<(String, i32)>,
}

impl LogSystem {
    fn new() -> Self {
        Self { logs: Vec::new() }
    }

    fn granularity_len(granularity: &str) -> usize {
        match granularity {
            "Year" => 4,
            "Month" => 7,
            "Day" => 10,
            "Hour" => 13,
            "Minute" => 16,
            _ => 19,
        }
    }

    fn put(&mut self, id: i32, timestamp: String) {
        self.logs.push((timestamp, id));
    }

    fn retrieve(&self, start: String, end: String, granularity: String) -> Vec<i32> {
        let len = Self::granularity_len(&granularity);
        let s = &start[..len];
        let e = &end[..len];
        let mut res = Vec::new();

        for (ts, id) in &self.logs {
            let prefix = &ts[..len];
            if prefix >= s && prefix <= e {
                res.push(*id);
            }
        }
        res
    }
}
```

```typescript
class LogSystem {
    private logs: [string, number][];
    private granularityLen: Record<string, number>;

    constructor() {
        this.logs = [];
        this.granularityLen = {
            Year: 4,
            Month: 7,
            Day: 10,
            Hour: 13,
            Minute: 16,
            Second: 19,
        };
    }

    /**
     * @param {number} id
     * @param {string} timestamp
     * @return {void}
     */
    put(id: number, timestamp: string): void {
        this.logs.push([timestamp, id]);
    }

    /**
     * @param {string} start
     * @param {string} end
     * @param {string} granularity
     * @return {number[]}
     */
    retrieve(start: string, end: string, granularity: string): number[] {
        const len = this.granularityLen[granularity];
        const s = start.slice(0, len);
        const e = end.slice(0, len);
        const res: number[] = [];

        for (const [ts, id] of this.logs) {
            const prefix = ts.slice(0, len);
            if (prefix >= s && prefix <= e) {
                res.push(id);
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(1)$ for `put`, $O(n)$ for `retrieve`
- Space complexity: $O(n)$

> Where $n$ is the total number of stored logs. Each timestamp has a fixed length of 19 characters, so prefix slicing and string comparison take $O(1)$ time.

---

## 2. Ordered Map / Binary Search

### Intuition

Scanning all logs on every `retrieve` call does unnecessary work when only a small range of timestamps matches. If we keep logs ordered by their full timestamp, we can jump directly to the matching range using an ordered map (balanced BST) or binary search.

To query by full timestamp at any `granularity`, we expand `start` down to the earliest possible suffix (`"0000:00:00:00:00:00"`) and `end` up to the latest possible suffix (`"9999:12:31:23:59:59"`). Because multiple logs can share the same timestamp, we store a list of IDs per timestamp (or keep `(timestamp, id)` pairs in sorted order).

### Algorithm

1. Keep logs ordered by timestamp (using a balanced BST map `timestamp -> list of ids` where available, or a sorted list of `(timestamp, id)` pairs).
2. In `put(id, timestamp)`, insert `id` at its sorted position by `timestamp`.
3. In `retrieve(start, end, granularity)`:
   - Look up the prefix length `len` for `granularity`.
   - Build `low = start[:len] + "0000:00:00:00:00:00"[len:]` and `high = end[:len] + "9999:12:31:23:59:59"[len:]`.
   - If `low > high`, return an empty list.
   - Locate all entries in the inclusive range `[low, high]` via a tree range view or binary search (`lowerBound(low)` to `upperBound(high)`) and collect their IDs.

::tabs-start

```python
import bisect


class LogSystem:

    def __init__(self):
        self.logs = []
        self.granularity_len = {
            "Year": 4,
            "Month": 7,
            "Day": 10,
            "Hour": 13,
            "Minute": 16,
            "Second": 19,
        }
        self.min_ts = "0000:00:00:00:00:00"
        self.max_ts = "9999:12:31:23:59:59"

    def put(self, id: int, timestamp: str) -> None:
        bisect.insort(self.logs, (timestamp, id))

    def retrieve(self, start: str, end: str, granularity: str) -> List[int]:
        length = self.granularity_len[granularity]
        low = start[:length] + self.min_ts[length:]
        high = end[:length] + self.max_ts[length:]
        if low > high:
            return []

        left = bisect.bisect_left(self.logs, (low, -1))
        right = bisect.bisect_right(self.logs, (high, float("inf")))
        return [log_id for _, log_id in self.logs[left:right]]
```

```java
public class LogSystem {
    private TreeMap<String, List<Integer>> logs;
    private Map<String, Integer> granularityLen;
    private final String minTs = "0000:00:00:00:00:00";
    private final String maxTs = "9999:12:31:23:59:59";

    public LogSystem() {
        logs = new TreeMap<>();
        granularityLen = new HashMap<>();
        granularityLen.put("Year", 4);
        granularityLen.put("Month", 7);
        granularityLen.put("Day", 10);
        granularityLen.put("Hour", 13);
        granularityLen.put("Minute", 16);
        granularityLen.put("Second", 19);
    }

    public void put(int id, String timestamp) {
        logs.computeIfAbsent(timestamp, k -> new ArrayList<>()).add(id);
    }

    public List<Integer> retrieve(String start, String end, String granularity) {
        int len = granularityLen.get(granularity);
        String low = start.substring(0, len) + minTs.substring(len);
        String high = end.substring(0, len) + maxTs.substring(len);
        List<Integer> res = new ArrayList<>();
        if (low.compareTo(high) > 0) {
            return res;
        }

        for (List<Integer> ids : logs.subMap(low, true, high, true).values()) {
            res.addAll(ids);
        }
        return res;
    }
}
```

```cpp
class LogSystem {
private:
    map<string, vector<int>> logs;
    unordered_map<string, int> granularityLen = {
        {"Year", 4}, {"Month", 7}, {"Day", 10},
        {"Hour", 13}, {"Minute", 16}, {"Second", 19}
    };
    const string minTs = "0000:00:00:00:00:00";
    const string maxTs = "9999:12:31:23:59:59";

public:
    LogSystem() {}

    void put(int id, string timestamp) {
        logs[timestamp].push_back(id);
    }

    vector<int> retrieve(string start, string end, string granularity) {
        int len = granularityLen[granularity];
        string low = start.substr(0, len) + minTs.substr(len);
        string high = end.substr(0, len) + maxTs.substr(len);
        vector<int> res;
        if (low > high) {
            return res;
        }

        auto endIt = logs.upper_bound(high);
        for (auto it = logs.lower_bound(low); it != endIt; ++it) {
            for (int id : it->second) {
                res.push_back(id);
            }
        }
        return res;
    }
};
```

```javascript
class LogSystem {
    constructor() {
        this.logs = [];
        this.granularityLen = {
            Year: 4,
            Month: 7,
            Day: 10,
            Hour: 13,
            Minute: 16,
            Second: 19,
        };
        this.minTs = '0000:00:00:00:00:00';
        this.maxTs = '9999:12:31:23:59:59';
    }

    /**
     * @param {string} target
     * @return {number}
     */
    lowerBound(target) {
        let l = 0;
        let r = this.logs.length;
        while (l < r) {
            const mid = (l + r) >> 1;
            if (this.logs[mid][0] < target) {
                l = mid + 1;
            } else {
                r = mid;
            }
        }
        return l;
    }

    /**
     * @param {string} target
     * @return {number}
     */
    upperBound(target) {
        let l = 0;
        let r = this.logs.length;
        while (l < r) {
            const mid = (l + r) >> 1;
            if (this.logs[mid][0] <= target) {
                l = mid + 1;
            } else {
                r = mid;
            }
        }
        return l;
    }

    /**
     * @param {number} id
     * @param {string} timestamp
     * @return {void}
     */
    put(id, timestamp) {
        const idx = this.upperBound(timestamp);
        this.logs.splice(idx, 0, [timestamp, id]);
    }

    /**
     * @param {string} start
     * @param {string} end
     * @param {string} granularity
     * @return {number[]}
     */
    retrieve(start, end, granularity) {
        const len = this.granularityLen[granularity];
        const low = start.slice(0, len) + this.minTs.slice(len);
        const high = end.slice(0, len) + this.maxTs.slice(len);
        if (low > high) {
            return [];
        }

        const left = this.lowerBound(low);
        const right = this.upperBound(high);
        const res = [];
        for (let i = left; i < right; i++) {
            res.push(this.logs[i][1]);
        }
        return res;
    }
}
```

```csharp
public class LogSystem {
    private SortedSet<(string ts, int id)> logs;
    private Dictionary<string, int> granularityLen;
    private const string MinTs = "0000:00:00:00:00:00";
    private const string MaxTs = "9999:12:31:23:59:59";

    public LogSystem() {
        logs = new SortedSet<(string ts, int id)>(
            Comparer<(string ts, int id)>.Create((a, b) => {
                int cmp = string.CompareOrdinal(a.ts, b.ts);
                return cmp != 0 ? cmp : a.id.CompareTo(b.id);
            })
        );
        granularityLen = new Dictionary<string, int> {
            { "Year", 4 },
            { "Month", 7 },
            { "Day", 10 },
            { "Hour", 13 },
            { "Minute", 16 },
            { "Second", 19 }
        };
    }

    public void Put(int id, string timestamp) {
        logs.Add((timestamp, id));
    }

    public List<int> Retrieve(string start, string end, string granularity) {
        int len = granularityLen[granularity];
        string low = start.Substring(0, len) + MinTs.Substring(len);
        string high = end.Substring(0, len) + MaxTs.Substring(len);
        List<int> res = new List<int>();
        if (string.CompareOrdinal(low, high) > 0) {
            return res;
        }

        foreach (var entry in logs.GetViewBetween((low, int.MinValue), (high, int.MaxValue))) {
            res.Add(entry.id);
        }
        return res;
    }
}
```

```go
type logEntry struct {
    ts string
    id int
}

type LogSystem struct {
    logs           []logEntry
    granularityLen map[string]int
}

func Constructor() LogSystem {
    return LogSystem{
        logs: []logEntry{},
        granularityLen: map[string]int{
            "Year":   4,
            "Month":  7,
            "Day":    10,
            "Hour":   13,
            "Minute": 16,
            "Second": 19,
        },
    }
}

func (this *LogSystem) lowerBound(target string) int {
    l, r := 0, len(this.logs)
    for l < r {
        mid := l + (r-l)/2
        if this.logs[mid].ts < target {
            l = mid + 1
        } else {
            r = mid
        }
    }
    return l
}

func (this *LogSystem) upperBound(target string) int {
    l, r := 0, len(this.logs)
    for l < r {
        mid := l + (r-l)/2
        if this.logs[mid].ts <= target {
            l = mid + 1
        } else {
            r = mid
        }
    }
    return l
}

func (this *LogSystem) Put(id int, timestamp string) {
    idx := this.upperBound(timestamp)
    this.logs = append(this.logs, logEntry{})
    copy(this.logs[idx+1:], this.logs[idx:])
    this.logs[idx] = logEntry{ts: timestamp, id: id}
}

func (this *LogSystem) Retrieve(start string, end string, granularity string) []int {
    const minTs = "0000:00:00:00:00:00"
    const maxTs = "9999:12:31:23:59:59"

    length := this.granularityLen[granularity]
    low := start[:length] + minTs[length:]
    high := end[:length] + maxTs[length:]
    if low > high {
        return []int{}
    }

    left := this.lowerBound(low)
    right := this.upperBound(high)
    res := make([]int, 0, right-left)
    for i := left; i < right; i++ {
        res = append(res, this.logs[i].id)
    }
    return res
}
```

```kotlin
class LogSystem() {
    private val logs = java.util.TreeMap<String, MutableList<Int>>()
    private val granularityLen = mapOf(
        "Year" to 4,
        "Month" to 7,
        "Day" to 10,
        "Hour" to 13,
        "Minute" to 16,
        "Second" to 19
    )
    private val minTs = "0000:00:00:00:00:00"
    private val maxTs = "9999:12:31:23:59:59"

    fun put(id: Int, timestamp: String) {
        logs.computeIfAbsent(timestamp) { mutableListOf() }.add(id)
    }

    fun retrieve(start: String, end: String, granularity: String): List<Int> {
        val len = granularityLen[granularity]!!
        val low = start.substring(0, len) + minTs.substring(len)
        val high = end.substring(0, len) + maxTs.substring(len)
        val res = mutableListOf<Int>()
        if (low > high) {
            return res
        }

        for (ids in logs.subMap(low, true, high, true).values) {
            res.addAll(ids)
        }
        return res
    }
}
```

```swift
class LogSystem {
    private var logs: [(String, Int)] = []
    private let granularityLen: [String: Int] = [
        "Year": 4,
        "Month": 7,
        "Day": 10,
        "Hour": 13,
        "Minute": 16,
        "Second": 19
    ]
    private let minTs = "0000:00:00:00:00:00"
    private let maxTs = "9999:12:31:23:59:59"

    init() {}

    private func lowerBound(_ target: String) -> Int {
        var l = 0
        var r = logs.count
        while l < r {
            let mid = l + (r - l) / 2
            if logs[mid].0 < target {
                l = mid + 1
            } else {
                r = mid
            }
        }
        return l
    }

    private func upperBound(_ target: String) -> Int {
        var l = 0
        var r = logs.count
        while l < r {
            let mid = l + (r - l) / 2
            if logs[mid].0 <= target {
                l = mid + 1
            } else {
                r = mid
            }
        }
        return l
    }

    func put(_ id: Int, _ timestamp: String) {
        let idx = upperBound(timestamp)
        logs.insert((timestamp, id), at: idx)
    }

    func retrieve(_ start: String, _ end: String, _ granularity: String) -> [Int] {
        let len = granularityLen[granularity]!
        let low = String(start.prefix(len)) + String(minTs.dropFirst(len))
        let high = String(end.prefix(len)) + String(maxTs.dropFirst(len))
        if low > high {
            return []
        }

        let left = lowerBound(low)
        let right = upperBound(high)
        var res: [Int] = []
        for i in left..<right {
            res.append(logs[i].1)
        }
        return res
    }
}
```

```rust
use std::collections::BTreeMap;

struct LogSystem {
    logs: BTreeMap<String, Vec<i32>>,
}

impl LogSystem {
    fn new() -> Self {
        Self {
            logs: BTreeMap::new(),
        }
    }

    fn granularity_len(granularity: &str) -> usize {
        match granularity {
            "Year" => 4,
            "Month" => 7,
            "Day" => 10,
            "Hour" => 13,
            "Minute" => 16,
            _ => 19,
        }
    }

    fn put(&mut self, id: i32, timestamp: String) {
        self.logs.entry(timestamp).or_default().push(id);
    }

    fn retrieve(&self, start: String, end: String, granularity: String) -> Vec<i32> {
        let min_ts = "0000:00:00:00:00:00";
        let max_ts = "9999:12:31:23:59:59";
        let len = Self::granularity_len(&granularity);
        let low = format!("{}{}", &start[..len], &min_ts[len..]);
        let high = format!("{}{}", &end[..len], &max_ts[len..]);
        if low > high {
            return Vec::new();
        }

        let mut res = Vec::new();
        for (_, ids) in self.logs.range(low..=high) {
            res.extend(ids.iter().copied());
        }
        res
    }
}
```

```typescript
class LogSystem {
    private logs: [string, number][];
    private granularityLen: Record<string, number>;
    private readonly minTs = '0000:00:00:00:00:00';
    private readonly maxTs = '9999:12:31:23:59:59';

    constructor() {
        this.logs = [];
        this.granularityLen = {
            Year: 4,
            Month: 7,
            Day: 10,
            Hour: 13,
            Minute: 16,
            Second: 19,
        };
    }

    /**
     * @param {string} target
     * @return {number}
     */
    private lowerBound(target: string): number {
        let l = 0;
        let r = this.logs.length;
        while (l < r) {
            const mid = (l + r) >> 1;
            if (this.logs[mid][0] < target) {
                l = mid + 1;
            } else {
                r = mid;
            }
        }
        return l;
    }

    /**
     * @param {string} target
     * @return {number}
     */
    private upperBound(target: string): number {
        let l = 0;
        let r = this.logs.length;
        while (l < r) {
            const mid = (l + r) >> 1;
            if (this.logs[mid][0] <= target) {
                l = mid + 1;
            } else {
                r = mid;
            }
        }
        return l;
    }

    /**
     * @param {number} id
     * @param {string} timestamp
     * @return {void}
     */
    put(id: number, timestamp: string): void {
        const idx = this.upperBound(timestamp);
        this.logs.splice(idx, 0, [timestamp, id]);
    }

    /**
     * @param {string} start
     * @param {string} end
     * @param {string} granularity
     * @return {number[]}
     */
    retrieve(start: string, end: string, granularity: string): number[] {
        const len = this.granularityLen[granularity];
        const low = start.slice(0, len) + this.minTs.slice(len);
        const high = end.slice(0, len) + this.maxTs.slice(len);
        if (low > high) {
            return [];
        }

        const left = this.lowerBound(low);
        const right = this.upperBound(high);
        const res: number[] = [];
        for (let i = left; i < right; i++) {
            res.push(this.logs[i][1]);
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(\log n)$ for `put` with a balanced BST (`TreeMap`, `std::map`, `SortedSet`, `BTreeMap`) or $O(n)$ with a sorted array; $O(\log n + k)$ for `retrieve`
- Space complexity: $O(n)$

> Where $n$ is the total number of stored logs and $k$ is the number of logs returned by `retrieve`.

---

## Common Pitfalls

### Overwriting Logs with Duplicate Timestamps

Although every log has a unique ID, multiple logs can arrive at the exact same timestamp. Mapping `timestamp -> id` directly in an ordered map overwrites earlier IDs. Always map each timestamp to a list of IDs (or store `(timestamp, id)` pairs).

### Using Off-by-One Prefix Lengths or Exclusive Upper Bounds

The colons between timestamp fields occupy indices `4`, `7`, `10`, `13`, and `16`, so prefix lengths step by 3 starting at 4 (`4, 7, 10, 13, 16, 19`). Using an exclusive upper bound on `end` (such as `ts < end` instead of `ts <= end` or failing to pad `high` to `:59`) drops logs that share `end`'s prefix at the requested granularity.
