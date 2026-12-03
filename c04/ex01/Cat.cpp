/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Cat.cpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ralhoura <ralhoura@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 18:44:42 by ralhoura          #+#    #+#             */
/*   Updated: 2026/11/30 18:44:42 by ralhoura         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */



#include "Cat.hpp"
#include <iostream>

Cat::Cat() : Animal() , brain(new Brain())
{
    type = "Cat";
    std::cout << "Cat default constructor called" << std::endl;
}




Cat::Cat(const Cat& other) : Animal(other) , brain(new Brain(*other.brain))
{
    std::cout << "Cat copy constructor called" << std::endl;
}

Cat& Cat::operator=(const Cat& other)
{
    if (this != &other)
    {
        Animal::operator=(other);
        *brain = *other.brain;
    }

    std::cout << "Cat copy assignment operator called"
              << std::endl;

    return *this;
}



Cat::~Cat()
{
    delete brain;
    std::cout << "Cat destructor called" << std::endl;
}

void Cat::makeSound() const
{
    std::cout << "The cat meows: Meow! Meow!" << std::endl;
}


void Cat::setIdea(int index, const std::string &idea)
{
    brain->setIdea(index, idea);
}

std::string Cat::getIdea(int index) const
{
    return brain->getIdea(index);
}










