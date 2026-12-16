<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(n)</code> time and <code>O(1)</code> extra space.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>Which links cross the boundaries of the interval you need to reverse?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>Place a dummy node before the head. Find the node just before <code>left</code> so reversing a prefix works the same as reversing an interior segment.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>Keep the first node of the segment as its eventual tail. Repeatedly detach the node after it and insert that node immediately after the predecessor, exactly <code>right - left</code> times.</p>
</details>
