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
        <input id='name' name='name'></input>
        <label for='category'> Категория </label>
        <select name='category' id='category'>
            <option value='учене'>Учене</option>
            <option value='пари'>Пари</option>
            <option value='успех'>Успех</option>
        </select>
        <button type='submit'>Късмет</button>
    </form>

    <?php
        $name = $_GET['name'] ?? '';
        $category = $_GET['category'] ?? '';
        // $luck = array('Здраве', 'Любов', 'Успех', 'Стипендия', 'Взет изпит', 'Намаление в магазина', 'Топла вода', 'Спокойствие');
        $luck = array('учене'=>array('Шест на изпит', 'Лесна домашна', 'Научено задно салто'),
        'пари'=>array('Спечелено тото', 'Стипендия', 'Намерени 5 евро'),
        'успех'=>array('Повишен Win-Rate във всяко MMO', 'Повишен в работата', 'Успех в следващия разговор'));
        // $date = getdate();
        $date = date('d.m.Y');
        if($name !== ''){
            $index = rand(0,count($luck[$category])-1);
            // echo '<b>' . htmlspecialchars($name) . '</b>, днес '. $date['mday']. '-' . $date['mon'] . '-'. $date['year'] .  ' имаш късмета <b>' . $luck[$index] . '</b>'; 
            echo '<b>' . htmlspecialchars($name) . '</b>, днес '. $date .  ' имаш късмета <b>' . $luck[$category][$index] . '</b>'; 
        }
    ?>
</body>
</html>