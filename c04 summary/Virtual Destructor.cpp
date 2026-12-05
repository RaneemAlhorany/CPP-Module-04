//! Virtual Destructor
/*
## 1. Definition
    A **virtual destructor** : 
        ensures that the correct destructor chain 
        is executed when a derived object is deleted 
        through a base-class pointer.

## 2. Why Is It Needed?
    Without a virtual destructor, deleting a 
    derived object through a base-class pointer leads 
    to undefined behavior.

    Consider:

    ```cpp
        Animal* animal = new Cat();
        delete animal;
    ```

    If `Animal` has a virtual destructor, 
    the destructors are called in this order:
        1. `Cat::~Cat()`
        2. `Animal::~Animal()`

    This ensures that the derived object's destruction 
    is handled correctly.

## 3. Declaration

    ```cpp
        class Animal
        {
        public:
            virtual ~Animal();
        };
    ```

    When the base-class destructor is virtual, 
    derived-class destructors remain virtual automatically.
    They do not need to repeat the `virtual` keyword.

## 4. Without a Virtual Destructor

    Deleting a derived object through a base-class 
    pointer when the base destructor is non-virtual 
    causes **undefined behavior** in C++.

## 5. Mental Model

    Construction proceeds from the base class to the 
    derived class. 
    Destruction proceeds in the reverse order: 
        derived class first, then base class.

## Key Takeaway

    **If a base class is intended to be used 
    polymorphically and derived objects may be 
    deleted through base-class pointers, 
    give it a virtual destructor.**
*/
