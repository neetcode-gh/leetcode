<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(S log(S + 1))</code> expected time and <code>O(S)</code> space for S email occurrences, treating emails as fixed-size keys.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>Two identical names may refer to different people. What does a shared email prove?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>Treat emails as vertices. Within an account, connect its first email to all the others. Shared addresses connect accounts transitively.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>Traverse each unseen component once. Collect its unique addresses, sort them, and prepend the name associated with one of its emails. Include single-address accounts.</p>
</details>
