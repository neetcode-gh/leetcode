<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(n)</code> time and <code>O(1)</code> extra space.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>In an array of length <code>n</code>, could the smallest missing positive exceed <code>n + 1</code>?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>Give each value from 1 through <code>n</code> a home at index <code>value - 1</code>. Ignore values outside that range.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>Swap misplaced values home until the current value is out of range or its home already contains it. This prevents duplicate loops. Scan for the first mismatch, or return <code>n + 1</code>.</p>
</details>
