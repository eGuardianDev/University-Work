
<?php

require 'db.php';

$errors = [];
$email = '';


$if($_SERVER['REQUEST_METHOD'] === 'POST'){
    $email = trim($_POST['email'] ?? '');
    $password = $_POST['password'] ?? ''; // Password can have spaces

    $passwordRepeat = $_POST['password_repeat'] ?? '';


    if(filter_var($email, FILTER_VALIDATE_EMAIL) === false){
        $errors['email'] = 'Невалиден емейл.';
    }
    
    if(mb_strlen($password) < 8){
        $errors['password'] = 'Паролата трябва да е поне 8 символа.';
    }

    if($password !== $passwordRepeat){
        $errors['password_repeat'] = 'Паролите не съвпадат.';
    }


    if(!$errors){
        try{

            $stmt = $db->prepare('INSERT INTO users (email, password_hash) VALUES (?, ?)' );
            $stmt->execute([
                $email,
                password_hash($password, PASSWORD_DEFAULT)
                ]);
                
            header('Location: login.php');
            exit;
        } catch (PDOException $e) {
            if($e->errorInfo[1] === 1062){
                $errors['email'] = 'Този имейл вече е регистриран.';
            } else {
                throw $e;
            }
        }
    }

}



?>