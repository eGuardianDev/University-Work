# php - Intro

## Допълване на елементи
```php
include 'header.php'
```

```php
require 'db.php
```


## Example

```php
$name = $_GET['name'] ?? '';
if($name !== ''){
    echo '<p> Здравей '. htmlspecialchars($name) . '!</p>';
}
```

`htmlspecialchars` - избягване на html елементи


## Class
```php
class Person{
    public $name;

    public function __construct($name){
        $this->name = $name;
    }

    public function greet(){
        return 'Hello ' . $this->name;
    }
}

$ivan = new Person('Иван');
echo $ivan->greet();
```

## special functions
```php
// $date = getdate(); // -- array with a lot of data
$date = date('d.m.Y'); // -- specific data
```

```php
$array = array(...);
count($array); // size
```

```php
date('d-m-Y');
```

```php
if(isset($kasmeti[$category])){
    ...
}
```



# db


htmlspecialchars - дори за данни от базата данни


## PHP

```php
<?php foreach ($electives as $elective); ?>
 <li> ... </li>
<?php endforeach>
```



### protection against injection
```php

$stmt = $db->prepare('SELECT * FROM electives WHERE title = ?');
$stmt->execute([$_GET['title']]);
$rows = $stmt->fetchAll();
echo $rows;



```