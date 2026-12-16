<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(10⁴)</code> time and space for the four-wheel lock.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>Think of a combination as a vertex. What are its eight possible one-turn neighbors?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>All moves cost one turn. Explore reachable combinations in layers from <code>0000</code>, skipping deadends.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>Reject a blocked start before checking for success. Generate both wraparound moves for each wheel, mark each state on enqueue, and stop when you reach the target or exhaust the queue.</p>
</details>
