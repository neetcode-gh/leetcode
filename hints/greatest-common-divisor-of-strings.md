<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(m + n)</code> time and space for strings of lengths m and n using concatenation.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>If both strings repeat the same block, does swapping their order in a concatenation change anything?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>Compare the two concatenation orders. A mismatch rules out every shared repeating block.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>When the orders match, the strings repeat a common unit. The longest valid block length must divide both lengths. Take the prefix of length <code>gcd(m, n)</code>.</p>
</details>
