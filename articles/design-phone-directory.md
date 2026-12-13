## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Hash Sets** - Tracking membership and performing $O(1)$ insertions, deletions, and lookups
- **Stacks / Queues** - Maintaining a pool of available or recycled slots in $O(1)$ time
- **Boolean Arrays** - Indexing slot availability directly by number in $O(1)$ worst-case time

---

## 1. Hash Set

### Intuition

Since `get()` is allowed to return any unassigned phone number, we can store all currently available numbers in a single hash set. Checking whether a slot is free is a membership query, releasing a slot simply inserts it back into the set (automatically ignoring duplicate releases), and assigning a slot removes and returns any element from the set.

### Algorithm

1. In the constructor, insert every integer from `0` to `maxNumbers - 1` into a hash set `available`.
2. For `get()`:
   - If `available` is empty, return `-1`.
   - Otherwise, remove and return an arbitrary element from `available`.
3. For `check(number)`:
   - Return whether `number` is present in `available`.
4. For `release(number)`:
   - Insert `number` into `available`.

::tabs-start

```python
class PhoneDirectory:

    def __init__(self, maxNumbers: int):
        self.available = set(range(maxNumbers))

    def get(self) -> int:
        if not self.available:
            return -1
        return self.available.pop()

    def check(self, number: int) -> bool:
        return number in self.available

    def release(self, number: int) -> None:
        self.available.add(number)
```

```java
public class PhoneDirectory {
    private Set<Integer> available;

    public PhoneDirectory(int maxNumbers) {
        available = new HashSet<>();
        for (int i = 0; i < maxNumbers; i++) {
            available.add(i);
        }
    }

    public int get() {
        if (available.isEmpty()) {
            return -1;
        }
        int slot = available.iterator().next();
        available.remove(slot);
        return slot;
    }

    public boolean check(int number) {
        return available.contains(number);
    }

    public void release(int number) {
        available.add(number);
    }
}
```

```cpp
class PhoneDirectory {
private:
    unordered_set<int> available;

public:
    PhoneDirectory(int maxNumbers) {
        for (int i = 0; i < maxNumbers; i++) {
            available.insert(i);
        }
    }

    int get() {
        if (available.empty()) {
            return -1;
        }
        int slot = *available.begin();
        available.erase(slot);
        return slot;
    }

    bool check(int number) {
        return available.count(number) > 0;
    }

    void release(int number) {
        available.insert(number);
    }
};
```

```javascript
class PhoneDirectory {
    /**
     * @param {number} maxNumbers
     */
    constructor(maxNumbers) {
        this.available = new Set();
        for (let i = 0; i < maxNumbers; i++) {
            this.available.add(i);
        }
    }

    /**
     * @return {number}
     */
    get() {
        if (this.available.size === 0) {
            return -1;
        }
        const slot = this.available.values().next().value;
        this.available.delete(slot);
        return slot;
    }

    /**
     * @param {number} number
     * @return {boolean}
     */
    check(number) {
        return this.available.has(number);
    }

    /**
     * @param {number} number
     * @return {void}
     */
    release(number) {
        this.available.add(number);
    }
}
```

```csharp
public class PhoneDirectory {
    private HashSet<int> available;

    public PhoneDirectory(int maxNumbers) {
        available = new HashSet<int>();
        for (int i = 0; i < maxNumbers; i++) {
            available.Add(i);
        }
    }

    public int get() {
        if (available.Count == 0) {
            return -1;
        }
        var enumerator = available.GetEnumerator();
        enumerator.MoveNext();
        int slot = enumerator.Current;
        available.Remove(slot);
        return slot;
    }

    public bool check(int number) {
        return available.Contains(number);
    }

    public void release(int number) {
        available.Add(number);
    }
}
```

```go
type PhoneDirectory struct {
    available map[int]struct{}
}

func Constructor(maxNumbers int) PhoneDirectory {
    available := make(map[int]struct{}, maxNumbers)
    for i := 0; i < maxNumbers; i++ {
        available[i] = struct{}{}
    }
    return PhoneDirectory{available: available}
}

func (this *PhoneDirectory) Get() int {
    for slot := range this.available {
        delete(this.available, slot)
        return slot
    }
    return -1
}

func (this *PhoneDirectory) Check(number int) bool {
    _, ok := this.available[number]
    return ok
}

func (this *PhoneDirectory) Release(number int) {
    this.available[number] = struct{}{}
}
```

```kotlin
class PhoneDirectory(maxNumbers: Int) {
    private val available = HashSet<Int>(maxNumbers)

    init {
        for (i in 0 until maxNumbers) {
            available.add(i)
        }
    }

    fun get(): Int {
        if (available.isEmpty()) {
            return -1
        }
        val slot = available.iterator().next()
        available.remove(slot)
        return slot
    }

    fun check(number: Int): Boolean {
        return available.contains(number)
    }

    fun release(number: Int) {
        available.add(number)
    }
}
```

```swift
class PhoneDirectory {
    private var available: Set<Int>

    init(_ maxNumbers: Int) {
        self.available = Set(0..<maxNumbers)
    }

    func get() -> Int {
        return available.popFirst() ?? -1
    }

    func check(_ number: Int) -> Bool {
        return available.contains(number)
    }

    func release(_ number: Int) {
        available.insert(number)
    }
}
```

```rust
use std::collections::HashSet;

struct PhoneDirectory {
    available: HashSet<i32>,
}

impl PhoneDirectory {
    fn new(max_numbers: i32) -> Self {
        let available: HashSet<i32> = (0..max_numbers).collect();
        PhoneDirectory { available }
    }

    fn get(&mut self) -> i32 {
        if let Some(&slot) = self.available.iter().next() {
            self.available.remove(&slot);
            slot
        } else {
            -1
        }
    }

    fn check(&self, number: i32) -> bool {
        self.available.contains(&number)
    }

    fn release(&mut self, number: i32) {
        self.available.insert(number);
    }
}
```

```typescript
class PhoneDirectory {
    private available: Set<number>;

    /**
     * @param {number} maxNumbers
     */
    constructor(maxNumbers: number) {
        this.available = new Set();
        for (let i = 0; i < maxNumbers; i++) {
            this.available.add(i);
        }
    }

    /**
     * @return {number}
     */
    get(): number {
        if (this.available.size === 0) {
            return -1;
        }
        const slot = this.available.values().next().value!;
        this.available.delete(slot);
        return slot;
    }

    /**
     * @param {number} number
     * @return {boolean}
     */
    check(number: number): boolean {
        return this.available.has(number);
    }

    /**
     * @param {number} number
     * @return {void}
     */
    release(number: number): void {
        this.available.add(number);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity:
  - $O(n)$ for initialization.
  - $O(1)$ average time for `get`, `check`, and `release`.
- Space complexity: $O(n)$ to store all slots in the hash set.

> Where $n$ is `maxNumbers`.

---

## 2. Stack + Boolean Array

### Intuition

Hash sets carry hashing overhead and only guarantee $O(1)$ average time. Because slot numbers lie in the fixed contiguous range `[0, maxNumbers - 1]`, we can replace the hash set with a boolean array `isAvailable` for direct $O(1)$ lookups and a stack `available` holding all free slots for strict $O(1)$ pops and pushes. When releasing a slot, we check `isAvailable[number]` first so we never push a duplicate slot onto the stack.

### Algorithm

1. In the constructor:
   - Initialize a boolean array `isAvailable` of length `maxNumbers` filled with `true`.
   - Initialize a stack `available` with numbers `maxNumbers - 1` down to `0`.
2. For `get()`:
   - If `available` is empty, return `-1`.
   - Pop `slot` from `available`, set `isAvailable[slot] = false`, and return `slot`.
3. For `check(number)`:
   - Return `isAvailable[number]`.
4. For `release(number)`:
   - If `isAvailable[number]` is `false`, set `isAvailable[number] = true` and push `number` onto `available`.

::tabs-start

```python
class PhoneDirectory:

    def __init__(self, maxNumbers: int):
        self.is_available = [True] * maxNumbers
        self.available = list(range(maxNumbers - 1, -1, -1))

    def get(self) -> int:
        if not self.available:
            return -1
        slot = self.available.pop()
        self.is_available[slot] = False
        return slot

    def check(self, number: int) -> bool:
        return self.is_available[number]

    def release(self, number: int) -> None:
        if not self.is_available[number]:
            self.is_available[number] = True
            self.available.append(number)
```

```java
public class PhoneDirectory {
    private boolean[] isAvailable;
    private Deque<Integer> available;

    public PhoneDirectory(int maxNumbers) {
        isAvailable = new boolean[maxNumbers];
        available = new ArrayDeque<>(maxNumbers);
        Arrays.fill(isAvailable, true);
        for (int i = maxNumbers - 1; i >= 0; i--) {
            available.push(i);
        }
    }

    public int get() {
        if (available.isEmpty()) {
            return -1;
        }
        int slot = available.pop();
        isAvailable[slot] = false;
        return slot;
    }

    public boolean check(int number) {
        return isAvailable[number];
    }

    public void release(int number) {
        if (!isAvailable[number]) {
            isAvailable[number] = true;
            available.push(number);
        }
    }
}
```

```cpp
class PhoneDirectory {
private:
    vector<bool> isAvailable;
    vector<int> available;

public:
    PhoneDirectory(int maxNumbers) : isAvailable(maxNumbers, true) {
        available.reserve(maxNumbers);
        for (int i = maxNumbers - 1; i >= 0; i--) {
            available.push_back(i);
        }
    }

    int get() {
        if (available.empty()) {
            return -1;
        }
        int slot = available.back();
        available.pop_back();
        isAvailable[slot] = false;
        return slot;
    }

    bool check(int number) {
        return isAvailable[number];
    }

    void release(int number) {
        if (!isAvailable[number]) {
            isAvailable[number] = true;
            available.push_back(number);
        }
    }
};
```

```javascript
class PhoneDirectory {
    /**
     * @param {number} maxNumbers
     */
    constructor(maxNumbers) {
        this.isAvailable = new Array(maxNumbers).fill(true);
        this.available = [];
        for (let i = maxNumbers - 1; i >= 0; i--) {
            this.available.push(i);
        }
    }

    /**
     * @return {number}
     */
    get() {
        if (this.available.length === 0) {
            return -1;
        }
        const slot = this.available.pop();
        this.isAvailable[slot] = false;
        return slot;
    }

    /**
     * @param {number} number
     * @return {boolean}
     */
    check(number) {
        return this.isAvailable[number];
    }

    /**
     * @param {number} number
     * @return {void}
     */
    release(number) {
        if (!this.isAvailable[number]) {
            this.isAvailable[number] = true;
            this.available.push(number);
        }
    }
}
```

```csharp
public class PhoneDirectory {
    private bool[] isAvailable;
    private Stack<int> available;

    public PhoneDirectory(int maxNumbers) {
        isAvailable = new bool[maxNumbers];
        available = new Stack<int>(maxNumbers);
        for (int i = maxNumbers - 1; i >= 0; i--) {
            isAvailable[i] = true;
            available.Push(i);
        }
    }

    public int get() {
        if (available.Count == 0) {
            return -1;
        }
        int slot = available.Pop();
        isAvailable[slot] = false;
        return slot;
    }

    public bool check(int number) {
        return isAvailable[number];
    }

    public void release(int number) {
        if (!isAvailable[number]) {
            isAvailable[number] = true;
            available.Push(number);
        }
    }
}
```

```go
type PhoneDirectory struct {
    isAvailable []bool
    available   []int
}

func Constructor(maxNumbers int) PhoneDirectory {
    isAvailable := make([]bool, maxNumbers)
    available := make([]int, maxNumbers)
    for i := 0; i < maxNumbers; i++ {
        isAvailable[i] = true
        available[i] = maxNumbers - 1 - i
    }
    return PhoneDirectory{
        isAvailable: isAvailable,
        available:   available,
    }
}

func (this *PhoneDirectory) Get() int {
    n := len(this.available)
    if n == 0 {
        return -1
    }
    slot := this.available[n-1]
    this.available = this.available[:n-1]
    this.isAvailable[slot] = false
    return slot
}

func (this *PhoneDirectory) Check(number int) bool {
    return this.isAvailable[number]
}

func (this *PhoneDirectory) Release(number int) {
    if !this.isAvailable[number] {
        this.isAvailable[number] = true
        this.available = append(this.available, number)
    }
}
```

```kotlin
class PhoneDirectory(maxNumbers: Int) {
    private val isAvailable = BooleanArray(maxNumbers) { true }
    private val available = mutableListOf<Int>()

    init {
        for (i in maxNumbers - 1 downTo 0) {
            available.add(i)
        }
    }

    fun get(): Int {
        if (available.isEmpty()) {
            return -1
        }
        val slot = available.removeAt(available.size - 1)
        isAvailable[slot] = false
        return slot
    }

    fun check(number: Int): Boolean {
        return isAvailable[number]
    }

    fun release(number: Int) {
        if (!isAvailable[number]) {
            isAvailable[number] = true
            available.add(number)
        }
    }
}
```

```swift
class PhoneDirectory {
    private var isAvailable: [Bool]
    private var available: [Int]

    init(_ maxNumbers: Int) {
        self.isAvailable = Array(repeating: true, count: maxNumbers)
        self.available = Array((0..<maxNumbers).reversed())
    }

    func get() -> Int {
        guard let slot = available.popLast() else {
            return -1
        }
        isAvailable[slot] = false
        return slot
    }

    func check(_ number: Int) -> Bool {
        return isAvailable[number]
    }

    func release(_ number: Int) {
        if !isAvailable[number] {
            isAvailable[number] = true
            available.append(number)
        }
    }
}
```

```rust
struct PhoneDirectory {
    is_available: Vec<bool>,
    available: Vec<i32>,
}

impl PhoneDirectory {
    fn new(max_numbers: i32) -> Self {
        let n = max_numbers as usize;
        PhoneDirectory {
            is_available: vec![true; n],
            available: (0..max_numbers).rev().collect(),
        }
    }

    fn get(&mut self) -> i32 {
        if let Some(slot) = self.available.pop() {
            self.is_available[slot as usize] = false;
            slot
        } else {
            -1
        }
    }

    fn check(&self, number: i32) -> bool {
        self.is_available[number as usize]
    }

    fn release(&mut self, number: i32) {
        let idx = number as usize;
        if !self.is_available[idx] {
            self.is_available[idx] = true;
            self.available.push(number);
        }
    }
}
```

```typescript
class PhoneDirectory {
    private isAvailable: boolean[];
    private available: number[];

    /**
     * @param {number} maxNumbers
     */
    constructor(maxNumbers: number) {
        this.isAvailable = new Array(maxNumbers).fill(true);
        this.available = [];
        for (let i = maxNumbers - 1; i >= 0; i--) {
            this.available.push(i);
        }
    }

    /**
     * @return {number}
     */
    get(): number {
        if (this.available.length === 0) {
            return -1;
        }
        const slot = this.available.pop()!;
        this.isAvailable[slot] = false;
        return slot;
    }

    /**
     * @param {number} number
     * @return {boolean}
     */
    check(number: number): boolean {
        return this.isAvailable[number];
    }

    /**
     * @param {number} number
     * @return {void}
     */
    release(number: number): void {
        if (!this.isAvailable[number]) {
            this.isAvailable[number] = true;
            this.available.push(number);
        }
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity:
  - $O(n)$ for initialization.
  - $O(1)$ worst-case time for `get`, `check`, and `release`.
- Space complexity: $O(n)$ for the stack and boolean array.

> Where $n$ is `maxNumbers`.

---

## 3. Lazy Allocation (Counter + Stack + Hash Set)

### Intuition

Both previous approaches spend $O(n)$ time and memory during initialization even if `maxNumbers` is huge and only a handful of numbers are ever requested. Instead, we can allocate numbers lazily using a counter `nextNum` starting at `0`. Any number not in our `used` hash set is available. When `get()` is called, we first reuse a number from a `recycled` stack of released slots; if `recycled` is empty, we dispense `nextNum` and increment it. This achieves $O(1)$ initialization and memory proportional only to the number of slots actually used.

### Algorithm

1. In the constructor, store `maxNumbers`, initialize `nextNum = 0`, an empty stack `recycled`, and an empty hash set `used`.
2. For `get()`:
   - If `recycled` is not empty, pop `slot`, add it to `used`, and return `slot`.
   - Else if `nextNum < maxNumbers`, let `slot = nextNum`, increment `nextNum`, add `slot` to `used`, and return `slot`.
   - Else return `-1`.
3. For `check(number)`:
   - Return whether `number` is not in `used`.
4. For `release(number)`:
   - If `number` is in `used`, remove it from `used` and push it onto `recycled`.

::tabs-start

```python
class PhoneDirectory:

    def __init__(self, maxNumbers: int):
        self.max_numbers = maxNumbers
        self.next_num = 0
        self.recycled = []
        self.used = set()

    def get(self) -> int:
        if self.recycled:
            slot = self.recycled.pop()
        elif self.next_num < self.max_numbers:
            slot = self.next_num
            self.next_num += 1
        else:
            return -1
        self.used.add(slot)
        return slot

    def check(self, number: int) -> bool:
        return number not in self.used

    def release(self, number: int) -> None:
        if number in self.used:
            self.used.remove(number)
            self.recycled.append(number)
```

```java
public class PhoneDirectory {
    private int maxNumbers;
    private int nextNum;
    private Deque<Integer> recycled;
    private Set<Integer> used;

    public PhoneDirectory(int maxNumbers) {
        this.maxNumbers = maxNumbers;
        this.nextNum = 0;
        this.recycled = new ArrayDeque<>();
        this.used = new HashSet<>();
    }

    public int get() {
        int slot;
        if (!recycled.isEmpty()) {
            slot = recycled.pop();
        } else if (nextNum < maxNumbers) {
            slot = nextNum++;
        } else {
            return -1;
        }
        used.add(slot);
        return slot;
    }

    public boolean check(int number) {
        return !used.contains(number);
    }

    public void release(int number) {
        if (used.remove(number)) {
            recycled.push(number);
        }
    }
}
```

```cpp
class PhoneDirectory {
private:
    int maxNumbers;
    int nextNum;
    vector<int> recycled;
    unordered_set<int> used;

public:
    PhoneDirectory(int maxNumbers) : maxNumbers(maxNumbers), nextNum(0) {}

    int get() {
        int slot;
        if (!recycled.empty()) {
            slot = recycled.back();
            recycled.pop_back();
        } else if (nextNum < maxNumbers) {
            slot = nextNum++;
        } else {
            return -1;
        }
        used.insert(slot);
        return slot;
    }

    bool check(int number) {
        return used.find(number) == used.end();
    }

    void release(int number) {
        if (used.erase(number) > 0) {
            recycled.push_back(number);
        }
    }
};
```

```javascript
class PhoneDirectory {
    /**
     * @param {number} maxNumbers
     */
    constructor(maxNumbers) {
        this.maxNumbers = maxNumbers;
        this.nextNum = 0;
        this.recycled = [];
        this.used = new Set();
    }

    /**
     * @return {number}
     */
    get() {
        let slot;
        if (this.recycled.length > 0) {
            slot = this.recycled.pop();
        } else if (this.nextNum < this.maxNumbers) {
            slot = this.nextNum++;
        } else {
            return -1;
        }
        this.used.add(slot);
        return slot;
    }

    /**
     * @param {number} number
     * @return {boolean}
     */
    check(number) {
        return !this.used.has(number);
    }

    /**
     * @param {number} number
     * @return {void}
     */
    release(number) {
        if (this.used.delete(number)) {
            this.recycled.push(number);
        }
    }
}
```

```csharp
public class PhoneDirectory {
    private int maxNumbers;
    private int nextNum;
    private Stack<int> recycled;
    private HashSet<int> used;

    public PhoneDirectory(int maxNumbers) {
        this.maxNumbers = maxNumbers;
        this.nextNum = 0;
        this.recycled = new Stack<int>();
        this.used = new HashSet<int>();
    }

    public int get() {
        int slot;
        if (recycled.Count > 0) {
            slot = recycled.Pop();
        } else if (nextNum < maxNumbers) {
            slot = nextNum++;
        } else {
            return -1;
        }
        used.Add(slot);
        return slot;
    }

    public bool check(int number) {
        return !used.Contains(number);
    }

    public void release(int number) {
        if (used.Remove(number)) {
            recycled.Push(number);
        }
    }
}
```

```go
type PhoneDirectory struct {
    maxNumbers int
    nextNum    int
    recycled   []int
    used       map[int]struct{}
}

func Constructor(maxNumbers int) PhoneDirectory {
    return PhoneDirectory{
        maxNumbers: maxNumbers,
        nextNum:    0,
        recycled:   make([]int, 0),
        used:       make(map[int]struct{}),
    }
}

func (this *PhoneDirectory) Get() int {
    var slot int
    if n := len(this.recycled); n > 0 {
        slot = this.recycled[n-1]
        this.recycled = this.recycled[:n-1]
    } else if this.nextNum < this.maxNumbers {
        slot = this.nextNum
        this.nextNum++
    } else {
        return -1
    }
    this.used[slot] = struct{}{}
    return slot
}

func (this *PhoneDirectory) Check(number int) bool {
    _, ok := this.used[number]
    return !ok
}

func (this *PhoneDirectory) Release(number int) {
    if _, ok := this.used[number]; ok {
        delete(this.used, number)
        this.recycled = append(this.recycled, number)
    }
}
```

```kotlin
class PhoneDirectory(private val maxNumbers: Int) {
    private var nextNum = 0
    private val recycled = mutableListOf<Int>()
    private val used = HashSet<Int>()

    fun get(): Int {
        val slot = when {
            recycled.isNotEmpty() -> recycled.removeAt(recycled.size - 1)
            nextNum < maxNumbers -> nextNum++
            else -> return -1
        }
        used.add(slot)
        return slot
    }

    fun check(number: Int): Boolean {
        return !used.contains(number)
    }

    fun release(number: Int) {
        if (used.remove(number)) {
            recycled.add(number)
        }
    }
}
```

```swift
class PhoneDirectory {
    private let maxNumbers: Int
    private var nextNum = 0
    private var recycled: [Int] = []
    private var used: Set<Int> = []

    init(_ maxNumbers: Int) {
        self.maxNumbers = maxNumbers
    }

    func get() -> Int {
        let slot: Int
        if let num = recycled.popLast() {
            slot = num
        } else if nextNum < maxNumbers {
            slot = nextNum
            nextNum += 1
        } else {
            return -1
        }
        used.insert(slot)
        return slot
    }

    func check(_ number: Int) -> Bool {
        return !used.contains(number)
    }

    func release(_ number: Int) {
        if used.remove(number) != nil {
            recycled.append(number)
        }
    }
}
```

```rust
use std::collections::HashSet;

struct PhoneDirectory {
    max_numbers: i32,
    next_num: i32,
    recycled: Vec<i32>,
    used: HashSet<i32>,
}

impl PhoneDirectory {
    fn new(max_numbers: i32) -> Self {
        PhoneDirectory {
            max_numbers,
            next_num: 0,
            recycled: Vec::new(),
            used: HashSet::new(),
        }
    }

    fn get(&mut self) -> i32 {
        let slot = if let Some(num) = self.recycled.pop() {
            num
        } else if self.next_num < self.max_numbers {
            let num = self.next_num;
            self.next_num += 1;
            num
        } else {
            return -1;
        };
        self.used.insert(slot);
        slot
    }

    fn check(&self, number: i32) -> bool {
        !self.used.contains(&number)
    }

    fn release(&mut self, number: i32) {
        if self.used.remove(&number) {
            self.recycled.push(number);
        }
    }
}
```

```typescript
class PhoneDirectory {
    private maxNumbers: number;
    private nextNum: number;
    private recycled: number[];
    private used: Set<number>;

    /**
     * @param {number} maxNumbers
     */
    constructor(maxNumbers: number) {
        this.maxNumbers = maxNumbers;
        this.nextNum = 0;
        this.recycled = [];
        this.used = new Set();
    }

    /**
     * @return {number}
     */
    get(): number {
        let slot: number;
        if (this.recycled.length > 0) {
            slot = this.recycled.pop()!;
        } else if (this.nextNum < this.maxNumbers) {
            slot = this.nextNum++;
        } else {
            return -1;
        }
        this.used.add(slot);
        return slot;
    }

    /**
     * @param {number} number
     * @return {boolean}
     */
    check(number: number): boolean {
        return !this.used.has(number);
    }

    /**
     * @param {number} number
     * @return {void}
     */
    release(number: number): void {
        if (this.used.delete(number)) {
            this.recycled.push(number);
        }
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity:
  - $O(1)$ for initialization.
  - $O(1)$ average time for `get`, `check`, and `release`.
- Space complexity: $O(\min(n, q))$ to store the used and recycled slots.

> Where $n$ is `maxNumbers` and $q$ is the number of `get` calls.

---

## Common Pitfalls

### Pushing Duplicate Numbers on Repeated `release` Calls

Calling `release(number)` on a slot that is already available (either never assigned or already released) must be a no-op. If you push `number` onto a stack or queue without first verifying it is currently assigned, subsequent `get()` calls will hand out the same number twice.

### Using a Linear Scan for `get()`

Scanning a boolean array from `0` to `maxNumbers - 1` on every `get()` call takes $O(n)$ per call and $O(n \cdot q)$ overall when slots fill up. Pairing the availability tracker with a stack, queue, or hash set keeps `get()` at $O(1)$.
