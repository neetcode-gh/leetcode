<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(n)</code> time and <code>O(1)</code> extra space.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>If you cross out two different values, can a strict majority lose its majority among the remaining values?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>Represent the uncanceled votes with a single candidate and a count.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>When the count reaches zero, use the next value as your candidate. Count a match as one extra vote and a mismatch as one cancellation. The guaranteed majority survives.</p>
</details>
