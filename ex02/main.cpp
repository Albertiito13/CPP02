/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: albcamac <albcamac@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 23:45:54 by albcamac          #+#    #+#             */
/*   Updated: 2025/10/15 23:57:46 by albcamac         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include "Fixed.hpp"

int main(void) {
	Fixed a;
    Fixed const b( Fixed(5.05f) * Fixed(2) );

    std::cout << a << std::endl;
    std::cout << ++a << std::endl;
    std::cout << a << std::endl;
    std::cout << a++ << std::endl;
    std::cout << a << std::endl;
    std::cout << b << std::endl;
    std::cout << Fixed::max(a, b) << std::endl;
    return 0;
}

/*
#include <iostream>
#include <iomanip>
#include <cassert>
#include "Fixed.hpp"

static void title(const char* t) {
    std::cout << "\n==================== " << t << " ====================\n";
}

int main() {
    std::cout << std::fixed << std::setprecision(7); // ver bien los decimales

    // 1) Constructores, copia y asignación
    title("Constructores / Copia / Asignacion");
    Fixed a;                    // 0
    Fixed b(10);                // 10.0
    Fixed c(42.42f);            // ~42.421875
    Fixed d(b);                 // copia de b (10.0)
    Fixed e; e = c;             // asignacion (42.421875)
    std::cout << "a=" << a << ", b=" << b << ", c=" << c
              << ", d=" << d << ", e=" << e << "\n";

    // 2) toInt() y toFloat()
    title("toInt / toFloat");
    std::cout << "c.toFloat()=" << c.toFloat() << "  c.toInt()=" << c.toInt() << "\n";
    std::cout << "b.toFloat()=" << b.toFloat() << "  b.toInt()=" << b.toInt() << "\n";
    assert(b.toInt() == 10);

    // 3) Comparaciones
    title("Comparaciones");
    Fixed x(3.5f), y(3.5f), z(7);
    std::cout << "x=" << x << ", y=" << y << ", z=" << z << "\n";
    std::cout << "x==y ? " << (x == y) << " (esperado 1)\n";
    std::cout << "x!=y ? " << (x != y) << " (esperado 0)\n";
    std::cout << "x<z ? "  << (x < z)  << " (esperado 1)\n";
    std::cout << "z>x ? "  << (z > x)  << " (esperado 1)\n";
    std::cout << "x<=y ? " << (x <= y) << " (esperado 1)\n";
    std::cout << "x>=y ? " << (x >= y) << " (esperado 1)\n";
    assert(x == y);
    assert(x < z && z > x);

    // 4) Aritmética básica (+ - * /)
    title("Aritmetica (+ - * /)");
    Fixed p(5.05f), q(2);
    Fixed sum = p + q;
    Fixed dif = p - q;
    Fixed mul = p * q;
    Fixed div = p / q;      // subject permite crash en div/0, aquí no hacemos /0
    std::cout << "p=" << p << ", q=" << q << "\n";
    std::cout << "p+q=" << sum << "  (esperado ~7.0507812)\n";
    std::cout << "p-q=" << dif << "  (esperado ~3.0507812)\n";
    std::cout << "p*q=" << mul << "  (esperado ~10.1015625)\n";
    std::cout << "p/q=" << div << "  (esperado ~2.5253906)\n";

    // Aritmética con negativos
    title("Aritmetica con negativos");
    Fixed n1(-3), n2(-0.5f), n3(0.5f);
    std::cout << "n1=" << n1 << ", n2=" << n2 << ", n3=" << n3 << "\n";
    std::cout << "n1+n2=" << (n1 + n2) << " (esperado -3.5)\n";
    std::cout << "n1-n3=" << (n1 - n3) << " (esperado -3.5)\n";
    std::cout << "n2*n3=" << (n2 * n3) << " (esperado -0.25)\n";
    std::cout << "n1/n3=" << (n1 / n3) << " (esperado -6)\n";

    // 5) Pre/post incremento y decremento (epsilon = 1/256)
    title("Pre/Post ++/-- (epsilon)");
    Fixed t; // 0
    std::cout << "t=" << t << "\n";         // 0
    std::cout << "++t=" << ++t << "\n";     // +eps
    std::cout << "t=" << t << "\n";         // +eps
    std::cout << "t++=" << t++ << "\n";     // imprime valor previo
    std::cout << "t=" << t << "\n";         // ahora +2*eps
    std::cout << "--t=" << --t << "\n";     // baja a +eps
    std::cout << "t--=" << t-- << "\n";     // imprime +eps, luego queda 0
    std::cout << "t=" << t << "\n";         // 0

    // 6) min / max (no const y const)
    title("min / max");
    Fixed m1(1.25f), m2(1.26f);
    Fixed& mmin = Fixed::min(m1, m2);
    Fixed& mmax = Fixed::max(m1, m2);
    std::cout << "m1=" << m1 << ", m2=" << m2 << "\n";
    std::cout << "min=" << mmin << "  max=" << mmax << "\n";

    const Fixed cm1(100.0f), cm2(50.5f);
    const Fixed& cmin = Fixed::min(cm1, cm2);
    const Fixed& cmax = Fixed::max(cm1, cm2);
    std::cout << "cm1=" << cm1 << ", cm2=" << cm2 << "\n";
    std::cout << "cmin=" << cmin << "  cmax=" << cmax << "\n";

    // 7) Prueba de ϵ exacto
    title("Verificando epsilon exacto (1/256)");
    Fixed epsStart;                // 0
    Fixed eps1 = ++epsStart;       // +eps
    Fixed eps2 = ++epsStart;       // +2*eps
    std::cout << "eps1=" << eps1 << "  (esperado 0.00390625)\n";
    std::cout << "eps2=" << eps2 << "  (esperado 0.00781250)\n";

    // 8) División por cero (comentado; el subject permite crash)
    title("Division por cero (no ejecutar por defecto)");
    Fixed dzNum(1.0f), dzDen(0);
    std::cout << "dzNum=" << dzNum << ", dzDen=" << dzDen << "\n";
    std::cout << "Si descomentas la linea siguiente, el subject permite crash:\n";
    // std::cout << (dzNum / dzDen) << "\n";

    // 9) Comprobacion de consistencia toInt vs toFloat truncado
    title("Consistencia toInt()");
    Fixed ci(123.99f); // truncado deberia ser 123
    std::cout << "ci=" << ci << "  toInt()=" << ci.toInt() << " (esperado 123)\n";
    assert(ci.toInt() == 123);

    std::cout << "\n[OK] Pruebas basicas completadas.\n";
    return 0;
}
 */
