/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Dog.cpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ralhoura <ralhoura@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 19:20:36 by ralhoura          #+#    #+#             */
/*   Updated: 2026/11/30 19:20:36 by ralhoura         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */



#include "Dog.hpp"
#include <iostream>

Dog::Dog() : Animal() , brain(new Brain())
{
    type = "Dog";
    std::cout << "Dog default constructor called" << std::endl;
}




Dog::Dog(const Dog& other) : Animal(other) , brain(new Brain(*other.brain))
{
    std::cout << "Dog copy constructor called" << std::endl;
}


Dog& Dog::operator=(const Dog& other)
{
    if (this != &other)
    {
        Animal::operator=(other);
        *brain = *other.brain;
    }

    std::cout << "Dog copy assignment operator called"
              << std::endl;

    return *this;
}


Dog::~Dog()
{
    delete brain;
    std::cout << "Dog destructor called" << std::endl;
}

void Dog::makeSound() const
{
    std::cout << "The dog barks: Woof! Woof!" << std::endl;
}


void Dog::setIdea(int index, const std::string &idea)
{
    brain->setIdea(index, idea);
}

std::string Dog::getIdea(int index) const
{
    return brain->getIdea(index);
}












