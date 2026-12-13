## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Binary Tree Construction** - Creating nodes and wiring left and right child references
- **Stack Data Structure** - Matching nested parentheses and tracking active ancestor nodes
- **String Parsing** - Reading signed multi-digit integers with an advancing index pointer

---

## 1. Matching Parentheses + Iterative Divide and Conquer

### Intuition

Every nonempty substring follows the structure `val`, `val(left)`, or `val(left)(right)`. If we precompute the index of each `'('`'s matching `')'` in a single pass, we can locate the exact boundaries of the left and right child substrings in $O(1)$ time. Using an explicit stack of substring ranges `(l, r)` lets us divide and build the tree iteratively, avoiding recursion depth limits on skewed trees.

### Algorithm

1. If `s` is empty, return `null`.
2. Scan `s` with a stack to build a `match` array mapping every `'('` index to its matching `')'` index.
3. Create a `dummy` node and push `(0, n - 1, dummy, true)` onto an explicit stack.
4. While the stack is not empty, pop `(l, r, parent, isLeft)`:
    - Parse the signed integer starting at `l` and advance index `idx` past the digits.
    - Create `node` and attach it as `parent.left` if `isLeft` is true, else `parent.right`.
    - If `idx <= r` (so `s[idx] == '('`), let `leftEnd = match[idx]`.
        - If `leftEnd + 1 <= r`, push the right child range `(leftEnd + 2, r - 1, node, false)`.
        - Push the left child range `(idx + 1, leftEnd - 1, node, true)`.
5. Return `dummy.left`.

::tabs-start

```python
class Solution:
    def str2tree(self, s: str) -> Optional[TreeNode]:
        n = len(s)
        if n == 0:
            return None

        match = [-1] * n
        open_stack = []
        for i, ch in enumerate(s):
            if ch == "(":
                open_stack.append(i)
            elif ch == ")":
                match[open_stack.pop()] = i

        dummy = TreeNode(0)
        stack = [(0, n - 1, dummy, True)]

        while stack:
            l, r, parent, is_left = stack.pop()
            idx = l
            sign = 1
            if s[idx] == "-":
                sign = -1
                idx += 1
            val = 0
            while idx <= r and s[idx].isdigit():
                val = val * 10 + int(s[idx])
                idx += 1
            node = TreeNode(sign * val)

            if is_left:
                parent.left = node
            else:
                parent.right = node

            if idx <= r:
                left_end = match[idx]
                if left_end + 1 <= r:
                    stack.append((left_end + 2, r - 1, node, False))
                stack.append((idx + 1, left_end - 1, node, True))

        return dummy.left
```

```java
class Solution {
    public TreeNode str2tree(String s) {
        int n = s.length();
        if (n == 0) return null;

        int[] match = new int[n];
        Deque<Integer> openStack = new ArrayDeque<>();
        for (int i = 0; i < n; i++) {
            if (s.charAt(i) == '(') {
                openStack.push(i);
            } else if (s.charAt(i) == ')') {
                match[openStack.pop()] = i;
            }
        }

        TreeNode dummy = new TreeNode(0);
        Deque<Object[]> stack = new ArrayDeque<>();
        stack.push(new Object[]{0, n - 1, dummy, true});

        while (!stack.isEmpty()) {
            Object[] frame = stack.pop();
            int l = (int) frame[0];
            int r = (int) frame[1];
            TreeNode parent = (TreeNode) frame[2];
            boolean isLeft = (boolean) frame[3];

            int idx = l;
            int sign = 1;
            if (s.charAt(idx) == '-') {
                sign = -1;
                idx++;
            }
            int val = 0;
            while (idx <= r && Character.isDigit(s.charAt(idx))) {
                val = val * 10 + (s.charAt(idx) - '0');
                idx++;
            }
            TreeNode node = new TreeNode(sign * val);

            if (isLeft) {
                parent.left = node;
            } else {
                parent.right = node;
            }

            if (idx <= r) {
                int leftEnd = match[idx];
                if (leftEnd + 1 <= r) {
                    stack.push(new Object[]{leftEnd + 2, r - 1, node, false});
                }
                stack.push(new Object[]{idx + 1, leftEnd - 1, node, true});
            }
        }

        return dummy.left;
    }
}
```

```cpp
class Solution {
public:
    TreeNode* str2tree(string s) {
        int n = s.size();
        if (n == 0) return nullptr;

        vector<int> match(n, -1);
        vector<int> openStack;
        for (int i = 0; i < n; i++) {
            if (s[i] == '(') {
                openStack.push_back(i);
            } else if (s[i] == ')') {
                match[openStack.back()] = i;
                openStack.pop_back();
            }
        }

        TreeNode dummy(0);
        vector<tuple<int, int, TreeNode*, bool>> stack;
        stack.emplace_back(0, n - 1, &dummy, true);

        while (!stack.empty()) {
            auto [l, r, parent, isLeft] = stack.back();
            stack.pop_back();

            int idx = l;
            int sign = 1;
            if (s[idx] == '-') {
                sign = -1;
                idx++;
            }
            int val = 0;
            while (idx <= r && isdigit(s[idx])) {
                val = val * 10 + (s[idx] - '0');
                idx++;
            }
            TreeNode* node = new TreeNode(sign * val);

            if (isLeft) {
                parent->left = node;
            } else {
                parent->right = node;
            }

            if (idx <= r) {
                int leftEnd = match[idx];
                if (leftEnd + 1 <= r) {
                    stack.emplace_back(leftEnd + 2, r - 1, node, false);
                }
                stack.emplace_back(idx + 1, leftEnd - 1, node, true);
            }
        }

        return dummy.left;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @return {TreeNode}
     */
    str2tree(s) {
        const n = s.length;
        if (n === 0) return null;

        const match = new Array(n).fill(-1);
        const openStack = [];
        for (let i = 0; i < n; i++) {
            if (s[i] === '(') {
                openStack.push(i);
            } else if (s[i] === ')') {
                match[openStack.pop()] = i;
            }
        }

        const dummy = new TreeNode(0);
        const stack = [[0, n - 1, dummy, true]];

        while (stack.length > 0) {
            const [l, r, parent, isLeft] = stack.pop();
            let idx = l;
            let sign = 1;
            if (s[idx] === '-') {
                sign = -1;
                idx++;
            }
            let val = 0;
            while (idx <= r && s[idx] >= '0' && s[idx] <= '9') {
                val = val * 10 + (s.charCodeAt(idx) - 48);
                idx++;
            }
            const node = new TreeNode(sign * val);

            if (isLeft) {
                parent.left = node;
            } else {
                parent.right = node;
            }

            if (idx <= r) {
                const leftEnd = match[idx];
                if (leftEnd + 1 <= r) {
                    stack.push([leftEnd + 2, r - 1, node, false]);
                }
                stack.push([idx + 1, leftEnd - 1, node, true]);
            }
        }

        return dummy.left;
    }
}
```

```csharp
public class Solution {
    public TreeNode Str2tree(string s) {
        int n = s.Length;
        if (n == 0) return null;

        int[] match = new int[n];
        var openStack = new Stack<int>();
        for (int i = 0; i < n; i++) {
            if (s[i] == '(') {
                openStack.Push(i);
            } else if (s[i] == ')') {
                match[openStack.Pop()] = i;
            }
        }

        TreeNode dummy = new TreeNode(0);
        var stack = new Stack<(int l, int r, TreeNode parent, bool isLeft)>();
        stack.Push((0, n - 1, dummy, true));

        while (stack.Count > 0) {
            var (l, r, parent, isLeft) = stack.Pop();
            int idx = l;
            int sign = 1;
            if (s[idx] == '-') {
                sign = -1;
                idx++;
            }
            int val = 0;
            while (idx <= r && char.IsDigit(s[idx])) {
                val = val * 10 + (s[idx] - '0');
                idx++;
            }
            TreeNode node = new TreeNode(sign * val);

            if (isLeft) {
                parent.left = node;
            } else {
                parent.right = node;
            }

            if (idx <= r) {
                int leftEnd = match[idx];
                if (leftEnd + 1 <= r) {
                    stack.Push((leftEnd + 2, r - 1, node, false));
                }
                stack.Push((idx + 1, leftEnd - 1, node, true));
            }
        }

        return dummy.left;
    }
}
```

```go
func str2tree(s string) *TreeNode {
    n := len(s)
    if n == 0 {
        return nil
    }

    match := make([]int, n)
    openStack := []int{}
    for i := 0; i < n; i++ {
        if s[i] == '(' {
            openStack = append(openStack, i)
        } else if s[i] == ')' {
            open := openStack[len(openStack)-1]
            openStack = openStack[:len(openStack)-1]
            match[open] = i
        }
    }

    type frame struct {
        l, r   int
        parent *TreeNode
        isLeft bool
    }

    dummy := &TreeNode{}
    stack := []frame{{0, n - 1, dummy, true}}

    for len(stack) > 0 {
        f := stack[len(stack)-1]
        stack = stack[:len(stack)-1]

        idx := f.l
        sign := 1
        if s[idx] == '-' {
            sign = -1
            idx++
        }
        val := 0
        for idx <= f.r && s[idx] >= '0' && s[idx] <= '9' {
            val = val*10 + int(s[idx]-'0')
            idx++
        }
        node := &TreeNode{Val: sign * val}

        if f.isLeft {
            f.parent.Left = node
        } else {
            f.parent.Right = node
        }

        if idx <= f.r {
            leftEnd := match[idx]
            if leftEnd+1 <= f.r {
                stack = append(stack, frame{leftEnd + 2, f.r - 1, node, false})
            }
            stack = append(stack, frame{idx + 1, leftEnd - 1, node, true})
        }
    }

    return dummy.Left
}
```

```kotlin
class Solution {
    private class Frame(val l: Int, val r: Int, val parent: TreeNode, val isLeft: Boolean)

    fun str2tree(s: String): TreeNode? {
        val n = s.length
        if (n == 0) return null

        val match = IntArray(n)
        val openStack = mutableListOf<Int>()
        for (i in 0 until n) {
            if (s[i] == '(') {
                openStack.add(i)
            } else if (s[i] == ')') {
                match[openStack.removeAt(openStack.lastIndex)] = i
            }
        }

        val dummy = TreeNode(0)
        val stack = mutableListOf(Frame(0, n - 1, dummy, true))

        while (stack.isNotEmpty()) {
            val f = stack.removeAt(stack.lastIndex)
            var idx = f.l
            var sign = 1
            if (s[idx] == '-') {
                sign = -1
                idx++
            }
            var value = 0
            while (idx <= f.r && s[idx].isDigit()) {
                value = value * 10 + (s[idx] - '0')
                idx++
            }
            val node = TreeNode(sign * value)

            if (f.isLeft) {
                f.parent.left = node
            } else {
                f.parent.right = node
            }

            if (idx <= f.r) {
                val leftEnd = match[idx]
                if (leftEnd + 1 <= f.r) {
                    stack.add(Frame(leftEnd + 2, f.r - 1, node, false))
                }
                stack.add(Frame(idx + 1, leftEnd - 1, node, true))
            }
        }

        return dummy.left
    }
}
```

```swift
class Solution {
    func str2tree(_ s: String) -> TreeNode? {
        let bytes = Array(s.utf8)
        let n = bytes.count
        if n == 0 { return nil }

        var match = [Int](repeating: -1, count: n)
        var openStack = [Int]()
        for i in 0..<n {
            if bytes[i] == UInt8(ascii: "(") {
                openStack.append(i)
            } else if bytes[i] == UInt8(ascii: ")") {
                match[openStack.removeLast()] = i
            }
        }

        let dummy = TreeNode(0)
        var stack: [(Int, Int, TreeNode, Bool)] = [(0, n - 1, dummy, true)]

        while let (l, r, parent, isLeft) = stack.popLast() {
            var idx = l
            var sign = 1
            if bytes[idx] == UInt8(ascii: "-") {
                sign = -1
                idx += 1
            }
            var val = 0
            while idx <= r && bytes[idx] >= UInt8(ascii: "0") && bytes[idx] <= UInt8(ascii: "9") {
                val = val * 10 + Int(bytes[idx] - UInt8(ascii: "0"))
                idx += 1
            }
            let node = TreeNode(sign * val)

            if isLeft {
                parent.left = node
            } else {
                parent.right = node
            }

            if idx <= r {
                let leftEnd = match[idx]
                if leftEnd + 1 <= r {
                    stack.append((leftEnd + 2, r - 1, node, false))
                }
                stack.append((idx + 1, leftEnd - 1, node, true))
            }
        }

        return dummy.left
    }
}
```

```rust
impl Solution {
    pub fn str2tree(s: String) -> Option<Rc<RefCell<TreeNode>>> {
        let b = s.as_bytes();
        let n = b.len();
        if n == 0 {
            return None;
        }

        let mut matched = vec![0usize; n];
        let mut open_stack = Vec::new();
        for i in 0..n {
            if b[i] == b'(' {
                open_stack.push(i);
            } else if b[i] == b')' {
                if let Some(open) = open_stack.pop() {
                    matched[open] = i;
                }
            }
        }

        let dummy = Rc::new(RefCell::new(TreeNode::new(0)));
        let mut stack = vec![(0usize, n - 1, dummy.clone(), true)];

        while let Some((l, r, parent, is_left)) = stack.pop() {
            let mut idx = l;
            let mut sign = 1;
            if b[idx] == b'-' {
                sign = -1;
                idx += 1;
            }
            let mut val = 0i32;
            while idx <= r && b[idx].is_ascii_digit() {
                val = val * 10 + (b[idx] - b'0') as i32;
                idx += 1;
            }
            let node = Rc::new(RefCell::new(TreeNode::new(sign * val)));

            if is_left {
                parent.borrow_mut().left = Some(node.clone());
            } else {
                parent.borrow_mut().right = Some(node.clone());
            }

            if idx <= r {
                let left_end = matched[idx];
                if left_end + 1 <= r {
                    stack.push((left_end + 2, r - 1, node.clone(), false));
                }
                stack.push((idx + 1, left_end - 1, node, true));
            }
        }

        let res = dummy.borrow_mut().left.take();
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @return {TreeNode | null}
     */
    str2tree(s: string): TreeNode | null {
        const n = s.length;
        if (n === 0) return null;

        const match: number[] = new Array(n).fill(-1);
        const openStack: number[] = [];
        for (let i = 0; i < n; i++) {
            if (s[i] === '(') {
                openStack.push(i);
            } else if (s[i] === ')') {
                match[openStack.pop()!] = i;
            }
        }

        const dummy = new TreeNode(0);
        const stack: [number, number, TreeNode, boolean][] = [[0, n - 1, dummy, true]];

        while (stack.length > 0) {
            const [l, r, parent, isLeft] = stack.pop()!;
            let idx = l;
            let sign = 1;
            if (s[idx] === '-') {
                sign = -1;
                idx++;
            }
            let val = 0;
            while (idx <= r && s[idx] >= '0' && s[idx] <= '9') {
                val = val * 10 + (s.charCodeAt(idx) - 48);
                idx++;
            }
            const node = new TreeNode(sign * val);

            if (isLeft) {
                parent.left = node;
            } else {
                parent.right = node;
            }

            if (idx <= r) {
                const leftEnd = match[idx];
                if (leftEnd + 1 <= r) {
                    stack.push([leftEnd + 2, r - 1, node, false]);
                }
                stack.push([idx + 1, leftEnd - 1, node, true]);
            }
        }

        return dummy.left;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the length of the string `s`.

---

## 2. Stack (Single Pass)

### Intuition

We do not need to precompute matching parentheses at all. Scanning `s` left to right with a stack of active ancestor nodes mirrors the preorder structure of the tree: an integer creates a new node attached to the top of the stack (left child first, then right child), `'('` simply introduces a child, and `')'` finishes the current node's subtree so we pop it off the stack.

### Algorithm

1. Initialize an empty `stack`, `root = null`, and index `i = 0`.
2. While `i < s.length`:
    - If `s[i] == '('`, increment `i`.
    - Else if `s[i] == ')'`, pop the top node from `stack` and increment `i`.
    - Else parse the signed integer starting at `i` (optional `'-'` followed by digits) and create `node`:
        - If `stack` is empty, set `root = node`.
        - Else if `stack.top().left` is `null`, set `stack.top().left = node`; otherwise set `stack.top().right = node`.
        - Push `node` onto `stack`.
3. Return `root`.

::tabs-start

```python
class Solution:
    def str2tree(self, s: str) -> Optional[TreeNode]:
        stack = []
        root = None
        i = 0
        n = len(s)

        while i < n:
            if s[i] == "(":
                i += 1
            elif s[i] == ")":
                stack.pop()
                i += 1
            else:
                sign = 1
                if s[i] == "-":
                    sign = -1
                    i += 1
                val = 0
                while i < n and s[i].isdigit():
                    val = val * 10 + int(s[i])
                    i += 1
                node = TreeNode(sign * val)

                if not stack:
                    root = node
                elif stack[-1].left is None:
                    stack[-1].left = node
                else:
                    stack[-1].right = node
                stack.append(node)

        return root
```

```java
class Solution {
    public TreeNode str2tree(String s) {
        Deque<TreeNode> stack = new ArrayDeque<>();
        TreeNode root = null;
        int i = 0, n = s.length();

        while (i < n) {
            char c = s.charAt(i);
            if (c == '(') {
                i++;
            } else if (c == ')') {
                stack.pop();
                i++;
            } else {
                int sign = 1;
                if (c == '-') {
                    sign = -1;
                    i++;
                }
                int val = 0;
                while (i < n && Character.isDigit(s.charAt(i))) {
                    val = val * 10 + (s.charAt(i) - '0');
                    i++;
                }
                TreeNode node = new TreeNode(sign * val);

                if (stack.isEmpty()) {
                    root = node;
                } else if (stack.peek().left == null) {
                    stack.peek().left = node;
                } else {
                    stack.peek().right = node;
                }
                stack.push(node);
            }
        }

        return root;
    }
}
```

```cpp
class Solution {
public:
    TreeNode* str2tree(string s) {
        vector<TreeNode*> stack;
        TreeNode* root = nullptr;
        int i = 0, n = s.size();

        while (i < n) {
            if (s[i] == '(') {
                i++;
            } else if (s[i] == ')') {
                stack.pop_back();
                i++;
            } else {
                int sign = 1;
                if (s[i] == '-') {
                    sign = -1;
                    i++;
                }
                int val = 0;
                while (i < n && isdigit(s[i])) {
                    val = val * 10 + (s[i] - '0');
                    i++;
                }
                TreeNode* node = new TreeNode(sign * val);

                if (stack.empty()) {
                    root = node;
                } else if (!stack.back()->left) {
                    stack.back()->left = node;
                } else {
                    stack.back()->right = node;
                }
                stack.push_back(node);
            }
        }

        return root;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @return {TreeNode}
     */
    str2tree(s) {
        const stack = [];
        let root = null;
        let i = 0;
        const n = s.length;

        while (i < n) {
            if (s[i] === '(') {
                i++;
            } else if (s[i] === ')') {
                stack.pop();
                i++;
            } else {
                let sign = 1;
                if (s[i] === '-') {
                    sign = -1;
                    i++;
                }
                let val = 0;
                while (i < n && s[i] >= '0' && s[i] <= '9') {
                    val = val * 10 + (s.charCodeAt(i) - 48);
                    i++;
                }
                const node = new TreeNode(sign * val);

                if (stack.length === 0) {
                    root = node;
                } else {
                    const parent = stack[stack.length - 1];
                    if (parent.left === null) {
                        parent.left = node;
                    } else {
                        parent.right = node;
                    }
                }
                stack.push(node);
            }
        }

        return root;
    }
}
```

```csharp
public class Solution {
    public TreeNode Str2tree(string s) {
        var stack = new Stack<TreeNode>();
        TreeNode root = null;
        int i = 0, n = s.Length;

        while (i < n) {
            if (s[i] == '(') {
                i++;
            } else if (s[i] == ')') {
                stack.Pop();
                i++;
            } else {
                int sign = 1;
                if (s[i] == '-') {
                    sign = -1;
                    i++;
                }
                int val = 0;
                while (i < n && char.IsDigit(s[i])) {
                    val = val * 10 + (s[i] - '0');
                    i++;
                }
                TreeNode node = new TreeNode(sign * val);

                if (stack.Count == 0) {
                    root = node;
                } else if (stack.Peek().left == null) {
                    stack.Peek().left = node;
                } else {
                    stack.Peek().right = node;
                }
                stack.Push(node);
            }
        }

        return root;
    }
}
```

```go
func str2tree(s string) *TreeNode {
    stack := []*TreeNode{}
    var root *TreeNode
    i, n := 0, len(s)

    for i < n {
        if s[i] == '(' {
            i++
        } else if s[i] == ')' {
            stack = stack[:len(stack)-1]
            i++
        } else {
            sign := 1
            if s[i] == '-' {
                sign = -1
                i++
            }
            val := 0
            for i < n && s[i] >= '0' && s[i] <= '9' {
                val = val*10 + int(s[i]-'0')
                i++
            }
            node := &TreeNode{Val: sign * val}

            if len(stack) == 0 {
                root = node
            } else {
                parent := stack[len(stack)-1]
                if parent.Left == nil {
                    parent.Left = node
                } else {
                    parent.Right = node
                }
            }
            stack = append(stack, node)
        }
    }

    return root
}
```

```kotlin
class Solution {
    fun str2tree(s: String): TreeNode? {
        val stack = mutableListOf<TreeNode>()
        var root: TreeNode? = null
        var i = 0
        val n = s.length

        while (i < n) {
            if (s[i] == '(') {
                i++
            } else if (s[i] == ')') {
                stack.removeAt(stack.lastIndex)
                i++
            } else {
                var sign = 1
                if (s[i] == '-') {
                    sign = -1
                    i++
                }
                var value = 0
                while (i < n && s[i].isDigit()) {
                    value = value * 10 + (s[i] - '0')
                    i++
                }
                val node = TreeNode(sign * value)

                if (stack.isEmpty()) {
                    root = node
                } else {
                    val parent = stack.last()
                    if (parent.left == null) {
                        parent.left = node
                    } else {
                        parent.right = node
                    }
                }
                stack.add(node)
            }
        }

        return root
    }
}
```

```swift
class Solution {
    func str2tree(_ s: String) -> TreeNode? {
        let bytes = Array(s.utf8)
        let n = bytes.count
        var stack = [TreeNode]()
        var root: TreeNode? = nil
        var i = 0

        while i < n {
            if bytes[i] == UInt8(ascii: "(") {
                i += 1
            } else if bytes[i] == UInt8(ascii: ")") {
                stack.removeLast()
                i += 1
            } else {
                var sign = 1
                if bytes[i] == UInt8(ascii: "-") {
                    sign = -1
                    i += 1
                }
                var val = 0
                while i < n && bytes[i] >= UInt8(ascii: "0") && bytes[i] <= UInt8(ascii: "9") {
                    val = val * 10 + Int(bytes[i] - UInt8(ascii: "0"))
                    i += 1
                }
                let node = TreeNode(sign * val)

                if let parent = stack.last {
                    if parent.left == nil {
                        parent.left = node
                    } else {
                        parent.right = node
                    }
                } else {
                    root = node
                }
                stack.append(node)
            }
        }

        return root
    }
}
```

```rust
impl Solution {
    pub fn str2tree(s: String) -> Option<Rc<RefCell<TreeNode>>> {
        let b = s.as_bytes();
        let n = b.len();
        let mut stack: Vec<Rc<RefCell<TreeNode>>> = Vec::new();
        let mut root = None;
        let mut i = 0;

        while i < n {
            if b[i] == b'(' {
                i += 1;
            } else if b[i] == b')' {
                stack.pop();
                i += 1;
            } else {
                let mut sign = 1;
                if b[i] == b'-' {
                    sign = -1;
                    i += 1;
                }
                let mut val = 0i32;
                while i < n && b[i].is_ascii_digit() {
                    val = val * 10 + (b[i] - b'0') as i32;
                    i += 1;
                }
                let node = Rc::new(RefCell::new(TreeNode::new(sign * val)));

                if let Some(parent) = stack.last() {
                    let mut p = parent.borrow_mut();
                    if p.left.is_none() {
                        p.left = Some(node.clone());
                    } else {
                        p.right = Some(node.clone());
                    }
                } else {
                    root = Some(node.clone());
                }
                stack.push(node);
            }
        }

        root
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @return {TreeNode | null}
     */
    str2tree(s: string): TreeNode | null {
        const stack: TreeNode[] = [];
        let root: TreeNode | null = null;
        let i = 0;
        const n = s.length;

        while (i < n) {
            if (s[i] === '(') {
                i++;
            } else if (s[i] === ')') {
                stack.pop();
                i++;
            } else {
                let sign = 1;
                if (s[i] === '-') {
                    sign = -1;
                    i++;
                }
                let val = 0;
                while (i < n && s[i] >= '0' && s[i] <= '9') {
                    val = val * 10 + (s.charCodeAt(i) - 48);
                    i++;
                }
                const node = new TreeNode(sign * val);

                if (stack.length === 0) {
                    root = node;
                } else {
                    const parent = stack[stack.length - 1];
                    if (parent.left === null) {
                        parent.left = node;
                    } else {
                        parent.right = node;
                    }
                }
                stack.push(node);
            }
        }

        return root;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(h)$ auxiliary space for the stack, $O(n)$ including the output tree

> Where $n$ is the length of `s` and $h$ is the height of the constructed binary tree ($h$ can be $O(n)$ in the worst case for a skewed tree).

---

## Common Pitfalls

### Mishandling Negative and Multi-Digit Values

Reading only a single character for each node value fails on negative numbers like `-4` or large values up to $2^{30}$. Always check for a leading `'-'` sign first, then accumulate all consecutive digits until a parenthesis or the end of the string is reached.

### Recursion Stack Overflow on Deep Skewed Trees

With string lengths up to `30,000`, a completely left-skewed tree can nest nearly `10,000` levels deep, which exceeds default call stack limits in languages like Python. Using an explicit stack avoids recursion depth errors entirely while keeping linear time complexity.

### Forgetting the Empty String Case

When `s` is `""`, the method must immediately return `null` without indexing `s[0]`. Both iterative approaches handle this cleanly when checking `n == 0` or running the loop only while `i < n`.
