<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(n)</code> time and <code>O(1)</code> extra space.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>Where do equal values appear in a sorted array?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>Maintain a prefix with just one copy of each value seen so far.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>Keep a write index. Write a value only if the prefix is empty or its last value differs. Advance the write index on each write and return it at the end.</p>
</details>
