<?php
require 'db.php';

$count = $db->query('SELECT COUNT(*) FROM electives')->fetchColumn();

$electives = $db->query('SELECT * FROM electives ORDER BY title')->fetchAll();

echo $electives

?>