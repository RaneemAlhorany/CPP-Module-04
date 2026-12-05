//!  Overriding vs Name Hiding

/*

## 1. Introduction

    In C++, a derived class can define a function with 
    the same name as a function in its base class. 
    However, the behavior depends on whether the 
    base-class function is declared `virtual`.

## 2. Function Overriding

    **Overriding** occurs when a derived class provides 
    its own implementation of a `virtual` function 
    inherited from its base class, 
    using a matching function signature.

### Example

    ```cpp
    class Animal
    {
    public:
        virtual void makeSound() const;
    };

    class Cat : public Animal
    {
    public:
        void makeSound() const;
    };
    ```

### Behavior

    ```cpp
    Animal* animal = new Cat();
    animal->makeSound(); // Calls Cat::makeSound()
    ```

    - `makeSound()` is declared `virtual` in `Animal`.
    - `Cat` provides its own implementation.
    - C++ uses **dynamic binding** to select the function based 
        on the actual object's type.

    **Key idea:** 
        Overriding enables runtime polymorphism 
        through base-class pointers and references.

## 3. Name Hiding

    **Name hiding** 
        occurs when a derived class declares a function 
        with the same name as a base-class function that 
        is not `virtual`.

### Example

    ```cpp
    class Animal
    {
    public:
        void makeSound() const;
    };

    class Cat : public Animal
    {
    public:
        void makeSound() const;
    };
    ```

### Behavior

    ```cpp
    Animal* animal = new Cat();
    animal->makeSound(); // Calls Animal::makeSound()

    Cat cat;
    cat.makeSound();     // Calls Cat::makeSound()
    ```

- `Animal::makeSound()` is not `virtual`.
- `Cat` declares a function with the same name and signature.
- The derived-class function hides the base-class function 
    during name lookup through `Cat`.
- A call through `Animal*` uses **static binding**, 
    so it calls `Animal::makeSound()`.

**Key idea:** 
    Defining a function with the same name does not, by 
    itself, enable runtime polymorphism.

## 4. Main Differences

| Feature                                  | Overriding                                         | Name Hiding |
|---                                       |---                                                 |---|
| Base function                            | Must be `virtual`                                  | Does not need to be `virtual` |
| Derived function                         | Provides an implementation of the virtual function | Declares a function with the same name |
| Binding through a base pointer           | Dynamic binding                                    | Static binding |
| Actual object's type determines the call | Yes                                                | No |
| Runtime polymorphism                     | Supported                                          | Not through that non-virtual function |

## 5. Common Mistake

    Do not assume that defining a function with the 
    same name in a derived class automatically means 
    overriding.

    The critical distinction is whether the base-class 
    function is `virtual`.

    In C++98, `override` is not a supported keyword, so 
    the programmer must ensure that the function signature 
    matches the virtual function being overridden.

## 6. Key Takeaways

$ **Overriding:** 
    A derived class replaces the implementation of an 
    inherited virtual function.
$ **Name hiding:** 
    A derived class declares a function with the same 
    name, but the base function is non-virtual.
% **`virtual` enables dynamic dispatch**, 
    allowing a call through a base pointer or reference 
    to reach the derived implementation.
% Without `virtual`, 
    a same-named derived function does not provide 
    runtime polymorphism through the base-class interface.
*/