# C++ Module 05

Repetition and exceptions in C++98.

This module focuses on building a small bureaucratic system with validation,
exception handling, inheritance, abstract classes, and polymorphism.

## Module Goals

- Work with custom exceptions and range validation.
- Practice orthodox canonical form where required.
- Use inheritance and abstract interfaces to model forms.
- Implement execution logic through virtual dispatch.
- Keep the code compatible with `-std=c++98`.

## General Rules

- Compile with `c++` using `-Wall -Wextra -Werror`.
- The code must still compile with `-std=c++98`.
- Do not use external libraries.
- Do not use `printf()`, `alloc()`, or `free()`.
- Do not use `using namespace` unless explicitly allowed.
- Keep headers self-contained and protected by include guards.

## Repository Layout

Each exercise lives in its own directory and has its own `Makefile`.

## Exercises

### ex00: Mommy, when I grow up, I want to be a bureaucrat!

Implement `Bureaucrat` with:

- a constant name,
- a grade in the range `1..150`,
- grade increment/decrement operations,
- custom exceptions for invalid grades,
- stream insertion output in the required format.

**Directory:** `ex00/`

**Files to Submit:**

- `ex00/Bureaucrat.cpp`
- `ex00/Bureaucrat.hpp`
- `ex00/main.cpp`
- `ex00/Makefile`

### ex01: Form up, maggots!

Add a `Form` class with signing rules and integrate it with `Bureaucrat`.
The bureaucrat must be able to attempt signing a form and report success or
failure.

**Directory:** `ex01/`

**Files to Submit:**

- `ex01/Bureaucrat.cpp`
- `ex01/Bureaucrat.hpp`
- `ex01/Form.cpp`
- `ex01/Form.hpp`
- `ex01/main.cpp`
- `ex01/Makefile`

### ex02: No, you need form 28B, not 28C...

Rename the base form to `AForm` and make it abstract. Add three concrete forms:

- `ShrubberyCreationForm`
- `RobotomyRequestForm`
- `PresidentialPardonForm`

Each form defines its own sign and execution grades and performs its own action.
`Bureaucrat` must also be able to execute forms.

**Directory:** `ex02/`

**Files to Submit:**

- `ex02/AForm.cpp`
- `ex02/AForm.hpp`
- `ex02/Bureaucrat.cpp`
- `ex02/Bureaucrat.hpp`
- `ex02/PresidentialPardonForm.cpp`
- `ex02/PresidentialPardonForm.hpp`
- `ex02/RobotomyRequestForm.cpp`
- `ex02/RobotomyRequestForm.hpp`
- `ex02/ShrubberyCreationForm.cpp`
- `ex02/ShrubberyCreationForm.hpp`
- `ex02/main.cpp`
- `ex02/Makefile`

### ex03: At least this beats coffee-making

Introduce `Intern`, whose job is to create forms by name and return a pointer to
the corresponding `AForm` instance. The implementation should stay clean and
avoid long chains of conditionals.

**Directory:** `ex03/`

**Files to Submit:**

- `ex03/AForm.cpp`
- `ex03/AForm.hpp`
- `ex03/Bureaucrat.cpp`
- `ex03/Bureaucrat.hpp`
- `ex03/Intern.cpp`
- `ex03/Intern.hpp`
- `ex03/PresidentialPardonForm.cpp`
- `ex03/PresidentialPardonForm.hpp`
- `ex03/RobotomyRequestForm.cpp`
- `ex03/RobotomyRequestForm.hpp`
- `ex03/ShrubberyCreationForm.cpp`
- `ex03/ShrubberyCreationForm.hpp`
- `ex03/main.cpp`
- `ex03/Makefile`

## Practical Notes

- Run `make` inside the exercise directory you want to test.
- Clean generated objects with `make clean`.
- Remove all build artifacts with `make fclean`.
- Rebuild from scratch with `make re`.
- Submit only the files listed for each exercise.

## Suggested Validation

Each exercise should be tested with cases that cover:

- valid and invalid grades,
- boundary values `1` and `150`,
- signing and execution failures,
- polymorphic behavior for forms,
- unknown form names in `Intern::makeForm()`.
