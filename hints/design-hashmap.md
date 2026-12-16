<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(U)</code> initialization and space for U possible keys, then <code>O(1)</code> per operation.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>Can you use the key as an index? Consider how much memory the given key range would need.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>What value could represent a missing entry without being confused with a stored zero?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>Initialize each slot to <code>-1</code>. A put overwrites the slot for that key, a get reads it, and a removal resets it.</p>
</details>
