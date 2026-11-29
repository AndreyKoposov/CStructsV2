# CStructsV2

Коллекция обобщённых структур данных на C: вектор, список, хеш-таблица и B-дерево. Все структуры работают с произвольными типами через `void*` + размер элемента + компаратор, не требуют внешних зависимостей и собираются как статическая библиотека.

## Содержание

- [Состав библиотеки](#состав-библиотеки)
- [Требования](#требования)
- [Сборка](#сборка)
- [Подключение к проекту](#подключение-к-проекту)
- [Настройка VS Code](#настройка-vs-code)

---

## Состав библиотеки

| Структура | Заголовок | Назначение |
|---|---|---|
| `Vector` | `structs/vector.h` | Динамический массив с резервированием вместимости |
| `List` | `structs/list.h` | Односвязный список с доступом по индексу |
| `HashMap` | `structs/hashmap.h` | Хеш-таблица «ключ → значение» |
| `BTree` | `structs/btree.h` | B-дерево (упорядоченное множество) |

Общие утилиты:

- `utils/comparators.h` — компараторы (`comparator_int`, `comparator_str`, ...);
- `utils/hashs.h` — хеш-функции (`hash_int`, `hash_str`, ...).

Все структуры владеют копиями данных: при вставке элемент **копируется** (`memcpy` размером `el_size`/`val_size`), а при уничтожении структуры освобождается. Указатели, переданные в `*push*`/`*put*`/`*ins`, остаются во владении вызывающего.

---

## Требования

- Компилятор C11 или новее (`gcc`, `clang`);
- `make`;
- Для отладки: `gdb`, `valgrind`;
- Опционально: VS Code с расширением **C/C++** (ms-vscode.cpptools).

---

## Сборка

### Через Makefile

```bash
make            # собрать libcstructs.a в build/
make clean      # удалить артефакты
make test       # собрать и запустить тесты
```

Ожидаемый результат — `build/libcstructs.a` и каталог `include/` (или `structs/`, `utils/` — в зависимости от раскладки).

### Вручную (без Makefile)

```bash
mkdir -p build
gcc -std=c11 -Wall -Wextra -Wpedantic -O2 -g \
    -I. \
    -c structs/vector.c structs/list.c structs/hashmap.c structs/btree.c \
       utils/comparators.c utils/hashs.c
ar rcs build/libcstructs.a *.o
rm -f *.o
```

Ключевые флаги:

| Флаг | Зачем |
|---|---|
| `-std=c11` | Стандарт, на который рассчитан код |
| `-Wall -Wextra -Wpedantic` | Максимум предупреждений — код чувствителен к типам (`void*`, размеры) |
| `-g` | Отладочная информация (нужна для `valgrind --track-origins`, gdb, VS Code) |
| `-O2` | Обычная оптимизация; для отладки используйте `-O0` |
| `-I.` | Чтобы `#include "structs/vector.h"` находился |
| `-fsanitize=address,undefined` | **Настоятельно рекомендуется** при разработке (см. ниже) |

---

## Подключение к проекту

### Вариант 1: статическая библиотека (рекомендуется)

```bash
# 1. Установка (по умолчанию устанавливается в ~/.local. Для изменения директории установки используйте переменную PREFIX)
make install PREFIX=/your/installation/path

# 2. В своём проекте
gcc vector_test.c
    -I$HOME/.local/include
    -I$HOME/.local/include/cstructsv2
    -L$HOME/.local/lib/cstructsv2
    -lcstructs -o app
```

В коде:

```c
#include "cstructsv2/structs/vector.h"
#include "cstructsv2/structs/list.h"
#include "cstructsv2/structs/hashmap.h"
#include "cstructsv2/structs/btree.h"
#include "cstructsv2/utils/comparators.h"
#include "cstructsv2/utils/hashs.h"
```

### Вариант 2: исходники напрямую

Если не хотите возиться с `.a`, просто добавьте все `.c` в сборку:

```bash
gcc -std=c11 -g -O2 -I/path/to/CStructsV2 \
    main.c \
    /path/to/CStructsV2/structs/*.c \
    /path/to/CStructsV2/utils/*.c \
    -o app
```

## Настройка VS Code

### 1. Установите расширения

**C/C++** (`ms-vscode.cpptools`) — IntelliSense, отладка;

### 2. `c_cpp_properties.json`

`Ctrl+Shift+P` → **C/C++: Edit Configurations (JSON)**:

```json
{
  "configurations": [
    {
      "name": "Linux",
      "includePath": [
        "${workspaceFolder}/**",
        "${env:HOME}/.local/include/**"
      ],
      "compilerPath": "/usr/bin/gcc",
      "cStandard": "c11",
      "intelliSenseMode": "linux-gcc-x64"
    }
  ],
  "version": 4
}
```
