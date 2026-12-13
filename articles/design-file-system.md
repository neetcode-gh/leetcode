## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Hash Maps/Dictionaries** - Storing and querying key-value pairs in average $O(1)$ lookup time.
- **Tries (Prefix Trees)** - Representing hierarchical paths by sharing common ancestor nodes.
- **String Parsing** - Splitting file paths on `'/'` delimiters or locating parent paths via the last `'/'`.

---

## 1. Hash Map

### Intuition

Every path uniquely identifies a node in the file system, and its immediate parent is simply the prefix strictly before the final `'/'` character (for example, the parent of `"/neet/code"` is `"/neet"`, while a top-level path like `"/a"` has no parent other than the root).

By storing every created path string and its associated value in a single hash map, `get(path)` becomes a direct lookup. For `createPath(path, value)`, we just verify that `path` is not already present and — whenever `path` is not top-level — that its parent substring already exists in the map.

### Algorithm

1. Initialize an empty hash map `paths` mapping each full path string to its integer value.
2. **`createPath(path, value)`**:
   - If `path` is already in `paths`, return `false`.
   - Find `lastSlash`, the index of the rightmost `'/'` in `path`.
   - If `lastSlash > 0`, extract `parent = path[0..lastSlash]`. If `parent` is not in `paths`, return `false`.
   - Insert `paths[path] = value` and return `true`.
3. **`get(path)`**:
   - Return `paths[path]` if present, otherwise `-1`.

::tabs-start

```python
class FileSystem:

    def __init__(self):
        self.paths = {}

    def createPath(self, path: str, value: int) -> bool:
        if path in self.paths:
            return False
        last_slash = path.rfind("/")
        if last_slash > 0 and path[:last_slash] not in self.paths:
            return False
        self.paths[path] = value
        return True

    def get(self, path: str) -> int:
        return self.paths.get(path, -1)
```

```java
class FileSystem {
    private final Map<String, Integer> paths;

    public FileSystem() {
        this.paths = new HashMap<>();
    }

    public boolean createPath(String path, int value) {
        if (paths.containsKey(path)) {
            return false;
        }
        int lastSlash = path.lastIndexOf('/');
        if (lastSlash > 0 && !paths.containsKey(path.substring(0, lastSlash))) {
            return false;
        }
        paths.put(path, value);
        return true;
    }

    public int get(String path) {
        return paths.getOrDefault(path, -1);
    }
}
```

```cpp
class FileSystem {
    unordered_map<string, int> paths;

public:
    FileSystem() {}

    bool createPath(string path, int value) {
        if (paths.count(path)) {
            return false;
        }
        size_t lastSlash = path.rfind('/');
        if (lastSlash > 0 && !paths.count(path.substr(0, lastSlash))) {
            return false;
        }
        paths[path] = value;
        return true;
    }

    int get(string path) {
        auto it = paths.find(path);
        return it == paths.end() ? -1 : it->second;
    }
};
```

```javascript
class FileSystem {
    constructor() {
        this.paths = new Map();
    }

    /**
     * @param {string} path
     * @param {number} value
     * @return {boolean}
     */
    createPath(path, value) {
        if (this.paths.has(path)) {
            return false;
        }
        const lastSlash = path.lastIndexOf('/');
        if (lastSlash > 0 && !this.paths.has(path.slice(0, lastSlash))) {
            return false;
        }
        this.paths.set(path, value);
        return true;
    }

    /**
     * @param {string} path
     * @return {number}
     */
    get(path) {
        return this.paths.has(path) ? this.paths.get(path) : -1;
    }
}
```

```csharp
public class FileSystem {
    private readonly Dictionary<string, int> paths;

    public FileSystem() {
        paths = new Dictionary<string, int>();
    }

    public bool CreatePath(string path, int value) {
        if (paths.ContainsKey(path)) {
            return false;
        }
        int lastSlash = path.LastIndexOf('/');
        if (lastSlash > 0 && !paths.ContainsKey(path.Substring(0, lastSlash))) {
            return false;
        }
        paths[path] = value;
        return true;
    }

    public int Get(string path) {
        return paths.TryGetValue(path, out int val) ? val : -1;
    }
}
```

```go
type FileSystem struct {
    paths map[string]int
}

func Constructor() FileSystem {
    return FileSystem{
        paths: make(map[string]int),
    }
}

func (this *FileSystem) CreatePath(path string, value int) bool {
    if _, exists := this.paths[path]; exists {
        return false
    }
    lastSlash := strings.LastIndex(path, "/")
    if lastSlash > 0 {
        if _, parentExists := this.paths[path[:lastSlash]]; !parentExists {
            return false
        }
    }
    this.paths[path] = value
    return true
}

func (this *FileSystem) Get(path string) int {
    if val, exists := this.paths[path]; exists {
        return val
    }
    return -1
}
```

```kotlin
class FileSystem {
    private val paths = HashMap<String, Int>()

    fun createPath(path: String, value: Int): Boolean {
        if (path in paths) {
            return false
        }
        val lastSlash = path.lastIndexOf('/')
        if (lastSlash > 0 && path.substring(0, lastSlash) !in paths) {
            return false
        }
        paths[path] = value
        return true
    }

    fun get(path: String): Int {
        return paths[path] ?: -1
    }
}
```

```swift
class FileSystem {
    private var paths: [String: Int]

    init() {
        self.paths = [:]
    }

    func createPath(_ path: String, _ value: Int) -> Bool {
        if paths[path] != nil {
            return false
        }
        if let lastSlash = path.lastIndex(of: "/"), lastSlash != path.startIndex {
            let parent = String(path[..<lastSlash])
            if paths[parent] == nil {
                return false
            }
        }
        paths[path] = value
        return true
    }

    func get(_ path: String) -> Int {
        return paths[path] ?? -1
    }
}
```

```rust
use std::collections::HashMap;

struct FileSystem {
    paths: HashMap<String, i32>,
}

impl FileSystem {
    pub fn new() -> Self {
        FileSystem {
            paths: HashMap::new(),
        }
    }

    pub fn create_path(&mut self, path: String, value: i32) -> bool {
        if self.paths.contains_key(&path) {
            return false;
        }
        if let Some(last_slash) = path.rfind('/') {
            if last_slash > 0 && !self.paths.contains_key(&path[..last_slash]) {
                return false;
            }
        }
        self.paths.insert(path, value);
        true
    }

    pub fn get(&self, path: String) -> i32 {
        *self.paths.get(&path).unwrap_or(&-1)
    }
}
```

```typescript
class FileSystem {
    private paths: Map<string, number>;

    constructor() {
        this.paths = new Map();
    }

    /**
     * @param {string} path
     * @param {number} value
     * @return {boolean}
     */
    createPath(path: string, value: number): boolean {
        if (this.paths.has(path)) {
            return false;
        }
        const lastSlash = path.lastIndexOf('/');
        if (lastSlash > 0 && !this.paths.has(path.slice(0, lastSlash))) {
            return false;
        }
        this.paths.set(path, value);
        return true;
    }

    /**
     * @param {string} path
     * @return {number}
     */
    get(path: string): number {
        const val = this.paths.get(path);
        return val !== undefined ? val : -1;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(L)$ per `createPath` and `get` call for hashing and slicing `path`.
- Space complexity: $O(N \cdot L)$ to store every full path string in the hash map.

> Where $N$ is the number of created paths and $L$ is the average length of a path.

---

## 2. Trie (Prefix Tree)

### Intuition

Storing full path strings in a hash map duplicates every shared directory prefix across all of its descendants. A **Trie** (prefix tree) keyed by directory component names mirrors the hierarchical structure of a real file system: each edge corresponds to one path component, and each node holds its associated value along with a map of child components.

When `createPath(path, value)` is called, we split `path` by `'/'` and walk down the Trie through every parent component. If any intermediate component is missing, the parent path does not exist and we return `false`. Once we reach the parent node, we insert the final component only if it does not already exist. Because common prefixes are shared across paths, memory scales with the number of unique nodes rather than the total length of all full paths.

### Algorithm

1. Define `TrieNode` with an integer `val` (default `-1`) and a hash map `children` mapping component names to child `TrieNode`s. Initialize `FileSystem` with an empty `root` node.
2. **`createPath(path, value)`**:
   - Split `path` on `'/'` to extract its non-empty components.
   - Start `cur = root` and walk through all components except the last one. If a component is missing from `cur.children`, return `false`.
   - For the last component, if it already exists in `cur.children`, return `false`.
   - Otherwise, create a new `TrieNode` with `val = value`, store it in `cur.children[lastComponent]`, and return `true`.
3. **`get(path)`**:
   - Split `path` on `'/'` and walk from `root` through every component.
   - If any component is missing from `cur.children`, return `-1`.
   - After reaching the target node, return `cur.val`.

::tabs-start

```python
class TrieNode:
    def __init__(self, val: int = -1):
        self.val = val
        self.children = {}


class FileSystem:

    def __init__(self):
        self.root = TrieNode()

    def createPath(self, path: str, value: int) -> bool:
        components = path.split("/")
        cur = self.root
        for i in range(1, len(components) - 1):
            comp = components[i]
            if comp not in cur.children:
                return False
            cur = cur.children[comp]

        last = components[-1]
        if last in cur.children:
            return False
        cur.children[last] = TrieNode(value)
        return True

    def get(self, path: str) -> int:
        components = path.split("/")
        cur = self.root
        for i in range(1, len(components)):
            comp = components[i]
            if comp not in cur.children:
                return -1
            cur = cur.children[comp]
        return cur.val
```

```java
class FileSystem {
    private static class TrieNode {
        int val;
        Map<String, TrieNode> children = new HashMap<>();

        TrieNode(int val) {
            this.val = val;
        }
    }

    private final TrieNode root;

    public FileSystem() {
        this.root = new TrieNode(-1);
    }

    public boolean createPath(String path, int value) {
        String[] components = path.split("/");
        TrieNode cur = root;
        for (int i = 1; i < components.length - 1; i++) {
            cur = cur.children.get(components[i]);
            if (cur == null) {
                return false;
            }
        }
        String last = components[components.length - 1];
        if (cur.children.containsKey(last)) {
            return false;
        }
        cur.children.put(last, new TrieNode(value));
        return true;
    }

    public int get(String path) {
        String[] components = path.split("/");
        TrieNode cur = root;
        for (int i = 1; i < components.length; i++) {
            cur = cur.children.get(components[i]);
            if (cur == null) {
                return -1;
            }
        }
        return cur.val;
    }
}
```

```cpp
class FileSystem {
    struct TrieNode {
        int val;
        unordered_map<string, TrieNode*> children;

        TrieNode(int val = -1) : val(val) {}
    };

    TrieNode* root;

    vector<string> splitPath(const string& path) {
        vector<string> components;
        stringstream ss(path);
        string token;
        while (getline(ss, token, '/')) {
            components.push_back(token);
        }
        return components;
    }

public:
    FileSystem() {
        root = new TrieNode(-1);
    }

    bool createPath(string path, int value) {
        vector<string> components = splitPath(path);
        TrieNode* cur = root;
        for (int i = 1; i < (int)components.size() - 1; i++) {
            auto it = cur->children.find(components[i]);
            if (it == cur->children.end()) {
                return false;
            }
            cur = it->second;
        }
        const string& last = components.back();
        if (cur->children.count(last)) {
            return false;
        }
        cur->children[last] = new TrieNode(value);
        return true;
    }

    int get(string path) {
        vector<string> components = splitPath(path);
        TrieNode* cur = root;
        for (int i = 1; i < (int)components.size(); i++) {
            auto it = cur->children.find(components[i]);
            if (it == cur->children.end()) {
                return -1;
            }
            cur = it->second;
        }
        return cur->val;
    }
};
```

```javascript
class TrieNode {
    /**
     * @param {number} val
     */
    constructor(val = -1) {
        this.val = val;
        this.children = new Map();
    }
}

class FileSystem {
    constructor() {
        this.root = new TrieNode(-1);
    }

    /**
     * @param {string} path
     * @param {number} value
     * @return {boolean}
     */
    createPath(path, value) {
        const components = path.split('/');
        let cur = this.root;
        for (let i = 1; i < components.length - 1; i++) {
            if (!cur.children.has(components[i])) {
                return false;
            }
            cur = cur.children.get(components[i]);
        }
        const last = components[components.length - 1];
        if (cur.children.has(last)) {
            return false;
        }
        cur.children.set(last, new TrieNode(value));
        return true;
    }

    /**
     * @param {string} path
     * @return {number}
     */
    get(path) {
        const components = path.split('/');
        let cur = this.root;
        for (let i = 1; i < components.length; i++) {
            if (!cur.children.has(components[i])) {
                return -1;
            }
            cur = cur.children.get(components[i]);
        }
        return cur.val;
    }
}
```

```csharp
public class FileSystem {
    private class TrieNode {
        public int Val;
        public Dictionary<string, TrieNode> Children = new Dictionary<string, TrieNode>();

        public TrieNode(int val = -1) {
            Val = val;
        }
    }

    private readonly TrieNode root;

    public FileSystem() {
        root = new TrieNode(-1);
    }

    public bool CreatePath(string path, int value) {
        string[] components = path.Split('/');
        TrieNode cur = root;
        for (int i = 1; i < components.Length - 1; i++) {
            if (!cur.Children.TryGetValue(components[i], out TrieNode next)) {
                return false;
            }
            cur = next;
        }
        string last = components[components.Length - 1];
        if (cur.Children.ContainsKey(last)) {
            return false;
        }
        cur.Children[last] = new TrieNode(value);
        return true;
    }

    public int Get(string path) {
        string[] components = path.Split('/');
        TrieNode cur = root;
        for (int i = 1; i < components.Length; i++) {
            if (!cur.Children.TryGetValue(components[i], out TrieNode next)) {
                return -1;
            }
            cur = next;
        }
        return cur.Val;
    }
}
```

```go
type TrieNode struct {
    val      int
    children map[string]*TrieNode
}

type FileSystem struct {
    root *TrieNode
}

func Constructor() FileSystem {
    return FileSystem{
        root: &TrieNode{
            val:      -1,
            children: make(map[string]*TrieNode),
        },
    }
}

func (this *FileSystem) CreatePath(path string, value int) bool {
    components := strings.Split(path, "/")
    cur := this.root
    for i := 1; i < len(components)-1; i++ {
        next, exists := cur.children[components[i]]
        if !exists {
            return false
        }
        cur = next
    }
    last := components[len(components)-1]
    if _, exists := cur.children[last]; exists {
        return false
    }
    cur.children[last] = &TrieNode{
        val:      value,
        children: make(map[string]*TrieNode),
    }
    return true
}

func (this *FileSystem) Get(path string) int {
    components := strings.Split(path, "/")
    cur := this.root
    for i := 1; i < len(components); i++ {
        next, exists := cur.children[components[i]]
        if !exists {
            return -1
        }
        cur = next
    }
    return cur.val
}
```

```kotlin
class FileSystem {
    private class TrieNode(val value: Int = -1) {
        val children = HashMap<String, TrieNode>()
    }

    private val root = TrieNode(-1)

    fun createPath(path: String, value: Int): Boolean {
        val components = path.split("/")
        var cur = root
        for (i in 1 until components.size - 1) {
            cur = cur.children[components[i]] ?: return false
        }
        val last = components.last()
        if (last in cur.children) {
            return false
        }
        cur.children[last] = TrieNode(value)
        return true
    }

    fun get(path: String): Int {
        val components = path.split("/")
        var cur = root
        for (i in 1 until components.size) {
            cur = cur.children[components[i]] ?: return -1
        }
        return cur.value
    }
}
```

```swift
class FileSystem {
    private class TrieNode {
        var val: Int
        var children: [String: TrieNode] = [:]

        init(_ val: Int = -1) {
            self.val = val
        }
    }

    private let root = TrieNode(-1)

    init() {}

    func createPath(_ path: String, _ value: Int) -> Bool {
        let components = path.split(separator: "/").map { String($0) }
        var cur = root
        for i in 0..<(components.count - 1) {
            guard let next = cur.children[components[i]] else {
                return false
            }
            cur = next
        }
        let last = components[components.count - 1]
        if cur.children[last] != nil {
            return false
        }
        cur.children[last] = TrieNode(value)
        return true
    }

    func get(_ path: String) -> Int {
        let components = path.split(separator: "/").map { String($0) }
        var cur = root
        for comp in components {
            guard let next = cur.children[comp] else {
                return -1
            }
            cur = next
        }
        return cur.val
    }
}
```

```rust
use std::collections::HashMap;

struct TrieNode {
    val: i32,
    children: HashMap<String, TrieNode>,
}

impl TrieNode {
    fn new(val: i32) -> Self {
        TrieNode {
            val,
            children: HashMap::new(),
        }
    }
}

struct FileSystem {
    root: TrieNode,
}

impl FileSystem {
    pub fn new() -> Self {
        FileSystem {
            root: TrieNode::new(-1),
        }
    }

    pub fn create_path(&mut self, path: String, value: i32) -> bool {
        let components: Vec<&str> = path.split('/').collect();
        let mut cur = &mut self.root;
        for &comp in &components[1..components.len() - 1] {
            match cur.children.get_mut(comp) {
                Some(next) => cur = next,
                None => return false,
            }
        }
        let last = components[components.len() - 1];
        if cur.children.contains_key(last) {
            return false;
        }
        cur.children.insert(last.to_string(), TrieNode::new(value));
        true
    }

    pub fn get(&self, path: String) -> i32 {
        let components: Vec<&str> = path.split('/').collect();
        let mut cur = &self.root;
        for &comp in &components[1..] {
            match cur.children.get(comp) {
                Some(next) => cur = next,
                None => return -1,
            }
        }
        cur.val
    }
}
```

```typescript
class TrieNode {
    val: number;
    children: Map<string, TrieNode>;

    constructor(val: number = -1) {
        this.val = val;
        this.children = new Map();
    }
}

class FileSystem {
    private root: TrieNode;

    constructor() {
        this.root = new TrieNode(-1);
    }

    /**
     * @param {string} path
     * @param {number} value
     * @return {boolean}
     */
    createPath(path: string, value: number): boolean {
        const components = path.split('/');
        let cur = this.root;
        for (let i = 1; i < components.length - 1; i++) {
            const next = cur.children.get(components[i]);
            if (!next) {
                return false;
            }
            cur = next;
        }
        const last = components[components.length - 1];
        if (cur.children.has(last)) {
            return false;
        }
        cur.children.set(last, new TrieNode(value));
        return true;
    }

    /**
     * @param {string} path
     * @return {number}
     */
    get(path: string): number {
        const components = path.split('/');
        let cur = this.root;
        for (let i = 1; i < components.length; i++) {
            const next = cur.children.get(components[i]);
            if (!next) {
                return -1;
            }
            cur = next;
        }
        return cur.val;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(L)$ per `createPath` and `get` call, since splitting and traversing touches each character of `path` once.
- Space complexity: $O(T)$ where $T$ is the sum of lengths of all unique path components stored in the Trie (shared ancestor prefixes are stored only once).

> Where $L$ is the length of `path` and $T$ is the total size of all unique Trie edges.

---

## Common Pitfalls

### Overwriting Existing Paths Instead of Returning `false`

Calling `createPath("/a", 2)` when `"/a"` already exists must return `false` and leave the stored value as `1`. Always check whether the target path already exists before writing `value`.

### Mishandling Top-Level Paths or Leading Empty Split Tokens

For a top-level path like `"/a"`, `lastIndexOf('/')` is `0` (its parent is the implicit root, which always exists), so checking `paths.contains("")` would wrongly reject it. Similarly, `"/a".split("/")` yields `["", "a"]` in most languages (starting at index `1`), whereas Swift's `split(separator: "/")` omits empty substrings by default (starting at index `0`).
