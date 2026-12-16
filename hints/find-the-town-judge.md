<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(n + t)</code> time and <code>O(n)</code> space for n people and t trust pairs.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>What incoming and outgoing trust counts must the judge have?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>Give each person one point per incoming edge and subtract one per outgoing edge.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>A score of <code>n - 1</code> requires every other person to trust you and no outgoing trust. Check all labels, including the lone person when <code>n = 1</code>.</p>
</details>
