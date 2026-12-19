## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Best Time to Buy and Sell Stock (one transaction)** - Tracking the lowest price so far to get the best single profit in one pass
- **Prefix and Suffix Arrays** - Precomputing a result for every prefix and every suffix so they can be combined at any split point
- **Dynamic Programming (State Machines)** - Modeling "holding" and "not holding" states and moving between them day by day

---

## 1. Prefix and Suffix Profits

### Intuition

Two transactions never overlap, so there is always a day where the first one is finished and the second one has not started. If we pick a split day `i`, the best total is the best single transaction in `prices[0..i]` plus the best single transaction in `prices[i..n-1]`. A split where one side makes nothing covers the case of fewer than two transactions.

The best single transaction in a prefix can be built left to right by remembering the lowest price seen so far. The best single transaction in a suffix is built right to left by remembering the highest price seen so far. Combining both at every split day gives the answer.

### Algorithm

1. Create an array `left` of size `n`, where `left[i]` is the best single-transaction profit using days `0..i`.
2. Scan from left to right, keeping `minPrice`. Set `left[i] = max(left[i - 1], prices[i] - minPrice)`.
3. Scan from right to left, keeping `maxPrice` and `right`, the best single-transaction profit using days `i..n-1`.
    - Update `maxPrice = max(maxPrice, prices[i])`.
    - Update `right = max(right, maxPrice - prices[i])`.
    - Update `res = max(res, left[i] + right)`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def maxProfit(self, prices: List[int]) -> int:
        n = len(prices)
        left = [0] * n
        min_price = prices[0]

        for i in range(1, n):
            min_price = min(min_price, prices[i])
            left[i] = max(left[i - 1], prices[i] - min_price)

        res = left[n - 1]
        max_price = prices[n - 1]
        right = 0

        for i in range(n - 2, -1, -1):
            max_price = max(max_price, prices[i])
            right = max(right, max_price - prices[i])
            res = max(res, left[i] + right)

        return res
```

```java
public class Solution {
    public int maxProfit(int[] prices) {
        int n = prices.length;
        int[] left = new int[n];
        int minPrice = prices[0];

        for (int i = 1; i < n; i++) {
            minPrice = Math.min(minPrice, prices[i]);
            left[i] = Math.max(left[i - 1], prices[i] - minPrice);
        }

        int res = left[n - 1];
        int maxPrice = prices[n - 1];
        int right = 0;

        for (int i = n - 2; i >= 0; i--) {
            maxPrice = Math.max(maxPrice, prices[i]);
            right = Math.max(right, maxPrice - prices[i]);
            res = Math.max(res, left[i] + right);
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int maxProfit(vector<int>& prices) {
        int n = prices.size();
        vector<int> left(n, 0);
        int minPrice = prices[0];

        for (int i = 1; i < n; i++) {
            minPrice = min(minPrice, prices[i]);
            left[i] = max(left[i - 1], prices[i] - minPrice);
        }

        int res = left[n - 1];
        int maxPrice = prices[n - 1];
        int right = 0;

        for (int i = n - 2; i >= 0; i--) {
            maxPrice = max(maxPrice, prices[i]);
            right = max(right, maxPrice - prices[i]);
            res = max(res, left[i] + right);
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} prices
     * @return {number}
     */
    maxProfit(prices) {
        const n = prices.length;
        const left = new Array(n).fill(0);
        let minPrice = prices[0];

        for (let i = 1; i < n; i++) {
            minPrice = Math.min(minPrice, prices[i]);
            left[i] = Math.max(left[i - 1], prices[i] - minPrice);
        }

        let res = left[n - 1];
        let maxPrice = prices[n - 1];
        let right = 0;

        for (let i = n - 2; i >= 0; i--) {
            maxPrice = Math.max(maxPrice, prices[i]);
            right = Math.max(right, maxPrice - prices[i]);
            res = Math.max(res, left[i] + right);
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int MaxProfit(int[] prices) {
        int n = prices.Length;
        int[] left = new int[n];
        int minPrice = prices[0];

        for (int i = 1; i < n; i++) {
            minPrice = Math.Min(minPrice, prices[i]);
            left[i] = Math.Max(left[i - 1], prices[i] - minPrice);
        }

        int res = left[n - 1];
        int maxPrice = prices[n - 1];
        int right = 0;

        for (int i = n - 2; i >= 0; i--) {
            maxPrice = Math.Max(maxPrice, prices[i]);
            right = Math.Max(right, maxPrice - prices[i]);
            res = Math.Max(res, left[i] + right);
        }

        return res;
    }
}
```

```go
func maxProfit(prices []int) int {
    n := len(prices)
    left := make([]int, n)
    minPrice := prices[0]

    for i := 1; i < n; i++ {
        if prices[i] < minPrice {
            minPrice = prices[i]
        }
        left[i] = left[i-1]
        if prices[i]-minPrice > left[i] {
            left[i] = prices[i] - minPrice
        }
    }

    res := left[n-1]
    maxPrice := prices[n-1]
    right := 0

    for i := n - 2; i >= 0; i-- {
        if prices[i] > maxPrice {
            maxPrice = prices[i]
        }
        if maxPrice-prices[i] > right {
            right = maxPrice - prices[i]
        }
        if left[i]+right > res {
            res = left[i] + right
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun maxProfit(prices: IntArray): Int {
        val n = prices.size
        val left = IntArray(n)
        var minPrice = prices[0]

        for (i in 1 until n) {
            minPrice = minOf(minPrice, prices[i])
            left[i] = maxOf(left[i - 1], prices[i] - minPrice)
        }

        var res = left[n - 1]
        var maxPrice = prices[n - 1]
        var right = 0

        for (i in n - 2 downTo 0) {
            maxPrice = maxOf(maxPrice, prices[i])
            right = maxOf(right, maxPrice - prices[i])
            res = maxOf(res, left[i] + right)
        }

        return res
    }
}
```

```swift
class Solution {
    func maxProfit(_ prices: [Int]) -> Int {
        let n = prices.count
        var left = Array(repeating: 0, count: n)
        var minPrice = prices[0]

        for i in 1..<n {
            minPrice = min(minPrice, prices[i])
            left[i] = max(left[i - 1], prices[i] - minPrice)
        }

        var res = left[n - 1]
        var maxPrice = prices[n - 1]
        var right = 0

        for i in stride(from: n - 2, through: 0, by: -1) {
            maxPrice = max(maxPrice, prices[i])
            right = max(right, maxPrice - prices[i])
            res = max(res, left[i] + right)
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn max_profit(prices: Vec<i32>) -> i32 {
        let n = prices.len();
        let mut left = vec![0; n];
        let mut min_price = prices[0];

        for i in 1..n {
            min_price = min_price.min(prices[i]);
            left[i] = left[i - 1].max(prices[i] - min_price);
        }

        let mut res = left[n - 1];
        let mut max_price = prices[n - 1];
        let mut right = 0;

        for i in (0..n - 1).rev() {
            max_price = max_price.max(prices[i]);
            right = right.max(max_price - prices[i]);
            res = res.max(left[i] + right);
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} prices
     * @return {number}
     */
    maxProfit(prices: number[]): number {
        const n = prices.length;
        const left: number[] = new Array(n).fill(0);
        let minPrice = prices[0];

        for (let i = 1; i < n; i++) {
            minPrice = Math.min(minPrice, prices[i]);
            left[i] = Math.max(left[i - 1], prices[i] - minPrice);
        }

        let res = left[n - 1];
        let maxPrice = prices[n - 1];
        let right = 0;

        for (let i = n - 2; i >= 0; i--) {
            maxPrice = Math.max(maxPrice, prices[i]);
            right = Math.max(right, maxPrice - prices[i]);
            res = Math.max(res, left[i] + right);
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the length of `prices`.

---

## 2. Dynamic Programming (State Machine)

### Intuition

Instead of splitting the timeline, track four running values that describe the best cash balance in each stage of the process:

- `buy1`: best balance after the first purchase (negative, since we paid).
- `sell1`: best balance after finishing the first transaction.
- `buy2`: best balance after the second purchase.
- `sell2`: best balance after finishing the second transaction.

Each stage can only be reached from the stage before it, so on every day we try to improve each one in order. Updating them in order within the same day is safe: buying and selling on the same day just adds zero profit. The answer is `sell2`, which is never below `sell1` or `0`.

### Algorithm

1. Initialize `buy1 = buy2 = -prices[0]` and `sell1 = sell2 = 0`.
2. For each price `p`:
    - `buy1 = max(buy1, -p)`.
    - `sell1 = max(sell1, buy1 + p)`.
    - `buy2 = max(buy2, sell1 - p)`.
    - `sell2 = max(sell2, buy2 + p)`.
3. Return `sell2`.

::tabs-start

```python
class Solution:
    def maxProfit(self, prices: List[int]) -> int:
        buy1 = buy2 = -prices[0]
        sell1 = sell2 = 0

        for p in prices:
            buy1 = max(buy1, -p)
            sell1 = max(sell1, buy1 + p)
            buy2 = max(buy2, sell1 - p)
            sell2 = max(sell2, buy2 + p)

        return sell2
```

```java
public class Solution {
    public int maxProfit(int[] prices) {
        int buy1 = -prices[0], buy2 = -prices[0];
        int sell1 = 0, sell2 = 0;

        for (int p : prices) {
            buy1 = Math.max(buy1, -p);
            sell1 = Math.max(sell1, buy1 + p);
            buy2 = Math.max(buy2, sell1 - p);
            sell2 = Math.max(sell2, buy2 + p);
        }

        return sell2;
    }
}
```

```cpp
class Solution {
public:
    int maxProfit(vector<int>& prices) {
        int buy1 = -prices[0], buy2 = -prices[0];
        int sell1 = 0, sell2 = 0;

        for (int p : prices) {
            buy1 = max(buy1, -p);
            sell1 = max(sell1, buy1 + p);
            buy2 = max(buy2, sell1 - p);
            sell2 = max(sell2, buy2 + p);
        }

        return sell2;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} prices
     * @return {number}
     */
    maxProfit(prices) {
        let buy1 = -prices[0], buy2 = -prices[0];
        let sell1 = 0, sell2 = 0;

        for (const p of prices) {
            buy1 = Math.max(buy1, -p);
            sell1 = Math.max(sell1, buy1 + p);
            buy2 = Math.max(buy2, sell1 - p);
            sell2 = Math.max(sell2, buy2 + p);
        }

        return sell2;
    }
}
```

```csharp
public class Solution {
    public int MaxProfit(int[] prices) {
        int buy1 = -prices[0], buy2 = -prices[0];
        int sell1 = 0, sell2 = 0;

        foreach (int p in prices) {
            buy1 = Math.Max(buy1, -p);
            sell1 = Math.Max(sell1, buy1 + p);
            buy2 = Math.Max(buy2, sell1 - p);
            sell2 = Math.Max(sell2, buy2 + p);
        }

        return sell2;
    }
}
```

```go
func maxProfit(prices []int) int {
    buy1, buy2 := -prices[0], -prices[0]
    sell1, sell2 := 0, 0

    for _, p := range prices {
        if -p > buy1 {
            buy1 = -p
        }
        if buy1+p > sell1 {
            sell1 = buy1 + p
        }
        if sell1-p > buy2 {
            buy2 = sell1 - p
        }
        if buy2+p > sell2 {
            sell2 = buy2 + p
        }
    }

    return sell2
}
```

```kotlin
class Solution {
    fun maxProfit(prices: IntArray): Int {
        var buy1 = -prices[0]
        var buy2 = -prices[0]
        var sell1 = 0
        var sell2 = 0

        for (p in prices) {
            buy1 = maxOf(buy1, -p)
            sell1 = maxOf(sell1, buy1 + p)
            buy2 = maxOf(buy2, sell1 - p)
            sell2 = maxOf(sell2, buy2 + p)
        }

        return sell2
    }
}
```

```swift
class Solution {
    func maxProfit(_ prices: [Int]) -> Int {
        var buy1 = -prices[0], buy2 = -prices[0]
        var sell1 = 0, sell2 = 0

        for p in prices {
            buy1 = max(buy1, -p)
            sell1 = max(sell1, buy1 + p)
            buy2 = max(buy2, sell1 - p)
            sell2 = max(sell2, buy2 + p)
        }

        return sell2
    }
}
```

```rust
impl Solution {
    pub fn max_profit(prices: Vec<i32>) -> i32 {
        let mut buy1 = -prices[0];
        let mut buy2 = -prices[0];
        let mut sell1 = 0;
        let mut sell2 = 0;

        for &p in &prices {
            buy1 = buy1.max(-p);
            sell1 = sell1.max(buy1 + p);
            buy2 = buy2.max(sell1 - p);
            sell2 = sell2.max(buy2 + p);
        }

        sell2
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} prices
     * @return {number}
     */
    maxProfit(prices: number[]): number {
        let buy1 = -prices[0], buy2 = -prices[0];
        let sell1 = 0, sell2 = 0;

        for (const p of prices) {
            buy1 = Math.max(buy1, -p);
            sell1 = Math.max(sell1, buy1 + p);
            buy2 = Math.max(buy2, sell1 - p);
            sell2 = Math.max(sell2, buy2 + p);
        }

        return sell2;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

> Where $n$ is the length of `prices`.

---

## Common Pitfalls

### Greedily Taking the Two Biggest Single Profits

The two largest profitable intervals can overlap, and then they cannot both be used. Picking the best transaction first and then the best remaining one can also miss the optimal pair. Always enforce that the second transaction starts after the first ends, either with a split day or with ordered states.

### Forgetting the Fewer-than-Two-Transactions Case

A strictly rising array such as `[1,2,3,4,5]` is best served by one transaction, and a falling array earns nothing. The split approach handles this because one side can be `0`, and the state machine handles it because `sell2` can equal `sell1`. Make sure the answer is never negative.

### Using the Wrong Initial Value for the Buy States

The buy states hold negative cash, so initializing them to `0` would let you "buy" for free and report a profit that does not exist. Start them at `-prices[0]` (or negative infinity), not `0`.
