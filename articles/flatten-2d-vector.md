## Prerequisites

Before attempting this problem, you should be comfortable with:

- **2D Arrays / Jagged Arrays** - Navigating nested arrays where rows can have different lengths or be empty
- **Iterator Design Pattern** - Implementing stateful `next()` and `hasNext()` methods without mutating the underlying data
- **Two Pointers** - Tracking row and column indices to traverse nested structures lazily

---

## 1. Flatten in Constructor

### Intuition

The most straightforward way to iterate over a 2D vector is to flatten all of its elements into a single 1D list during initialization. Empty rows naturally contribute zero elements, so we never have to worry about skipping them later. Once flattened, `next()` and `hasNext()` reduce to checking and advancing a single index pointer in $O(1)$ time.

### Algorithm

1. In the constructor, initialize an empty list `nums` and an index pointer `idx = 0`.
2. Iterate through every row in `vec`, and for each value in the row, append it to `nums`.
3. For `next()`, read `nums[idx]`, increment `idx`, and return the value.
4. For `hasNext()`, return whether `idx < len(nums)`.

::tabs-start

```python
class Vector2D:
    def __init__(self, vec: List[List[int]]):
        self.nums = []
        for row in vec:
            for val in row:
                self.nums.append(val)
        self.idx = 0

    def next(self) -> int:
        val = self.nums[self.idx]
        self.idx += 1
        return val

    def hasNext(self) -> bool:
        return self.idx < len(self.nums)
```

```java
class Vector2D {
    private List<Integer> nums;
    private int idx;

    public Vector2D(int[][] vec) {
        this.nums = new ArrayList<>();
        for (int[] row : vec) {
            for (int val : row) {
                nums.add(val);
            }
        }
        this.idx = 0;
    }

    public int next() {
        return nums.get(idx++);
    }

    public boolean hasNext() {
        return idx < nums.size();
    }
}
```

```cpp
class Vector2D {
    vector<int> nums;
    size_t idx = 0;

public:
    Vector2D(vector<vector<int>>& vec) {
        for (const auto& row : vec) {
            for (int val : row) {
                nums.push_back(val);
            }
        }
    }

    int next() {
        return nums[idx++];
    }

    bool hasNext() {
        return idx < nums.size();
    }
};
```

```javascript
class Vector2D {
    /**
     * @param {number[][]} vec
     */
    constructor(vec) {
        this.nums = [];
        for (const row of vec) {
            for (const val of row) {
                this.nums.push(val);
            }
        }
        this.idx = 0;
    }

    /**
     * @return {number}
     */
    next() {
        return this.nums[this.idx++];
    }

    /**
     * @return {boolean}
     */
    hasNext() {
        return this.idx < this.nums.length;
    }
}
```

```csharp
public class Vector2D {
    private List<int> nums;
    private int idx;

    public Vector2D(int[][] vec) {
        nums = new List<int>();
        foreach (int[] row in vec) {
            foreach (int val in row) {
                nums.Add(val);
            }
        }
        idx = 0;
    }

    public int Next() {
        return nums[idx++];
    }

    public bool HasNext() {
        return idx < nums.Count;
    }
}
```

```go
type Vector2D struct {
    nums []int
    idx  int
}

func Constructor(vec [][]int) Vector2D {
    nums := []int{}
    for _, row := range vec {
        nums = append(nums, row...)
    }
    return Vector2D{nums: nums, idx: 0}
}

func (v *Vector2D) Next() int {
    val := v.nums[v.idx]
    v.idx++
    return val
}

func (v *Vector2D) HasNext() bool {
    return v.idx < len(v.nums)
}
```

```kotlin
class Vector2D(vec: Array<IntArray>) {
    private val nums = mutableListOf<Int>()
    private var idx = 0

    init {
        for (row in vec) {
            for (value in row) {
                nums.add(value)
            }
        }
    }

    fun next(): Int {
        return nums[idx++]
    }

    fun hasNext(): Boolean {
        return idx < nums.size
    }
}
```

```swift
class Vector2D {
    private var nums: [Int] = []
    private var idx = 0

    init(_ vec: [[Int]]) {
        for row in vec {
            nums.append(contentsOf: row)
        }
    }

    func next() -> Int {
        let val = nums[idx]
        idx += 1
        return val
    }

    func hasNext() -> Bool {
        return idx < nums.count
    }
}
```

```rust
struct Vector2D {
    nums: Vec<i32>,
    idx: usize,
}

impl Vector2D {
    fn new(vec: Vec<Vec<i32>>) -> Self {
        let mut nums = Vec::new();
        for row in vec {
            nums.extend(row);
        }
        Self { nums, idx: 0 }
    }

    fn next(&mut self) -> i32 {
        let val = self.nums[self.idx];
        self.idx += 1;
        val
    }

    fn has_next(&mut self) -> bool {
        self.idx < self.nums.len()
    }
}
```

```typescript
class Vector2D {
    private nums: number[];
    private idx: number;

    /**
     * @param {number[][]} vec
     */
    constructor(vec: number[][]) {
        this.nums = [];
        for (const row of vec) {
            for (const val of row) {
                this.nums.push(val);
            }
        }
        this.idx = 0;
    }

    /**
     * @return {number}
     */
    next(): number {
        return this.nums[this.idx++];
    }

    /**
     * @return {boolean}
     */
    hasNext(): boolean {
        return this.idx < this.nums.length;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n + v)$ for the constructor; $O(1)$ for `next()` and `hasNext()`.
- Space complexity: $O(n)$ extra space to store the flattened list.

> Where $n$ is the total number of integers in `vec` and $v$ is the number of rows (inner vectors) in `vec`.

---

## 2. Two Pointers (Lazy Traversal)

### Intuition

Flattening the entire 2D vector up front copies all $n$ elements even if the caller only reads a few values. Instead, we can keep a reference to `vec` and maintain two pointers, `row` and `col`, pointing to the current position. Whenever we need to check availability or fetch the next value, we advance `row` past any exhausted or empty rows until `col` points to a valid element (or `row` reaches the end of `vec`). Because `row` only ever moves forward, skipping empty rows is amortized $O(1)$ across a full traversal, and repeated calls to `hasNext()` do not consume any element.

### Algorithm

1. In the constructor, store `vec` and initialize `row = 0` and `col = 0`.
2. In `hasNext()`:
   - While `row < len(vec)` and `col == len(vec[row])`, increment `row` and reset `col = 0`.
   - Return whether `row < len(vec)`.
3. In `next()`:
   - Call `hasNext()` to ensure `(row, col)` points to the next available element.
   - Read `vec[row][col]`, increment `col`, and return the value.

::tabs-start

```python
class Vector2D:
    def __init__(self, vec: List[List[int]]):
        self.vec = vec
        self.row = 0
        self.col = 0

    def next(self) -> int:
        self.hasNext()
        val = self.vec[self.row][self.col]
        self.col += 1
        return val

    def hasNext(self) -> bool:
        while self.row < len(self.vec) and self.col == len(self.vec[self.row]):
            self.row += 1
            self.col = 0
        return self.row < len(self.vec)
```

```java
class Vector2D {
    private int[][] vec;
    private int row;
    private int col;

    public Vector2D(int[][] vec) {
        this.vec = vec;
        this.row = 0;
        this.col = 0;
    }

    public int next() {
        hasNext();
        return vec[row][col++];
    }

    public boolean hasNext() {
        while (row < vec.length && col == vec[row].length) {
            row++;
            col = 0;
        }
        return row < vec.length;
    }
}
```

```cpp
class Vector2D {
    vector<vector<int>> vec;
    size_t row = 0;
    size_t col = 0;

public:
    Vector2D(vector<vector<int>>& vec) : vec(vec) {}

    int next() {
        hasNext();
        return vec[row][col++];
    }

    bool hasNext() {
        while (row < vec.size() && col == vec[row].size()) {
            row++;
            col = 0;
        }
        return row < vec.size();
    }
};
```

```javascript
class Vector2D {
    /**
     * @param {number[][]} vec
     */
    constructor(vec) {
        this.vec = vec;
        this.row = 0;
        this.col = 0;
    }

    /**
     * @return {number}
     */
    next() {
        this.hasNext();
        return this.vec[this.row][this.col++];
    }

    /**
     * @return {boolean}
     */
    hasNext() {
        while (
            this.row < this.vec.length &&
            this.col === this.vec[this.row].length
        ) {
            this.row++;
            this.col = 0;
        }
        return this.row < this.vec.length;
    }
}
```

```csharp
public class Vector2D {
    private int[][] vec;
    private int row;
    private int col;

    public Vector2D(int[][] vec) {
        this.vec = vec;
        this.row = 0;
        this.col = 0;
    }

    public int Next() {
        HasNext();
        return vec[row][col++];
    }

    public bool HasNext() {
        while (row < vec.Length && col == vec[row].Length) {
            row++;
            col = 0;
        }
        return row < vec.Length;
    }
}
```

```go
type Vector2D struct {
    vec [][]int
    row int
    col int
}

func Constructor(vec [][]int) Vector2D {
    return Vector2D{vec: vec, row: 0, col: 0}
}

func (v *Vector2D) Next() int {
    v.HasNext()
    val := v.vec[v.row][v.col]
    v.col++
    return val
}

func (v *Vector2D) HasNext() bool {
    for v.row < len(v.vec) && v.col == len(v.vec[v.row]) {
        v.row++
        v.col = 0
    }
    return v.row < len(v.vec)
}
```

```kotlin
class Vector2D(private val vec: Array<IntArray>) {
    private var row = 0
    private var col = 0

    fun next(): Int {
        hasNext()
        return vec[row][col++]
    }

    fun hasNext(): Boolean {
        while (row < vec.size && col == vec[row].size) {
            row++
            col = 0
        }
        return row < vec.size
    }
}
```

```swift
class Vector2D {
    private var vec: [[Int]]
    private var row = 0
    private var col = 0

    init(_ vec: [[Int]]) {
        self.vec = vec
    }

    func next() -> Int {
        _ = hasNext()
        let val = vec[row][col]
        col += 1
        return val
    }

    func hasNext() -> Bool {
        while row < vec.count && col == vec[row].count {
            row += 1
            col = 0
        }
        return row < vec.count
    }
}
```

```rust
struct Vector2D {
    vec: Vec<Vec<i32>>,
    row: usize,
    col: usize,
}

impl Vector2D {
    fn new(vec: Vec<Vec<i32>>) -> Self {
        Self { vec, row: 0, col: 0 }
    }

    fn next(&mut self) -> i32 {
        self.has_next();
        let val = self.vec[self.row][self.col];
        self.col += 1;
        val
    }

    fn has_next(&mut self) -> bool {
        while self.row < self.vec.len() && self.col == self.vec[self.row].len() {
            self.row += 1;
            self.col = 0;
        }
        self.row < self.vec.len()
    }
}
```

```typescript
class Vector2D {
    private vec: number[][];
    private row: number;
    private col: number;

    /**
     * @param {number[][]} vec
     */
    constructor(vec: number[][]) {
        this.vec = vec;
        this.row = 0;
        this.col = 0;
    }

    /**
     * @return {number}
     */
    next(): number {
        this.hasNext();
        return this.vec[this.row][this.col++];
    }

    /**
     * @return {boolean}
     */
    hasNext(): boolean {
        while (
            this.row < this.vec.length &&
            this.col === this.vec[this.row].length
        ) {
            this.row++;
            this.col = 0;
        }
        return this.row < this.vec.length;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(1)$ for the constructor; $O(1)$ amortized ($O(v)$ worst-case) for `next()` and `hasNext()`.
- Space complexity: $O(1)$ extra space (ignoring the reference to the input vector).

> Where $v$ is the number of rows (inner vectors) in `vec`.

---

## Common Pitfalls

### Skipping Only One Empty Row with `if` Instead of `while`

Using an `if` check instead of a `while` loop when `col == len(vec[row])` fails whenever two or more consecutive empty rows appear (such as `[[], [], [1]]`). Always use a `while` loop so any run of consecutive empty rows is skipped in one step.

### Assuming `hasNext()` Is Called Before Every `next()`

Callers are allowed to invoke `next()` directly without calling `hasNext()` first whenever a value is guaranteed to exist. If empty-row skipping only happens inside `hasNext()` and `next()` does not invoke `hasNext()` (or a shared advance helper), `next()` will index out of bounds on leading or intermediate empty rows.

### Failing to Reset `col` to `0` When Moving to the Next Row

After finishing a non-empty row, incrementing `row` without resetting `col = 0` causes the iterator to skip elements at the start of the next row or go out of bounds if the next row is shorter. Always reset `col = 0` immediately whenever `row` is incremented.
