//! Polymorphism, Virtual Functions & Virtual Destructors

/*
## 1. Introduction

    In C++, inheritance allows a derived class to 
    inherit members from a base class. 
    However, inheritance alone does not provide 
    runtime polymorphism.

    To understand polymorphism, 
    we must distinguish between:

    ~ Function Overriding: 
        Providing a derived-class implementation of 
        an inherited virtual function.
    ~ Virtual Functions: 
        Enabling runtime selection of the appropriate 
        function implementation.
    ~ Dynamic Binding:
        Selecting the function implementation at 
        runtime based on the actual object type.
    ~ Virtual Destructors:
         Ensuring correct destruction when deleting 
         derived objects through base-class pointers.

    These concepts work together but serve different 
    purposes.

---

## 2. Function Overriding

### Definition

    Function overriding occurs when a derived class 
    provides its own implementation of a virtual member 
    function declared in its base class.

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

    Here, `Cat::makeSound()` 
        overrides `Animal::makeSound()`.

    The derived class provides a specialized 
    implementation while preserving the common 
    function interface defined by the base class.

### Important Distinction

    Declaring a function with the same name and 
    signature in a derived class does not, by itself, 
    enable runtime polymorphism.

    The base-class function must be virtual for calls 
    through a base-class pointer or reference to 
    use dynamic dispatch.

---

## 3. The `virtual` Keyword

### Definition

    The `virtual` keyword declares a member function 
    as virtual, allowing C++ to select the appropriate 
    overridden implementation at runtime when the 
    function is called through a base-class pointer 
    or reference.

### Example

    ```cpp
    class Animal
    {
    public:
        virtual void makeSound() const;
    };
    ```

    The `virtual` keyword tells C++ that calls to 
    this function can use runtime polymorphism.

### Example with a Derived Object

    ```cpp
    Animal* animal = new Cat();

    animal->makeSound();

    delete animal;
    ```

    Assuming `Cat` overrides `makeSound()` 
    and `Animal::makeSound()` is virtual:

    - The pointer's static type is `Animal*`.
    - The object's dynamic type is `Cat`.
    - `Cat::makeSound()` is called.

    Only the selected function implementation executes. 
    The base-class implementation does not execute 
    automatically.

    If the derived implementation explicitly calls 
    `Animal::makeSound()`, 
    then the base implementation can execute as part 
    of that call.

---

## 4. Static Type vs. Dynamic Type

    These terms explain why virtual functions are useful.

    $ Static Type

        The type declared for a variable, pointer, 
        or reference.
            ```cpp
            Animal* animal;
            ```
        The static type of `animal` is `Animal*`.

    $ Dynamic Type

        The actual type of the object to which a 
        pointer or reference refers at runtime.

        ```cpp
        Animal* animal = new Cat();
        ```

        The dynamic type of the pointed-to object is `Cat`.

### Why Does This Matter?

    With a virtual function, C++ selects the appropriate 
    implementation based on the dynamic type.

    Without a virtual function, a call through a 
    base-class pointer or reference is resolved 
    using the static type for that function call.

---

## 5. Subtype Polymorphism

### Definition

    Subtype polymorphism allows different 
    derived-class objects to be accessed through a 
    common base-class pointer or reference while 
    retaining their specialized behavior.

### Example

    ```cpp
    Animal* animals[2];

    animals[0] = new Dog();
    animals[1] = new Cat();

    for (int i = 0; i < 2; i++)
        animals[i]->makeSound();
    ```

    Assuming `Animal::makeSound()` is virtual:

        - The first call executes `Dog::makeSound()`.
        - The second call executes `Cat::makeSound()`.

### Why Is This Useful?

    Without subtype polymorphism, code may need 
    separate handling for each derived type.

    With it, one common interface can work with many 
    different derived objects. 
    Each object supplies its own behavior through 
    overriding.

### Mental Model

    **One common interface, multiple specialized 
    behaviors.**

    The base class defines what can be called; 
    the derived classes define how the behavior is 
    specialized.

---

## 6. What Happens Without `virtual`?

    Consider the `WrongAnimal` and `WrongCat` classes 
    from this exercise.

    ```cpp
        class WrongAnimal
        {
        public:
            void makeSound() const;
        };

        class WrongCat : public WrongAnimal
        {
        public:
            void makeSound() const;
        };
    ```

Now consider:

    ```cpp
    WrongAnimal* animal = new WrongCat();

    animal->makeSound();

    delete animal;
    ```

    Because `WrongAnimal::makeSound()` is not virtual, 
    the call through `WrongAnimal*` invokes 
    `WrongAnimal::makeSound()`, 
    not `WrongCat::makeSound()`.

    The derived class has a function with the same name 
    and signature, but the call through the base pointer 
    does not use dynamic dispatch.

### Direct Call vs. Base-Pointer Call

    ```cpp
        WrongCat cat;
        cat.makeSound();
    ```

This direct call invokes `WrongCat::makeSound()`.

However:

    ```cpp
    WrongAnimal* animal = new WrongCat();
    animal->makeSound();
    ```
        
    This call invokes `WrongAnimal::makeSound()` 
    because the base function is non-virtual.

### Important Terminology

    In strict C++ terminology, overriding applies to 
    virtual functions. 
    
    A same-signature function in a derived class does not
    override a non-virtual base function; 
    it hides the base function for relevant name-lookup 
    situations.

    This is the distinction demonstrated by `WrongAnimal`
    and `WrongCat`.

---

## 7. Virtual Destructor

### Definition

    A virtual destructor allows the correct 
    destructor chain to execute when a derived 
    object is deleted through a base-class pointer.

### Example

    ```cpp
    class Animal
    {
    public:
        virtual ~Animal();
    };

    class Cat : public Animal
    {
    public:
        ~Cat();
    };
    ```

Now consider:

    ```cpp
    Animal* animal = new Cat();

    delete animal;
    ```

The destructor calls occur in this order:

1. `Cat::~Cat()`
2. `Animal::~Animal()`

The derived part is destroyed first, followed by 
the base part.

### Why Is It Necessary?

    A base-class pointer can refer to a derived-class 
    object:

    ```cpp
    Animal* animal = new Cat();
    ```

    If the base destructor is virtual, deleting the 
    object through this pointer correctly invokes 
    the derived destructor and then the base destructor.

    If the base destructor is non-virtual, 
    deleting a derived object through a base-class 
    pointer causes undefined behavior in C++.

### Does Every Derived Destructor Need `virtual`?

    No. Once the base destructor is virtual, 
    the destructors in derived classes are virtual 
    automatically.

For example:

    ```cpp
    class Animal
    {
    public:
        virtual ~Animal();
    };

    class Dog : public Animal
    {
    public:
        ~Dog();
    };
    ```

    Writing `virtual` again in `Dog` is unnecessary, 
    although it is permitted.

### Mental Model

    Construction proceeds from the base class to the 
    derived class. 
    Destruction proceeds in the reverse order: 
        derived class first, then base class.

---

## 8. Function Virtuality vs. Destructor Virtuality

Although both use the `virtual` keyword, they solve different problems.

| Feature         | Virtual Member Function                           | Virtual Destructor |
|---              |---                                                |---|
| Primary purpose | Select the appropriate behavior at runtime        | Ensure correct destruction through a base pointer |
| Example         | `virtual void makeSound() const;`                 | `virtual ~Animal();` |
| What it affects | Which function implementation is called           | Which destructors execute during deletion |
| Typical use     | Calling derived behavior through a base interface | Deleting polymorphic objects through base pointers |

A class may need both because it supports polymorphic
behavior and polymorphic deletion.

---

## 9. Applying the Concepts to CPP04

### `Animal`, `Dog`, and `Cat`

- `Animal::makeSound()` is virtual.
- `Dog` and `Cat` provide specialized implementations.
- Calls through `Animal*` use the actual object's type.
- `Animal::~Animal()` is virtual so derived objects can be deleted safely through `Animal*`.

### `WrongAnimal` and `WrongCat`

- `WrongAnimal::makeSound()` is not virtual.
- `WrongCat` defines a same-signature function, but it does not override a virtual base function.
- Calls through `WrongAnimal*` invoke `WrongAnimal::makeSound()`.
- `WrongAnimal` also has a non-virtual destructor, so deleting a `WrongCat` through `WrongAnimal*` causes undefined behavior.

The `WrongAnimal` classes intentionally demonstrate what happens when virtual functions and virtual destructors are omitted.

---

## 10. Common Mistakes

1. **Assuming inheritance automatically enables polymorphism.**  
   Inheritance alone does not make non-virtual functions dynamically dispatched.

2. **Assuming both base and derived implementations execute.**  
   A virtual call selects one implementation. 
   The base implementation executes only if explicitly called.

3. **Confusing the static type with the dynamic type.**  
   The pointer may be `Animal*`, while the object is actually a `Cat`.

4. **Assuming a same-signature function always overrides.**  
   In strict C++ terminology, overriding requires a virtual base-class function.

5. **Forgetting a virtual destructor in a polymorphic base class.**  
   Deleting a derived object through a base pointer requires a virtual base destructor 
   for defined behavior.

6. **Assuming a derived destructor must repeat `virtual`.**  
   Virtuality is inherited by derived destructors.

---

## 11. Key Takeaways

- Inheritance establishes a base-derived relationship.
- Overriding provides a specialized implementation of a virtual function.
- `virtual` enables dynamic dispatch through base-class pointers and references.
- Subtype polymorphism lets one base interface work with different derived objects.
- A virtual destructor ensures correct destruction through a base-class pointer.
- Function virtuality and destructor virtuality serve different purposes.

    **Golden Idea:** 
    Use virtual functions when the behavior should 
    depend on the actual object type, and use a 
    virtual destructor when derived objects may be 
    deleted through a base-class pointer.
*/

