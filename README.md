# ОС — лабораторная работа №2: процессы и каналы (вариант 21)

## Сборка

```bash
cmake -S . -B cmake-build-debug
cmake --build cmake-build-debug -j
```

Бинарники появятся в `cmake-build-debug/`: `parent` и `child`.

## Запуск

Запускать **из каталога сборки** 
```bash
cd cmake-build-debug
```

### Режим 1 — данные из файла

```bash
./parent <файл-нечётных> <файл-чётных> <входной-файл>
# пример:
./parent ../files/odd.txt ../files/even.txt ../files/input.txt
```

### Режим 2 — интерактивный

```bash
./parent
```

Первые две строки — имена выходных файлов, далее строки данных. Конец ввода — `Ctrl+D`.


## Проверка устойчивости 

```bash
yes "abcdefghij" | head -4000000 > /tmp/temp.txt
./parent ../files/odd.txt ../files/even.txt /tmp/temp.txt &
sleep 0.25
pkill -9 -x child
wait
```

## Трассировка системных вызовов

```bash
strace -f -y -e trace=pipe,pipe2,clone,dup2,execve,wait4 ./parent ../files/odd.txt ../files/even.txt ../files/input.txt 2>&1 \
  | grep -E 'pipe|pipe2|clone|dup2|execve|wait4'
```

## Отчёт

`report/ОС ЛР2 Чеботарь Иван.docx`
