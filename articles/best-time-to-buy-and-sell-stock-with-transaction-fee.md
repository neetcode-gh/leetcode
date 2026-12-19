## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Dynamic Programming** - Defining states for each day and building the answer from earlier days
- **State Machines** - Modeling "holding a share" and "not holding a share" as two states with transitions between them
- **Space Optimization** - Replacing a table by the few values the next step actually reads

---

## 1. Dynamic Programming (Bottom-Up)

### Intuition

At the end of each day we are in one of two situations: we hold a share, or we do not. Track the best profit for each:

- `cash[i]` is the best profit at the end of day `i` while holding nothing.
- `hold[i]` is the best profit at the end of day `i` while holding one share.

On day `i`, `cash[i]` is either carried over from yesterday, or we sell the share we held yesterday, which adds `prices[i]` and pays the fee. Likewise, `hold[i]` is either carried over, or we buy today using yesterday's `cash`, which subtracts `prices[i]`. The fee is paid once per transaction, so it is enough to charge it when we sell.

On day `0` we either do nothing (`cash[0] = 0`) or buy (`hold[0] = -prices[0]`). The best final result never ends with a share in hand, so the answer is `cash[n - 1]`.

### Algorithm

1. Create arrays `cash` and `hold` of size `n`, with `cash[0] = 0` and `hold[0] = -prices[0]`.
2. For each day `i` from `1` to `n - 1`:
    - Set `cash[i] = max(cash[i - 1], hold[i - 1] + prices[i] - fee)`.
    - Set `hold[i] = max(hold[i - 1], cash[i - 1] - prices[i])`.
3. Return `cash[n - 1]`.

::tabs-start

```python
class Solution:
    def maxProfit(self, prices: List[int], fee: int) -> int:
        n = len(prices)
        cash = [0] * n
        hold = [0] * n
        hold[0] = -prices[0]

        for i in range(1, n):
            cash[i] = max(cash[i - 1], hold[i - 1] + prices[i] - fee)
            hold[i] = max(hold[i - 1], cash[i - 1] - prices[i])

        return cash[n - 1]
```

```java
public class Solution {
    public int maxProfit(int[] prices, int fee) {
        int n = prices.length;
        int[] cash = new int[n];
        int[] hold = new int[n];
        hold[0] = -prices[0];

        for (int i = 1; i < n; i++) {
            cash[i] = Math.max(cash[i - 1], hold[i - 1] + prices[i] - fee);
            hold[i] = Math.max(hold[i - 1], cash[i - 1] - prices[i]);
        }

        return cash[n - 1];
    }
}
```

```cpp
class Solution {
public:
    int maxProfit(vector<int>& prices, int fee) {
        int n = prices.size();
        vector<int> cash(n, 0), hold(n, 0);
        hold[0] = -prices[0];

        for (int i = 1; i < n; i++) {
            cash[i] = max(cash[i - 1], hold[i - 1] + prices[i] - fee);
            hold[i] = max(hold[i - 1], cash[i - 1] - prices[i]);
        }

        return cash[n - 1];
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} prices
     * @param {number} fee
     * @return {number}
     */
    maxProfit(prices, fee) {
        const n = prices.length;
        const cash = new Array(n).fill(0);
        const hold = new Array(n).fill(0);
        hold[0] = -prices[0];

        for (let i = 1; i < n; i++) {
            cash[i] = Math.max(cash[i - 1], hold[i - 1] + prices[i] - fee);
            hold[i] = Math.max(hold[i - 1], cash[i - 1] - prices[i]);
        }

        return cash[n - 1];
    }
}
```

```csharp
public class Solution {
    public int MaxProfit(int[] prices, int fee) {
        int n = prices.Length;
        int[] cash = new int[n];
        int[] hold = new int[n];
        hold[0] = -prices[0];

        for (int i = 1; i < n; i++) {
            cash[i] = Math.Max(cash[i - 1], hold[i - 1] + prices[i] - fee);
            hold[i] = Math.Max(hold[i - 1], cash[i - 1] - prices[i]);
        }

        return cash[n - 1];
    }
}
```

```go
func maxProfit(prices []int, fee int) int {
    n := len(prices)
    cash := make([]int, n)
    hold := make([]int, n)
    hold[0] = -prices[0]

    for i := 1; i < n; i++ {
        cash[i] = max(cash[i-1], hold[i-1]+prices[i]-fee)
        hold[i] = max(hold[i-1], cash[i-1]-prices[i])
    }

    return cash[n-1]
}
```

```kotlin
class Solution {
    fun maxProfit(prices: IntArray, fee: Int): Int {
        val n = prices.size
        val cash = IntArray(n)
        val hold = IntArray(n)
        hold[0] = -prices[0]

        for (i in 1 until n) {
            cash[i] = maxOf(cash[i - 1], hold[i - 1] + prices[i] - fee)
            hold[i] = maxOf(hold[i - 1], cash[i - 1] - prices[i])
        }

        return cash[n - 1]
    }
}
```

```swift
class Solution {
    func maxProfit(_ prices: [Int], _ fee: Int) -> Int {
        let n = prices.count
        var cash = Array(repeating: 0, count: n)
        var hold = Array(repeating: 0, count: n)
        hold[0] = -prices[0]

        for i in 1..<n {
            cash[i] = max(cash[i - 1], hold[i - 1] + prices[i] - fee)
            hold[i] = max(hold[i - 1], cash[i - 1] - prices[i])
        }

        return cash[n - 1]
    }
}
```

```rust
impl Solution {
    pub fn max_profit(prices: Vec<i32>, fee: i32) -> i32 {
        let n = prices.len();
        let mut cash = vec![0; n];
        let mut hold = vec![0; n];
        hold[0] = -prices[0];

        for i in 1..n {
            cash[i] = cash[i - 1].max(hold[i - 1] + prices[i] - fee);
            hold[i] = hold[i - 1].max(cash[i - 1] - prices[i]);
        }

        cash[n - 1]
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} prices
     * @param {number} fee
     * @return {number}
     */
    maxProfit(prices: number[], fee: number): number {
        const n = prices.length;
        const cash: number[] = new Array(n).fill(0);
        const hold: number[] = new Array(n).fill(0);
        hold[0] = -prices[0];

        for (let i = 1; i < n; i++) {
            cash[i] = Math.max(cash[i - 1], hold[i - 1] + prices[i] - fee);
            hold[i] = Math.max(hold[i - 1], cash[i - 1] - prices[i]);
        }

        return cash[n - 1];
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the length of `prices`.

---

## 2. Dynamic Programming (Space Optimized)

### Intuition

Day `i` only reads the values from day `i - 1`, so the two arrays can be replaced by two variables, `cash` and `hold`. The one detail to watch is the order of the updates: `hold` uses yesterday's `cash`, but `cash` has just been updated. Selling and buying on the same day never helps, though. If we sell today and then buy today, the new `cash - price` is no larger than the old `hold`, because `cash` only grew to `hold + price - fee`, giving `hold - fee`. So using the updated `cash` cannot produce a value above the true best, and the result stays correct.

### Algorithm

1. Initialize `cash = 0` and `hold = -prices[0]`.
2. For each day `i` from `1` to `n - 1`:
    - Update `cash = max(cash, hold + prices[i] - fee)`.
    - Update `hold = max(hold, cash - prices[i])`.
3. Return `cash`.

::tabs-start

```python
class Solution:
    def maxProfit(self, prices: List[int], fee: int) -> int:
        cash, hold = 0, -prices[0]

        for i in range(1, len(prices)):
            price = prices[i]
            cash = max(cash, hold + price - fee)
            hold = max(hold, cash - price)

        return cash
```

```java
public class Solution {
    public int maxProfit(int[] prices, int fee) {
        int cash = 0;
        int hold = -prices[0];

        for (int i = 1; i < prices.length; i++) {
            cash = Math.max(cash, hold + prices[i] - fee);
            hold = Math.max(hold, cash - prices[i]);
        }

        return cash;
    }
}
```

```cpp
class Solution {
public:
    int maxProfit(vector<int>& prices, int fee) {
        int cash = 0;
        int hold = -prices[0];

        for (int i = 1; i < (int)prices.size(); i++) {
            cash = max(cash, hold + prices[i] - fee);
            hold = max(hold, cash - prices[i]);
        }

        return cash;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} prices
     * @param {number} fee
     * @return {number}
     */
    maxProfit(prices, fee) {
        let cash = 0;
        let hold = -prices[0];

        for (let i = 1; i < prices.length; i++) {
            cash = Math.max(cash, hold + prices[i] - fee);
            hold = Math.max(hold, cash - prices[i]);
        }

        return cash;
    }
}
```

```csharp
public class Solution {
    public int MaxProfit(int[] prices, int fee) {
        int cash = 0;
        int hold = -prices[0];

        for (int i = 1; i < prices.Length; i++) {
            cash = Math.Max(cash, hold + prices[i] - fee);
            hold = Math.Max(hold, cash - prices[i]);
        }

        return cash;
    }
}
```

```go
func maxProfit(prices []int, fee int) int {
    cash := 0
    hold := -prices[0]

    for i := 1; i < len(prices); i++ {
        cash = max(cash, hold+prices[i]-fee)
        hold = max(hold, cash-prices[i])
    }

    return cash
}
```

```kotlin
class Solution {
    fun maxProfit(prices: IntArray, fee: Int): Int {
        var cash = 0
        var hold = -prices[0]

        for (i in 1 until prices.size) {
            cash = maxOf(cash, hold + prices[i] - fee)
            hold = maxOf(hold, cash - prices[i])
        }

        return cash
    }
}
```

```swift
class Solution {
    func maxProfit(_ prices: [Int], _ fee: Int) -> Int {
        var cash = 0
        var hold = -prices[0]

        for i in 1..<prices.count {
            cash = max(cash, hold + prices[i] - fee)
            hold = max(hold, cash - prices[i])
        }

        return cash
    }
}
```

```rust
impl Solution {
    pub fn max_profit(prices: Vec<i32>, fee: i32) -> i32 {
        let mut cash = 0;
        let mut hold = -prices[0];

        for i in 1..prices.len() {
            cash = cash.max(hold + prices[i] - fee);
            hold = hold.max(cash - prices[i]);
        }

        cash
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} prices
     * @param {number} fee
     * @return {number}
     */
    maxProfit(prices: number[], fee: number): number {
        let cash = 0;
        let hold = -prices[0];

        for (let i = 1; i < prices.length; i++) {
            cash = Math.max(cash, hold + prices[i] - fee);
            hold = Math.max(hold, cash - prices[i]);
        }

        return cash;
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

### Charging the Fee Twice

The fee applies once per transaction, not once for the buy and once for the sell. Subtract it in only one of the two transitions (the sell, in the code above), otherwise every trade looks `fee` worse than it is.

### Starting With the Wrong Initial State

On day `0` we cannot be holding a share unless we bought it, so `hold` starts at `-prices[0]`, not `0`. Starting `hold` at `0` would pretend a share was free and inflate the answer.

### Returning the Holding State

The answer is `cash`, the best profit with no share in hand. `hold` includes the price of a share that is never sold, so it is always lower than `cash`, and returning it understates the profit.
