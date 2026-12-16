<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(n)</code> time and <code>O(n)</code> space.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>Which opposing senator is most urgent to ban before they get a turn?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>Keep one queue of upcoming turn indices for each party. The earlier of the two front senators acts first.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>Remove both front indices. Only the earlier senator returns, at their old index plus the original string length. Repeat until one queue is empty.</p>
</details>
