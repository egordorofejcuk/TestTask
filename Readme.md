# Тестовое задание для стажёра на позицию разработчик С++

Проект консольного приложения клиента и сервера для передачи и приёма файлов по сети. Он включает в себя: 2 динамические библиотеки ./libs/fileSystem и ./libs/screenPrinter, клиентскую часть ./client и серверную ./server.

## 1. Описание структуры программы
### libs/fileSystem
+   fileSystem - интерфейсы для работы с файлами
+   readFile - класс для чтения файлов
+   writeFile - класс для записи в файлы
### libs/screenPrinter
+ screenPrinter - функция печаи прогресса
### client
+    lateBinding - подключение screenPrinter
+    myClient - основной класс клиента
+    myConnection - класс для взаимодействия с сервером
+    myParser - обработчик введённых даных
+    mySignal - обработчик сигналов
### server
+    myServer - многопоточный сервер
+    clientThread - отдельный поток для подключения
+    mySignal - обработчик сигнала

## 2. Сборка проекта
+ **Сборка сервера:**
    cmake -S server -B server/build
    cmake --build server/build --config Release
+ **Сборка клиента:**
    cmake -S client -B client/build
    cmake --build client/build --config Release

## 3. Запуск проекта
+ Передача файла testClient.txt от клиента к серверу  
    **Запуск сервера на порту 4040:** ./server_app -p 4040  
    **Передаём серверу файл:** ./client_app -p 4040 -src ./client/testClient.txt -dst 127.0.0.1:./server/testClient.txt  
+ Переедача файла testServer.txt от сервера к клиенту  
    **Запуск сервера на порту 8080:** ./server_app  
    **Получаем серверу файл по 10 байт:** ./client_app -chunk 10 -src 127.0.0.1:./server/testServer.txt -dst ./client/testServer.txt  
    