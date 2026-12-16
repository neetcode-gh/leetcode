<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(D + n * L)</code> time and <code>O(D + n)</code> space with a trie, for total dictionary length D and maximum word length L.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>At a position in the string, what are your choices if the character can be left unused?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>Let <code>dp[i]</code> be the fewest extra characters in the suffix starting at <code>i</code>. Skipping the character costs <code>1 + dp[i + 1]</code>.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>Start with <code>dp[n] = 0</code> and work backward. Walk the trie from each index. Whenever a word ends at <code>j</code>, consider <code>dp[j + 1]</code> with no extra cost for the word.</p>
</details>
