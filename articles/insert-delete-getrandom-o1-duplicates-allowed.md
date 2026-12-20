## Prerequisites

- **Hash maps** – Look up the occurrences of a given value in average constant time.
- **Dynamic arrays** – Append, remove the last item, and read or overwrite an item by index.

---

## 1. Array with Back-Pointers

### Intuition

Imagine that every copy occupies its own numbered seat. Picking a seat uniformly gives the right probabilities automatically. We can use a dense array called `items` for these seats. Keeping it dense also means we never need to retry a random choice.

Deleting a copy creates a hole. Moving the last item into that hole avoids shifting everything after the deletion. The tricky part is finding the record for the item we moved. A value may appear many times, so searching through its occurrences could take linear time.

Keep a list of array indices for each value in `positions`. Store each item as a pair `(value, offset)`, where `offset` is its position in the corresponding list. These two structures point back to each other. If `items[i] = (v, j)`, then `positions[v][j] = i`. Moving an item changes exactly one entry in `positions`.

### Walkthrough

Insert `4`, `7`, and `7`. The array now holds `[(4, 0), (7, 0), (7, 1)]`, with `positions[4] = [0]` and `positions[7] = [1, 2]`. The two copies of `7` occupy two of the three slots.

Remove `4`. Its list tells us to fill slot `0`. The last item is `(7, 1)`, so we move it into slot `0` and set `positions[7][1] = 0`. That list now reads `[1, 0]`.

Remove `7` next. Popping from `[1, 0]` frees slot `0`. We move the other copy of `7` into that slot and update `positions[7][0]`. Even when both copies have the same value, their offsets identify the right record to update.

### Algorithm

1. Start with an empty array `items` and an empty map `positions`.
2. To insert `v`, get or create its list of positions. Append `(v, list length)` to `items` and append the new array index to the list. Return whether the list had been empty.
3. To remove `v`, return `false` if its list is missing. Otherwise pop the last index from its list so every remaining offset stays valid. Erase the map entry if the list becomes empty.
4. If the freed index is before the last slot, copy the last pair `(w, j)` there and set `positions[w][j]` to the freed index. Pop the last slot and return `true`.
5. To sample, choose a uniform integer from `0` through `items.length - 1` and return the value at that index.

The Rust version uses `HashMap` from `std::collections` and `Rng` from the `rand` crate. NeetCode supplies both imports.

::tabs-start

```python
class RandomizedCollection:
    def __init__(self):
        self.items = []
        self.positions = {}

    def insert(self, val: int) -> bool:
        indices = self.positions.setdefault(val, [])
        self.items.append((val, len(indices)))
        indices.append(len(self.items) - 1)
        return len(indices) == 1

    def remove(self, val: int) -> bool:
        if val not in self.positions:
            return False
        index = self.positions[val].pop()
        if not self.positions[val]:
            del self.positions[val]
        last = self.items.pop()
        if index < len(self.items):
            self.items[index] = last
            value, offset = last
            self.positions[value][offset] = index
        return True

    def getRandom(self) -> int:
        return random.choice(self.items)[0]
```

```java
class RandomizedCollection {
    private final List<int[]> items = new ArrayList<>();
    private final Map<Integer, List<Integer>> positions = new HashMap<>();
    private final Random random = new Random();

    public RandomizedCollection() {}

    public boolean insert(int val) {
        List<Integer> indices = positions.computeIfAbsent(val, k -> new ArrayList<>());
        items.add(new int[]{val, indices.size()});
        indices.add(items.size() - 1);
        return indices.size() == 1;
    }

    public boolean remove(int val) {
        List<Integer> indices = positions.get(val);
        if (indices == null) return false;
        int index = indices.remove(indices.size() - 1);
        if (indices.isEmpty()) positions.remove(val);
        int[] last = items.remove(items.size() - 1);
        if (index < items.size()) {
            items.set(index, last);
            positions.get(last[0]).set(last[1], index);
        }
        return true;
    }

    public int getRandom() {
        return items.get(random.nextInt(items.size()))[0];
    }
}
```

```cpp
class RandomizedCollection {
    vector<pair<int, int>> items;
    unordered_map<int, vector<int>> positions;
    mt19937 rng;

public:
    RandomizedCollection() : rng(random_device{}()) {}

    bool insert(int val) {
        auto& indices = positions[val];
        items.emplace_back(val, indices.size());
        indices.push_back(items.size() - 1);
        return indices.size() == 1;
    }

    bool remove(int val) {
        auto it = positions.find(val);
        if (it == positions.end()) return false;
        int index = it->second.back();
        it->second.pop_back();
        if (it->second.empty()) positions.erase(it);
        auto last = items.back();
        items.pop_back();
        if (index < items.size()) {
            items[index] = last;
            positions[last.first][last.second] = index;
        }
        return true;
    }

    int getRandom() {
        uniform_int_distribution<int> pick(0, items.size() - 1);
        return items[pick(rng)].first;
    }
};
```

```javascript
class RandomizedCollection {
    constructor() {
        this.items = [];
        this.positions = new Map();
    }

    /**
     * @param {number} val
     * @return {boolean}
     */
    insert(val) {
        const indices = this.positions.get(val) ?? [];
        this.items.push([val, indices.length]);
        indices.push(this.items.length - 1);
        this.positions.set(val, indices);
        return indices.length === 1;
    }

    /**
     * @param {number} val
     * @return {boolean}
     */
    remove(val) {
        const indices = this.positions.get(val);
        if (!indices) return false;
        const index = indices.pop();
        if (!indices.length) this.positions.delete(val);
        const last = this.items.pop();
        if (index < this.items.length) {
            this.items[index] = last;
            const [value, offset] = last;
            this.positions.get(value)[offset] = index;
        }
        return true;
    }

    /**
     * @return {number}
     */
    getRandom() {
        const index = Math.floor(Math.random() * this.items.length);
        return this.items[index][0];
    }
}
```

```csharp
public class RandomizedCollection {
    private readonly List<(int value, int offset)> items = new List<(int, int)>();
    private readonly Dictionary<int, List<int>> positions = new Dictionary<int, List<int>>();
    private readonly Random random = new Random();

    public RandomizedCollection() {}

    public bool Insert(int val) {
        if (!positions.TryGetValue(val, out var indices)) {
            indices = new List<int>();
            positions[val] = indices;
        }
        items.Add((val, indices.Count));
        indices.Add(items.Count - 1);
        return indices.Count == 1;
    }

    public bool Remove(int val) {
        if (!positions.TryGetValue(val, out var indices)) return false;
        int index = indices[indices.Count - 1];
        indices.RemoveAt(indices.Count - 1);
        if (indices.Count == 0) positions.Remove(val);
        var last = items[items.Count - 1];
        items.RemoveAt(items.Count - 1);
        if (index < items.Count) {
            items[index] = last;
            positions[last.value][last.offset] = index;
        }
        return true;
    }

    public int GetRandom() {
        return items[random.Next(items.Count)].value;
    }
}
```

```go
type RandomizedCollection struct {
	items     [][2]int
	positions map[int][]int
}

func Constructor() RandomizedCollection {
	return RandomizedCollection{positions: make(map[int][]int)}
}

func (this *RandomizedCollection) Insert(val int) bool {
	indices := this.positions[val]
	this.items = append(this.items, [2]int{val, len(indices)})
	this.positions[val] = append(indices, len(this.items)-1)
	return len(indices) == 0
}

func (this *RandomizedCollection) Remove(val int) bool {
	indices := this.positions[val]
	if len(indices) == 0 {
		return false
	}
	index := indices[len(indices)-1]
	if len(indices) == 1 {
		delete(this.positions, val)
	} else {
		this.positions[val] = indices[:len(indices)-1]
	}
	last := this.items[len(this.items)-1]
	this.items = this.items[:len(this.items)-1]
	if index < len(this.items) {
		this.items[index] = last
		this.positions[last[0]][last[1]] = index
	}
	return true
}

func (this *RandomizedCollection) GetRandom() int {
	return this.items[rand.Intn(len(this.items))][0]
}
```

```kotlin
class RandomizedCollection() {
    private val items = mutableListOf<Pair<Int, Int>>()
    private val positions = mutableMapOf<Int, MutableList<Int>>()

    fun insert(value: Int): Boolean {
        val indices = positions.getOrPut(value) { mutableListOf() }
        items.add(value to indices.size)
        indices.add(items.lastIndex)
        return indices.size == 1
    }

    fun remove(value: Int): Boolean {
        val indices = positions[value] ?: return false
        val index = indices.removeAt(indices.lastIndex)
        if (indices.isEmpty()) positions.remove(value)
        val last = items.removeAt(items.lastIndex)
        if (index < items.size) {
            items[index] = last
            positions.getValue(last.first)[last.second] = index
        }
        return true
    }

    fun getRandom(): Int = items.random().first
}
```

```swift
class RandomizedCollection {
    private var items = [(value: Int, offset: Int)]()
    private var positions = [Int: [Int]]()

    init() {}

    func insert(_ val: Int) -> Bool {
        let offset = positions[val]?.count ?? 0
        positions[val, default: []].append(items.count)
        items.append((val, offset))
        return offset == 0
    }

    func remove(_ val: Int) -> Bool {
        guard let index = positions[val]?.popLast() else { return false }
        if positions[val]!.isEmpty {
            positions.removeValue(forKey: val)
        }
        let last = items.removeLast()
        if index < items.count {
            items[index] = last
            positions[last.value]![last.offset] = index
        }
        return true
    }

    func getRandom() -> Int {
        return items.randomElement()!.value
    }
}
```

```rust
struct RandomizedCollection {
    items: Vec<(i32, usize)>,
    positions: HashMap<i32, Vec<usize>>,
}

impl RandomizedCollection {
    pub fn new() -> Self {
        Self {
            items: Vec::new(),
            positions: HashMap::new(),
        }
    }

    pub fn insert(&mut self, val: i32) -> bool {
        let indices = self.positions.entry(val).or_default();
        self.items.push((val, indices.len()));
        indices.push(self.items.len() - 1);
        indices.len() == 1
    }

    pub fn remove(&mut self, val: i32) -> bool {
        let Some(indices) = self.positions.get_mut(&val) else {
            return false;
        };
        let index = indices.pop().unwrap();
        if indices.is_empty() {
            self.positions.remove(&val);
        }
        let last = self.items.pop().unwrap();
        if index < self.items.len() {
            self.items[index] = last;
            let (value, offset) = last;
            self.positions.get_mut(&value).unwrap()[offset] = index;
        }
        true
    }

    pub fn get_random(&self) -> i32 {
        let index = rand::thread_rng().gen_range(0..self.items.len());
        self.items[index].0
    }
}
```

```typescript
class RandomizedCollection {
    private items: [number, number][];
    private positions: Map<number, number[]>;

    constructor() {
        this.items = [];
        this.positions = new Map();
    }

    /**
     * @param {number} val
     * @return {boolean}
     */
    insert(val: number): boolean {
        const indices = this.positions.get(val) ?? [];
        this.items.push([val, indices.length]);
        indices.push(this.items.length - 1);
        this.positions.set(val, indices);
        return indices.length === 1;
    }

    /**
     * @param {number} val
     * @return {boolean}
     */
    remove(val: number): boolean {
        const indices = this.positions.get(val);
        if (!indices) return false;
        const index = indices.pop()!;
        if (!indices.length) this.positions.delete(val);
        const last = this.items.pop()!;
        if (index < this.items.length) {
            this.items[index] = last;
            const [value, offset] = last;
            this.positions.get(value)![offset] = index;
        }
        return true;
    }

    /**
     * @return {number}
     */
    getRandom(): number {
        const index = Math.floor(Math.random() * this.items.length);
        return this.items[index][0];
    }
}
```

::tabs-end

### Time & Space Complexity

- **Time complexity:** $O(1)$ on average per operation. Hash lookups take expected constant time and dynamic array appends take amortized constant time.
- **Space complexity:** The $n$ live copies use $O(n)$ entries. Each copy has one array entry and one index in a positions list. After removals, dynamic arrays can retain unused capacity. Over $m$ operations the total allocated space is bounded by $O(m)$.

---

## Common Pitfalls

### Ignoring an insertion that returns false

A repeated insertion still adds a copy. Its return value records whether this was the first copy. Skipping the append changes both the sampling probabilities and how many removals can succeed.

### Updating the wrong copy

When a value appears more than once, its list of positions can be in any order. After moving the last item, use the offset stored in that item to update the correct entry. If the removed slot was already last, skip the move entirely.
