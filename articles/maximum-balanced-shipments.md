## Prerequisites

- **Arrays** — Comparing neighboring elements in a single pass
- **Greedy Algorithms** — Choosing an interval that leaves as much room as possible for later intervals

---

## 1. Greedy Adjacent Pairs

### Intuition

A shipment is balanced when its last package weighs less than some earlier package in the shipment. That sounds like we need to remember the heaviest package seen so far. What happens if we look for the shortest possible shipment?

Every balanced shipment contains at least one adjacent drop in weight. Without a drop, the weights would be nondecreasing, so the last package would be among the heaviest. An adjacent drop forms a balanced shipment all by itself. We can shrink each shipment to such a pair and still keep the same number of disjoint shipments, since unused packages are allowed.

Now take the first available drop. It ends no later than the first pair in any optimal solution. Replacing that first pair with ours keeps all subsequent pairs available. The same argument applies each time we start looking for another pair.

For `[6, 2, 1, 8, 3]`, we take `[6, 2]` immediately. We cannot reuse the `2` for `[2, 1]`. The next comparison, `1 < 8`, gives no shipment, but `[8, 3]` does. We finish with two shipments and leave the `1` unused.

### Algorithm

1. Start at index `i = 0` with a count of zero.
2. While there is a next package, compare `weight[i]` and `weight[i + 1]`.
3. If the left weight is strictly larger, count the pair and advance by two. Otherwise, advance by one.
4. Return the count.

::tabs-start

```python
class Solution:
    def maxBalancedShipments(self, weight: List[int]) -> int:
        count = i = 0
        while i + 1 < len(weight):
            if weight[i] > weight[i + 1]:
                count += 1
                i += 2
            else:
                i += 1
        return count
```

```java
class Solution {
    public int maxBalancedShipments(int[] weight) {
        int count = 0, i = 0;
        while (i + 1 < weight.length) {
            if (weight[i] > weight[i + 1]) {
                ++count;
                i += 2;
            } else {
                ++i;
            }
        }
        return count;
    }
}
```

```cpp
class Solution {
public:
    int maxBalancedShipments(vector<int>& weight) {
        int count = 0, i = 0;
        while (i + 1 < (int)weight.size()) {
            if (weight[i] > weight[i + 1]) {
                ++count;
                i += 2;
            } else {
                ++i;
            }
        }
        return count;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} weight
     * @return {number}
     */
    maxBalancedShipments(weight) {
        let count = 0,
            i = 0;
        while (i + 1 < weight.length) {
            if (weight[i] > weight[i + 1]) {
                ++count;
                i += 2;
            } else {
                ++i;
            }
        }
        return count;
    }
}
```

```csharp
public class Solution {
    public int MaxBalancedShipments(int[] weight) {
        int count = 0, i = 0;
        while (i + 1 < weight.Length) {
            if (weight[i] > weight[i + 1]) {
                ++count;
                i += 2;
            } else {
                ++i;
            }
        }
        return count;
    }
}
```

```go
func maxBalancedShipments(weight []int) int {
    count := 0
    for i := 0; i+1 < len(weight); {
        if weight[i] > weight[i+1] {
            count++
            i += 2
        } else {
            i++
        }
    }
    return count
}
```

```kotlin
class Solution {
    fun maxBalancedShipments(weight: IntArray): Int {
        var count = 0
        var i = 0
        while (i + 1 < weight.size) {
            if (weight[i] > weight[i + 1]) {
                count++
                i += 2
            } else {
                i++
            }
        }
        return count
    }
}
```

```swift
class Solution {
    func maxBalancedShipments(_ weight: [Int]) -> Int {
        var count = 0, i = 0
        while i + 1 < weight.count {
            if weight[i] > weight[i + 1] {
                count += 1
                i += 2
            } else {
                i += 1
            }
        }
        return count
    }
}
```

```rust
impl Solution {
    pub fn max_balanced_shipments(weight: Vec<i32>) -> i32 {
        let mut count = 0;
        let mut i = 0;
        while i + 1 < weight.len() {
            if weight[i] > weight[i + 1] {
                count += 1;
                i += 2;
            } else {
                i += 1;
            }
        }
        count
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} weight
     * @return {number}
     */
    maxBalancedShipments(weight: number[]): number {
        let count = 0,
            i = 0;
        while (i + 1 < weight.length) {
            if (weight[i] > weight[i + 1]) {
                ++count;
                i += 2;
            } else {
                ++i;
            }
        }
        return count;
    }
}
```

::tabs-end

### Time & Space Complexity

- The scan takes $O(n)$ time for $n$ packages.
- The index and count take $O(1)$ extra space.

---

## Common Pitfalls

### Counting Equal Weights

In `[4, 4]` the last weight equals the maximum. The comparison must be strict.

### Reusing a Package

After taking a pair, advance past both elements. For `[5, 4, 3]`, counting both drops would use the middle package twice.
