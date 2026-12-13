## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Greedy Algorithms** - Identifying which single level benefits most from applying the armor
- **Dynamic Programming** - Tracking optimal subproblem states with and without using a one-time ability
- **64-bit Integer Arithmetic** - Preventing 32-bit signed integer overflow when summing large arrays

---

## 1. Dynamic Programming

### Intuition

At each level, we have two possible states: we have either not used our armor yet, or we have already used our armor on some level up to this point. Since all damage values are non-negative, our health only ever decreases, so surviving every level simply means starting with at least one more than the minimum possible total net damage taken across all levels.

For each level with hit `d`:
- If we still have not used armor, the total damage increases by `d`.
- If we have used armor at or before this level, we either already used it earlier (adding `d` to the previous armor-used total) or we use it right now (adding `max(0, d - armor)` to the previous no-armor total).

Because each level only depends on the previous level's two values, we only need two variables rather than an entire DP array.

### Algorithm

1. Initialize two 64-bit integers `noArmor = 0` and `usedArmor = 0`.
2. Iterate through each `hit` in `damage`:
   - Update `usedArmor = min(usedArmor + hit, noArmor + max(0, hit - armor))`.
   - Update `noArmor = noArmor + hit`.
3. Return `usedArmor + 1` so that health remains strictly greater than zero after the final level.

::tabs-start

```python
class Solution:
    def minimumHealth(self, damage: List[int], armor: int) -> int:
        no_armor = 0
        used_armor = 0

        for hit in damage:
            used_armor = min(used_armor + hit, no_armor + max(0, hit - armor))
            no_armor += hit

        return used_armor + 1
```

```java
public class Solution {
    public long minimumHealth(int[] damage, int armor) {
        long noArmor = 0;
        long usedArmor = 0;

        for (int hit : damage) {
            usedArmor = Math.min(usedArmor + hit, noArmor + Math.max(0, hit - armor));
            noArmor += hit;
        }

        return usedArmor + 1;
    }
}
```

```cpp
class Solution {
public:
    long long minimumHealth(vector<int>& damage, int armor) {
        long long noArmor = 0;
        long long usedArmor = 0;

        for (int hit : damage) {
            usedArmor = min(usedArmor + hit, noArmor + max(0, hit - armor));
            noArmor += hit;
        }

        return usedArmor + 1;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} damage
     * @param {number} armor
     * @return {number}
     */
    minimumHealth(damage, armor) {
        let noArmor = 0;
        let usedArmor = 0;

        for (const hit of damage) {
            usedArmor = Math.min(usedArmor + hit, noArmor + Math.max(0, hit - armor));
            noArmor += hit;
        }

        return usedArmor + 1;
    }
}
```

```csharp
public class Solution {
    public long MinimumHealth(int[] damage, int armor) {
        long noArmor = 0;
        long usedArmor = 0;

        foreach (int hit in damage) {
            usedArmor = Math.Min(usedArmor + hit, noArmor + Math.Max(0, hit - armor));
            noArmor += hit;
        }

        return usedArmor + 1;
    }
}
```

```go
func minimumHealth(damage []int, armor int) int64 {
    var noArmor, usedArmor int64

    for _, hit := range damage {
        reduced := hit - armor
        if reduced < 0 {
            reduced = 0
        }
        keepArmor := usedArmor + int64(hit)
        useNow := noArmor + int64(reduced)
        if useNow < keepArmor {
            usedArmor = useNow
        } else {
            usedArmor = keepArmor
        }
        noArmor += int64(hit)
    }

    return usedArmor + 1
}
```

```kotlin
class Solution {
    fun minimumHealth(damage: IntArray, armor: Int): Long {
        var noArmor = 0L
        var usedArmor = 0L

        for (hit in damage) {
            usedArmor = minOf(usedArmor + hit, noArmor + maxOf(0, hit - armor))
            noArmor += hit
        }

        return usedArmor + 1
    }
}
```

```swift
class Solution {
    func minimumHealth(_ damage: [Int], _ armor: Int) -> Int {
        var noArmor = 0
        var usedArmor = 0

        for hit in damage {
            usedArmor = min(usedArmor + hit, noArmor + max(0, hit - armor))
            noArmor += hit
        }

        return usedArmor + 1
    }
}
```

```rust
impl Solution {
    pub fn minimum_health(damage: Vec<i32>, armor: i32) -> i64 {
        let mut no_armor: i64 = 0;
        let mut used_armor: i64 = 0;

        for hit in damage {
            let reduced = (hit - armor).max(0) as i64;
            used_armor = (used_armor + hit as i64).min(no_armor + reduced);
            no_armor += hit as i64;
        }

        used_armor + 1
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} damage
     * @param {number} armor
     * @return {number}
     */
    minimumHealth(damage: number[], armor: number): number {
        let noArmor = 0;
        let usedArmor = 0;

        for (const hit of damage) {
            usedArmor = Math.min(usedArmor + hit, noArmor + Math.max(0, hit - armor));
            noArmor += hit;
        }

        return usedArmor + 1;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

> Where $n$ is the length of the `damage` array.

---

## 2. Greedy

### Intuition

Using armor on level `i` reduces total damage taken by `min(damage[i], armor)`. Because all damage values are non-negative, health never increases at any level, so staying strictly above zero at the end guarantees staying strictly above zero at every earlier level as well.

To minimize total net damage, we should maximize the amount of damage blocked by the armor, which means applying it to the level with the largest damage. Thus, the minimum starting health is simply the sum of all damages minus `min(maxDamage, armor)`, plus `1`.

### Algorithm

1. Initialize a 64-bit sum `totalDamage = 0` and `maxDamage = 0`.
2. Iterate through `damage`, adding each value to `totalDamage` and updating `maxDamage`.
3. Subtract `min(maxDamage, armor)` from `totalDamage`, add `1`, and return the result.

::tabs-start

```python
class Solution:
    def minimumHealth(self, damage: List[int], armor: int) -> int:
        total_damage = 0
        max_damage = 0

        for hit in damage:
            total_damage += hit
            if hit > max_damage:
                max_damage = hit

        return total_damage - min(max_damage, armor) + 1
```

```java
public class Solution {
    public long minimumHealth(int[] damage, int armor) {
        long totalDamage = 0;
        int maxDamage = 0;

        for (int hit : damage) {
            totalDamage += hit;
            maxDamage = Math.max(maxDamage, hit);
        }

        return totalDamage - Math.min(maxDamage, armor) + 1;
    }
}
```

```cpp
class Solution {
public:
    long long minimumHealth(vector<int>& damage, int armor) {
        long long totalDamage = 0;
        int maxDamage = 0;

        for (int hit : damage) {
            totalDamage += hit;
            maxDamage = max(maxDamage, hit);
        }

        return totalDamage - min(maxDamage, armor) + 1;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} damage
     * @param {number} armor
     * @return {number}
     */
    minimumHealth(damage, armor) {
        let totalDamage = 0;
        let maxDamage = 0;

        for (const hit of damage) {
            totalDamage += hit;
            maxDamage = Math.max(maxDamage, hit);
        }

        return totalDamage - Math.min(maxDamage, armor) + 1;
    }
}
```

```csharp
public class Solution {
    public long MinimumHealth(int[] damage, int armor) {
        long totalDamage = 0;
        int maxDamage = 0;

        foreach (int hit in damage) {
            totalDamage += hit;
            maxDamage = Math.Max(maxDamage, hit);
        }

        return totalDamage - Math.Min(maxDamage, armor) + 1;
    }
}
```

```go
func minimumHealth(damage []int, armor int) int64 {
    var totalDamage int64
    maxDamage := 0

    for _, hit := range damage {
        totalDamage += int64(hit)
        if hit > maxDamage {
            maxDamage = hit
        }
    }

    blocked := maxDamage
    if armor < blocked {
        blocked = armor
    }

    return totalDamage - int64(blocked) + 1
}
```

```kotlin
class Solution {
    fun minimumHealth(damage: IntArray, armor: Int): Long {
        var totalDamage = 0L
        var maxDamage = 0

        for (hit in damage) {
            totalDamage += hit
            maxDamage = maxOf(maxDamage, hit)
        }

        return totalDamage - minOf(maxDamage, armor) + 1
    }
}
```

```swift
class Solution {
    func minimumHealth(_ damage: [Int], _ armor: Int) -> Int {
        var totalDamage = 0
        var maxDamage = 0

        for hit in damage {
            totalDamage += hit
            maxDamage = max(maxDamage, hit)
        }

        return totalDamage - min(maxDamage, armor) + 1
    }
}
```

```rust
impl Solution {
    pub fn minimum_health(damage: Vec<i32>, armor: i32) -> i64 {
        let mut total_damage: i64 = 0;
        let mut max_damage: i32 = 0;

        for hit in damage {
            total_damage += hit as i64;
            max_damage = max_damage.max(hit);
        }

        total_damage - max_damage.min(armor) as i64 + 1
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} damage
     * @param {number} armor
     * @return {number}
     */
    minimumHealth(damage: number[], armor: number): number {
        let totalDamage = 0;
        let maxDamage = 0;

        for (const hit of damage) {
            totalDamage += hit;
            maxDamage = Math.max(maxDamage, hit);
        }

        return totalDamage - Math.min(maxDamage, armor) + 1;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

> Where $n$ is the length of the `damage` array.

---

## Common Pitfalls

### 32-bit Integer Overflow

With up to $10^5$ levels each dealing up to $10^5$ damage, the sum of damages can reach $10^{10}$, which overflows a 32-bit signed integer. Always accumulate the sum in a 64-bit integer type (`long`, `long long`, `int64`, `i64`) in statically typed languages.

### Subtracting Full Armor Instead of Clamping

Armor can only prevent damage on a single level and cannot heal you or carry leftover protection to other levels. Subtracting `armor` directly instead of `min(maxDamage, armor)` underestimates the required health whenever `armor > max(damage)`.

### Forgetting the `+ 1` Requirement

Your health must remain strictly greater than `0` throughout the game, not merely non-negative. Forgetting to add `1` to the net damage leaves you with `0` health at the end (and fails when all damages are `0`, where the answer must be `1`).
