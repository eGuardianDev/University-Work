<?php

session_start();
require 'db.php';

$error = '';

if($_SERVER['REQUEST_METHOD'] === 'POST') {

    $email = trim($_POST['email'] ?? '');
    $password = $_POST['password'] ?? ''; // Password can have spaces

    $stmt = $db->prepare('SELECT * FROM users WHERE email = ?');
    $stmt->execute([$email]);

    $user = $stmt->fetch();

    if($user && password_verify($password, $user['password_hash'])){
        session_regenerate_id();

        $_SESSION['user_id'] = $user['id'];
        header('Location: home.php');
        exit;
    }
    $error = 'Невалиден имейл или парола.';
}
    
?>