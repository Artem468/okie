# Okie

**Okie** — это сверхлегкая (Zero-Cost) C++20 библиотека для декларативной валидации данных. Она позволяет описывать правила проверки прямо в типах полей, гарантируя чистоту кода и высокую производительность

## Особенности
- 🚀 **Zero-overhead**: Благодаря `[[no_unique_address]]` правила не раздувают размер ваших структур.
- 🧩 **Гибкая логика**: Встроенные комбинаторы `And(...)` и `Or(...)` для построения сложных проверок.
- 🛠 **Compile-time safe**: Валидаторы проверяются компилятором и поддерживают `constexpr`.

## Пример использования

```cpp
#include <okie/okie.hpp>
#include <iostream>

using namespace okie;

struct User {
    // Валидация с логическим ИЛИ
    Valid<std::string, Or(is_email(), And(min_len<10>(), max_len<20>()))> email;
    
    // Простая проверка диапазона
    Valid<int, range<18, 99>()> age;
    
    // Проверка UUID
    Valid<std::string, is_uuid()> id;

    User(std::string e, int a, std::string i)
        : email(std::move(e)), age(a), id(std::move(i)) {}

    void print_status() const {
        if (email.is_ok()) {
            std::cout << "Email ok: " << *email << "\n";
        } else {
            // .errs() вернет вектор строк с ошибками
            std::cout << "Email errors: " << email.errs() << "\n";
        }
    }
};
```

## Логические операторы


| Оператор | Поведение | Ошибки |
| :--- | :--- | :--- |
| `And(R1, R2)` | Валидно, если **все** правила пройдены. | Возвращает первую встреченную ошибку. |
| `Or(R1, R2)` | Валидно, если **хотя бы одно** правило пройдено. | Если всё плохо, возвращает ошибку последнего правила. |

## Создание собственных правил

Правило — это простая структура-функтор. Важно, чтобы она была **агрегатом** (без приватных полей)

```cpp
template<size_t N>
struct MustStartWith {
    char prefix[N];

    constexpr std::optional<std::string_view> operator()(const std::string_view s) const {
        if (s.starts_with(std::string_view(prefix, N - 1))) return std::nullopt;
        return "Invalid prefix";
    }
};

// Использование:
Valid<std::string, MustStartWith{"ID_"}> my_id;
```

## Почему это Zero-Cost?

В отличие от стандартных подходов с хранением указателей на функции или `std::function`, **Okie** хранит правила как параметры шаблона (`NTTP`).
Размер структуры `User` с валидацией будет идентичен размеру структуры с обычными `std::string` и `int`.

## Требования
- C++20 или выше.
- Поддерживаемые компиляторы: GCC 10+, Clang 12+, MSVC 19.28+.

