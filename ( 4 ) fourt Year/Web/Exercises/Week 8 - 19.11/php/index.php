<!DOCTYPE html>
<html lang="bg">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Document</title>
</head>
<body>
    
    <form>
        <label for='name'>Име</label>
        <input id='name' name='name'>
        <button type="submit"> Поздрави</button>
    </form>
    <?php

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
    ?>
</body>
</html>