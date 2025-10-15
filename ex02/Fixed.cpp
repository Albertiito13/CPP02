/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Fixed.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: albcamac <albcamac@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 23:38:12 by albcamac          #+#    #+#             */
/*   Updated: 2025/10/15 23:45:06 by albcamac         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Fixed.hpp"
#include <cmath>

const int Fixed::_fractionalBits = 8;

Fixed::Fixed() : _rawBits(0) {
	std::cout << "Default constructor called" << std::endl;
}

Fixed::Fixed(const Fixed& other) : _rawBits(other._rawBits) {
	std::cout << "Copy constructor called" << std::endl;
}

Fixed& Fixed::operator=(const Fixed& other) {
	std::cout << "Copy assignment operator called" << std::endl;
	if (this != &other) {
	this->_rawBits = other._rawBits;
	}
	return *this;
}

Fixed::~Fixed() {
	std::cout << "Destructor called" << std::endl;
}

Fixed::Fixed(int const value) {
	std::cout << "Int constructor called" << std::endl;
	this->_rawBits = value << _fractionalBits;
}

Fixed::Fixed(float const value) {
	std::cout << "Float constructor called" << std::endl;
	this->_rawBits = static_cast<int>(roundf(value * (1 << _fractionalBits)));
}

int Fixed::getRawBits(void) const {
	std::cout << "getRawBits member function called" << std::endl;
	return this->_rawBits;
}

void Fixed::setRawBits(int const raw) {
	this->_rawBits = raw;
}

float Fixed::toFloat(void) const {
	return static_cast<float>(this->_rawBits) / static_cast<float>(1 << _fractionalBits);
}

int Fixed::toInt(void) const {
	return this->_rawBits >> _fractionalBits;
}

bool Fixed::operator>(Fixed const& rhs) const  { return this->_rawBits >  rhs._rawBits; }
bool Fixed::operator<(Fixed const& rhs) const  { return this->_rawBits <  rhs._rawBits; }
bool Fixed::operator>=(Fixed const& rhs) const { return this->_rawBits >= rhs._rawBits; }
bool Fixed::operator<=(Fixed const& rhs) const { return this->_rawBits <= rhs._rawBits; }
bool Fixed::operator==(Fixed const& rhs) const { return this->_rawBits == rhs._rawBits; }
bool Fixed::operator!=(Fixed const& rhs) const { return this->_rawBits != rhs._rawBits; }

Fixed Fixed::operator+(Fixed const& rhs) const {
	return Fixed(this->toFloat() + rhs.toFloat());
}

Fixed Fixed::operator-(Fixed const& rhs) const {
	return Fixed(this->toFloat() - rhs.toFloat());
}

Fixed Fixed::operator*(Fixed const& rhs) const {
	return Fixed(this->toFloat() * rhs.toFloat());
}

Fixed Fixed::operator/(Fixed const& rhs) const {
	return Fixed(this->toFloat() / rhs.toFloat());
}

Fixed& Fixed::operator++() {
	++this->_rawBits;
	return *this;
}

Fixed Fixed::operator++(int) {
	Fixed tmp(*this);
	++this->_rawBits;
	return tmp;
}

Fixed& Fixed::operator--() {
	--this->_rawBits;
	return *this;
}

Fixed Fixed::operator--(int) {
	Fixed tmp(*this);
	--this->_rawBits;
	return tmp;
}

// ===== min / max =====
Fixed& Fixed::min(Fixed& a, Fixed& b) {
	return (a < b) ? a : b;
}

Fixed const& Fixed::min(Fixed const& a, Fixed const& b) {
	return (a < b) ? a : b;
}

Fixed& Fixed::max(Fixed& a, Fixed& b) {
	return (a > b) ? a : b;
}

Fixed const& Fixed::max(Fixed const& a, Fixed const& b) {
	return (a > b) ? a : b;
}

std::ostream& operator<<(std::ostream& os, Fixed const& rhs) {
	os << rhs.toFloat();
	return os;
}
