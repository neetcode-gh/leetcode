## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Iterator Pattern** - Implementing `next()` and `hasNext()` on top of another iterator
- **Class Design** - State is kept in fields between method calls
- **Buffering** - Holding one value in advance is what makes `peek()` possible

---

## 1. Copy Everything Into a List

### Intuition

The wrapped iterator can only move forward, so we cannot look at the next value without taking it. The most direct fix is to take every value out up front and store it in a list. After that, an index into the list is the iterator's position: `peek()` reads the list at the index, `next()` reads it and moves the index, and `hasNext()` checks whether the index is still inside the list.

### Algorithm

1. In the constructor, call the given iterator's `hasNext()` and `next()` until it is exhausted, and append each value to a list `items`.
2. Keep an `index`, starting at `0`.
3. `peek()` returns `items[index]` without changing `index`.
4. `next()` returns `items[index]` and then increments `index`.
5. `hasNext()` returns `true` while `index < items.length`.

::tabs-start

```python
class PeekingIterator:
    def __init__(self, iterator: Iterator):
        self.items = []
        while iterator.hasNext():
            self.items.append(iterator.next())
        self.index = 0

    def peek(self) -> int:
        return self.items[self.index]

    def next(self) -> int:
        val = self.items[self.index]
        self.index += 1
        return val

    def hasNext(self) -> bool:
        return self.index < len(self.items)
```

```java
class PeekingIterator implements Iterator<Integer> {
    private final List<Integer> items = new ArrayList<>();
    private int index = 0;

    public PeekingIterator(Iterator<Integer> iterator) {
        while (iterator.hasNext()) {
            items.add(iterator.next());
        }
    }

    public Integer peek() {
        return items.get(index);
    }

    @Override
    public Integer next() {
        return items.get(index++);
    }

    @Override
    public boolean hasNext() {
        return index < items.size();
    }
}
```

```cpp
class PeekingIterator : public Iterator {
    vector<int> items;
    int index = 0;

public:
    PeekingIterator(const vector<int>& nums) : Iterator(nums) {
        while (Iterator::hasNext()) {
            items.push_back(Iterator::next());
        }
    }

    int peek() {
        return items[index];
    }

    int next() {
        return items[index++];
    }

    bool hasNext() const {
        return index < (int)items.size();
    }
};
```

```javascript
class PeekingIterator {
    /**
     * @param {Iterator} iterator
     */
    constructor(iterator) {
        this.items = [];
        while (iterator.hasNext()) {
            this.items.push(iterator.next());
        }
        this.index = 0;
    }

    /**
     * @return {number}
     */
    peek() {
        return this.items[this.index];
    }

    /**
     * @return {number}
     */
    next() {
        return this.items[this.index++];
    }

    /**
     * @return {boolean}
     */
    hasNext() {
        return this.index < this.items.length;
    }
}
```

```csharp
class PeekingIterator {
    private readonly List<int> items = new List<int>();
    private int index = 0;

    public PeekingIterator(IEnumerator<int> iterator) {
        do {
            items.Add(iterator.Current);
        } while (iterator.MoveNext());
    }

    public int Peek() {
        return items[index];
    }

    public int Next() {
        return items[index++];
    }

    public bool HasNext() {
        return index < items.Count;
    }
}
```

```go
type PeekingIterator struct {
    items []int
    index int
}

func Constructor(iter *Iterator) *PeekingIterator {
    items := []int{}
    for iter.hasNext() {
        items = append(items, iter.next())
    }
    return &PeekingIterator{items: items}
}

func (this *PeekingIterator) hasNext() bool {
    return this.index < len(this.items)
}

func (this *PeekingIterator) next() int {
    val := this.items[this.index]
    this.index++
    return val
}

func (this *PeekingIterator) peek() int {
    return this.items[this.index]
}
```

```kotlin
class PeekingIterator(iterator: Iterator<Int>) : Iterator<Int> {
    private val items = ArrayList<Int>()
    private var index = 0

    init {
        while (iterator.hasNext()) {
            items.add(iterator.next())
        }
    }

    fun peek(): Int {
        return items[index]
    }

    override fun next(): Int {
        return items[index++]
    }

    override fun hasNext(): Boolean {
        return index < items.size
    }
}
```

```swift
class PeekingIterator {
    private var items: [Int] = []
    private var index = 0

    init(_ arr: IndexingIterator<Array<Int>>) {
        var iterator = arr
        while let val = iterator.next() {
            items.append(val)
        }
    }

    func next() -> Int {
        let val = items[index]
        index += 1
        return val
    }

    func peek() -> Int {
        return items[index]
    }

    func hasNext() -> Bool {
        return index < items.count
    }
}
```

```rust
struct PeekingIterator {
    items: Vec<i32>,
    index: usize,
}

impl PeekingIterator {
    fn new(iter: std::vec::IntoIter<i32>) -> Self {
        PeekingIterator {
            items: iter.collect(),
            index: 0,
        }
    }

    fn peek(&mut self) -> i32 {
        self.items[self.index]
    }

    fn next(&mut self) -> i32 {
        let val = self.items[self.index];
        self.index += 1;
        val
    }

    fn has_next(&self) -> bool {
        self.index < self.items.len()
    }
}
```

```typescript
class PeekingIterator {
    private items: number[] = [];
    private index = 0;

    constructor(iterator: Iterator) {
        while (iterator.hasNext()) {
            this.items.push(iterator.next());
        }
    }

    peek(): number {
        return this.items[this.index];
    }

    next(): number {
        return this.items[this.index++];
    }

    hasNext(): boolean {
        return this.index < this.items.length;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$ for the constructor and $O(1)$ for each of `peek()`, `next()` and `hasNext()`
- Space complexity: $O(n)$

> Where $n$ is the number of elements in the given iterator.

---

## 2. Cache One Element Ahead

### Intuition

We only ever need to see one element ahead, so there is no reason to store the rest. Keep a single buffered value: the element that the next call to `next()` should return. `peek()` just reports it. When `next()` hands it out, we immediately pull the following element from the wrapped iterator into the buffer, or mark the buffer empty if the iterator is finished. Then `hasNext()` only has to check whether the buffer holds a value.

### Algorithm

1. Keep the wrapped `iterator`, a buffered `value` and a flag telling whether the buffer is full.
2. Define a helper that refills the buffer: if the wrapped iterator `hasNext()`, store its `next()` in the buffer, otherwise mark the buffer empty.
3. Call the helper in the constructor so the first element is buffered right away.
4. `peek()` returns the buffered value.
5. `next()` saves the buffered value, refills the buffer, and returns the saved value.
6. `hasNext()` returns whether the buffer is full.

::tabs-start

```python
class PeekingIterator:
    def __init__(self, iterator: Iterator):
        self.iterator = iterator
        self.has_value = False
        self.value = 0
        self._advance()

    def _advance(self) -> None:
        self.has_value = self.iterator.hasNext()
        if self.has_value:
            self.value = self.iterator.next()

    def peek(self) -> int:
        return self.value

    def next(self) -> int:
        val = self.value
        self._advance()
        return val

    def hasNext(self) -> bool:
        return self.has_value
```

```java
class PeekingIterator implements Iterator<Integer> {
    private final Iterator<Integer> iterator;
    private Integer peeked;

    public PeekingIterator(Iterator<Integer> iterator) {
        this.iterator = iterator;
        peeked = iterator.hasNext() ? iterator.next() : null;
    }

    public Integer peek() {
        return peeked;
    }

    @Override
    public Integer next() {
        Integer value = peeked;
        peeked = iterator.hasNext() ? iterator.next() : null;
        return value;
    }

    @Override
    public boolean hasNext() {
        return peeked != null;
    }
}
```

```cpp
class PeekingIterator : public Iterator {
    bool hasValue = false;
    int value = 0;

    void advance() {
        hasValue = Iterator::hasNext();
        if (hasValue) {
            value = Iterator::next();
        }
    }

public:
    PeekingIterator(const vector<int>& nums) : Iterator(nums) {
        advance();
    }

    int peek() {
        return value;
    }

    int next() {
        int val = value;
        advance();
        return val;
    }

    bool hasNext() const {
        return hasValue;
    }
};
```

```javascript
class PeekingIterator {
    /**
     * @param {Iterator} iterator
     */
    constructor(iterator) {
        this.iterator = iterator;
        this.hasValue = false;
        this.value = 0;
        this.advance();
    }

    advance() {
        this.hasValue = this.iterator.hasNext();
        if (this.hasValue) {
            this.value = this.iterator.next();
        }
    }

    /**
     * @return {number}
     */
    peek() {
        return this.value;
    }

    /**
     * @return {number}
     */
    next() {
        const val = this.value;
        this.advance();
        return val;
    }

    /**
     * @return {boolean}
     */
    hasNext() {
        return this.hasValue;
    }
}
```

```csharp
class PeekingIterator {
    private readonly IEnumerator<int> iterator;
    private bool hasNext = true;

    public PeekingIterator(IEnumerator<int> iterator) {
        this.iterator = iterator;
    }

    public int Peek() {
        return iterator.Current;
    }

    public int Next() {
        int value = iterator.Current;
        hasNext = iterator.MoveNext();
        return value;
    }

    public bool HasNext() {
        return hasNext;
    }
}
```

```go
type PeekingIterator struct {
    iter     *Iterator
    hasValue bool
    value    int
}

func Constructor(iter *Iterator) *PeekingIterator {
    p := &PeekingIterator{iter: iter}
    p.advance()
    return p
}

func (this *PeekingIterator) advance() {
    this.hasValue = this.iter.hasNext()
    if this.hasValue {
        this.value = this.iter.next()
    }
}

func (this *PeekingIterator) hasNext() bool {
    return this.hasValue
}

func (this *PeekingIterator) next() int {
    val := this.value
    this.advance()
    return val
}

func (this *PeekingIterator) peek() int {
    return this.value
}
```

```kotlin
class PeekingIterator(private val iterator: Iterator<Int>) : Iterator<Int> {
    private var peeked: Int? = if (iterator.hasNext()) iterator.next() else null

    fun peek(): Int {
        return peeked!!
    }

    override fun next(): Int {
        val value = peeked!!
        peeked = if (iterator.hasNext()) iterator.next() else null
        return value
    }

    override fun hasNext(): Boolean {
        return peeked != null
    }
}
```

```swift
class PeekingIterator {
    private var iterator: IndexingIterator<Array<Int>>
    private var peeked: Int?

    init(_ arr: IndexingIterator<Array<Int>>) {
        iterator = arr
        peeked = iterator.next()
    }

    func next() -> Int {
        let value = peeked!
        peeked = iterator.next()
        return value
    }

    func peek() -> Int {
        return peeked!
    }

    func hasNext() -> Bool {
        return peeked != nil
    }
}
```

```rust
struct PeekingIterator {
    iter: std::vec::IntoIter<i32>,
    peeked: Option<i32>,
}

impl PeekingIterator {
    fn new(mut iter: std::vec::IntoIter<i32>) -> Self {
        let peeked = iter.next();
        PeekingIterator { iter, peeked }
    }

    fn peek(&mut self) -> i32 {
        self.peeked.unwrap()
    }

    fn next(&mut self) -> i32 {
        let value = self.peeked.unwrap();
        self.peeked = self.iter.next();
        value
    }

    fn has_next(&self) -> bool {
        self.peeked.is_some()
    }
}
```

```typescript
class PeekingIterator {
    private iterator: Iterator;
    private hasValue = false;
    private value = 0;

    constructor(iterator: Iterator) {
        this.iterator = iterator;
        this.advance();
    }

    private advance(): void {
        this.hasValue = this.iterator.hasNext();
        if (this.hasValue) {
            this.value = this.iterator.next();
        }
    }

    peek(): number {
        return this.value;
    }

    next(): number {
        const val = this.value;
        this.advance();
        return val;
    }

    hasNext(): boolean {
        return this.hasValue;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(1)$ for each of the constructor, `peek()`, `next()` and `hasNext()`
- Space complexity: $O(1)$

---

## Common Pitfalls

### Skipping the First Element in C#

The C# driver calls `MoveNext()` once before it passes the nonempty iterator to the constructor. Both approaches can read `Current` immediately. Calling `MoveNext()` again in the constructor would skip the first value. If you create your own enumerator with `GetEnumerator()`, call `MoveNext()` and check that it returns `true` before passing it in.

### Calling `next()` on the Wrapped Iterator When `peek()` Is Called Twice

If `peek()` is implemented by taking a value from the wrapped iterator each time, the second `peek()` skips an element. Take the value once, store it, and return the stored value on every later `peek()`.

### Returning the Buffered Value Without Refilling

After `next()` hands out the buffered value, the buffer has to be refilled (or marked empty). Forgetting this makes `next()` return the same element again and `hasNext()` stay `true` forever.

### Checking Only the Wrapped Iterator in `hasNext()`

The wrapped iterator can be exhausted while a value is still waiting in the buffer. `hasNext()` must look at the buffer as well, not only at the wrapped iterator's `hasNext()`.
