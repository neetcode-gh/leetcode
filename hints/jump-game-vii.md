<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(n)</code> time and <code>O(n)</code> space.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>Which earlier indices are close enough to jump to position <code>i</code> but far enough to meet the minimum jump?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>You only need to know whether at least one reachable index lies in <code>[i - maxJump, i - minJump]</code>.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>Mark index zero reachable. For each next index, add the flag entering the range and subtract the one leaving it, ignoring negative indices. A zero character is reachable if the count is positive.</p>
</details>
