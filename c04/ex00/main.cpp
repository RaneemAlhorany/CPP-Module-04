/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ralhoura <ralhoura@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/30 16:43:19 by ralhoura          #+#    #+#             */
/*   Updated: 2026/10/30 16:43:19 by ralhoura         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Animal.hpp"
#include "Dog.hpp"
#include "Cat.hpp"
#include "WrongAnimal.hpp"
#include "WrongCat.hpp"


void testAnimalArray()
{
    std::cout << "\n===== Animal Array Test =====" << std::endl;

    const int size = 4;
    const Animal* animals[size];

    for (int i = 0; i < size; i++)
    {
        if (i < size / 2)
            animals[i] = new Dog();
        else
            animals[i] = new Cat();
    }

    for (int i = 0; i < size; i++)
    {
        std::cout << animals[i]->getType() << std::endl;
        animals[i]->makeSound();
    }

    for (int i = 0; i < size; i++)
        delete animals[i];
}


void testPolymorphicDeletion()
{
    std::cout << "\n===== Polymorphic Deletion Test =====" << std::endl;

    const Animal* dog = new Dog();
    const Animal* cat = new Cat();

    delete dog;
    delete cat;
}


void testWrongPolymorphism()
{
    std::cout << "\n===== Wrong Polymorphism Test =====" << std::endl;

    const WrongAnimal* wrongCat = new WrongCat();

    std::cout << wrongCat->getType() << std::endl;
    wrongCat->makeSound();

    delete wrongCat;
}


void testWrongDeletion()
{
    std::cout << "\n===== Wrong Deletion Test =====" << std::endl;

    const WrongAnimal* wrongCat = new WrongCat();

    delete wrongCat;
}


int main()
{
    std::cout << "===== Animal Test =====" << std::endl;

    const Animal* meta = new Animal();
    const Animal* dog = new Dog();
    const Animal* cat = new Cat();

    std::cout << dog->getType() << std::endl;
    std::cout << cat->getType() << std::endl;

    dog->makeSound();
    cat->makeSound();
    meta->makeSound();

    delete meta;
    delete dog;
    delete cat;

    std::cout << std::endl;

    std::cout << "===== WrongAnimal Test =====" << std::endl;

    const WrongAnimal* wrongAnimal = new WrongAnimal();
    const WrongAnimal* wrongCat = new WrongCat();

    std::cout << wrongCat->getType() << std::endl;

    wrongCat->makeSound();
    wrongAnimal->makeSound();

    delete wrongAnimal;
    delete wrongCat;

    testAnimalArray();
    testPolymorphicDeletion();
    testWrongPolymorphism();
    testWrongDeletion();

    return 0;
}
