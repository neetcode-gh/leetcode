<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(n)</code> time and <code>O(n)</code> space with a suffix table.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>Instead of tracking both scores, ask how far the player to move can finish ahead from this position.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>Taking one, two or three stones gives an immediate sum. The next player's best advantage counts against you.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>Work backward from a zero advantage at the end. Maximize the taken sum minus the next advantage over legal moves, even if all are negative. The sign at the start determines the winner or a tie.</p>
</details>
