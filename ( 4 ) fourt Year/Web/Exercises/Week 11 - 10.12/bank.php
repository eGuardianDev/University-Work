
<?php

session_start();


if(empty($_SESSION['carf_token'])){
    $_SESSION['carf_token'] = bin2hex(random_bytes(32));
}

?>

<form method="POST">
    <input type="hidden" name="csrf_token" value="<?= $_SESSION['carf_token']; ?>">
    <label for="to">To:</label>
    <input type="text" id="to" name="to" required>
    <br>
    <label for="amount">Amount:</label>
    <input type="number" id="amount" name="amount" required>
    <br>
    <button type="submit">Transfer</button>
</form>

<?php
if(!hash_equals($_SESSION['carf_token'] ?? '', $_POST['csrf_token'] ?? '')){
    http_response_code(403);
    exit('Невалидна заявка.');    
    
}