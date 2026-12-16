<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(log(x + 1))</code> time and <code>O(1)</code> extra space.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>For a number between two perfect squares, which square determines the rounded-down answer?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>Search for the largest integer whose square is at most <code>x</code>.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>Handle 0 and 1 directly. For a positive midpoint, compare it with <code>x // mid</code> to avoid multiplication overflow. Save feasible midpoints and look farther right.</p>
</details>
