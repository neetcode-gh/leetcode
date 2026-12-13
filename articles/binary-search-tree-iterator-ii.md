## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Binary Search Tree Properties** - Understanding that inorder traversal of a BST yields values in ascending sorted order
- **Iterative Inorder Traversal** - Simulating inorder traversal with an explicit stack so traversal can be paused and resumed
- **Amortized Complexity Analysis** - Analyzing why each tree node is pushed and popped at most once across all `next()` calls

---

## 1. Flattening the BST (Iterative Inorder Traversal)

### Intuition

An inorder traversal of a binary search tree visits all values in ascending order. The most straightforward design is to flatten the BST into an array `arr` during construction and track the iterator's position with an index `pos` initialized to `-1` (before the first element).

Once flattened, moving forward (`next()`) increments `pos`, moving backward (`prev()`) decrements `pos`, and checking bounds (`hasNext()` / `hasPrev()`) is a single index comparison. Using an explicit stack instead of recursion ensures construction never overflows the call stack on deep skewed trees.

### Algorithm

1. In the constructor, initialize an empty array `arr`, an empty `stack`, `cur = root`, and `pos = -1`.
2. Run iterative inorder traversal: while `cur` is not `null` or `stack` is not empty, push the left spine from `cur`, pop the top `node`, append `node.val` to `arr`, and move `cur = node.right`.
3. For `hasNext()`, return `pos + 1 < arr.length`.
4. For `next()`, increment `pos` and return `arr[pos]`.
5. For `hasPrev()`, return `pos > 0` (since index `-1` is not a valid value to return).
6. For `prev()`, decrement `pos` and return `arr[pos]`.

::tabs-start

```python
# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right
class BSTIterator:
    def __init__(self, root: Optional[TreeNode]):
        self.arr = []
        self.pos = -1
        stack = []
        cur = root

        while cur or stack:
            while cur:
                stack.append(cur)
                cur = cur.left
            node = stack.pop()
            self.arr.append(node.val)
            cur = node.right

    def hasNext(self) -> bool:
        return self.pos + 1 < len(self.arr)

    def next(self) -> int:
        self.pos += 1
        return self.arr[self.pos]

    def hasPrev(self) -> bool:
        return self.pos > 0

    def prev(self) -> int:
        self.pos -= 1
        return self.arr[self.pos]
```

```java
/**
 * Definition for a binary tree node.
 * public class TreeNode {
 *     int val;
 *     TreeNode left;
 *     TreeNode right;
 *     TreeNode() {}
 *     TreeNode(int val) { this.val = val; }
 *     TreeNode(int val, TreeNode left, TreeNode right) {
 *         this.val = val;
 *         this.left = left;
 *         this.right = right;
 *     }
 * }
 */
class BSTIterator {
    private final List<Integer> arr;
    private int pos;

    public BSTIterator(TreeNode root) {
        arr = new ArrayList<>();
        pos = -1;
        Deque<TreeNode> stack = new ArrayDeque<>();
        TreeNode cur = root;

        while (cur != null || !stack.isEmpty()) {
            while (cur != null) {
                stack.push(cur);
                cur = cur.left;
            }
            TreeNode node = stack.pop();
            arr.add(node.val);
            cur = node.right;
        }
    }

    public boolean hasNext() {
        return pos + 1 < arr.size();
    }

    public int next() {
        return arr.get(++pos);
    }

    public boolean hasPrev() {
        return pos > 0;
    }

    public int prev() {
        return arr.get(--pos);
    }
}
```

```cpp
/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class BSTIterator {
private:
    vector<int> arr;
    int pos = -1;

public:
    BSTIterator(TreeNode* root) {
        vector<TreeNode*> stack;
        TreeNode* cur = root;

        while (cur || !stack.empty()) {
            while (cur) {
                stack.push_back(cur);
                cur = cur->left;
            }
            TreeNode* node = stack.back();
            stack.pop_back();
            arr.push_back(node->val);
            cur = node->right;
        }
    }

    bool hasNext() {
        return pos + 1 < (int)arr.size();
    }

    int next() {
        return arr[++pos];
    }

    bool hasPrev() {
        return pos > 0;
    }

    int prev() {
        return arr[--pos];
    }
};
```

```javascript
/**
 * Definition for a binary tree node.
 * class TreeNode {
 *     constructor(val = 0, left = null, right = null) {
 *         this.val = val;
 *         this.left = left;
 *         this.right = right;
 *     }
 * }
 */
class BSTIterator {
    /**
     * @constructor
     * @param {TreeNode} root
     */
    constructor(root) {
        this.arr = [];
        this.pos = -1;
        const stack = [];
        let cur = root;

        while (cur !== null || stack.length > 0) {
            while (cur !== null) {
                stack.push(cur);
                cur = cur.left;
            }
            const node = stack.pop();
            this.arr.push(node.val);
            cur = node.right;
        }
    }

    /**
     * @return {boolean}
     */
    hasNext() {
        return this.pos + 1 < this.arr.length;
    }

    /**
     * @return {number}
     */
    next() {
        return this.arr[++this.pos];
    }

    /**
     * @return {boolean}
     */
    hasPrev() {
        return this.pos > 0;
    }

    /**
     * @return {number}
     */
    prev() {
        return this.arr[--this.pos];
    }
}
```

```csharp
/**
 * Definition for a binary tree node.
 * public class TreeNode {
 *     public int val;
 *     public TreeNode left;
 *     public TreeNode right;
 *     public TreeNode(int val = 0, TreeNode left = null, TreeNode right = null) {
 *         this.val = val;
 *         this.left = left;
 *         this.right = right;
 *     }
 * }
 */
public class BSTIterator {
    private readonly List<int> arr;
    private int pos;

    public BSTIterator(TreeNode root) {
        arr = new List<int>();
        pos = -1;
        var stack = new Stack<TreeNode>();
        TreeNode cur = root;

        while (cur != null || stack.Count > 0) {
            while (cur != null) {
                stack.Push(cur);
                cur = cur.left;
            }
            TreeNode node = stack.Pop();
            arr.Add(node.val);
            cur = node.right;
        }
    }

    public bool HasNext() {
        return pos + 1 < arr.Count;
    }

    public int Next() {
        return arr[++pos];
    }

    public bool HasPrev() {
        return pos > 0;
    }

    public int Prev() {
        return arr[--pos];
    }
}
```

```go
/**
 * Definition for a binary tree node.
 * type TreeNode struct {
 *     Val   int
 *     Left  *TreeNode
 *     Right *TreeNode
 * }
 */
type BSTIterator struct {
    arr []int
    pos int
}

func Constructor(root *TreeNode) BSTIterator {
    arr := []int{}
    stack := []*TreeNode{}
    cur := root

    for cur != nil || len(stack) > 0 {
        for cur != nil {
            stack = append(stack, cur)
            cur = cur.Left
        }
        node := stack[len(stack)-1]
        stack = stack[:len(stack)-1]
        arr = append(arr, node.Val)
        cur = node.Right
    }

    return BSTIterator{arr: arr, pos: -1}
}

func (this *BSTIterator) HasNext() bool {
    return this.pos+1 < len(this.arr)
}

func (this *BSTIterator) Next() int {
    this.pos++
    return this.arr[this.pos]
}

func (this *BSTIterator) HasPrev() bool {
    return this.pos > 0
}

func (this *BSTIterator) Prev() int {
    this.pos--
    return this.arr[this.pos]
}
```

```kotlin
// Definition for a binary tree node.
// class TreeNode(var `val`: Int) {
//     var left: TreeNode? = null
//     var right: TreeNode? = null
// }
class BSTIterator(root: TreeNode?) {
    private val arr = ArrayList<Int>()
    private var pos = -1

    init {
        val stack = ArrayDeque<TreeNode>()
        var cur = root

        while (cur != null || stack.isNotEmpty()) {
            while (cur != null) {
                stack.addLast(cur)
                cur = cur.left
            }
            val node = stack.removeLast()
            arr.add(node.`val`)
            cur = node.right
        }
    }

    fun hasNext(): Boolean {
        return pos + 1 < arr.size
    }

    fun next(): Int {
        pos++
        return arr[pos]
    }

    fun hasPrev(): Boolean {
        return pos > 0
    }

    fun prev(): Int {
        pos--
        return arr[pos]
    }
}
```

```swift
/**
 * Definition for a binary tree node.
 * class TreeNode {
 *     var val: Int
 *     var left: TreeNode?
 *     var right: TreeNode?
 *     init(_ val: Int) {
 *         self.val = val
 *         self.left = nil
 *         self.right = nil
 *     }
 * }
 */
class BSTIterator {
    private var arr: [Int] = []
    private var pos = -1

    init(_ root: TreeNode?) {
        var stack: [TreeNode] = []
        var cur = root

        while cur != nil || !stack.isEmpty {
            while let node = cur {
                stack.append(node)
                cur = node.left
            }
            let node = stack.removeLast()
            arr.append(node.val)
            cur = node.right
        }
    }

    func hasNext() -> Bool {
        return pos + 1 < arr.count
    }

    func next() -> Int {
        pos += 1
        return arr[pos]
    }

    func hasPrev() -> Bool {
        return pos > 0
    }

    func prev() -> Int {
        pos -= 1
        return arr[pos]
    }
}
```

```rust
// Definition for a binary tree node.
// #[derive(Debug, PartialEq, Eq)]
// pub struct TreeNode {
//     pub val: i32,
//     pub left: Option<Rc<RefCell<TreeNode>>>,
//     pub right: Option<Rc<RefCell<TreeNode>>>,
// }
use std::cell::RefCell;
use std::rc::Rc;

struct BSTIterator {
    arr: Vec<i32>,
    pos: isize,
}

impl BSTIterator {
    pub fn new(root: Option<Rc<RefCell<TreeNode>>>) -> Self {
        let mut arr = Vec::new();
        let mut stack = Vec::new();
        let mut cur = root;

        while cur.is_some() || !stack.is_empty() {
            while let Some(node) = cur {
                cur = node.borrow().left.clone();
                stack.push(node);
            }
            let node = stack.pop().unwrap();
            arr.push(node.borrow().val);
            cur = node.borrow().right.clone();
        }

        Self { arr, pos: -1 }
    }

    pub fn has_next(&self) -> bool {
        self.pos + 1 < self.arr.len() as isize
    }

    pub fn next(&mut self) -> i32 {
        self.pos += 1;
        self.arr[self.pos as usize]
    }

    pub fn has_prev(&self) -> bool {
        self.pos > 0
    }

    pub fn prev(&mut self) -> i32 {
        self.pos -= 1;
        self.arr[self.pos as usize]
    }
}
```

```typescript
/**
 * Definition for a binary tree node.
 * class TreeNode {
 *     val: number;
 *     left: TreeNode | null;
 *     right: TreeNode | null;
 *     constructor(val = 0, left: TreeNode | null = null, right: TreeNode | null = null) {
 *         this.val = val;
 *         this.left = left;
 *         this.right = right;
 *     }
 * }
 */
class BSTIterator {
    private arr: number[];
    private pos: number;

    /**
     * @constructor
     * @param {TreeNode | null} root
     */
    constructor(root: TreeNode | null) {
        this.arr = [];
        this.pos = -1;
        const stack: TreeNode[] = [];
        let cur: TreeNode | null = root;

        while (cur !== null || stack.length > 0) {
            while (cur !== null) {
                stack.push(cur);
                cur = cur.left;
            }
            const node = stack.pop()!;
            this.arr.push(node.val);
            cur = node.right;
        }
    }

    /**
     * @return {boolean}
     */
    hasNext(): boolean {
        return this.pos + 1 < this.arr.length;
    }

    /**
     * @return {number}
     */
    next(): number {
        return this.arr[++this.pos];
    }

    /**
     * @return {boolean}
     */
    hasPrev(): boolean {
        return this.pos > 0;
    }

    /**
     * @return {number}
     */
    prev(): number {
        return this.arr[--this.pos];
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity:
    - $O(n)$ for initialization.
    - $O(1)$ for each `hasNext()`, `next()`, `hasPrev()`, and `prev()` call.
- Space complexity: $O(n)$

> Where $n$ is the number of nodes in the BST.

---

## 2. Lazy Inorder Traversal (Stack + History)

### Intuition

To answer the follow-up and avoid flattening the entire BST upfront, we can pause the iterative inorder traversal and advance it lazily only when `next()` steps past all previously visited values.

We maintain two structures:
- A `history` list storing only the values visited so far, indexed by `pos`.
- A `cur` pointer and explicit `stack` holding the paused state of the inorder traversal.

When `prev()` is called or `next()` replays already-visited positions, we simply move `pos` inside `history` in $O(1)$ time. Only when `next()` advances to `pos == history.length` do we pull the next unseen node from the BST via `cur` and `stack` and append its value to `history`. Because each tree node is pushed and popped at most once over the iterator's lifetime, `next()` runs in amortized $O(1)$ time.

### Algorithm

1. In the constructor, store `cur = root`, initialize an empty `stack` and an empty `history` list, and set `pos = -1`.
2. For `hasNext()`, return `true` if `pos + 1 < history.length` (there are already-visited values ahead) OR `cur != null` OR `stack` is not empty (there are unvisited nodes left in the BST).
3. For `next()`:
   - Increment `pos`.
   - If `pos == history.length`:
     - While `cur` is not `null`, push `cur` onto `stack` and set `cur = cur.left`.
     - Pop `node` from `stack`, set `cur = node.right`, and append `node.val` to `history`.
   - Return `history[pos]`.
4. For `hasPrev()`, return `pos > 0`.
5. For `prev()`, decrement `pos` and return `history[pos]`.

::tabs-start

```python
# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right
class BSTIterator:
    def __init__(self, root: Optional[TreeNode]):
        self.cur = root
        self.stack = []
        self.history = []
        self.pos = -1

    def hasNext(self) -> bool:
        return (
            self.pos + 1 < len(self.history)
            or self.cur is not None
            or len(self.stack) > 0
        )

    def next(self) -> int:
        self.pos += 1
        if self.pos == len(self.history):
            while self.cur:
                self.stack.append(self.cur)
                self.cur = self.cur.left
            node = self.stack.pop()
            self.cur = node.right
            self.history.append(node.val)
        return self.history[self.pos]

    def hasPrev(self) -> bool:
        return self.pos > 0

    def prev(self) -> int:
        self.pos -= 1
        return self.history[self.pos]
```

```java
/**
 * Definition for a binary tree node.
 * public class TreeNode {
 *     int val;
 *     TreeNode left;
 *     TreeNode right;
 *     TreeNode() {}
 *     TreeNode(int val) { this.val = val; }
 *     TreeNode(int val, TreeNode left, TreeNode right) {
 *         this.val = val;
 *         this.left = left;
 *         this.right = right;
 *     }
 * }
 */
class BSTIterator {
    private TreeNode cur;
    private final Deque<TreeNode> stack;
    private final List<Integer> history;
    private int pos;

    public BSTIterator(TreeNode root) {
        cur = root;
        stack = new ArrayDeque<>();
        history = new ArrayList<>();
        pos = -1;
    }

    public boolean hasNext() {
        return pos + 1 < history.size() || cur != null || !stack.isEmpty();
    }

    public int next() {
        pos++;
        if (pos == history.size()) {
            while (cur != null) {
                stack.push(cur);
                cur = cur.left;
            }
            TreeNode node = stack.pop();
            cur = node.right;
            history.add(node.val);
        }
        return history.get(pos);
    }

    public boolean hasPrev() {
        return pos > 0;
    }

    public int prev() {
        return history.get(--pos);
    }
}
```

```cpp
/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class BSTIterator {
private:
    TreeNode* cur;
    vector<TreeNode*> stack;
    vector<int> history;
    int pos = -1;

public:
    BSTIterator(TreeNode* root) : cur(root) {}

    bool hasNext() {
        return pos + 1 < (int)history.size() || cur != nullptr || !stack.empty();
    }

    int next() {
        pos++;
        if (pos == (int)history.size()) {
            while (cur != nullptr) {
                stack.push_back(cur);
                cur = cur->left;
            }
            TreeNode* node = stack.back();
            stack.pop_back();
            cur = node->right;
            history.push_back(node->val);
        }
        return history[pos];
    }

    bool hasPrev() {
        return pos > 0;
    }

    int prev() {
        return history[--pos];
    }
};
```

```javascript
/**
 * Definition for a binary tree node.
 * class TreeNode {
 *     constructor(val = 0, left = null, right = null) {
 *         this.val = val;
 *         this.left = left;
 *         this.right = right;
 *     }
 * }
 */
class BSTIterator {
    /**
     * @constructor
     * @param {TreeNode} root
     */
    constructor(root) {
        this.cur = root;
        this.stack = [];
        this.history = [];
        this.pos = -1;
    }

    /**
     * @return {boolean}
     */
    hasNext() {
        return (
            this.pos + 1 < this.history.length ||
            this.cur !== null ||
            this.stack.length > 0
        );
    }

    /**
     * @return {number}
     */
    next() {
        this.pos++;
        if (this.pos === this.history.length) {
            while (this.cur !== null) {
                this.stack.push(this.cur);
                this.cur = this.cur.left;
            }
            const node = this.stack.pop();
            this.cur = node.right;
            this.history.push(node.val);
        }
        return this.history[this.pos];
    }

    /**
     * @return {boolean}
     */
    hasPrev() {
        return this.pos > 0;
    }

    /**
     * @return {number}
     */
    prev() {
        return this.history[--this.pos];
    }
}
```

```csharp
/**
 * Definition for a binary tree node.
 * public class TreeNode {
 *     public int val;
 *     public TreeNode left;
 *     public TreeNode right;
 *     public TreeNode(int val = 0, TreeNode left = null, TreeNode right = null) {
 *         this.val = val;
 *         this.left = left;
 *         this.right = right;
 *     }
 * }
 */
public class BSTIterator {
    private TreeNode cur;
    private readonly Stack<TreeNode> stack;
    private readonly List<int> history;
    private int pos;

    public BSTIterator(TreeNode root) {
        cur = root;
        stack = new Stack<TreeNode>();
        history = new List<int>();
        pos = -1;
    }

    public bool HasNext() {
        return pos + 1 < history.Count || cur != null || stack.Count > 0;
    }

    public int Next() {
        pos++;
        if (pos == history.Count) {
            while (cur != null) {
                stack.Push(cur);
                cur = cur.left;
            }
            TreeNode node = stack.Pop();
            cur = node.right;
            history.Add(node.val);
        }
        return history[pos];
    }

    public bool HasPrev() {
        return pos > 0;
    }

    public int Prev() {
        return history[--pos];
    }
}
```

```go
/**
 * Definition for a binary tree node.
 * type TreeNode struct {
 *     Val   int
 *     Left  *TreeNode
 *     Right *TreeNode
 * }
 */
type BSTIterator struct {
    cur     *TreeNode
    stack   []*TreeNode
    history []int
    pos     int
}

func Constructor(root *TreeNode) BSTIterator {
    return BSTIterator{cur: root, pos: -1}
}

func (this *BSTIterator) HasNext() bool {
    return this.pos+1 < len(this.history) || this.cur != nil || len(this.stack) > 0
}

func (this *BSTIterator) Next() int {
    this.pos++
    if this.pos == len(this.history) {
        for this.cur != nil {
            this.stack = append(this.stack, this.cur)
            this.cur = this.cur.Left
        }
        node := this.stack[len(this.stack)-1]
        this.stack = this.stack[:len(this.stack)-1]
        this.cur = node.Right
        this.history = append(this.history, node.Val)
    }
    return this.history[this.pos]
}

func (this *BSTIterator) HasPrev() bool {
    return this.pos > 0
}

func (this *BSTIterator) Prev() int {
    this.pos--
    return this.history[this.pos]
}
```

```kotlin
// Definition for a binary tree node.
// class TreeNode(var `val`: Int) {
//     var left: TreeNode? = null
//     var right: TreeNode? = null
// }
class BSTIterator(root: TreeNode?) {
    private var cur = root
    private val stack = ArrayDeque<TreeNode>()
    private val history = ArrayList<Int>()
    private var pos = -1

    fun hasNext(): Boolean {
        return pos + 1 < history.size || cur != null || stack.isNotEmpty()
    }

    fun next(): Int {
        pos++
        if (pos == history.size) {
            while (cur != null) {
                val node = cur!!
                stack.addLast(node)
                cur = node.left
            }
            val node = stack.removeLast()
            cur = node.right
            history.add(node.`val`)
        }
        return history[pos]
    }

    fun hasPrev(): Boolean {
        return pos > 0
    }

    fun prev(): Int {
        pos--
        return history[pos]
    }
}
```

```swift
/**
 * Definition for a binary tree node.
 * class TreeNode {
 *     var val: Int
 *     var left: TreeNode?
 *     var right: TreeNode?
 *     init(_ val: Int) {
 *         self.val = val
 *         self.left = nil
 *         self.right = nil
 *     }
 * }
 */
class BSTIterator {
    private var cur: TreeNode?
    private var stack: [TreeNode] = []
    private var history: [Int] = []
    private var pos = -1

    init(_ root: TreeNode?) {
        self.cur = root
    }

    func hasNext() -> Bool {
        return pos + 1 < history.count || cur != nil || !stack.isEmpty
    }

    func next() -> Int {
        pos += 1
        if pos == history.count {
            while let node = cur {
                stack.append(node)
                cur = node.left
            }
            let node = stack.removeLast()
            cur = node.right
            history.append(node.val)
        }
        return history[pos]
    }

    func hasPrev() -> Bool {
        return pos > 0
    }

    func prev() -> Int {
        pos -= 1
        return history[pos]
    }
}
```

```rust
// Definition for a binary tree node.
// #[derive(Debug, PartialEq, Eq)]
// pub struct TreeNode {
//     pub val: i32,
//     pub left: Option<Rc<RefCell<TreeNode>>>,
//     pub right: Option<Rc<RefCell<TreeNode>>>,
// }
use std::cell::RefCell;
use std::rc::Rc;

struct BSTIterator {
    cur: Option<Rc<RefCell<TreeNode>>>,
    stack: Vec<Rc<RefCell<TreeNode>>>,
    history: Vec<i32>,
    pos: isize,
}

impl BSTIterator {
    pub fn new(root: Option<Rc<RefCell<TreeNode>>>) -> Self {
        Self {
            cur: root,
            stack: Vec::new(),
            history: Vec::new(),
            pos: -1,
        }
    }

    pub fn has_next(&self) -> bool {
        self.pos + 1 < self.history.len() as isize
            || self.cur.is_some()
            || !self.stack.is_empty()
    }

    pub fn next(&mut self) -> i32 {
        self.pos += 1;
        if self.pos as usize == self.history.len() {
            while let Some(node) = self.cur.take() {
                self.cur = node.borrow().left.clone();
                self.stack.push(node);
            }
            let node = self.stack.pop().unwrap();
            self.cur = node.borrow().right.clone();
            self.history.push(node.borrow().val);
        }
        self.history[self.pos as usize]
    }

    pub fn has_prev(&self) -> bool {
        self.pos > 0
    }

    pub fn prev(&mut self) -> i32 {
        self.pos -= 1;
        self.history[self.pos as usize]
    }
}
```

```typescript
/**
 * Definition for a binary tree node.
 * class TreeNode {
 *     val: number;
 *     left: TreeNode | null;
 *     right: TreeNode | null;
 *     constructor(val = 0, left: TreeNode | null = null, right: TreeNode | null = null) {
 *         this.val = val;
 *         this.left = left;
 *         this.right = right;
 *     }
 * }
 */
class BSTIterator {
    private cur: TreeNode | null;
    private stack: TreeNode[];
    private history: number[];
    private pos: number;

    /**
     * @constructor
     * @param {TreeNode | null} root
     */
    constructor(root: TreeNode | null) {
        this.cur = root;
        this.stack = [];
        this.history = [];
        this.pos = -1;
    }

    /**
     * @return {boolean}
     */
    hasNext(): boolean {
        return (
            this.pos + 1 < this.history.length ||
            this.cur !== null ||
            this.stack.length > 0
        );
    }

    /**
     * @return {number}
     */
    next(): number {
        this.pos++;
        if (this.pos === this.history.length) {
            while (this.cur !== null) {
                this.stack.push(this.cur);
                this.cur = this.cur.left;
            }
            const node = this.stack.pop()!;
            this.cur = node.right;
            this.history.push(node.val);
        }
        return this.history[this.pos];
    }

    /**
     * @return {boolean}
     */
    hasPrev(): boolean {
        return this.pos > 0;
    }

    /**
     * @return {number}
     */
    prev(): number {
        return this.history[--this.pos];
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity:
    - $O(1)$ for initialization, `hasNext()`, `hasPrev()`, and `prev()`.
    - $O(1)$ amortized (and $O(h)$ worst-case) for `next()`.
- Space complexity: $O(k + h)$

> Where $h$ is the height of the BST and $k$ is the number of distinct nodes visited so far ($O(n)$ in the worst case if all $n$ nodes are traversed).

---

## Common Pitfalls

### Returning `true` from `hasPrev()` on the First Element

Before any call to `next()`, the iterator sits at an imaginary starting position (`pos = -1`). After a single `next()` call, the iterator is at index `0`, and there is still no valid previous element because `prev()` cannot return the starting sentinel. Always check `pos > 0`, not `pos >= 0`.

### Re-traversing the BST After Calling `prev()`

In the lazy stack approach, calling `prev()` followed by `next()` must read from `history` rather than popping from `stack` again. Only pull a new node from `cur` and `stack` when `pos == history.length`; otherwise you will skip values or corrupt the inorder sequence.

### Forgetting `cur` in `hasNext()`

When you push the left spine lazily inside `next()`, `stack` can be empty even though `cur` still points to the root or to an unexplored right subtree. Checking `pos + 1 < history.length || cur != null || !stack.isEmpty()` handles all three cases accurately.
