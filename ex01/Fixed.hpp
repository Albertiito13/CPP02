/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Fixed.hpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: albcamac <albcamac@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 22:46:36 by albcamac          #+#    #+#             */
/*   Updated: 2025/10/15 22:50:24 by albcamac         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FIXED_HPP
#define FIXED_HPP

#include <iostream>

class Fixed {

	private:

		int					_rawBits;
		static const int	_fractionalBits;

	public:

		Fixed();
		Fixed(const Fixed& other);
		Fixed& operator=(const Fixed& other);
		~Fixed();

		Fixed(int const value);
		Fixed(float const value);


		int   getRawBits(void) const;
		void  setRawBits(int const raw);

		float toFloat(void) const;
		int   toInt(void) const;

	};

	std::ostream& operator<<(std::ostream& os, Fixed const& rhs);

#endif
