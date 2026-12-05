//! Deep Copy vs Shallow Copy

/*
## 1. Introduction

    In C++, copying an object that contains a pointer
    requires special attention.

    A pointer stores a memory address, not the actual
    object or data located at that address.

    When an object containing a pointer is copied,
    we must understand whether we are copying:

    - The pointer address.
    - The actual resource and its contents.

    This leads to two different concepts:

    - Shallow Copy
    - Deep Copy

    These concepts are especially important when
    working with dynamically allocated memory.

## 2. Understanding the Concept Through a Game

    Imagine a game where each character has an inventory bag.

    Dog1 has a bag containing 100 idea slots.

    Dog2 is created as a copy of Dog1.

    We have two possible scenarios:

    1. Dog2 receives the address of Dog1's existing bag.
    2. Dog2 receives a completely new bag containing
       copies of all the ideas from Dog1's bag.

    These scenarios represent Shallow Copy and Deep Copy.

### Example

    Dog1:
        Bag A
        +----------------------+
        | 0: Chase a cat       |
        | 1: Eat food          |
        | 2: Sleep             |
        | ...                  |
        | 99: Play             |
        +----------------------+

    When Dog2 is created, we must decide whether
    it shares Bag A or receives its own Bag B.

## 3. Shallow Copy

    Shallow Copy occurs when an object is copied
    by copying the pointer address instead of
    creating a new independent resource.

### Example

    class Dog
    {
    private:
        Brain* brain;

    public:
        Dog(const Dog& other)
        {
            brain = other.brain;
        }
    };

### What Happens?

    Dog dog1;
    Dog dog2(dog1);

    The pointer address stored in dog1.brain
    is copied into dog2.brain.

    Both pointers now refer to the same Brain object.

### Memory Representation

              Dog1                 Dog2
                |                    |
                |                    |
                v                    v
             +-------------------------+
             |       Same Brain        |
             |                         |
             | 0: Chase a cat          |
             | 1: Eat food             |
             | 2: Sleep                |
             | ...                     |
             +-------------------------+

### Behavior

    dog1.setIdea(0, "Chase a cat");

    Dog dog2(dog1);

    dog2.setIdea(0, "Sleep");

    std::cout << dog1.getIdea(0) << std::endl;
    std::cout << dog2.getIdea(0) << std::endl;

### Output

    Sleep
    Sleep

### Explanation

    - dog1 and dog2 point to the same Brain.
    - Changing an idea through dog2 also affects dog1.
    - Both objects share the same resource.

### Important Problem: Shared Ownership

    If both objects believe they own the same dynamically
    allocated resource, problems can occur.

    For example:

        - dog1 is destroyed and deletes the Brain.
        - dog2 still holds the old address.
        - dog2 now contains a dangling pointer.
        - Deleting the same resource again can cause
          a double deletion and undefined behavior.

    Therefore, simply copying a pointer is not enough
    when each object is expected to own its own resource.

**Key idea:**

    Shallow Copy copies the pointer address.
    Both objects refer to the same resource.

## 4. Deep Copy

    Deep Copy occurs when an object creates a new,
    independent resource and copies the contents
    of the original resource into it.

    Each object gets its own resource in memory.

### Example

    class Dog
    {
    private:
        Brain* brain;

    public:
        Dog(const Dog& other)
        {
            brain = new Brain(*other.brain);
        }
    };

### What Happens?

    Dog dog1;
    Dog dog2(dog1);

    The following operation takes place:

        1. new Brain allocates a new Brain object.
        2. *other.brain accesses the original Brain object.
        3. The Brain copy constructor copies its contents
           into the newly allocated Brain.

    As a result, dog2 owns a separate Brain containing
    the same ideas as dog1 at the time of copying.

### Memory Representation

              Dog1                 Dog2
                |                    |
                v                    v
             +---------+          +---------+
             | Brain A |          | Brain B |
             |         |          |         |
             | 0: Cat  |          | 0: Cat  |
             | 1: Eat  |          | 1: Eat  |
             | 2: Sleep|          | 2: Sleep|
             +---------+          +---------+

    The contents are initially identical,
    but the memory resources are independent.

### Behavior

    dog1.setIdea(0, "Chase a cat");

    Dog dog2(dog1);

    dog2.setIdea(0, "Sleep");

    std::cout << dog1.getIdea(0) << std::endl;
    std::cout << dog2.getIdea(0) << std::endl;

### Output

    Chase a cat
    Sleep

### Explanation

    - dog1 owns Brain A.
    - dog2 owns Brain B.
    - Both Brain objects initially contain the same ideas.
    - Changing dog2's ideas does not affect dog1.
    - Each object can safely destroy its own resource.

**Key idea:**

    Deep Copy creates a new resource and copies
    the original resource's contents into it.

    Each object has an independent copy.

## 5. Understanding the Difference in Code

### Shallow Copy

    brain = other.brain;

    This copies the pointer address.

    Both pointers refer to the same Brain object.

### Deep Copy

    brain = new Brain(*other.brain);

    This creates a new Brain object and copies
    the contents of the original Brain into it.

    The pointers refer to different Brain objects.

### Important Difference

    The * operator dereferences a pointer.

    other.brain:
        Represents the memory address of the Brain.

    *other.brain:
        Accesses the actual Brain object at that address.

    new Brain(*other.brain):
        Creates a new Brain using the existing Brain
        as the source for its copy constructor.

## 6. Applying Deep Copy in CPP04 - ex01

    In this exercise, Dog and Cat each own a dynamically
    allocated Brain object.

    The Brain class contains:

        std::string ideas[100];

    Each Dog or Cat must have its own independent Brain.

### Dog Copy Constructor

    Dog::Dog(const Dog& other)
        : Animal(other), brain(new Brain(*other.brain))
    {
        std::cout << "Dog copy constructor called" << std::endl;
    }

### Explanation

    - Animal(other) copies the Animal base-class part.
    - new Brain creates a new Brain object.
    - *other.brain accesses the original Brain.
    - Brain's copy constructor copies the 100 ideas.
    - dog1 and dog2 now own separate Brain objects.

### Brain Copy Constructor

    Brain::Brain(const Brain &copy)
    {
        for (int i = 0; i < 100; i++)
            ideas[i] = copy.ideas[i];
    }

    This copies every idea from the original Brain
    into the new Brain object.

    Since ideas is an array of std::string,
    each string is copied into its corresponding slot.

## 7. Testing Deep Copy

    Dog dog1;

    dog1.setIdea(0, "I want to chase a cat!");

    Dog dog2(dog1);

    std::cout << dog1.getIdea(0) << std::endl;
    std::cout << dog2.getIdea(0) << std::endl;

    dog2.setIdea(0, "I want to sleep!");

    std::cout << dog1.getIdea(0) << std::endl;
    std::cout << dog2.getIdea(0) << std::endl;

### Expected Output

    I want to chase a cat!
    I want to chase a cat!

    I want to chase a cat!
    I want to sleep!

### Explanation

    Before modification:
        Both objects contain the same idea.

    After modifying dog2:
        Only dog2's idea changes.

    This proves that the two objects have
    independent Brain resources.

## 8. Main Differences

| Feature                | Shallow Copy             | Deep Copy                            |
|---                     |---                       |---                                   |
| What is copied?        | Pointer address          | Resource contents                    |
| New memory allocation? | No                       | Yes                                  |
| Number of resources    | Shared resource          | Separate resources                   |
| Modification           | Affects both objects     | Affects only the modified object     |
| Ownership              | Shared address           | Independent resources                |
| Deletion risk          | Possible double deletion | Each object deletes its own resource |

## 9. Common Mistakes

### 1. Confusing a Pointer with the Object

    brain = other.brain;

    This does not copy the Brain object.
    It only copies its memory address.

### 2. Assuming Equal Contents Mean Shared Memory

    Two Brain objects can contain exactly the same ideas
    while occupying different memory locations.

    Equal contents do not mean the objects are identical
    or share the same memory.

### 3. Forgetting to Allocate New Memory

    When implementing Deep Copy for a dynamically
    allocated resource, we must create a new resource.

    Copying only the pointer does not produce
    an independent copy.

### 4. Forgetting Resource Ownership

    When each object owns its own dynamically allocated
    resource, each object must manage its resource's lifetime.

    This includes allocating and eventually releasing it.

## 10. Key Takeaways

    **Shallow Copy:**
        Copies the pointer address.
        Both objects refer to the same resource.

    **Deep Copy:**
        Creates a new resource and copies its contents.
        Each object owns an independent resource.

    **Pointer vs Object:**
        A pointer stores an address.
        Dereferencing a pointer accesses the object
        located at that address.

    **CPP04 ex01:**
        new Brain(*other.brain) creates an independent
        Brain object and copies its ideas.

    **Golden Idea:**
        Deep Copy means copying the contents into
        a new independent resource, not sharing
        the original resource's address.
*/

