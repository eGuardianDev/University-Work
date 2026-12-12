<?php


session_set_cookie_params([
    'httponly' => true,
    'samesite' => 'Lax',
    'secure' => true,
]);

session_start();