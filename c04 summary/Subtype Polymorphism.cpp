//! Subtype Polymorphism and Virtual Functions
/*
## 1. Definition
    **Subtype Polymorphism** 
        allows us to work with different 
        derived-class objects through a common 
        base-class pointer or reference while 
        preserving each object's specific behavior.

## 2. The `virtual` Keyword

    A virtual member function 
        allows C++ to select the function 
        implementation according to the object's 
        actual type at runtime when called through 
        a base-class pointer or reference.

    cpp
        class Animal
        {
        public:
            virtual void makeSound() const;
        };
```

## 3. Example

    ```cpp
    Animal* dog = new Dog();
    Animal* cat = new Cat();

    dog->makeSound(); // Calls Dog::makeSound()
    cat->makeSound(); // Calls Cat::makeSound()
    ```

    Because `makeSound()` is virtual, each object uses 
        its derived-class implementation.

## 4. Without `virtual`

    If `Animal::makeSound()` is not virtual, 
        calling it through an `Animal*` 
        invokes `Animal::makeSound()`, 
    even when the pointer refers to a `Dog` or `Cat`.

## 5. Important Distinction

    - **Function Overriding:** 
        A derived class provides its own implementation 
        of an inherited virtual function.
    - **Dynamic Binding:** 
        The implementation is selected at runtime 
        according to the actual object type.
    - **`virtual`:** 
        Enables this runtime dispatch for the 
        member function.

## 6. Mental Model

    The base-class pointer provides a common way 
    to access different objects; 
    the virtual function selects the appropriate 
    behavior for each object.

## Key Takeaway

    **One base-class interface, 
        multiple derived-class behaviors.**
*/