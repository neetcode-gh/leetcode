## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Stack Data Structure** - Tracking cars that are still waiting for something to hit
- **String Iteration** - Scanning the directions from one side to the other
- **Simulation Problems** - Replaying the process car by car and counting events
- **Two Pointers** - Trimming cars that can never collide from both ends

---

## 1. Stack

### Intuition

Process the cars from left to right. A car moving right (`'R'`) can only collide with something that comes after it, so we keep it on a stack until we know what it hits. A car that is stationary (`'S'`) or has already crashed behaves like a wall.

When a new car arrives:

- `'R'` cannot hit anything yet, so push it.
- `'S'` is hit by every waiting `'R'` directly behind it. Each of them adds `1`, and then the stationary car is pushed as a wall.
- `'L'` is the interesting case. If the top of the stack is `'R'`, they collide head-on and add `2`. The pair becomes stationary, so every other waiting `'R'` right behind it hits that wall and adds `1` each. If the top is a wall, the `'L'` car hits it and adds `1`. If the stack is empty, the `'L'` car drives away to the left forever.

### Algorithm

1. Initialize an empty stack and `res = 0`.
2. For each character `c` in `directions`:
    - If `c` is `'R'`, push it.
    - If `c` is `'S'`:
        - While the top is `'R'`, pop it and add `1` to `res`.
        - Push `'S'`.
    - If `c` is `'L'`:
        - If the top is `'R'`, pop it, add `2` to `res`, then pop every other `'R'` on top adding `1` each, and push `'S'`.
        - Otherwise, if the top is `'S'`, add `1` to `res`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def countCollisions(self, directions: str) -> int:
        stack = []
        res = 0

        for c in directions:
            if c == 'R':
                stack.append('R')
            elif c == 'S':
                while stack and stack[-1] == 'R':
                    stack.pop()
                    res += 1
                stack.append('S')
            else:
                if stack and stack[-1] == 'R':
                    stack.pop()
                    res += 2
                    while stack and stack[-1] == 'R':
                        stack.pop()
                        res += 1
                    stack.append('S')
                elif stack and stack[-1] == 'S':
                    res += 1

        return res
```

```java
public class Solution {
    public int countCollisions(String directions) {
        Stack<Character> stack = new Stack<>();
        int res = 0;

        for (char c : directions.toCharArray()) {
            if (c == 'R') {
                stack.push('R');
            } else if (c == 'S') {
                while (!stack.isEmpty() && stack.peek() == 'R') {
                    stack.pop();
                    res++;
                }
                stack.push('S');
            } else {
                if (!stack.isEmpty() && stack.peek() == 'R') {
                    stack.pop();
                    res += 2;
                    while (!stack.isEmpty() && stack.peek() == 'R') {
                        stack.pop();
                        res++;
                    }
                    stack.push('S');
                } else if (!stack.isEmpty() && stack.peek() == 'S') {
                    res++;
                }
            }
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int countCollisions(string directions) {
        vector<char> stack;
        int res = 0;

        for (char c : directions) {
            if (c == 'R') {
                stack.push_back('R');
            } else if (c == 'S') {
                while (!stack.empty() && stack.back() == 'R') {
                    stack.pop_back();
                    res++;
                }
                stack.push_back('S');
            } else {
                if (!stack.empty() && stack.back() == 'R') {
                    stack.pop_back();
                    res += 2;
                    while (!stack.empty() && stack.back() == 'R') {
                        stack.pop_back();
                        res++;
                    }
                    stack.push_back('S');
                } else if (!stack.empty() && stack.back() == 'S') {
                    res++;
                }
            }
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} directions
     * @return {number}
     */
    countCollisions(directions) {
        const stack = [];
        let res = 0;

        for (const c of directions) {
            if (c === 'R') {
                stack.push('R');
            } else if (c === 'S') {
                while (stack.length && stack[stack.length - 1] === 'R') {
                    stack.pop();
                    res++;
                }
                stack.push('S');
            } else {
                if (stack.length && stack[stack.length - 1] === 'R') {
                    stack.pop();
                    res += 2;
                    while (stack.length && stack[stack.length - 1] === 'R') {
                        stack.pop();
                        res++;
                    }
                    stack.push('S');
                } else if (stack.length && stack[stack.length - 1] === 'S') {
                    res++;
                }
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int CountCollisions(string directions) {
        Stack<char> stack = new Stack<char>();
        int res = 0;

        foreach (char c in directions) {
            if (c == 'R') {
                stack.Push('R');
            } else if (c == 'S') {
                while (stack.Count > 0 && stack.Peek() == 'R') {
                    stack.Pop();
                    res++;
                }
                stack.Push('S');
            } else {
                if (stack.Count > 0 && stack.Peek() == 'R') {
                    stack.Pop();
                    res += 2;
                    while (stack.Count > 0 && stack.Peek() == 'R') {
                        stack.Pop();
                        res++;
                    }
                    stack.Push('S');
                } else if (stack.Count > 0 && stack.Peek() == 'S') {
                    res++;
                }
            }
        }

        return res;
    }
}
```

```go
func countCollisions(directions string) int {
    stack := []byte{}
    res := 0

    for i := 0; i < len(directions); i++ {
        c := directions[i]
        if c == 'R' {
            stack = append(stack, 'R')
        } else if c == 'S' {
            for len(stack) > 0 && stack[len(stack)-1] == 'R' {
                stack = stack[:len(stack)-1]
                res++
            }
            stack = append(stack, 'S')
        } else {
            if len(stack) > 0 && stack[len(stack)-1] == 'R' {
                stack = stack[:len(stack)-1]
                res += 2
                for len(stack) > 0 && stack[len(stack)-1] == 'R' {
                    stack = stack[:len(stack)-1]
                    res++
                }
                stack = append(stack, 'S')
            } else if len(stack) > 0 && stack[len(stack)-1] == 'S' {
                res++
            }
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun countCollisions(directions: String): Int {
        val stack = CharArray(directions.length)
        var top = 0
        var res = 0

        for (c in directions) {
            if (c == 'R') {
                stack[top++] = 'R'
            } else if (c == 'S') {
                while (top > 0 && stack[top - 1] == 'R') {
                    top--
                    res++
                }
                stack[top++] = 'S'
            } else {
                if (top > 0 && stack[top - 1] == 'R') {
                    top--
                    res += 2
                    while (top > 0 && stack[top - 1] == 'R') {
                        top--
                        res++
                    }
                    stack[top++] = 'S'
                } else if (top > 0 && stack[top - 1] == 'S') {
                    res++
                }
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func countCollisions(_ directions: String) -> Int {
        var stack = [Character]()
        var res = 0

        for c in directions {
            if c == "R" {
                stack.append("R")
            } else if c == "S" {
                while let top = stack.last, top == "R" {
                    stack.removeLast()
                    res += 1
                }
                stack.append("S")
            } else {
                if let top = stack.last, top == "R" {
                    stack.removeLast()
                    res += 2
                    while let next = stack.last, next == "R" {
                        stack.removeLast()
                        res += 1
                    }
                    stack.append("S")
                } else if let top = stack.last, top == "S" {
                    res += 1
                }
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn count_collisions(directions: String) -> i32 {
        let mut stack: Vec<u8> = Vec::new();
        let mut res = 0;

        for c in directions.bytes() {
            if c == b'R' {
                stack.push(b'R');
            } else if c == b'S' {
                while stack.last() == Some(&b'R') {
                    stack.pop();
                    res += 1;
                }
                stack.push(b'S');
            } else if stack.last() == Some(&b'R') {
                stack.pop();
                res += 2;
                while stack.last() == Some(&b'R') {
                    stack.pop();
                    res += 1;
                }
                stack.push(b'S');
            } else if stack.last() == Some(&b'S') {
                res += 1;
            }
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} directions
     * @return {number}
     */
    countCollisions(directions: string): number {
        const stack: string[] = [];
        let res = 0;

        for (const c of directions) {
            if (c === 'R') {
                stack.push('R');
            } else if (c === 'S') {
                while (stack.length && stack[stack.length - 1] === 'R') {
                    stack.pop();
                    res++;
                }
                stack.push('S');
            } else {
                if (stack.length && stack[stack.length - 1] === 'R') {
                    stack.pop();
                    res += 2;
                    while (stack.length && stack[stack.length - 1] === 'R') {
                        stack.pop();
                        res++;
                    }
                    stack.push('S');
                } else if (stack.length && stack[stack.length - 1] === 'S') {
                    res++;
                }
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the length of the string `directions`.

---

## 2. Trim Both Ends and Count

### Intuition

Look at which cars can never collide. Any `'L'` car at the very start has nothing on its left, so it drives off forever. Any `'R'` car at the very end has nothing on its right, so it also drives off. Once those are removed, the first remaining car is `'R'` or `'S'`, and the last is `'L'` or `'S'`.

Every moving car in what is left will eventually be involved in a collision (a stationary car may never be hit, as in `"SS"`, but it never adds to the count). A moving car in the middle has something to its left that either blocks it or comes toward it, and something to its right that does the same. Collisions are counted per moving car (a head-on crash adds `2` for two moving cars, and a hit on a stationary car adds `1` for one moving car), while a stationary car never adds anything by itself. So the answer is simply the number of cars in the trimmed range that are not `'S'`.

### Algorithm

1. Set `l = 0` and `r = n - 1`.
2. Move `l` right while `directions[l] == 'L'`.
3. Move `r` left while `directions[r] == 'R'`, stopping if `r` passes `l`.
4. Count the characters in `directions[l..r]` that are not `'S'`.
5. Return that count.

::tabs-start

```python
class Solution:
    def countCollisions(self, directions: str) -> int:
        l, r = 0, len(directions) - 1

        while l <= r and directions[l] == 'L':
            l += 1
        while r >= l and directions[r] == 'R':
            r -= 1

        res = 0
        for i in range(l, r + 1):
            if directions[i] != 'S':
                res += 1

        return res
```

```java
public class Solution {
    public int countCollisions(String directions) {
        int l = 0, r = directions.length() - 1;

        while (l <= r && directions.charAt(l) == 'L') {
            l++;
        }
        while (r >= l && directions.charAt(r) == 'R') {
            r--;
        }

        int res = 0;
        for (int i = l; i <= r; i++) {
            if (directions.charAt(i) != 'S') {
                res++;
            }
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int countCollisions(string directions) {
        int l = 0, r = (int)directions.size() - 1;

        while (l <= r && directions[l] == 'L') {
            l++;
        }
        while (r >= l && directions[r] == 'R') {
            r--;
        }

        int res = 0;
        for (int i = l; i <= r; i++) {
            if (directions[i] != 'S') {
                res++;
            }
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} directions
     * @return {number}
     */
    countCollisions(directions) {
        let l = 0, r = directions.length - 1;

        while (l <= r && directions[l] === 'L') {
            l++;
        }
        while (r >= l && directions[r] === 'R') {
            r--;
        }

        let res = 0;
        for (let i = l; i <= r; i++) {
            if (directions[i] !== 'S') {
                res++;
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int CountCollisions(string directions) {
        int l = 0, r = directions.Length - 1;

        while (l <= r && directions[l] == 'L') {
            l++;
        }
        while (r >= l && directions[r] == 'R') {
            r--;
        }

        int res = 0;
        for (int i = l; i <= r; i++) {
            if (directions[i] != 'S') {
                res++;
            }
        }

        return res;
    }
}
```

```go
func countCollisions(directions string) int {
    l, r := 0, len(directions)-1

    for l <= r && directions[l] == 'L' {
        l++
    }
    for r >= l && directions[r] == 'R' {
        r--
    }

    res := 0
    for i := l; i <= r; i++ {
        if directions[i] != 'S' {
            res++
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun countCollisions(directions: String): Int {
        var l = 0
        var r = directions.length - 1

        while (l <= r && directions[l] == 'L') {
            l++
        }
        while (r >= l && directions[r] == 'R') {
            r--
        }

        var res = 0
        for (i in l..r) {
            if (directions[i] != 'S') {
                res++
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func countCollisions(_ directions: String) -> Int {
        let cars = Array(directions)
        var l = 0
        var r = cars.count - 1

        while l <= r && cars[l] == "L" {
            l += 1
        }
        while r >= l && cars[r] == "R" {
            r -= 1
        }

        var res = 0
        if l <= r {
            for i in l...r {
                if cars[i] != "S" {
                    res += 1
                }
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn count_collisions(directions: String) -> i32 {
        let cars = directions.as_bytes();
        let mut l = 0;
        let mut r = cars.len();

        while l < r && cars[l] == b'L' {
            l += 1;
        }
        while r > l && cars[r - 1] == b'R' {
            r -= 1;
        }

        let mut res = 0;
        for i in l..r {
            if cars[i] != b'S' {
                res += 1;
            }
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} directions
     * @return {number}
     */
    countCollisions(directions: string): number {
        let l = 0, r = directions.length - 1;

        while (l <= r && directions[l] === 'L') {
            l++;
        }
        while (r >= l && directions[r] === 'R') {
            r--;
        }

        let res = 0;
        for (let i = l; i <= r; i++) {
            if (directions[i] !== 'S') {
                res++;
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

> Where $n$ is the length of the string `directions`.

---

## Common Pitfalls

### Counting Cars That Escape

Cars at the start moving left and cars at the end moving right never collide with anything. Counting every `'L'` and `'R'` in the string overcounts them. In `"LLRR"` the answer is `0`, not `4`.

### Giving Head-On Collisions Only One Point

When an `'R'` meets an `'L'`, both cars are moving, so the collision adds `2`. Only a moving car hitting a stationary one adds `1`. Treating `"RL"` as `1` gives the wrong answer.

### Forgetting That Crashed Cars Become Walls

After two cars collide they stay where they are, and any later car that reaches that spot also collides. In `"RRL"` the first `'R'` crashes into the stopped pair, so the total is `3`, not `2`. A solution that only matches adjacent `"RL"` pairs misses these chain reactions.
