<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(n)</code> time and <code>O(1)</code> extra space.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>All the values are positive. How does adding to the right or removing from the left change the sum?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>Expand until the sum reaches the target. Could a shorter window ending at the same position still work?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>While the sum is at least the target, record the current length and remove the leftmost value. Return zero if no window ever qualified.</p>
</details>
