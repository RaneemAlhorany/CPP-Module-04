/*
# //! Abstract Class vs Concrete Class

## 1. Abstract Class

An Abstract Class is a class that contains at least one Pure Virtual Function that has not been implemented as required.

An Abstract Class cannot be instantiated directly.

```cpp
class Animal
{
public:
    virtual void makeSound() const = 0;
};
```

The following is invalid:

```cpp
Animal animal; // Compilation Error
```

However, pointers and references to an Abstract Class are allowed.

```cpp
Animal* animal = new Dog();
```

## 2. Concrete Class

A Concrete Class is a class that provides implementations for all inherited Pure Virtual Functions.

It can be instantiated normally.

```cpp
class Dog : public Animal
{
public:
    void makeSound() const;
};
```

Since `Dog` implements the inherited Pure Virtual Function, it becomes a Concrete Class.

The implementation can be written inside the header file or in a separate `.cpp` file.

## 3. A Derived Class Can Still Be Abstract

Inheriting from an Abstract Class does not automatically make the derived class concrete.

If the derived class does not implement all inherited Pure Virtual Functions, it remains abstract.

```cpp
class Animal
{
public:
    virtual void makeSound() const = 0;
    virtual void eat() const = 0;
};
```

```cpp
class Dog : public Animal
{
public:
    void makeSound() const;
};
```

`Dog` remains an Abstract Class because it has not implemented `eat()`.

## 4. Abstract Classes Across Multiple Inheritance Levels

A derived class can implement a missing Pure Virtual Function inherited from an earlier class.

```cpp
class Puppy : public Dog
{
public:
    void eat() const;
};
```

If `Dog` already implemented `makeSound()`, and `Puppy` implements `eat()`, then `Puppy` becomes a Concrete Class.

The implementation of inherited Pure Virtual Functions can happen at any level of the inheritance hierarchy.

## 5. Important Rules

- An Abstract Class cannot be instantiated directly.
- A Concrete Class can be instantiated.
- A class with at least one unimplemented inherited Pure Virtual Function remains abstract.
- A derived class must implement all inherited Pure Virtual Functions to become concrete.
- The implementation does not have to be inside the header file; it can be in a `.cpp` file.
- A derived class can inherit an implementation from an intermediate class.

## 6. Key Takeaways

**Abstract Class:** A class that still has at least one unimplemented Pure Virtual Function.

**Concrete Class:** A class that has implemented all inherited Pure Virtual Functions and can be instantiated.

**Golden Idea:**

A class becomes Concrete only when all Pure Virtual Function requirements inherited throughout its inheritance hierarchy have been fulfilled.

*/