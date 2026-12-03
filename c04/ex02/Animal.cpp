/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Animal.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ralhoura <ralhoura@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 19:20:18 by ralhoura          #+#    #+#             */
/*   Updated: 2026/11/30 19:20:18 by ralhoura         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "Animal.hpp"

Animal::Animal() : type("Animal")
{
    std::cout << "Animal default constructor called" << std::endl;
}


Animal::Animal(const Animal& other)
    : type(other.type)
{
    std::cout << "Animal copy constructor called" << std::endl;
}


Animal& Animal::operator=(const Animal& other)
{
    if (this != &other)
    {
        type = other.type;
    }

    std::cout << "Animal copy assignment operator called" << std::endl;

    return *this;
}



Animal::~Animal()
{
    std::cout << "Animal destructor called" << std::endl;
}


std::string Animal::getType() const {
    return type;
}

void Animal::makeSound() const {
    std::cout << "Some generic animal sound" << std::endl;
}





