<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(n)</code> time and <code>O(1)</code> extra space.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>A shift of an entire array length changes nothing. How many steps do you actually need?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>After reversing the whole array, the block that belongs at the front is there, but its internal order is backwards.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>Reduce <code>k</code> modulo the length. Reverse the whole array, then reverse the first <code>k</code> elements and the remaining elements separately, using swaps in place.</p>
</details>
