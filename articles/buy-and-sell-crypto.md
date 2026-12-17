## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Arrays** - Iterating through elements and tracking values
- **Two Pointers** - Using multiple pointers to track buy and sell positions
- **Greedy Algorithms** - Making locally optimal choices (tracking minimum buy price) for global optimization

---

## 1. Brute Force

### Intuition

The brute-force approach checks every possible buy–sell pair.  
For each day, we pretend to buy the stock, and then we look at all the future days to see what the best selling price would be.  
Among all these profits, we keep the highest one.

### Algorithm

1. Initialize `res = 0` to store the maximum profit.
2. Loop through each day `i` as the buy day.
3. For each buy day, loop through each day `j > i` as the sell day.
4. Calculate the profit `prices[j] - prices[i]` and update `res`.
5. Return `res` after checking all pairs.

::tabs-start

```python
class Solution:
    def maxProfit(self, prices: List[int]) -> int:
        res = 0
        for i in range(len(prices)):
            buy = prices[i]
            for j in range(i + 1, len(prices)):
                sell  = prices[j]
                res = max(res, sell - buy)
        return res
```

```java
public class Solution {
    public int maxProfit(int[] prices) {
        int res = 0;
        for (int i = 0; i < prices.length; i++) {
            int buy = prices[i];
            for (int j = i + 1; j < prices.length; j++) {
                int sell = prices[j];
                res = Math.max(res, sell - buy);
            }
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    int maxProfit(vector<int>& prices) {
        int res = 0;
        for (int i = 0; i < prices.size(); i++) {
            int buy = prices[i];
            for (int j = i + 1; j < prices.size(); j++) {
                int sell = prices[j];
                res = max(res, sell - buy);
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
     * @return {number}
     */
    maxProfit(prices) {
        let res = 0;
        for (let i = 0; i < prices.length; i++) {
            let buy = prices[i];
            for (let j = i + 1; j < prices.length; j++) {
                let sell = prices[j];
                res = Math.max(res, sell - buy);
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int MaxProfit(int[] prices) {
        int res = 0;
        for (int i = 0; i < prices.Length; i++) {
            int buy = prices[i];
            for (int j = i + 1; j < prices.Length; j++) {
                int sell = prices[j];
                res = Math.Max(res, sell - buy);
            }
        }
        return res;
    }
}
```

```go
func maxProfit(prices []int) int {
    res := 0
    for i := 0; i < len(prices); i++ {
        buy := prices[i]
        for j := i + 1; j < len(prices); j++ {
            sell := prices[j]
            res = max(res, sell - buy)
        }
    }
    return res
}

func max(a, b int) int {
    if a > b {
        return a
    }
    return b
}
```

```kotlin
class Solution {
    fun maxProfit(prices: IntArray): Int {
        var res = 0
        for (i in prices.indices) {
            val buy = prices[i]
            for (j in i + 1 until prices.size) {
                val sell = prices[j]
                res = maxOf(res, sell - buy)
            }
        }
        return res
    }
}
```

```swift
class Solution {
    func maxProfit(_ prices: [Int]) -> Int {
        var res = 0
        for i in 0..<prices.count {
            let buy = prices[i]
            for j in (i + 1)..<prices.count {
                let sell = prices[j]
                res = max(res, sell - buy)
            }
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn max_profit(prices: Vec<i32>) -> i32 {
        let mut res = 0;
        for i in 0..prices.len() {
            let buy = prices[i];
            for j in (i + 1)..prices.len() {
                let sell = prices[j];
                res = res.max(sell - buy);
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
     * @return {number}
     */
    maxProfit(prices: number[]): number {
        let res = 0;
        for (let i = 0; i < prices.length; i++) {
            let buy = prices[i];
            for (let j = i + 1; j < prices.length; j++) {
                let sell = prices[j];
                res = Math.max(res, sell - buy);
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n ^ 2)$
- Space complexity: $O(1)$

---

## 2. Two Pointers

### Intuition

We want to buy at a low price and sell at a higher price that comes **after** it.  
Using two pointers helps us track this efficiently:

- `l` is the **buy day** (looking for the lowest price)
- `r` is the **sell day** (looking for a higher price)

If the price at `r` is higher than at `l`, we can make a profit — so we update the maximum.
If the price at `r` is lower, then `r` becomes the new `l` because a cheaper buying price is always better.

By moving the pointers this way, we scan the list once and always keep the best buying opportunity.

### Algorithm

1. Set two pointers:
    - `l = 0` (buy day)
    - `r = 1` (sell day)
    - `maxP = 0` to track maximum profit
2. While `r` is within the array:
    - If `prices[r] > prices[l]`, compute the profit and update `maxP`.
    - Otherwise, move `l` to `r` (we found a cheaper buy price).
    - Move `r` to the next day.
3. Return `maxP` at the end.

::tabs-start

```python
class Solution:
    def maxProfit(self, prices: List[int]) -> int:
        l, r = 0, 1
        maxP = 0

        while r < len(prices):
            if prices[l] < prices[r]:
                profit = prices[r] - prices[l]
                maxP = max(maxP, profit)
            else:
                l = r
            r += 1
        return maxP
```

```java
public class Solution {
    public int maxProfit(int[] prices) {
        int l = 0, r = 1;
        int maxP = 0;

        while (r < prices.length) {
            if (prices[l] < prices[r]) {
                int profit = prices[r] - prices[l];
                maxP = Math.max(maxP, profit);
            } else {
                l = r;
            }
            r++;
        }
        return maxP;
    }
}
```

```cpp
class Solution {
public:
    int maxProfit(vector<int>& prices) {
        int l = 0, r = 1;
        int maxP = 0;

        while (r < prices.size()) {
            if (prices[l] < prices[r]) {
                int profit = prices[r] - prices[l];
                maxP = max(maxP, profit);
            } else {
                l = r;
            }
            r++;
        }
        return maxP;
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
        let l = 0,
            r = 1;
        let maxP = 0;

        while (r < prices.length) {
            if (prices[l] < prices[r]) {
                let profit = prices[r] - prices[l];
                maxP = Math.max(maxP, profit);
            } else {
                l = r;
            }
            r++;
        }
        return maxP;
    }
}
```

```csharp
public class Solution {
    public int MaxProfit(int[] prices) {
        int l = 0, r = 1;
        int maxP = 0;

        while (r < prices.Length) {
            if (prices[l] < prices[r]) {
                int profit = prices[r] - prices[l];
                maxP = Math.Max(maxP, profit);
            } else {
                l = r;
            }
            r++;
        }
        return maxP;
    }
}
```

```go
func maxProfit(prices []int) int {
    l, r := 0, 1
    maxP := 0

    for r < len(prices) {
        if prices[l] < prices[r] {
            profit := prices[r] - prices[l]
            if profit > maxP {
                maxP = profit
            }
        } else {
            l = r
        }
        r++
    }
    return maxP
}
```

```kotlin
class Solution {
    fun maxProfit(prices: IntArray): Int {
        var l = 0
        var r = 1
        var maxP = 0

        while (r < prices.size) {
            if (prices[l] < prices[r]) {
                val profit = prices[r] - prices[l]
                maxP = maxOf(maxP, profit)
            } else {
                l = r
            }
            r++
        }
        return maxP
    }
}
```

```swift
class Solution {
    func maxProfit(_ prices: [Int]) -> Int {
        var l = 0, r = 1
        var maxP = 0

        while r < prices.count {
            if prices[l] < prices[r] {
                let profit = prices[r] - prices[l]
                maxP = max(maxP, profit)
            } else {
                l = r
            }
            r += 1
        }
        return maxP
    }
}
```

```rust
impl Solution {
    pub fn max_profit(prices: Vec<i32>) -> i32 {
        let (mut l, mut r) = (0, 1);
        let mut max_p = 0;

        while r < prices.len() {
            if prices[l] < prices[r] {
                let profit = prices[r] - prices[l];
                max_p = max_p.max(profit);
            } else {
                l = r;
            }
            r += 1;
        }
        max_p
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
        let l = 0,
            r = 1;
        let maxP = 0;

        while (r < prices.length) {
            if (prices[l] < prices[r]) {
                let profit = prices[r] - prices[l];
                maxP = Math.max(maxP, profit);
            } else {
                l = r;
            }
            r++;
        }
        return maxP;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

---

## 3. Dynamic Programming

### Intuition

As we scan through the prices, we keep track of two things:

1. **The lowest price so far** → this is the best day to buy.
2. **The best profit so far** → selling today minus the lowest buy price seen earlier.

At each price, we imagine selling on that day.  
The profit would be:  
`current price – lowest price seen so far`

We then update:

- the maximum profit,
- and the lowest price if we find a cheaper one.

This way, we make the optimal buy–sell decision in one simple pass.

### Algorithm

1. Initialize:
    - `minBuy` as the first price
    - `maxP = 0` for the best profit
2. Loop through each price `sell`:
    - Update `maxP` with `sell - minBuy`.
    - Update `minBuy` if we find a smaller price.
3. Return `maxP` after scanning all days.

::tabs-start

```python
class Solution:
    def maxProfit(self, prices: List[int]) -> int:
        maxP = 0
        minBuy = prices[0]

        for sell in prices:
            maxP = max(maxP, sell - minBuy)
            minBuy = min(minBuy, sell)
        return maxP
```

```java
public class Solution {
    public int maxProfit(int[] prices) {
        int maxP = 0;
        int minBuy = prices[0];

        for (int sell : prices) {
            maxP = Math.max(maxP, sell - minBuy);
            minBuy = Math.min(minBuy, sell);
        }
        return maxP;
    }
}
```

```cpp
class Solution {
public:
    int maxProfit(vector<int>& prices) {
        int maxP = 0;
        int minBuy = prices[0];

        for (int& sell : prices) {
            maxP = max(maxP, sell - minBuy);
            minBuy = min(minBuy, sell);
        }
        return maxP;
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
        let maxP = 0;
        let minBuy = prices[0];

        for (let sell of prices) {
            maxP = Math.max(maxP, sell - minBuy);
            minBuy = Math.min(minBuy, sell);
        }
        return maxP;
    }
}
```

```csharp
public class Solution {
    public int MaxProfit(int[] prices) {
        int maxP = 0;
        int minBuy = prices[0];

        foreach (int sell in prices) {
            maxP = Math.Max(maxP, sell - minBuy);
            minBuy = Math.Min(minBuy, sell);
        }
        return maxP;
    }
}
```

```go
func maxProfit(prices []int) int {
    maxP := 0
    minBuy := math.MaxInt32

    for _, sell := range prices {
        if sell - minBuy > maxP {
            maxP = sell - minBuy
        }
        if sell < minBuy {
            minBuy = sell
        }
    }
    return maxP
}
```

```kotlin
class Solution {
    fun maxProfit(prices: IntArray): Int {
        var maxP = 0
        var minBuy = Int.MAX_VALUE

        for (sell in prices) {
            maxP = maxOf(maxP, sell - minBuy)
            minBuy = minOf(minBuy, sell)
        }
        return maxP
    }
}
```

```swift
class Solution {
    func maxProfit(_ prices: [Int]) -> Int {
        var maxP = 0
        var minBuy = prices[0]

        for sell in prices {
            maxP = max(maxP, sell - minBuy)
            minBuy = min(minBuy, sell)
        }
        return maxP
    }
}
```

```rust
impl Solution {
    pub fn max_profit(prices: Vec<i32>) -> i32 {
        let mut max_p = 0;
        let mut min_buy = prices[0];

        for &sell in &prices {
            max_p = max_p.max(sell - min_buy);
            min_buy = min_buy.min(sell);
        }
        max_p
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
        let maxP = 0;
        let minBuy = prices[0];

        for (let sell of prices) {
            maxP = Math.max(maxP, sell - minBuy);
            minBuy = Math.min(minBuy, sell);
        }
        return maxP;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

---




## Another intuitive Dynamic Programming Method :- 
> Keeping track of two variables : index and a boolean canBuy

>  canBuy ensures if the stock can be bought or not -> if the stock can be bought it basically implies that the stock has not been sold. But if stock cannot be

>  bought means that it has to be sold. So, we create two cases using the canBuy variable.

> For case 1 where we can buy a stock we check for the current indexed element if it is better to buy or not buy just recursing using two variables namely : 'take' for if we want to take the current stock and 'skip' for if we do not want to take the current stock.

>  Else we either sell the stock or hold it. > This process will only be done once as per the question.

>  But due do recursion we are actually exploring all possibilites, that gives exponential time. In order to bring down the time complexity we cache(Dynamic Programming) our results in a dp table so that we do not repeat any subproblems(standard procedure of Dynamic Programming to take care of overlapping subproblems)

>  two states for DP as we are updating both index and canBuy variables Code in CPP :-




##Recursion + Memoization :- 
```
class Solution {
public:
    int n;
    vector<vector<int>> dp;
    int f(int i, int canBuy, vector<int>& prices){
        if(i == n){
            return 0;
        }
        if(dp[i][canBuy] != -1 || i+1 > n) return dp[i][canBuy]; //reduces the number of calls

        //case 1 : we can buy it;
        if(canBuy == 1){
            int take = f(i+1, 0, prices) - prices[i];

            int skip = f(i+1, 1, prices);
            
            return dp[i][canBuy] = max(take, skip);

        }
        //case 2 : selling the stock (i.e., cannot buy)
        else{
            int sell =  prices[i];

            int hold = f(i + 1, 0, prices);

            return dp[i][canBuy] = max(sell, hold);
        }
    }
    int maxProfit(vector<int>& prices) {


        n = prices.size();
        dp.assign(n+1, vector<int>(2, -1)); //canBuy can have only two states, either yes or no

        return f(0, 1, prices);
        
    }
};

```
#Complexities 
>Time Complexity = O(2*n) -> O(n)
>>Space Complexity = O( (n* 2) -> O(n) + recursive stack [ O(n) ]






## Equivalent Tabulation Method
>> >Just write the above recursive calls in terms of Dp indices in an iterative manner.
>> > >Reduces Resursive Stack Overhead.


```
class Solution {
public:
    int n;
    vector<vector<int>> dp;
    int maxProfit(vector<int>& prices) {


        n = prices.size();
        dp.assign(n+1, vector<int>(2, 0));
        //tabulation
        for(int i = n-1;i>=0;i--){
            int take = dp[i+1][0] - prices[i];

            int skip = dp[i+1][1];

            dp[i][1] = max(take, skip);

            int sell = prices[i];

            int keep = dp[i+1][0];

            dp[i][0] = max(sell , keep);
        }
        return dp[0][1]; 
        
    }
};

```
#Complexities 
>Time Complexity = O(2*n) -> O(n)
>Space Complexity = O( (n+1)* 2) -> O(n) (No recursive stack)









## Common Pitfalls

### Selling Before Buying

The sell day must come after the buy day. Calculating `prices[i] - prices[j]` where `j > i` means you're selling in the past, which is invalid.

```python
# Wrong: selling before buying
for i in range(len(prices)):
    for j in range(i):  # j < i means selling earlier
        profit = prices[j] - prices[i]  # Backwards
```

### Returning Negative Profit

If prices only decrease, the maximum profit is 0 (don't trade), not a negative number. Always ensure the result is at least 0.

```python
# Wrong: can return negative
return maxPrice - minPrice  # Could be negative if maxPrice found before minPrice
```
