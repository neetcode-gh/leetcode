<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(N log(N + 1))</code> time and <code>O(N)</code> space for N cells.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>If the jumps on a path have sizes 1, 7 and 2, what effort does the path require?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>For each cell, track the smallest maximum jump needed to reach it. Extend a path by taking the larger of its current effort and the next height difference.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>Use a min-heap to expand the lowest effort first. Update a neighbor only when the new maximum is lower. The destination's effort is final when it is removed with the minimum priority.</p>
</details>
