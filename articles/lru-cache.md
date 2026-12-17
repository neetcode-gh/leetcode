## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Doubly Linked Lists** - Implementing nodes with prev/next pointers for O(1) insertion and removal from both ends
- **Hash Maps** - Using dictionaries for O(1) key-to-node lookup to enable fast cache access
- **Data Structure Design** - Combining multiple data structures (hash map + linked list) to achieve desired time complexity for all operations

---

## 1. Brute Force

### Intuition

We store all `(key, value)` pairs in a list.  
To follow **LRU (Least Recently Used)** behavior:

- Whenever we **access** a key, we move it to the **end** of the list (most recently used).
- When inserting a new key:
    - If the key already exists → update its value and move it to the end.
    - If the cache is full → remove the **first** element (least recently used).
    - Then add the new key at the end.

### Algorithm

1. **Initialization**
    - Store the cache as a list.
    - Store the capacity.

2. **`get(key)`**
    - Loop through the list to find the key.
    - If found:
        - Remove it from its current position.
        - Append it to the end (mark as recently used).
        - Return its value.
    - If not found, return `-1`.

3. **`put(key, value)`**
    - Look for the key in the list.
        - If found:
            - Remove it.
            - Update the value.
            - Append it to the end.
            - Return.
    - If not found:
        - If the cache is full, remove the **first** element.
        - Append `[key, value]` to the end.

::tabs-start

```python
class LRUCache:

    def __init__(self, capacity: int):
        self.cache = []
        self.capacity = capacity

    def get(self, key: int) -> int:
        for i in range(len(self.cache)):
            if self.cache[i][0] == key:
                tmp = self.cache.pop(i)
                self.cache.append(tmp)
                return tmp[1]
        return -1

    def put(self, key: int, value: int) -> None:
        for i in range(len(self.cache)):
            if self.cache[i][0] == key:
                tmp = self.cache.pop(i)
                tmp[1] = value
                self.cache.append(tmp)
                return

        if self.capacity == len(self.cache):
            self.cache.pop(0)

        self.cache.append([key, value])
```

```java
public class LRUCache {

    private ArrayList<int[]> cache;
    private int capacity;

    public LRUCache(int capacity) {
        this.cache = new ArrayList<>();
        this.capacity = capacity;
    }

    public int get(int key) {
        for (int i = 0; i < cache.size(); i++) {
            if (cache.get(i)[0] == key) {
                int[] tmp = cache.remove(i);
                cache.add(tmp);
                return tmp[1];
            }
        }
        return -1;
    }

    public void put(int key, int value) {
        for (int i = 0; i < cache.size(); i++) {
            if (cache.get(i)[0] == key) {
                int[] tmp = cache.remove(i);
                tmp[1] = value;
                cache.add(tmp);
                return;
            }
        }

        if (capacity == cache.size()) {
            cache.remove(0);
        }

        cache.add(new int[]{key, value});
    }
}
```

```cpp
class LRUCache {
private:
    vector<pair<int, int>> cache;
    int capacity;

public:
    LRUCache(int capacity) {
        this->capacity = capacity;
    }

    int get(int key) {
        for (int i = 0; i < cache.size(); i++) {
            if (cache[i].first == key) {
                pair<int, int> tmp = cache[i];
                cache.erase(cache.begin() + i);
                cache.push_back(tmp);
                return tmp.second;
            }
        }
        return -1;
    }

    void put(int key, int value) {
        for (int i = 0; i < cache.size(); i++) {
            if (cache[i].first == key) {
                cache.erase(cache.begin() + i);
                cache.push_back({key, value});
                return;
            }
        }

        if (cache.size() == capacity) {
            cache.erase(cache.begin());
        }

        cache.push_back({key, value});
    }
};
```

```javascript
class LRUCache {
    /**
     * @param {number} capacity
     */
    constructor(capacity) {
        this.cache = [];
        this.capacity = capacity;
    }

    /**
     * @param {number} key
     * @return {number}
     */
    get(key) {
        for (let i = 0; i < this.cache.length; i++) {
            if (this.cache[i][0] === key) {
                let tmp = this.cache.splice(i, 1)[0];
                this.cache.push(tmp);
                return tmp[1];
            }
        }
        return -1;
    }

    /**
     * @param {number} key
     * @param {number} value
     * @return {void}
     */
    put(key, value) {
        for (let i = 0; i < this.cache.length; i++) {
            if (this.cache[i][0] === key) {
                this.cache.splice(i, 1);
                this.cache.push([key, value]);
                return;
            }
        }

        if (this.cache.length === this.capacity) {
            this.cache.shift();
        }

        this.cache.push([key, value]);
    }
}
```

```csharp
public class LRUCache {
    private List<KeyValuePair<int, int>> cache;
    private int capacity;

    public LRUCache(int capacity) {
        this.cache = new List<KeyValuePair<int, int>>();
        this.capacity = capacity;
    }

    public int Get(int key) {
        for (int i = 0; i < cache.Count; i++) {
            if (cache[i].Key == key) {
                var tmp = cache[i];
                cache.RemoveAt(i);
                cache.Add(tmp);
                return tmp.Value;
            }
        }
        return -1;
    }

    public void Put(int key, int value) {
        for (int i = 0; i < cache.Count; i++) {
            if (cache[i].Key == key) {
                cache.RemoveAt(i);
                cache.Add(new KeyValuePair<int, int>(key, value));
                return;
            }
        }

        if (cache.Count == capacity) {
            cache.RemoveAt(0);
        }

        cache.Add(new KeyValuePair<int, int>(key, value));
    }
}
```

```go
type LRUCache struct {
    cache    [][2]int
    capacity int
}

func Constructor(capacity int) LRUCache {
    return LRUCache{
        cache:    make([][2]int, 0),
        capacity: capacity,
    }
}

func (this *LRUCache) Get(key int) int {
    for i := range this.cache {
        if this.cache[i][0] == key {
            tmp := this.cache[i]
            this.cache = append(this.cache[:i], this.cache[i+1:]...)
            this.cache = append(this.cache, tmp)
            return tmp[1]
        }
    }
    return -1
}

func (this *LRUCache) Put(key int, value int) {
    for i := range this.cache {
        if this.cache[i][0] == key {
            tmp := this.cache[i]
            this.cache = append(this.cache[:i], this.cache[i+1:]...)
            tmp[1] = value
            this.cache = append(this.cache, tmp)
            return
        }
    }

    if len(this.cache) == this.capacity {
        this.cache = this.cache[1:]
    }

    this.cache = append(this.cache, [2]int{key, value})
}
```

```kotlin
class LRUCache(capacity: Int) {
    private val capacity = capacity
    private val cache = mutableListOf<Pair<Int, Int>>()

    fun get(key: Int): Int {
        for (i in cache.indices) {
            if (cache[i].first == key) {
                val tmp = cache.removeAt(i)
                cache.add(tmp)
                return tmp.second
            }
        }
        return -1
    }

    fun put(key: Int, value: Int) {
        for (i in cache.indices) {
            if (cache[i].first == key) {
                cache.removeAt(i)
                cache.add(Pair(key, value))
                return
            }
        }

        if (cache.size == capacity) {
            cache.removeAt(0)
        }

        cache.add(Pair(key, value))
    }
}
```

```swift
class LRUCache {
    private var cache: [(Int, Int)]
    private let capacity: Int

    init(_ capacity: Int) {
        self.cache = []
        self.capacity = capacity
    }

    func get(_ key: Int) -> Int {
        for i in 0..<cache.count {
            if cache[i].0 == key {
                let tmp = cache.remove(at: i)
                cache.append(tmp)
                return tmp.1
            }
        }
        return -1
    }

    func put(_ key: Int, _ value: Int) {
        for i in 0..<cache.count {
            if cache[i].0 == key {
                var tmp = cache.remove(at: i)
                tmp.1 = value
                cache.append(tmp)
                return
            }
        }

        if cache.count == capacity {
            cache.removeFirst()
        }

        cache.append((key, value))
    }
}
```

```rust
struct LRUCache {
    cache: Vec<[i32; 2]>,
    capacity: usize,
}

impl LRUCache {
    fn new(capacity: i32) -> Self {
        Self {
            cache: Vec::new(),
            capacity: capacity as usize,
        }
    }

    fn get(&mut self, key: i32) -> i32 {
        for i in 0..self.cache.len() {
            if self.cache[i][0] == key {
                let tmp = self.cache.remove(i);
                self.cache.push(tmp);
                return tmp[1];
            }
        }
        -1
    }

    fn put(&mut self, key: i32, value: i32) {
        for i in 0..self.cache.len() {
            if self.cache[i][0] == key {
                self.cache.remove(i);
                self.cache.push([key, value]);
                return;
            }
        }
        if self.cache.len() == self.capacity {
            self.cache.remove(0);
        }
        self.cache.push([key, value]);
    }
}
```

```typescript
class LRUCache {
    private cache: number[][];
    private capacity: number;

    /**
     * @param {number} capacity
     */
    constructor(capacity: number) {
        this.cache = [];
        this.capacity = capacity;
    }

    /**
     * @param {number} key
     * @return {number}
     */
    get(key: number): number {
        for (let i = 0; i < this.cache.length; i++) {
            if (this.cache[i][0] === key) {
                let tmp = this.cache.splice(i, 1)[0];
                this.cache.push(tmp);
                return tmp[1];
            }
        }
        return -1;
    }

    /**
     * @param {number} key
     * @param {number} value
     * @return {void}
     */
    put(key: number, value: number): void {
        for (let i = 0; i < this.cache.length; i++) {
            if (this.cache[i][0] === key) {
                this.cache.splice(i, 1);
                this.cache.push([key, value]);
                return;
            }
        }

        if (this.cache.length === this.capacity) {
            this.cache.shift();
        }

        this.cache.push([key, value]);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$ for each $put()$ and $get()$ operation.
- Space complexity: $O(n)$

---

## 2. Doubly Linked List

### Intuition

We want all operations to be **O(1)** while still following **LRU (Least Recently Used)** rules.

To do that, we combine:

1. **Hash Map** -> quickly find a node by its key in O(1).
2. **Doubly Linked List** -> quickly move nodes to the **most recently used** position and remove the **least recently used** node from the other end in O(1).

We keep:

- The **most recently used** node near the **`right`** side.
- The **least recently used** node near the **`left`** side.

Whenever we:

- **Get** a key: move that node to the `right` (most recently used).
- **Put** a key:
    - If it exists: update value and move it to the `right`.
    - If it's new:
        - If at capacity: remove the leftmost real node (LRU).
        - Insert the new node at the `right`.

Dummy `left` and `right` nodes make insert/remove logic cleaner.

### Algorithm

1. **Data Structures**
    - A hash map `cache` that maps `key -> node`.
    - A doubly linked list with:
        - `left` dummy: before the least recently used node.
        - `right` dummy: after the most recently used node.

2. **Helper: `remove(node)`**
    - Unlink `node` from the list by connecting its `prev` and `next` nodes.

3. **Helper: `insert(node)`**
    - Insert `node` just before `right` (mark as most recently used).

4. **`get(key)`**
    - If `key` not in `cache`, return `-1`.
    - Otherwise:
        - Remove its node from the list.
        - Insert it again near `right` (mark as recently used).
        - Return the node's value.

5. **`put(key, value)`**
    - If `key` already exists:
        - Remove its old node from the list.
    - Create or update the node and store it in `cache[key]`.
    - Insert the node near `right`.
    - If `len(cache) > capacity`:
        - Take the node right after `left` (this is LRU).
        - Remove it from the list.
        - Delete its key from the hash map.

This way, both `get` and `put` run in **O(1)** time, and the LRU policy is always maintained.

::tabs-start

```python
class Node:
    def __init__(self, key, val):
        self.key, self.val = key, val
        self.prev = self.next = None

class LRUCache:
    def __init__(self, capacity: int):
        self.cap = capacity
        self.cache = {}  # map key to node

        self.left, self.right = Node(0, 0), Node(0, 0)
        self.left.next, self.right.prev = self.right, self.left

    def remove(self, node):
        prev, nxt = node.prev, node.next
        prev.next, nxt.prev = nxt, prev

    def insert(self, node):
        prev, nxt = self.right.prev, self.right
        prev.next = nxt.prev = node
        node.next, node.prev = nxt, prev

    def get(self, key: int) -> int:
        if key in self.cache:
            self.remove(self.cache[key])
            self.insert(self.cache[key])
            return self.cache[key].val
        return -1

    def put(self, key: int, value: int) -> None:
        if key in self.cache:
            self.remove(self.cache[key])
        self.cache[key] = Node(key, value)
        self.insert(self.cache[key])

        if len(self.cache) > self.cap:
            lru = self.left.next
            self.remove(lru)
            del self.cache[lru.key]
```

```java
public class Node {
    int key;
    int val;
    Node prev;
    Node next;

    public Node(int key, int val) {
        this.key = key;
        this.val = val;
        this.prev = null;
        this.next = null;
    }
}

public class LRUCache {

    private int cap;
    private HashMap<Integer, Node> cache;
    private Node left;
    private Node right;

    public LRUCache(int capacity) {
        this.cap = capacity;
        this.cache = new HashMap<>();
        this.left = new Node(0, 0);
        this.right = new Node(0, 0);
        this.left.next = this.right;
        this.right.prev = this.left;
    }

    private void remove(Node node) {
        Node prev = node.prev;
        Node nxt = node.next;
        prev.next = nxt;
        nxt.prev = prev;
    }

    private void insert(Node node) {
        Node prev = this.right.prev;
        prev.next = node;
        node.prev = prev;
        node.next = this.right;
        this.right.prev = node;
    }

    public int get(int key) {
        if (cache.containsKey(key)) {
            Node node = cache.get(key);
            remove(node);
            insert(node);
            return node.val;
        }
        return -1;
    }

    public void put(int key, int value) {
        if (cache.containsKey(key)) {
            remove(cache.get(key));
        }
        Node newNode = new Node(key, value);
        cache.put(key, newNode);
        insert(newNode);

        if (cache.size() > cap) {
            Node lru = this.left.next;
            remove(lru);
            cache.remove(lru.key);
        }
    }
}
```

```cpp
class Node {
public:
    int key;
    int val;
    Node* prev;
    Node* next;

    Node(int k, int v) : key(k), val(v), prev(nullptr), next(nullptr) {}
};

class LRUCache {
private:
    int cap;
    unordered_map<int, Node*> cache;
    Node* left;
    Node* right;

    void remove(Node* node) {
        Node* prev = node->prev;
        Node* nxt = node->next;
        prev->next = nxt;
        nxt->prev = prev;
    }

    void insert(Node* node) {
        Node* prev = right->prev;
        prev->next = node;
        node->prev = prev;
        node->next = right;
        right->prev = node;
    }

public:
    LRUCache(int capacity) {
        cap = capacity;
        cache.clear();
        left = new Node(0, 0);
        right = new Node(0, 0);
        left->next = right;
        right->prev = left;
    }

    int get(int key) {
        if (cache.find(key) != cache.end()) {
            Node* node = cache[key];
            remove(node);
            insert(node);
            return node->val;
        }
        return -1;
    }

    void put(int key, int value) {
        if (cache.find(key) != cache.end()) {
            remove(cache[key]);
            delete cache[key];
        }
        Node* newNode = new Node(key, value);
        cache[key] = newNode;
        insert(newNode);

        if (cache.size() > cap) {
            Node* lru = left->next;
            remove(lru);
            cache.erase(lru->key);
            delete lru;
        }
    }
};
```

```javascript
class Node {
    /**
     * @param {number} key
     * @param {number} val
     */
    constructor(key, val) {
        this.key = key;
        this.val = val;
        this.prev = null;
        this.next = null;
    }
}

class LRUCache {
    /**
     * @param {number} capacity
     */
    constructor(capacity) {
        this.cap = capacity;
        this.cache = new Map();
        this.left = new Node(0, 0);
        this.right = new Node(0, 0);
        this.left.next = this.right;
        this.right.prev = this.left;
    }

    /**
     * @param {Node} node
     */
    remove(node) {
        const prev = node.prev;
        const nxt = node.next;
        prev.next = nxt;
        nxt.prev = prev;
    }

    /**
     * @param {Node} node
     */
    insert(node) {
        const prev = this.right.prev;
        prev.next = node;
        node.prev = prev;
        node.next = this.right;
        this.right.prev = node;
    }

    /**
     * @param {number} key
     * @return {number}
     */
    get(key) {
        if (this.cache.has(key)) {
            const node = this.cache.get(key);
            this.remove(node);
            this.insert(node);
            return node.val;
        }
        return -1;
    }

    /**
     * @param {number} key
     * @param {number} value
     * @return {void}
     */
    put(key, value) {
        if (this.cache.has(key)) {
            this.remove(this.cache.get(key));
        }
        const newNode = new Node(key, value);
        this.cache.set(key, newNode);
        this.insert(newNode);

        if (this.cache.size > this.cap) {
            const lru = this.left.next;
            this.remove(lru);
            this.cache.delete(lru.key);
        }
    }
}
```

```csharp
public class Node {
    public int Key { get; set; }
    public int Val { get; set; }
    public Node Prev { get; set; }
    public Node Next { get; set; }

    public Node(int key, int val) {
        Key = key;
        Val = val;
        Prev = null;
        Next = null;
    }
}

public class LRUCache {

    private int cap;
    private Dictionary<int, Node> cache;
    private Node left;
    private Node right;

    public LRUCache(int capacity) {
        cap = capacity;
        cache = new Dictionary<int, Node>();
        left = new Node(0, 0);
        right = new Node(0, 0);
        left.Next = right;
        right.Prev = left;
    }

    private void Remove(Node node) {
        Node prev = node.Prev;
        Node nxt = node.Next;
        prev.Next = nxt;
        nxt.Prev = prev;
    }

    private void Insert(Node node) {
        Node prev = right.Prev;
        prev.Next = node;
        node.Prev = prev;
        node.Next = right;
        right.Prev = node;
    }

    public int Get(int key) {
        if (cache.ContainsKey(key)) {
            Node node = cache[key];
            Remove(node);
            Insert(node);
            return node.Val;
        }
        return -1;
    }

    public void Put(int key, int value) {
        if (cache.ContainsKey(key)) {
            Remove(cache[key]);
        }
        Node newNode = new Node(key, value);
        cache[key] = newNode;
        Insert(newNode);

        if (cache.Count > cap) {
            Node lru = left.Next;
            Remove(lru);
            cache.Remove(lru.Key);
        }
    }
}
```

```go
type Node struct {
    key, val   int
    prev, next *Node
}

type LRUCache struct {
    cap        int
    cache      map[int]*Node
    left,right *Node
}

func Constructor(capacity int) LRUCache {
    lru := LRUCache{
        cap:   capacity,
        cache: make(map[int]*Node),
        left:  &Node{},
        right: &Node{},
    }
    lru.left.next = lru.right
    lru.right.prev = lru.left
    return lru
}

func (this *LRUCache) remove(node *Node) {
    prev, next := node.prev, node.next
    prev.next = next
    next.prev = prev
}

func (this *LRUCache) insert(node *Node) {
    prev, next := this.right.prev, this.right
    prev.next = node
    next.prev = node
    node.next = next
    node.prev = prev
}

func (this *LRUCache) Get(key int) int {
    if node, ok := this.cache[key]; ok {
        this.remove(node)
        this.insert(node)
        return node.val
    }
    return -1
}

func (this *LRUCache) Put(key int, value int) {
    if node, ok := this.cache[key]; ok {
        this.remove(node)
        delete(this.cache, key)
    }

    node := &Node{key: key, val: value}
    this.cache[key] = node
    this.insert(node)

    if len(this.cache) > this.cap {
        lru := this.left.next
        this.remove(lru)
        delete(this.cache, lru.key)
    }
}
```

```kotlin
class LRUCache(capacity: Int) {
    private val capacity = capacity
    private class Node(
        val key: Int,
        var value: Int,
        var prev: Node? = null,
        var next: Node? = null
    )

    private val cache = mutableMapOf<Int, Node>()
    private val left = Node(0, 0)
    private val right = Node(0, 0)

    init {
        left.next = right
        right.prev = left
    }

    private fun remove(node: Node) {
        val prev = node.prev
        val next = node.next
        prev?.next = next
        next?.prev = prev
    }

    private fun insert(node: Node) {
        val prev = right.prev
        val next = right
        prev?.next = node
        next.prev = node
        node.next = next
        node.prev = prev
    }

    fun get(key: Int): Int {
        return cache[key]?.let { node ->
            remove(node)
            insert(node)
            node.value
        } ?: -1
    }

    fun put(key: Int, value: Int) {
        cache[key]?.let { node ->
            remove(node)
            cache.remove(key)
        }

        val node = Node(key, value)
        cache[key] = node
        insert(node)

        if (cache.size > capacity) {
            left.next?.let { lru ->
                remove(lru)
                cache.remove(lru.key)
            }
        }
    }
}
```

```swift
class Node {
    var key: Int
    var val: Int
    var prev: Node?
    var next: Node?

    init(_ key: Int, _ val: Int) {
        self.key = key
        self.val = val
    }
}

class LRUCache {
    private var cap: Int
    private var cache: [Int: Node] = [:]
    private var left: Node
    private var right: Node

    init(_ capacity: Int) {
        self.cap = capacity
        self.left = Node(0, 0)
        self.right = Node(0, 0)
        self.left.next = self.right
        self.right.prev = self.left
    }

    private func remove(_ node: Node?) {
        let prev = node?.prev
        let next = node?.next
        prev?.next = next
        next?.prev = prev
    }

    private func insert(_ node: Node?) {
        let prev = right.prev
        let next = right
        prev?.next = node
        next.prev = node
        node?.prev = prev
        node?.next = next
    }

    func get(_ key: Int) -> Int {
        if let node = cache[key] {
            remove(node)
            insert(node)
            return node.val
        }
        return -1
    }

    func put(_ key: Int, _ value: Int) {
        if let node = cache[key] {
            remove(node)
        }
        let newNode = Node(key, value)
        cache[key] = newNode
        insert(newNode)

        if cache.count > cap {
            if let lru = left.next {
                remove(lru)
                cache.removeValue(forKey: lru.key)
            }
        }
    }
}
```

```rust
struct LRUCache {
    cap: usize,
    map: HashMap<i32, usize>,
    entries: Vec<(i32, i32)>,   // (key, val)
    prev: Vec<usize>,
    next: Vec<usize>,
    head: usize,                // dummy head (LRU side)
    tail: usize,                // dummy tail (MRU side)
}

impl LRUCache {
    fn new(capacity: i32) -> Self {
        // index 0 = dummy head, index 1 = dummy tail
        let entries = vec![(0, 0), (0, 0)];
        let prev = vec![0, 0]; // head.prev=0, tail.prev=head(0)
        let next = vec![1, 1]; // head.next=tail(1), tail.next=1
        Self {
            cap: capacity as usize,
            map: HashMap::new(),
            entries,
            prev,
            next,
            head: 0,
            tail: 1,
        }
    }

    fn detach(&mut self, idx: usize) {
        let p = self.prev[idx];
        let n = self.next[idx];
        self.next[p] = n;
        self.prev[n] = p;
    }

    fn attach_before_tail(&mut self, idx: usize) {
        let p = self.prev[self.tail];
        self.next[p] = idx;
        self.prev[idx] = p;
        self.next[idx] = self.tail;
        self.prev[self.tail] = idx;
    }

    fn get(&mut self, key: i32) -> i32 {
        if let Some(&idx) = self.map.get(&key) {
            self.detach(idx);
            self.attach_before_tail(idx);
            return self.entries[idx].1;
        }
        -1
    }

    fn put(&mut self, key: i32, value: i32) {
        if let Some(&idx) = self.map.get(&key) {
            self.entries[idx].1 = value;
            self.detach(idx);
            self.attach_before_tail(idx);
        } else {
            let idx = self.entries.len();
            self.entries.push((key, value));
            self.prev.push(0);
            self.next.push(0);
            self.map.insert(key, idx);
            self.attach_before_tail(idx);

            if self.map.len() > self.cap {
                let lru = self.next[self.head];
                self.detach(lru);
                self.map.remove(&self.entries[lru].0);
            }
        }
    }
}
```

```typescript
class Node {
    key: number;
    val: number;
    prev: Node | null;
    next: Node | null;

    /**
     * @param {number} key
     * @param {number} val
     */
    constructor(key: number, val: number) {
        this.key = key;
        this.val = val;
        this.prev = null;
        this.next = null;
    }
}

class LRUCache {
    private cap: number;
    private cache: Map<number, Node>;
    private left: Node;
    private right: Node;

    /**
     * @param {number} capacity
     */
    constructor(capacity: number) {
        this.cap = capacity;
        this.cache = new Map();
        this.left = new Node(0, 0);
        this.right = new Node(0, 0);
        this.left.next = this.right;
        this.right.prev = this.left;
    }

    /**
     * @param {Node} node
     */
    remove(node: Node): void {
        const prev = node.prev!;
        const nxt = node.next!;
        prev.next = nxt;
        nxt.prev = prev;
    }

    /**
     * @param {Node} node
     */
    insert(node: Node): void {
        const prev = this.right.prev!;
        prev.next = node;
        node.prev = prev;
        node.next = this.right;
        this.right.prev = node;
    }

    /**
     * @param {number} key
     * @return {number}
     */
    get(key: number): number {
        if (this.cache.has(key)) {
            const node = this.cache.get(key)!;
            this.remove(node);
            this.insert(node);
            return node.val;
        }
        return -1;
    }

    /**
     * @param {number} key
     * @param {number} value
     * @return {void}
     */
    put(key: number, value: number): void {
        if (this.cache.has(key)) {
            this.remove(this.cache.get(key)!);
        }
        const newNode = new Node(key, value);
        this.cache.set(key, newNode);
        this.insert(newNode);

        if (this.cache.size > this.cap) {
            const lru = this.left.next!;
            this.remove(lru);
            this.cache.delete(lru.key);
        }
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(1)$ for each $put()$ and $get()$ operation.
- Space complexity: $O(n)$

---

## 3. Built-In Data Structure

### Intuition

Many languages provide a **built-in ordered map / dictionary** that:

- Stores key–value pairs
- Keeps track of the **order** in which keys were inserted or recently updated

This is perfect for an LRU cache:

- When we **access** a key (`get` or `put`), we mark it as **most recently used** by moving it to the "end" of the order.
- When the cache exceeds capacity, we remove the key that is at the **front** of the order (the least recently used).

So the ordered map itself handles:

- Fast lookups (like a normal hash map)
- Fast updates of usage order (moving keys to the end)
- Fast removal of the least recently used key (from the front)

This gives a clean and concise LRU implementation using library support.

### Algorithm

1. **Initialization**
    - Create an ordered map `cache`.
    - Store the maximum capacity `cap`.

2. **`get(key)`**
    - If `key` is not in `cache`, return `-1`.
    - Otherwise:
        - Move `key` to the "most recent" position in the ordered map.
        - Return the associated value.

3. **`put(key, value)`**
    - If `key` is already in `cache`:
        - Update its value.
        - Move `key` to the "most recent" position.
    - If `key` is not in `cache`:
        - Insert `(key, value)` into `cache` at the "most recent" position.
    - If the size of `cache` is now greater than `cap`:
        - Remove the **least recently used** key (the one at the "oldest" position in the ordered map).

This uses the built-in ordered map to achieve LRU behavior with **O(1)** average time for both `get` and `put`.

::tabs-start

```python
class LRUCache:

    def __init__(self, capacity: int):
        self.cache = OrderedDict()
        self.cap = capacity

    def get(self, key: int) -> int:
        if key not in self.cache:
            return -1
        self.cache.move_to_end(key)
        return self.cache[key]

    def put(self, key: int, value: int) -> None:
        if key in self.cache:
            self.cache.move_to_end(key)
        self.cache[key] = value

        if len(self.cache) > self.cap:
            self.cache.popitem(last=False)
```

```java
public class LRUCache {
    private final Map<Integer, Integer> cache;
    private final int capacity;

    public LRUCache(int capacity) {
        this.capacity = capacity;
        this.cache = new LinkedHashMap<>(capacity, 0.75f, true) {
            protected boolean removeEldestEntry(Map.Entry<Integer, Integer> eldest) {
                return size() > LRUCache.this.capacity;
            }
        };
    }

    public int get(int key) {
        return cache.getOrDefault(key, -1);
    }

    public void put(int key, int value) {
        cache.put(key, value);
    }
}
```

```cpp
class LRUCache {
private:
    unordered_map<int, pair<int, list<int>::iterator>> cache;
    list<int> order;
    int capacity;

public:
    LRUCache(int capacity) {
        this->capacity = capacity;
    }

    int get(int key) {
        if (cache.find(key) == cache.end()) return -1;
        order.erase(cache[key].second);
        order.push_back(key);
        cache[key].second = --order.end();
        return cache[key].first;
    }

    void put(int key, int value) {
        if (cache.find(key) != cache.end()) {
            order.erase(cache[key].second);
        } else if (cache.size() == capacity) {
            int lru = order.front();
            order.pop_front();
            cache.erase(lru);
        }
        order.push_back(key);
        cache[key] = {value, --order.end()};
    }
};
```

```javascript
class LRUCache {
    /**
     * @param {number} capacity
     */
    constructor(capacity) {
        this.cache = new Map();
        this.capacity = capacity;
    }

    /**
     * @param {number} key
     * @return {number}
     */
    get(key) {
        if (!this.cache.has(key)) return -1;
        const value = this.cache.get(key);
        this.cache.delete(key);
        this.cache.set(key, value);
        return value;
    }

    /**
     * @param {number} key
     * @param {number} value
     * @return {void}
     */
    put(key, value) {
        if (this.cache.has(key)) {
            this.cache.delete(key);
        } else if (this.cache.size === this.capacity) {
            const firstKey = this.cache.keys().next().value;
            this.cache.delete(firstKey);
        }
        this.cache.set(key, value);
    }
}
```

```csharp
public class LRUCache {
    private Dictionary<int, LinkedListNode<(int key, int value)>> cache;
    private LinkedList<(int key, int value)> order;
    private int capacity;

    public LRUCache(int capacity) {
        this.capacity = capacity;
        this.cache = new Dictionary<int, LinkedListNode<(int key, int value)>>();
        this.order = new LinkedList<(int key, int value)>();
    }

    public int Get(int key) {
        if (!cache.ContainsKey(key)) return -1;
        var node = cache[key];
        order.Remove(node);
        order.AddLast(node);
        return node.Value.value;
    }

    public void Put(int key, int value) {
        if (cache.ContainsKey(key)) {
            var node = cache[key];
            order.Remove(node);
            node.Value = (key, value);
            order.AddLast(node);
        } else {
            if (cache.Count == capacity) {
                var lru = order.First.Value;
                order.RemoveFirst();
                cache.Remove(lru.key);
            }
            var newNode = new LinkedListNode<(int key, int value)>((key, value));
            order.AddLast(newNode);
            cache[key] = newNode;
        }
    }
}
```

```go
type LRUCache struct {
    capacity int
    cache    map[int]*list.Element
    list     *list.List
}

type entry struct {
    key, value int
}

func Constructor(capacity int) LRUCache {
    return LRUCache{
        capacity: capacity,
        cache:    make(map[int]*list.Element),
        list:     list.New(),
    }
}

func (this *LRUCache) Get(key int) int {
    if node, exists := this.cache[key]; exists {
        this.list.MoveToFront(node)
        return node.Value.(entry).value
    }
    return -1
}

func (this *LRUCache) Put(key int, value int) {
    if node, exists := this.cache[key]; exists {
        this.list.MoveToFront(node)
        node.Value = entry{key, value}
        return
    }

    if this.list.Len() == this.capacity {
        back := this.list.Back()
        this.list.Remove(back)
        delete(this.cache, back.Value.(entry).key)
    }

    node := this.list.PushFront(entry{key, value})
    this.cache[key] = node
}
```

```kotlin
class LRUCache(capacity: Int) {
    private val capacity = capacity
    private val cache = object : LinkedHashMap<Int, Int>(capacity, 0.75f, true) {
        override fun removeEldestEntry(eldest: MutableMap.MutableEntry<Int, Int>): Boolean {
            return size > capacity
        }
    }

    fun get(key: Int): Int {
        return cache.getOrDefault(key, -1)
    }

    fun put(key: Int, value: Int) {
        cache[key] = value
    }
}
```

```swift
class LRUCache {
    private var capacity: Int
    private var cache: [Int: Int] = [:]
    private var keyOrder: [Int] = []

    init(_ capacity: Int) {
        self.capacity = capacity
    }

    func get(_ key: Int) -> Int {
        if let value = cache[key] {
            if let index = keyOrder.firstIndex(of: key) {
                keyOrder.remove(at: index)
            }
            keyOrder.append(key)
            return value
        }
        return -1
    }

    func put(_ key: Int, _ value: Int) {
        if cache[key] != nil {
            if let index = keyOrder.firstIndex(of: key) {
                keyOrder.remove(at: index)
            }
        } else if cache.count >= capacity {
            if let lruKey = keyOrder.first {
                cache.removeValue(forKey: lruKey)
                keyOrder.removeFirst()
            }
        }

        cache[key] = value
        keyOrder.append(key)
    }
}
```

```rust
struct LRUCache {
    cap: usize,
    map: HashMap<i32, usize>,
    order: Vec<i32>,
}

impl LRUCache {
    fn new(capacity: i32) -> Self {
        Self {
            cap: capacity as usize,
            map: HashMap::new(),
            order: Vec::new(),
        }
    }

    fn touch(&mut self, key: i32) {
        if let Some(pos) = self.order.iter().position(|&k| k == key) {
            self.order.remove(pos);
        }
        self.order.push(key);
    }

    fn get(&mut self, key: i32) -> i32 {
        if let Some(&val) = self.map.get(&key) {
            self.touch(key);
            return val as i32;
        }
        -1
    }

    fn put(&mut self, key: i32, value: i32) {
        if self.map.contains_key(&key) {
            self.touch(key);
        } else {
            if self.map.len() == self.cap {
                let lru = self.order.remove(0);
                self.map.remove(&lru);
            }
            self.order.push(key);
        }
        self.map.insert(key, value as usize);
    }
}
```

```typescript
class LRUCache {
    private cache: Map<number, number>;
    private capacity: number;

    /**
     * @param {number} capacity
     */
    constructor(capacity: number) {
        this.cache = new Map();
        this.capacity = capacity;
    }

    /**
     * @param {number} key
     * @return {number}
     */
    get(key: number): number {
        if (!this.cache.has(key)) return -1;
        const value = this.cache.get(key)!;
        this.cache.delete(key);
        this.cache.set(key, value);
        return value;
    }

    /**
     * @param {number} key
     * @param {number} value
     * @return {void}
     */
    put(key: number, value: number): void {
        if (this.cache.has(key)) {
            this.cache.delete(key);
        } else if (this.cache.size === this.capacity) {
            const firstKey = this.cache.keys().next().value!;
            this.cache.delete(firstKey);
        }
        this.cache.set(key, value);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(1)$ for each $put()$ and $get()$ operation.
- Space complexity: $O(n)$

> Note: Rust's standard library does not provide an $O(1)$ ordered hash map, so the Rust `Vec`-based implementation above runs in $O(n)$ time per operation. Use the Doubly Linked List approach above for $O(1)$ time in Rust.

---

## Common Pitfalls

### Forgetting to Update on Get Operations

A critical LRU requirement is that `get()` operations also update recency. Many implementations correctly update order on `put()` but forget that accessing a key via `get()` should also move it to the most recently used position. This breaks the LRU invariant and causes wrong evictions.

### Incorrect Doubly Linked List Pointer Updates

When implementing the doubly linked list approach, pointer manipulation errors are common. When removing a node, you must update both `prev.next` and `next.prev`. When inserting, you must update four pointers: the new node's `prev` and `next`, plus the adjacent nodes' pointers. Missing any of these updates corrupts the list structure.

### Not Storing Keys in List Nodes

When evicting the least recently used item, you need to remove it from both the linked list and the hash map. If your list nodes only store values (not keys), you cannot efficiently find and remove the corresponding hash map entry. Always store the key in each list node to enable O(1) eviction.
