<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(1)</code> amortized time per price and <code>O(n)</code> space after n prices.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>Looking backward from today, which price is the first one that would stop the span?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>A previous price no higher than today's can contribute its entire span at once.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>Keep a stack of price and span pairs. Start today's span at one, add the spans of all popped prices at or below today's price, then push the combined pair.</p>
</details>
