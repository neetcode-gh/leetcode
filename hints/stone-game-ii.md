<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(n³)</code> time and <code>O(n²)</code> space with memoization.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>Which two pieces of information determine all the legal choices on a turn?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>Store the most stones the current player can get starting at index <code>i</code> with limit parameter <code>M</code>. Precompute the number of stones in each suffix.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>For each legal <code>X</code>, subtract the opponent's best result at <code>(i + X, max(M, X))</code> from the entire current suffix sum. Maximize this difference. Take all remaining piles when they fit.</p>
</details>
