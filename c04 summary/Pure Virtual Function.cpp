/*
# //! Pure Virtual Function

## 1. What is a Pure Virtual Function?

A Pure Virtual Function is a virtual function declared in a base class using `= 0`.

It defines a function that derived classes are expected to implement.

Unlike an ordinary virtual function, a Pure Virtual Function makes its containing class abstract.

```cpp
class Animal
{
public:
    virtual void makeSound() const = 0;
};
```

Here:
- `virtual` enables runtime polymorphism.
- `= 0` declares the function as Pure Virtual.
- The derived classes must provide an implementation to become instantiable.

## 2. Ordinary Virtual Function vs Pure Virtual Function

### Ordinary Virtual Function

```cpp
class Animal
{
public:
    virtual void makeSound() const;
};
```

An ordinary virtual function can have an implementation in the base class.

Derived classes can override it, but they are not required to do so.

### Pure Virtual Function

```cpp
class Animal
{
public:
    virtual void makeSound() const = 0;
};
```

A Pure Virtual Function makes the base class abstract.

A derived class must override it to become a concrete class.

## 3. Why Do We Use Pure Virtual Functions?

Sometimes, a base class represents a general concept rather than a complete object.

For example, `Animal` represents a general animal, but we do not want to create a generic Animal object.

Instead, we want specific derived classes such as `Dog` and `Cat` to provide their own implementations.

```cpp
class Animal
{
public:
    virtual void makeSound() const = 0;
};
```

```cpp
class Dog : public Animal
{
public:
    void makeSound() const
    {
        std::cout << "Woof!" << std::endl;
    }
};
```

```cpp
class Cat : public Animal
{
public:
    void makeSound() const
    {
        std::cout << "Meow!" << std::endl;
    }
};
```

The base class establishes what must be implemented, while the derived classes define how it works.

## 4. Pure Virtual Functions and Polymorphism

Pure Virtual Functions work with runtime polymorphism.

```cpp
Animal* animal = new Dog();

animal->makeSound();

delete animal;
```

Although the pointer has the static type `Animal*`, the actual object is a `Dog`.

Therefore, the overridden `Dog::makeSound()` is called.

**Important:**

An abstract class cannot be instantiated directly, but pointers and references to it are allowed.

## 5. Can a Pure Virtual Function Have a Definition?

Yes.

A Pure Virtual Function can still have a definition outside the class.

```cpp
class Animal
{
public:
    virtual void makeSound() const = 0;
};
```

```cpp
void Animal::makeSound() const
{
    std::cout << "Some generic animal sound" << std::endl;
}
```

Even with this definition, `Animal` remains an abstract class.

The existence of a function definition does not remove its Pure Virtual status.

## 6. Common Mistakes

### Mistake 1: Thinking `= 0` means the function has no possible implementation.

A Pure Virtual Function can have an implementation outside the class.

### Mistake 2: Thinking abstract classes cannot be used through pointers.

This is valid:

```cpp
Animal* animal = new Dog();
```

### Mistake 3: Thinking `virtual` alone makes a class abstract.

This does not make the class abstract:

```cpp
virtual void makeSound() const;
```

The `= 0` is what makes the function Pure Virtual.

## 7. Key Takeaways

- A Pure Virtual Function is declared using `= 0`.
- It makes the containing class abstract.
- Derived classes must override inherited Pure Virtual Functions to become instantiable.
- Abstract classes cannot be instantiated directly.
- Pointers and references to abstract classes are allowed.
- Pure Virtual Functions support runtime polymorphism.
- A Pure Virtual Function can still have an external definition.

**Golden Idea:**

A Pure Virtual Function establishes a requirement that derived classes must fulfill, rather than providing an ordinary default implementation.

*/