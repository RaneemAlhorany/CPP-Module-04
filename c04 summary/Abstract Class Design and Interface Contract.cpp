/*
# //! Abstract Class Design and Interface Contract

## 1. What Is an Interface Contract?

An Interface Contract defines functions that derived classes are required to implement.

An Abstract Class can establish this contract using Pure Virtual Functions.

```cpp
class Animal
{
public:
    virtual void makeSound() const = 0;
};
```

This means that every derived class must provide an implementation of `makeSound()` to become a Concrete Class.

The base class defines the required behavior, while derived classes provide the actual implementation.

## 2. What vs How

One of the main design principles behind Abstract Classes is separating what must be done from how it is done.

**Base Class — What:**

Defines the required functionality.

```cpp
virtual void makeSound() const = 0;
```

**Derived Class — How:**

Defines the actual implementation.

```cpp
void Dog::makeSound() const
{
    std::cout << "Woof!" << std::endl;
}
```

```cpp
void Cat::makeSound() const
{
    std::cout << "Meow!" << std::endl;
}
```

The base class does not need to know the specific implementation of every derived class.

## 3. Shared Behavior and Different Implementations

Different derived classes can share the same function interface while implementing different behaviors.

For example:

- Dog produces a barking sound.
- Cat produces a meowing sound.
- Bird produces a chirping sound.
- Cow produces a mooing sound.

All these classes share the `makeSound()` function, but each provides its own implementation.

## 4. Why Is This Design Useful?

Without a shared interface, code may need separate function calls for every specific type.

With an Abstract Base Class, we can interact with different derived objects through a common interface.

```cpp
Animal* animals[2];

animals[0] = new Dog();
animals[1] = new Cat();

animals[0]->makeSound();
animals[1]->makeSound();
```

The same function call works for different object types.

Runtime Polymorphism selects the appropriate implementation according to the actual object type.

This makes the code easier to extend when new derived classes are introduced.

## 5. Important Rules

- An Abstract Class can define a common interface.
- Pure Virtual Functions establish implementation requirements.
- Derived classes provide their own implementations.
- Different derived classes can implement the same function differently.
- Runtime Polymorphism allows interaction through a shared base-class interface.
- Adding new derived classes does not require changing the shared interface when the existing contract is sufficient.

## 6. Key Takeaways

An Abstract Class defines common functionality requirements without specifying every implementation detail.

Derived classes fulfill those requirements according to their specific behavior.

**Golden Idea:**

Define what derived classes must do, but let each derived class decide how to do it.

*/