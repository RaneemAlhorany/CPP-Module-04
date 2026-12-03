/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ralhoura <ralhoura@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 18:44:57 by ralhoura          #+#    #+#             */
/*   Updated: 2026/11/30 18:44:57 by ralhoura         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Animal.hpp"
#include "Dog.hpp"
#include "Cat.hpp"
#include "WrongAnimal.hpp"
#include "WrongCat.hpp"


int main()
{
    std::cout << "===== Animal Array Test =====" << std::endl;

    Animal* animals[10];

    for (int i = 0; i < 5; i++)
        animals[i] = new Dog();

    for (int i = 5; i < 10; i++)
        animals[i] = new Cat();

    std::cout << std::endl;

    for (int i = 0; i < 10; i++)
        animals[i]->makeSound();

    std::cout << std::endl;

    for (int i = 0; i < 10; i++)
        delete animals[i];
    
        /////////////////////////////

    std::cout << std::endl;
    std::cout << "===== Dog Deep Copy Test =====" << std::endl;

    Dog dog1;
    dog1.setIdea(0, "I want to chase a cat!");

    Dog dog2(dog1);

    std::cout << "dog1 idea: " << dog1.getIdea(0) << std::endl;
    std::cout << "dog2 idea: " << dog2.getIdea(0) << std::endl;

    dog2.setIdea(0, "I want to sleep!");

    std::cout << "After changing dog2:" << std::endl;
    std::cout << "dog1 idea: " << dog1.getIdea(0) << std::endl;
    std::cout << "dog2 idea: " << dog2.getIdea(0) << std::endl;



    ///////////////////////////////////////////////////

    std::cout << std::endl;
    std::cout << "===== Dog Assignment Test =====" << std::endl;

    Dog dog3;
    Dog dog4;

    dog3.setIdea(0, "I want to eat!");
    dog4.setIdea(0, "I want to sleep!");

    dog4 = dog3;

    std::cout << "dog3 idea: " << dog3.getIdea(0) << std::endl;
    std::cout << "dog4 idea: " << dog4.getIdea(0) << std::endl;

    dog4.setIdea(0, "I want to play!");

    std::cout << "After changing dog4:" << std::endl;
    std::cout << "dog3 idea: " << dog3.getIdea(0) << std::endl;
    std::cout << "dog4 idea: " << dog4.getIdea(0) << std::endl;

///////////////////////////////////////////////////////////////

    std::cout << std::endl;
    std::cout << "===== Cat Deep Copy Test =====" << std::endl;

    Cat cat1;
    cat1.setIdea(0, "I want to catch a mouse!");

    Cat cat2(cat1);

    std::cout << "cat1 idea: " << cat1.getIdea(0) << std::endl;
    std::cout << "cat2 idea: " << cat2.getIdea(0) << std::endl;

    cat2.setIdea(0, "I want to sleep!");

    std::cout << "After changing cat2:" << std::endl;
    std::cout << "cat1 idea: " << cat1.getIdea(0) << std::endl;
    std::cout << "cat2 idea: " << cat2.getIdea(0) << std::endl;

    Cat cat3;
    cat3.setIdea(0, "I want to eat!");
    cat3 = cat1;

    std::cout << "After assigning cat1 to cat3:" << std::endl;
    std::cout << "cat1 idea: " << cat1.getIdea(0) << std::endl;
    std::cout << "cat3 idea: " << cat3.getIdea(0) << std::endl;
    
    return 0;
}

