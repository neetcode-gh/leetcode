<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(U)</code> initialization and space for U possible keys, then <code>O(1)</code> per operation.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>The keys are nonnegative and have a known maximum. Can a key itself tell you where to look?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>Only one bit of information matters for each key. Adding the same key twice changes nothing.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>Reserve a presence flag for every possible key, including zero and the maximum. Adding sets the flag, removing clears it, and lookup reads it.</p>
</details>
