## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Binary Tree Traversal** - Visiting every node of a binary tree using BFS, DFS, or Morris traversal
- **Frequency Counting** - Tallying occurrences of lowercase English letters in a fixed-size 26-element array
- **Properties of Addition** - Understanding that commutativity and associativity make operand order and grouping irrelevant

---

## 1. Breadth-First Search (BFS)

### Intuition

Because every internal node represents addition (`'+'`), and addition is both commutative ($a + b = b + a$) and associative ($(a + b) + c = a + (b + c)$), the tree structure and variable order do not affect the expression's value. Two expression trees evaluate to the same result for all variable assignments if and only if every variable `'a'` through `'z'` appears with the exact same frequency in both trees.

We can traverse each tree level by level with a queue, tallying leaf variable counts in a fixed 26-element array for each tree, and then compare the two frequency arrays.

### Algorithm

1. Define a helper `countVariables(root)` that initializes an integer array `freq` of size `26` filled with `0` and a queue containing `root`.
2. While the queue is not empty, dequeue `node`:
   - If `node.val == '+'`, enqueue both `node.left` and `node.right`.
   - Otherwise, increment `freq[node.val - 'a']`.
3. Call `countVariables(root1)` and `countVariables(root2)` and return whether the two arrays are identical.

::tabs-start

```python
# Definition for a binary tree node.
# class Node:
#     def __init__(self, val=" ", left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right
class Solution:
    def checkEquivalence(self, root1: Node, root2: Node) -> bool:
        def count_vars(root: Node) -> List[int]:
            freq = [0] * 26
            queue = deque([root])
            while queue:
                node = queue.popleft()
                if node.val == "+":
                    queue.append(node.left)
                    queue.append(node.right)
                else:
                    freq[ord(node.val) - ord("a")] += 1
            return freq

        return count_vars(root1) == count_vars(root2)
```

```java
/**
 * Definition for a binary tree node.
 * class Node {
 *     char val;
 *     Node left;
 *     Node right;
 *     Node() { this.val = ' '; }
 *     Node(char val) { this.val = val; }
 *     Node(char val, Node left, Node right) {
 *         this.val = val;
 *         this.left = left;
 *         this.right = right;
 *     }
 * }
 */
class Solution {
    public boolean checkEquivalence(Node root1, Node root2) {
        return Arrays.equals(countVars(root1), countVars(root2));
    }

    private int[] countVars(Node root) {
        int[] freq = new int[26];
        Queue<Node> queue = new ArrayDeque<>();
        queue.offer(root);

        while (!queue.isEmpty()) {
            Node node = queue.poll();
            if (node.val == '+') {
                queue.offer(node.left);
                queue.offer(node.right);
            } else {
                freq[node.val - 'a']++;
            }
        }

        return freq;
    }
}
```

```cpp
/**
 * Definition for a binary tree node.
 * struct Node {
 *     char val;
 *     Node *left;
 *     Node *right;
 *     Node() : val(' '), left(nullptr), right(nullptr) {}
 *     Node(char x) : val(x), left(nullptr), right(nullptr) {}
 *     Node(char x, Node *left, Node *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
public:
    bool checkEquivalence(Node* root1, Node* root2) {
        return countVars(root1) == countVars(root2);
    }

private:
    vector<int> countVars(Node* root) {
        vector<int> freq(26, 0);
        queue<Node*> q;
        q.push(root);

        while (!q.empty()) {
            Node* node = q.front();
            q.pop();
            if (node->val == '+') {
                q.push(node->left);
                q.push(node->right);
            } else {
                freq[node->val - 'a']++;
            }
        }

        return freq;
    }
};
```

```javascript
/**
 * Definition for a binary tree node.
 * class Node {
 *     constructor(val = ' ', left = null, right = null) {
 *         this.val = val;
 *         this.left = left;
 *         this.right = right;
 *     }
 * }
 */
class Solution {
    /**
     * @param {Node} root1
     * @param {Node} root2
     * @return {boolean}
     */
    checkEquivalence(root1, root2) {
        const countVars = (root) => {
            const freq = new Array(26).fill(0);
            const queue = [root];
            let head = 0;

            while (head < queue.length) {
                const node = queue[head++];
                if (node.val === '+') {
                    queue.push(node.left, node.right);
                } else {
                    freq[node.val.charCodeAt(0) - 97]++;
                }
            }

            return freq;
        };

        const freq1 = countVars(root1);
        const freq2 = countVars(root2);
        for (let i = 0; i < 26; i++) {
            if (freq1[i] !== freq2[i]) {
                return false;
            }
        }
        return true;
    }
}
```

```csharp
/**
 * Definition for a binary tree node.
 * public class Node {
 *     public char val;
 *     public Node left;
 *     public Node right;
 *     public Node(char val = ' ', Node left = null, Node right = null) {
 *         this.val = val;
 *         this.left = left;
 *         this.right = right;
 *     }
 * }
 */
public class Solution {
    public bool CheckEquivalence(Node root1, Node root2) {
        int[] freq1 = CountVars(root1);
        int[] freq2 = CountVars(root2);
        for (int i = 0; i < 26; i++) {
            if (freq1[i] != freq2[i]) {
                return false;
            }
        }
        return true;
    }

    private int[] CountVars(Node root) {
        int[] freq = new int[26];
        var queue = new Queue<Node>();
        queue.Enqueue(root);

        while (queue.Count > 0) {
            Node node = queue.Dequeue();
            if (node.val == '+') {
                queue.Enqueue(node.left);
                queue.Enqueue(node.right);
            } else {
                freq[node.val - 'a']++;
            }
        }

        return freq;
    }
}
```

```go
/**
 * Definition for a binary tree node.
 * type Node struct {
 *     Val   byte
 *     Left  *Node
 *     Right *Node
 * }
 */
func checkEquivalence(root1 *Node, root2 *Node) bool {
    countVars := func(root *Node) [26]int {
        var freq [26]int
        queue := []*Node{root}
        for head := 0; head < len(queue); head++ {
            node := queue[head]
            if node.Val == '+' {
                queue = append(queue, node.Left, node.Right)
            } else {
                freq[node.Val-'a']++
            }
        }
        return freq
    }

    return countVars(root1) == countVars(root2)
}
```

```kotlin
/**
 * Definition for a binary tree node.
 * class Node(var `val`: Char) {
 *     var left: Node? = null
 *     var right: Node? = null
 * }
 */
class Solution {
    fun checkEquivalence(root1: Node?, root2: Node?): Boolean {
        fun countVars(root: Node?): IntArray {
            val freq = IntArray(26)
            val queue = ArrayDeque<Node>()
            queue.addLast(root!!)

            while (queue.isNotEmpty()) {
                val node = queue.removeFirst()
                if (node.`val` == '+') {
                    queue.addLast(node.left!!)
                    queue.addLast(node.right!!)
                } else {
                    freq[node.`val` - 'a']++
                }
            }

            return freq
        }

        return countVars(root1).contentEquals(countVars(root2))
    }
}
```

```swift
/**
 * Definition for a binary tree node.
 * class Node {
 *     var val: Character
 *     var left: Node?
 *     var right: Node?
 *     init(_ val: Character) {
 *         self.val = val
 *         self.left = nil
 *         self.right = nil
 *     }
 * }
 */
class Solution {
    func checkEquivalence(_ root1: Node?, _ root2: Node?) -> Bool {
        func countVars(_ root: Node?) -> [Int] {
            var freq = Array(repeating: 0, count: 26)
            var queue = [root!]
            var head = 0

            while head < queue.count {
                let node = queue[head]
                head += 1
                if node.val == "+" {
                    queue.append(node.left!)
                    queue.append(node.right!)
                } else {
                    freq[Int(node.val.asciiValue!) - 97] += 1
                }
            }

            return freq
        }

        return countVars(root1) == countVars(root2)
    }
}
```

```rust
// Definition for a binary tree node.
// #[derive(Debug, PartialEq, Eq)]
// pub struct Node {
//     pub val: char,
//     pub left: Option<Rc<RefCell<Node>>>,
//     pub right: Option<Rc<RefCell<Node>>>,
// }
impl Solution {
    pub fn check_equivalence(
        root1: Option<Rc<RefCell<Node>>>,
        root2: Option<Rc<RefCell<Node>>>,
    ) -> bool {
        fn count_vars(root: Option<Rc<RefCell<Node>>>) -> [i32; 26] {
            let mut freq = [0; 26];
            let mut queue = VecDeque::new();
            queue.push_back(root.unwrap());

            while let Some(node) = queue.pop_front() {
                let n = node.borrow();
                if n.val == '+' {
                    queue.push_back(n.left.clone().unwrap());
                    queue.push_back(n.right.clone().unwrap());
                } else {
                    freq[(n.val as u8 - b'a') as usize] += 1;
                }
            }

            freq
        }

        count_vars(root1) == count_vars(root2)
    }
}
```

```typescript
/**
 * Definition for a binary tree node.
 * class Node {
 *     val: string;
 *     left: Node | null;
 *     right: Node | null;
 *     constructor(val = ' ', left: Node | null = null, right: Node | null = null) {
 *         this.val = val;
 *         this.left = left;
 *         this.right = right;
 *     }
 * }
 */
class Solution {
    /**
     * @param {Node} root1
     * @param {Node} root2
     * @return {boolean}
     */
    checkEquivalence(root1: Node, root2: Node): boolean {
        const countVars = (root: Node): number[] => {
            const freq = new Array<number>(26).fill(0);
            const queue: Node[] = [root];
            let head = 0;

            while (head < queue.length) {
                const node = queue[head++];
                if (node.val === '+') {
                    queue.push(node.left!, node.right!);
                } else {
                    freq[node.val.charCodeAt(0) - 97]++;
                }
            }

            return freq;
        };

        const freq1 = countVars(root1);
        const freq2 = countVars(root2);
        for (let i = 0; i < 26; i++) {
            if (freq1[i] !== freq2[i]) {
                return false;
            }
        }
        return true;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the number of nodes in each tree. Both trees are traversed once, and the queue can hold up to $O(n)$ nodes on a wide level (and up to $n$ references in array-backed queues).

---

## 2. Iterative Depth-First Search (Single Frequency Array)

### Intuition

Instead of building two separate frequency arrays, we can maintain a single 26-element `balance` array: add `+1` for every leaf variable in `root1` and `-1` for every leaf variable in `root2`. The two expressions are equivalent if and only if every entry in `balance` returns to `0`.

Using an explicit stack for iterative DFS avoids deep recursion limits on skewed trees (which can have depth up to $2500$ when $n = 4999$). This `+delta` / `-delta` pattern also extends directly to the subtraction follow-up by flipping the sign when descending into the right child of a `'-'` node.

### Algorithm

1. Initialize an integer array `balance` of size `26` filled with `0`.
2. Define a helper `traverse(root, delta)` using an explicit stack initialized with `root`:
   - Pop `node` from the stack.
   - If `node.val == '+'`, push `node.left` and `node.right`.
   - Otherwise, add `delta` to `balance[node.val - 'a']`.
3. Call `traverse(root1, 1)` and `traverse(root2, -1)`.
4. Return `true` if every value in `balance` is `0`, otherwise `false`.

::tabs-start

```python
# Definition for a binary tree node.
# class Node:
#     def __init__(self, val=" ", left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right
class Solution:
    def checkEquivalence(self, root1: Node, root2: Node) -> bool:
        balance = [0] * 26

        def traverse(root: Node, delta: int) -> None:
            stack = [root]
            while stack:
                node = stack.pop()
                if node.val == "+":
                    stack.append(node.left)
                    stack.append(node.right)
                else:
                    balance[ord(node.val) - ord("a")] += delta

        traverse(root1, 1)
        traverse(root2, -1)
        return all(count == 0 for count in balance)
```

```java
/**
 * Definition for a binary tree node.
 * class Node {
 *     char val;
 *     Node left;
 *     Node right;
 *     Node() { this.val = ' '; }
 *     Node(char val) { this.val = val; }
 *     Node(char val, Node left, Node right) {
 *         this.val = val;
 *         this.left = left;
 *         this.right = right;
 *     }
 * }
 */
class Solution {
    public boolean checkEquivalence(Node root1, Node root2) {
        int[] balance = new int[26];
        traverse(root1, 1, balance);
        traverse(root2, -1, balance);

        for (int count : balance) {
            if (count != 0) {
                return false;
            }
        }
        return true;
    }

    private void traverse(Node root, int delta, int[] balance) {
        Deque<Node> stack = new ArrayDeque<>();
        stack.push(root);

        while (!stack.isEmpty()) {
            Node node = stack.pop();
            if (node.val == '+') {
                stack.push(node.left);
                stack.push(node.right);
            } else {
                balance[node.val - 'a'] += delta;
            }
        }
    }
}
```

```cpp
/**
 * Definition for a binary tree node.
 * struct Node {
 *     char val;
 *     Node *left;
 *     Node *right;
 *     Node() : val(' '), left(nullptr), right(nullptr) {}
 *     Node(char x) : val(x), left(nullptr), right(nullptr) {}
 *     Node(char x, Node *left, Node *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
public:
    bool checkEquivalence(Node* root1, Node* root2) {
        int balance[26] = {0};
        traverse(root1, 1, balance);
        traverse(root2, -1, balance);

        for (int count : balance) {
            if (count != 0) {
                return false;
            }
        }
        return true;
    }

private:
    void traverse(Node* root, int delta, int balance[26]) {
        vector<Node*> stack{root};
        while (!stack.empty()) {
            Node* node = stack.back();
            stack.pop_back();
            if (node->val == '+') {
                stack.push_back(node->left);
                stack.push_back(node->right);
            } else {
                balance[node->val - 'a'] += delta;
            }
        }
    }
};
```

```javascript
/**
 * Definition for a binary tree node.
 * class Node {
 *     constructor(val = ' ', left = null, right = null) {
 *         this.val = val;
 *         this.left = left;
 *         this.right = right;
 *     }
 * }
 */
class Solution {
    /**
     * @param {Node} root1
     * @param {Node} root2
     * @return {boolean}
     */
    checkEquivalence(root1, root2) {
        const balance = new Array(26).fill(0);

        const traverse = (root, delta) => {
            const stack = [root];
            while (stack.length > 0) {
                const node = stack.pop();
                if (node.val === '+') {
                    stack.push(node.left, node.right);
                } else {
                    balance[node.val.charCodeAt(0) - 97] += delta;
                }
            }
        };

        traverse(root1, 1);
        traverse(root2, -1);
        return balance.every((count) => count === 0);
    }
}
```

```csharp
/**
 * Definition for a binary tree node.
 * public class Node {
 *     public char val;
 *     public Node left;
 *     public Node right;
 *     public Node(char val = ' ', Node left = null, Node right = null) {
 *         this.val = val;
 *         this.left = left;
 *         this.right = right;
 *     }
 * }
 */
public class Solution {
    public bool CheckEquivalence(Node root1, Node root2) {
        int[] balance = new int[26];
        Traverse(root1, 1, balance);
        Traverse(root2, -1, balance);

        foreach (int count in balance) {
            if (count != 0) {
                return false;
            }
        }
        return true;
    }

    private void Traverse(Node root, int delta, int[] balance) {
        var stack = new Stack<Node>();
        stack.Push(root);

        while (stack.Count > 0) {
            Node node = stack.Pop();
            if (node.val == '+') {
                stack.Push(node.left);
                stack.Push(node.right);
            } else {
                balance[node.val - 'a'] += delta;
            }
        }
    }
}
```

```go
/**
 * Definition for a binary tree node.
 * type Node struct {
 *     Val   byte
 *     Left  *Node
 *     Right *Node
 * }
 */
func checkEquivalence(root1 *Node, root2 *Node) bool {
    var balance [26]int

    traverse := func(root *Node, delta int) {
        stack := []*Node{root}
        for len(stack) > 0 {
            node := stack[len(stack)-1]
            stack = stack[:len(stack)-1]
            if node.Val == '+' {
                stack = append(stack, node.Left, node.Right)
            } else {
                balance[node.Val-'a'] += delta
            }
        }
    }

    traverse(root1, 1)
    traverse(root2, -1)

    for _, count := range balance {
        if count != 0 {
            return false
        }
    }
    return true
}
```

```kotlin
/**
 * Definition for a binary tree node.
 * class Node(var `val`: Char) {
 *     var left: Node? = null
 *     var right: Node? = null
 * }
 */
class Solution {
    fun checkEquivalence(root1: Node?, root2: Node?): Boolean {
        val balance = IntArray(26)

        fun traverse(root: Node?, delta: Int) {
            val stack = ArrayDeque<Node>()
            stack.addLast(root!!)

            while (stack.isNotEmpty()) {
                val node = stack.removeLast()
                if (node.`val` == '+') {
                    stack.addLast(node.left!!)
                    stack.addLast(node.right!!)
                } else {
                    balance[node.`val` - 'a'] += delta
                }
            }
        }

        traverse(root1, 1)
        traverse(root2, -1)
        return balance.all { it == 0 }
    }
}
```

```swift
/**
 * Definition for a binary tree node.
 * class Node {
 *     var val: Character
 *     var left: Node?
 *     var right: Node?
 *     init(_ val: Character) {
 *         self.val = val
 *         self.left = nil
 *         self.right = nil
 *     }
 * }
 */
class Solution {
    func checkEquivalence(_ root1: Node?, _ root2: Node?) -> Bool {
        var balance = Array(repeating: 0, count: 26)

        func traverse(_ root: Node?, _ delta: Int) {
            var stack = [root!]
            while let node = stack.popLast() {
                if node.val == "+" {
                    stack.append(node.left!)
                    stack.append(node.right!)
                } else {
                    balance[Int(node.val.asciiValue!) - 97] += delta
                }
            }
        }

        traverse(root1, 1)
        traverse(root2, -1)
        return balance.allSatisfy { $0 == 0 }
    }
}
```

```rust
// Definition for a binary tree node.
// #[derive(Debug, PartialEq, Eq)]
// pub struct Node {
//     pub val: char,
//     pub left: Option<Rc<RefCell<Node>>>,
//     pub right: Option<Rc<RefCell<Node>>>,
// }
impl Solution {
    pub fn check_equivalence(
        root1: Option<Rc<RefCell<Node>>>,
        root2: Option<Rc<RefCell<Node>>>,
    ) -> bool {
        fn traverse(root: Option<Rc<RefCell<Node>>>, delta: i32, balance: &mut [i32; 26]) {
            let mut stack = vec![root.unwrap()];
            while let Some(node) = stack.pop() {
                let n = node.borrow();
                if n.val == '+' {
                    stack.push(n.left.clone().unwrap());
                    stack.push(n.right.clone().unwrap());
                } else {
                    balance[(n.val as u8 - b'a') as usize] += delta;
                }
            }
        }

        let mut balance = [0; 26];
        traverse(root1, 1, &mut balance);
        traverse(root2, -1, &mut balance);
        balance.iter().all(|&count| count == 0)
    }
}
```

```typescript
/**
 * Definition for a binary tree node.
 * class Node {
 *     val: string;
 *     left: Node | null;
 *     right: Node | null;
 *     constructor(val = ' ', left: Node | null = null, right: Node | null = null) {
 *         this.val = val;
 *         this.left = left;
 *         this.right = right;
 *     }
 * }
 */
class Solution {
    /**
     * @param {Node} root1
     * @param {Node} root2
     * @return {boolean}
     */
    checkEquivalence(root1: Node, root2: Node): boolean {
        const balance = new Array<number>(26).fill(0);

        const traverse = (root: Node, delta: number): void => {
            const stack: Node[] = [root];
            while (stack.length > 0) {
                const node = stack.pop()!;
                if (node.val === '+') {
                    stack.push(node.left!, node.right!);
                } else {
                    balance[node.val.charCodeAt(0) - 97] += delta;
                }
            }
        };

        traverse(root1, 1);
        traverse(root2, -1);
        return balance.every((count) => count === 0);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(h)$

> Where $n$ is the number of nodes in each tree and $h$ is the maximum height of the two trees ($O(n)$ in the worst case for a skewed tree, and $O(\log n)$ for a balanced tree). The 26-element `balance` array uses $O(1)$ space.

---

## 3. Morris Traversal

### Intuition

We can eliminate both recursion and an explicit stack by using Morris inorder traversal. Whenever a node has a left child, we temporarily link the rightmost node of its left subtree (its inorder predecessor) back to the current node, descend left, and later remove that link once we return.

In a valid expression tree, every variable is a leaf (so `cur.left` is `null`), while every internal node is `'+'` (and has both children). Thus, every variable is visited exactly once when `cur.left` is `null`, and every temporary pointer modification is restored before the traversal finishes, leaving both trees unchanged in $O(1)$ extra space.

### Algorithm

1. Initialize an integer array `balance` of size `26` filled with `0`.
2. Define `morris(root, delta)` starting with `cur = root`:
   - While `cur` is not `null`:
     - If `cur.left` is `null`:
       - If `cur.val != '+'`, add `delta` to `balance[cur.val - 'a']`.
       - Advance `cur = cur.right`.
     - Else:
       - Find `pred`, the rightmost node in `cur.left` whose `right` is neither `null` nor `cur`.
       - If `pred.right` is `null`, create the temporary thread `pred.right = cur` and move `cur = cur.left`.
       - Otherwise, remove the thread `pred.right = null` and move `cur = cur.right`.
3. Run `morris(root1, 1)` and `morris(root2, -1)`.
4. Return `true` if every entry in `balance` is `0`, otherwise `false`.

::tabs-start

```python
# Definition for a binary tree node.
# class Node:
#     def __init__(self, val=" ", left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right
class Solution:
    def checkEquivalence(self, root1: Node, root2: Node) -> bool:
        balance = [0] * 26

        def morris(root: Optional[Node], delta: int) -> None:
            cur = root
            while cur:
                if cur.left is None:
                    if cur.val != "+":
                        balance[ord(cur.val) - ord("a")] += delta
                    cur = cur.right
                else:
                    pred = cur.left
                    while pred.right and pred.right is not cur:
                        pred = pred.right
                    if pred.right is None:
                        pred.right = cur
                        cur = cur.left
                    else:
                        pred.right = None
                        cur = cur.right

        morris(root1, 1)
        morris(root2, -1)
        return all(count == 0 for count in balance)
```

```java
/**
 * Definition for a binary tree node.
 * class Node {
 *     char val;
 *     Node left;
 *     Node right;
 *     Node() { this.val = ' '; }
 *     Node(char val) { this.val = val; }
 *     Node(char val, Node left, Node right) {
 *         this.val = val;
 *         this.left = left;
 *         this.right = right;
 *     }
 * }
 */
class Solution {
    public boolean checkEquivalence(Node root1, Node root2) {
        int[] balance = new int[26];
        morris(root1, 1, balance);
        morris(root2, -1, balance);

        for (int count : balance) {
            if (count != 0) {
                return false;
            }
        }
        return true;
    }

    private void morris(Node root, int delta, int[] balance) {
        Node cur = root;
        while (cur != null) {
            if (cur.left == null) {
                if (cur.val != '+') {
                    balance[cur.val - 'a'] += delta;
                }
                cur = cur.right;
            } else {
                Node pred = cur.left;
                while (pred.right != null && pred.right != cur) {
                    pred = pred.right;
                }
                if (pred.right == null) {
                    pred.right = cur;
                    cur = cur.left;
                } else {
                    pred.right = null;
                    cur = cur.right;
                }
            }
        }
    }
}
```

```cpp
/**
 * Definition for a binary tree node.
 * struct Node {
 *     char val;
 *     Node *left;
 *     Node *right;
 *     Node() : val(' '), left(nullptr), right(nullptr) {}
 *     Node(char x) : val(x), left(nullptr), right(nullptr) {}
 *     Node(char x, Node *left, Node *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
public:
    bool checkEquivalence(Node* root1, Node* root2) {
        int balance[26] = {0};
        morris(root1, 1, balance);
        morris(root2, -1, balance);

        for (int count : balance) {
            if (count != 0) {
                return false;
            }
        }
        return true;
    }

private:
    void morris(Node* root, int delta, int balance[26]) {
        Node* cur = root;
        while (cur != nullptr) {
            if (cur->left == nullptr) {
                if (cur->val != '+') {
                    balance[cur->val - 'a'] += delta;
                }
                cur = cur->right;
            } else {
                Node* pred = cur->left;
                while (pred->right != nullptr && pred->right != cur) {
                    pred = pred->right;
                }
                if (pred->right == nullptr) {
                    pred->right = cur;
                    cur = cur->left;
                } else {
                    pred->right = nullptr;
                    cur = cur->right;
                }
            }
        }
    }
};
```

```javascript
/**
 * Definition for a binary tree node.
 * class Node {
 *     constructor(val = ' ', left = null, right = null) {
 *         this.val = val;
 *         this.left = left;
 *         this.right = right;
 *     }
 * }
 */
class Solution {
    /**
     * @param {Node} root1
     * @param {Node} root2
     * @return {boolean}
     */
    checkEquivalence(root1, root2) {
        const balance = new Array(26).fill(0);

        const morris = (root, delta) => {
            let cur = root;
            while (cur !== null) {
                if (cur.left === null) {
                    if (cur.val !== '+') {
                        balance[cur.val.charCodeAt(0) - 97] += delta;
                    }
                    cur = cur.right;
                } else {
                    let pred = cur.left;
                    while (pred.right !== null && pred.right !== cur) {
                        pred = pred.right;
                    }
                    if (pred.right === null) {
                        pred.right = cur;
                        cur = cur.left;
                    } else {
                        pred.right = null;
                        cur = cur.right;
                    }
                }
            }
        };

        morris(root1, 1);
        morris(root2, -1);
        return balance.every((count) => count === 0);
    }
}
```

```csharp
/**
 * Definition for a binary tree node.
 * public class Node {
 *     public char val;
 *     public Node left;
 *     public Node right;
 *     public Node(char val = ' ', Node left = null, Node right = null) {
 *         this.val = val;
 *         this.left = left;
 *         this.right = right;
 *     }
 * }
 */
public class Solution {
    public bool CheckEquivalence(Node root1, Node root2) {
        int[] balance = new int[26];
        Morris(root1, 1, balance);
        Morris(root2, -1, balance);

        foreach (int count in balance) {
            if (count != 0) {
                return false;
            }
        }
        return true;
    }

    private void Morris(Node root, int delta, int[] balance) {
        Node cur = root;
        while (cur != null) {
            if (cur.left == null) {
                if (cur.val != '+') {
                    balance[cur.val - 'a'] += delta;
                }
                cur = cur.right;
            } else {
                Node pred = cur.left;
                while (pred.right != null && pred.right != cur) {
                    pred = pred.right;
                }
                if (pred.right == null) {
                    pred.right = cur;
                    cur = cur.left;
                } else {
                    pred.right = null;
                    cur = cur.right;
                }
            }
        }
    }
}
```

```go
/**
 * Definition for a binary tree node.
 * type Node struct {
 *     Val   byte
 *     Left  *Node
 *     Right *Node
 * }
 */
func checkEquivalence(root1 *Node, root2 *Node) bool {
    var balance [26]int

    morris := func(root *Node, delta int) {
        cur := root
        for cur != nil {
            if cur.Left == nil {
                if cur.Val != '+' {
                    balance[cur.Val-'a'] += delta
                }
                cur = cur.Right
            } else {
                pred := cur.Left
                for pred.Right != nil && pred.Right != cur {
                    pred = pred.Right
                }
                if pred.Right == nil {
                    pred.Right = cur
                    cur = cur.Left
                } else {
                    pred.Right = nil
                    cur = cur.Right
                }
            }
        }
    }

    morris(root1, 1)
    morris(root2, -1)

    for _, count := range balance {
        if count != 0 {
            return false
        }
    }
    return true
}
```

```kotlin
/**
 * Definition for a binary tree node.
 * class Node(var `val`: Char) {
 *     var left: Node? = null
 *     var right: Node? = null
 * }
 */
class Solution {
    fun checkEquivalence(root1: Node?, root2: Node?): Boolean {
        val balance = IntArray(26)

        fun morris(root: Node?, delta: Int) {
            var cur = root
            while (cur != null) {
                if (cur.left == null) {
                    if (cur.`val` != '+') {
                        balance[cur.`val` - 'a'] += delta
                    }
                    cur = cur.right
                } else {
                    var pred = cur.left!!
                    while (pred.right != null && pred.right !== cur) {
                        pred = pred.right!!
                    }
                    if (pred.right == null) {
                        pred.right = cur
                        cur = cur.left
                    } else {
                        pred.right = null
                        cur = cur.right
                    }
                }
            }
        }

        morris(root1, 1)
        morris(root2, -1)
        return balance.all { it == 0 }
    }
}
```

```swift
/**
 * Definition for a binary tree node.
 * class Node {
 *     var val: Character
 *     var left: Node?
 *     var right: Node?
 *     init(_ val: Character) {
 *         self.val = val
 *         self.left = nil
 *         self.right = nil
 *     }
 * }
 */
class Solution {
    func checkEquivalence(_ root1: Node?, _ root2: Node?) -> Bool {
        var balance = Array(repeating: 0, count: 26)

        func morris(_ root: Node?, _ delta: Int) {
            var cur = root
            while let node = cur {
                if node.left == nil {
                    if node.val != "+" {
                        balance[Int(node.val.asciiValue!) - 97] += delta
                    }
                    cur = node.right
                } else {
                    var pred = node.left!
                    while let next = pred.right, next !== node {
                        pred = next
                    }
                    if pred.right == nil {
                        pred.right = node
                        cur = node.left
                    } else {
                        pred.right = nil
                        cur = node.right
                    }
                }
            }
        }

        morris(root1, 1)
        morris(root2, -1)
        return balance.allSatisfy { $0 == 0 }
    }
}
```

```rust
// Definition for a binary tree node.
// #[derive(Debug, PartialEq, Eq)]
// pub struct Node {
//     pub val: char,
//     pub left: Option<Rc<RefCell<Node>>>,
//     pub right: Option<Rc<RefCell<Node>>>,
// }
impl Solution {
    pub fn check_equivalence(
        root1: Option<Rc<RefCell<Node>>>,
        root2: Option<Rc<RefCell<Node>>>,
    ) -> bool {
        fn morris(mut cur: Option<Rc<RefCell<Node>>>, delta: i32, balance: &mut [i32; 26]) {
            while let Some(node) = cur {
                let left_opt = node.borrow().left.clone();
                if let Some(left_node) = left_opt {
                    let mut pred = left_node.clone();
                    loop {
                        let right_opt = pred.borrow().right.clone();
                        match right_opt {
                            Some(r) if !Rc::ptr_eq(&r, &node) => pred = r,
                            _ => break,
                        }
                    }
                    let has_thread = pred
                        .borrow()
                        .right
                        .as_ref()
                        .map_or(false, |r| Rc::ptr_eq(r, &node));
                    if !has_thread {
                        pred.borrow_mut().right = Some(node.clone());
                        cur = Some(left_node);
                    } else {
                        pred.borrow_mut().right = None;
                        cur = node.borrow().right.clone();
                    }
                } else {
                    let ch = node.borrow().val;
                    if ch != '+' {
                        balance[(ch as u8 - b'a') as usize] += delta;
                    }
                    cur = node.borrow().right.clone();
                }
            }
        }

        let mut balance = [0; 26];
        morris(root1, 1, &mut balance);
        morris(root2, -1, &mut balance);
        balance.iter().all(|&count| count == 0)
    }
}
```

```typescript
/**
 * Definition for a binary tree node.
 * class Node {
 *     val: string;
 *     left: Node | null;
 *     right: Node | null;
 *     constructor(val = ' ', left: Node | null = null, right: Node | null = null) {
 *         this.val = val;
 *         this.left = left;
 *         this.right = right;
 *     }
 * }
 */
class Solution {
    /**
     * @param {Node} root1
     * @param {Node} root2
     * @return {boolean}
     */
    checkEquivalence(root1: Node, root2: Node): boolean {
        const balance = new Array<number>(26).fill(0);

        const morris = (root: Node | null, delta: number): void => {
            let cur: Node | null = root;
            while (cur !== null) {
                if (cur.left === null) {
                    if (cur.val !== '+') {
                        balance[cur.val.charCodeAt(0) - 97] += delta;
                    }
                    cur = cur.right;
                } else {
                    let pred: Node = cur.left;
                    while (pred.right !== null && pred.right !== cur) {
                        pred = pred.right;
                    }
                    if (pred.right === null) {
                        pred.right = cur;
                        cur = cur.left;
                    } else {
                        pred.right = null;
                        cur = cur.right;
                    }
                }
            }
        };

        morris(root1, 1);
        morris(root2, -1);
        return balance.every((count) => count === 0);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

> Where $n$ is the number of nodes in each tree. Each tree edge is traversed at most three times in Morris traversal, and only a fixed-size 26-element array and constant pointers are used.

---

## Common Pitfalls

### Comparing Sets Instead of Frequencies

Using a set of distinct variables fails when variables repeat with different multiplicities, such as `a + a + b` versus `a + b + b`. Always count exact frequencies (or signed net balances) for every leaf variable.

### Assuming Recursive DFS Cannot Overflow

With up to $4999$ nodes, a skewed expression tree can reach a depth of $2500$, which exceeds Python's default recursion limit of $1000$. Using an explicit stack, a queue, or Morris traversal guarantees safe execution on deep trees.

### Checking Tree Structure or Value Equality Alone

Trying to recursively match `root1.left` with `root2.left` or `root2.right` misses regroupings like `a + (b + c)` versus `(c + a) + b`. Because addition is associative as well as commutative, flattening the expression into variable frequencies is both simpler and exact.
