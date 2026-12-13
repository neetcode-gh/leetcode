## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Arrays and Nested Loops** - The brute force solution scans forward from each item to locate its first eligible discount.
- **Stack Data Structure** - Storing unresolved item indices on a stack lets us apply discounts as soon as a smaller or equal price arrives.
- **Monotonic Stack** - Maintaining indices in strictly increasing order of their prices solves "next smaller or equal element" queries in linear time.

---

## 1. Brute Force

### Intuition

For each item at index `i`, we simply need the first later index `j > i` whose original price satisfies `prices[j] <= prices[i]`. Copying `prices` into a result array and scanning forward from `i + 1` until we find the first qualifying price directly implements the problem statement. If no such later item exists, the item keeps its original price.

### Algorithm

1. Copy `prices` into a result array `res` of length `n`.
2. For each index `i` from `0` to `n - 1`:
   - Scan `j` from `i + 1` to `n - 1`.
   - As soon as `prices[j] <= prices[i]`, subtract `prices[j]` from `res[i]` and break out of the inner loop.
3. Return `res`.

::tabs-start

```python
class Solution:
    def finalPrices(self, prices: List[int]) -> List[int]:
        n = len(prices)
        res = prices[:]
        for i in range(n):
            for j in range(i + 1, n):
                if prices[j] <= prices[i]:
                    res[i] -= prices[j]
                    break
        return res
```

```java
public class Solution {
    public int[] finalPrices(int[] prices) {
        int n = prices.length;
        int[] res = prices.clone();
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                if (prices[j] <= prices[i]) {
                    res[i] -= prices[j];
                    break;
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
    vector<int> finalPrices(vector<int>& prices) {
        int n = prices.size();
        vector<int> res = prices;
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                if (prices[j] <= prices[i]) {
                    res[i] -= prices[j];
                    break;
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
     * @param {number[]} prices
     * @return {number[]}
     */
    finalPrices(prices) {
        const n = prices.length;
        const res = [...prices];
        for (let i = 0; i < n; i++) {
            for (let j = i + 1; j < n; j++) {
                if (prices[j] <= prices[i]) {
                    res[i] -= prices[j];
                    break;
                }
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int[] FinalPrices(int[] prices) {
        int n = prices.Length;
        int[] res = (int[])prices.Clone();
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                if (prices[j] <= prices[i]) {
                    res[i] -= prices[j];
                    break;
                }
            }
        }
        return res;
    }
}
```

```go
func finalPrices(prices []int) []int {
    n := len(prices)
    res := make([]int, n)
    copy(res, prices)
    for i := 0; i < n; i++ {
        for j := i + 1; j < n; j++ {
            if prices[j] <= prices[i] {
                res[i] -= prices[j]
                break
            }
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun finalPrices(prices: IntArray): IntArray {
        val n = prices.size
        val res = prices.copyOf()
        for (i in 0 until n) {
            for (j in i + 1 until n) {
                if (prices[j] <= prices[i]) {
                    res[i] -= prices[j]
                    break
                }
            }
        }
        return res
    }
}
```

```swift
class Solution {
    func finalPrices(_ prices: [Int]) -> [Int] {
        let n = prices.count
        var res = prices
        for i in 0..<n {
            for j in (i + 1)..<n {
                if prices[j] <= prices[i] {
                    res[i] -= prices[j]
                    break
                }
            }
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn final_prices(prices: Vec<i32>) -> Vec<i32> {
        let n = prices.len();
        let mut res = prices.clone();
        for i in 0..n {
            for j in i + 1..n {
                if prices[j] <= prices[i] {
                    res[i] -= prices[j];
                    break;
                }
            }
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} prices
     * @return {number[]}
     */
    finalPrices(prices: number[]): number[] {
        const n = prices.length;
        const res = [...prices];
        for (let i = 0; i < n; i++) {
            for (let j = i + 1; j < n; j++) {
                if (prices[j] <= prices[i]) {
                    res[i] -= prices[j];
                    break;
                }
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n ^ 2)$
- Space complexity:
    - $O(1)$ extra space.
    - $O(n)$ space for the output array.

---

## 2. Monotonic Stack

### Intuition

Instead of searching forward for every item, we can track indices of items still waiting for a discount in a monotonically increasing stack (ordered by their prices). As we sweep left to right, whenever the current price `prices[i]` is less than or equal to the price at the top index of the stack, `prices[i]` is guaranteed to be the first qualifying discount for that waiting item. Popping all such indices from the stack resolves them immediately, and any indices left on the stack at the end receive no discount.

### Algorithm

1. Copy `prices` into a result array `res` and initialize an empty `stack` to hold indices.
2. Iterate through `prices` with index `i` and value `price`:
   - While `stack` is not empty and `prices[stack[-1]] >= price`, pop the top index from `stack` and subtract `price` from `res[top]`.
   - Push `i` onto `stack`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def finalPrices(self, prices: List[int]) -> List[int]:
        res = prices[:]
        stack = []
        for i, price in enumerate(prices):
            while stack and prices[stack[-1]] >= price:
                res[stack.pop()] -= price
            stack.append(i)
        return res
```

```java
public class Solution {
    public int[] finalPrices(int[] prices) {
        int[] res = prices.clone();
        Stack<Integer> stack = new Stack<>();
        for (int i = 0; i < prices.length; i++) {
            while (!stack.isEmpty() && prices[stack.peek()] >= prices[i]) {
                res[stack.pop()] -= prices[i];
            }
            stack.push(i);
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<int> finalPrices(vector<int>& prices) {
        vector<int> res = prices;
        stack<int> stack;
        for (int i = 0; i < prices.size(); i++) {
            while (!stack.empty() && prices[stack.top()] >= prices[i]) {
                res[stack.top()] -= prices[i];
                stack.pop();
            }
            stack.push(i);
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} prices
     * @return {number[]}
     */
    finalPrices(prices) {
        const res = [...prices];
        const stack = [];
        for (let i = 0; i < prices.length; i++) {
            while (stack.length && prices[stack[stack.length - 1]] >= prices[i]) {
                res[stack.pop()] -= prices[i];
            }
            stack.push(i);
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int[] FinalPrices(int[] prices) {
        int[] res = (int[])prices.Clone();
        var stack = new Stack<int>();
        for (int i = 0; i < prices.Length; i++) {
            while (stack.Count > 0 && prices[stack.Peek()] >= prices[i]) {
                res[stack.Pop()] -= prices[i];
            }
            stack.Push(i);
        }
        return res;
    }
}
```

```go
func finalPrices(prices []int) []int {
    res := make([]int, len(prices))
    copy(res, prices)
    stack := []int{}
    for i, price := range prices {
        for len(stack) > 0 && prices[stack[len(stack)-1]] >= price {
            res[stack[len(stack)-1]] -= price
            stack = stack[:len(stack)-1]
        }
        stack = append(stack, i)
    }
    return res
}
```

```kotlin
class Solution {
    fun finalPrices(prices: IntArray): IntArray {
        val res = prices.copyOf()
        val stack = mutableListOf<Int>()
        for (i in prices.indices) {
            while (stack.isNotEmpty() && prices[stack[stack.size - 1]] >= prices[i]) {
                res[stack.removeAt(stack.size - 1)] -= prices[i]
            }
            stack.add(i)
        }
        return res
    }
}
```

```swift
class Solution {
    func finalPrices(_ prices: [Int]) -> [Int] {
        var res = prices
        var stack = [Int]()
        for i in 0..<prices.count {
            while let top = stack.last, prices[top] >= prices[i] {
                res[stack.removeLast()] -= prices[i]
            }
            stack.append(i)
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn final_prices(prices: Vec<i32>) -> Vec<i32> {
        let mut res = prices.clone();
        let mut stack: Vec<usize> = Vec::new();
        for i in 0..prices.len() {
            while let Some(&top) = stack.last() {
                if prices[top] < prices[i] {
                    break;
                }
                res[top] -= prices[i];
                stack.pop();
            }
            stack.push(i);
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} prices
     * @return {number[]}
     */
    finalPrices(prices: number[]): number[] {
        const res = [...prices];
        const stack: number[] = [];
        for (let i = 0; i < prices.length; i++) {
            while (stack.length && prices[stack[stack.length - 1]] >= prices[i]) {
                res[stack.pop() as number] -= prices[i];
            }
            stack.push(i);
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

---

## Common Pitfalls

### Using Strict Inequality Instead of Less Than or Equal

A discount applies whenever a later item's price is less than **or equal to** the current item's price (yielding a final price of `0` when equal). Using `<` in brute force or `>` in the monotonic stack `while` condition misses equal-price discounts.

### Modifying Input Prices Before Future Lookups

Every discount is based on the original input prices, not already-discounted prices. If you overwrite `prices` in place while still reading from `prices` to discount earlier or later items, those mutations can corrupt subsequent comparisons; write discounted values into a separate copy `res` instead.

### Forgetting to Break After the First Discount

In the brute force nested loop, forgetting to `break` after finding the first `j > i` with `prices[j] <= prices[i]` subtracts multiple later prices from the same item instead of only the earliest qualifying one.
