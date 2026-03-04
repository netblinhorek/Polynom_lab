#pragma once
#include <iostream>
#include <cmath>
#include <string>
#include <cctype>  

class Monom {
private:
    double coefficient;      
    int powers[3];           
public:
    Monom* next;  

    Monom(double coeff = 0.0, int px = 0, int py = 0, int pz = 0) {
        coefficient = coeff;
        powers[0] = px;
        powers[1] = py;
        powers[2] = pz;
        next = nullptr;
    }

    Monom(const Monom& other) {
        coefficient = other.coefficient;
        powers[0] = other.powers[0];
        powers[1] = other.powers[1];
        powers[2] = other.powers[2];
        next = nullptr;
    }

    ~Monom() {}

    double get_coeff() const { return coefficient; }
    void set_coeff(double coeff) { coefficient = coeff; }

    int get_power(int index) const {
        if (index >= 0 && index < 3) {
            return powers[index];
        }
        return 0;
    }

    void set_power(int index, int power) {
        if (index >= 0 && index < 3) {
            powers[index] = power;
        }
    }

    std::string get_variables() const {
        std::string result;
        char var_names[] = { 'x', 'y', 'z' };

        for (int i = 0; i < 3; i++) {
            if (powers[i] != 0) {
                result += var_names[i];
                if (powers[i] != 1) {
                    result += "^" + std::to_string(powers[i]);
                }
            }
        }
        return result;
    }

    Monom& operator=(const Monom& other) {
        if (this != &other) {
            coefficient = other.coefficient;
            powers[0] = other.powers[0];
            powers[1] = other.powers[1];
            powers[2] = other.powers[2];
        }
        return *this;
    }

    bool is_like(const Monom& other) const {
        return (powers[0] == other.powers[0] &&
            powers[1] == other.powers[1] &&
            powers[2] == other.powers[2]);
    }

    bool operator==(const Monom& other) const {
        return (coefficient == other.coefficient && is_like(other));
    }

    bool operator!=(const Monom& other) const {
        return !(*this == other);
    }

    Monom& operator+=(const Monom& other) {
        if (!is_like(other)) {
            throw std::logic_error("Нельзя складывать разные мономы!");
        }
        coefficient += other.coefficient;
        return *this;
    }

    Monom operator+(const Monom& other) const {
        Monom result = *this;
        result += other;
        return result;
    }

    Monom& operator-=(const Monom& other) {
        if (!is_like(other)) {
            throw std::logic_error("Нельзя вычитать разные мономы!");
        }
        coefficient -= other.coefficient;
        return *this;
    }

    Monom operator-(const Monom& other) const {
        Monom result = *this;
        result -= other;
        return result;
    }

    Monom& operator*=(const Monom& other) {
        coefficient *= other.coefficient;
        powers[0] += other.powers[0];
        powers[1] += other.powers[1];
        powers[2] += other.powers[2];
        return *this;
    }

    Monom operator*(const Monom& other) const {
        Monom result = *this;
        result *= other;
        return result;
    }

    Monom& operator/=(const Monom& other) {
        if (other.coefficient == 0) {
            throw std::logic_error("Деление на ноль!");
        }
        coefficient /= other.coefficient;
        powers[0] -= other.powers[0];
        powers[1] -= other.powers[1];
        powers[2] -= other.powers[2];
        return *this;
    }

    Monom operator/(const Monom& other) const {
        Monom result = *this;
        result /= other;
        return result;
    }

    Monom operator-() const {
        Monom result = *this;
        result.coefficient = -result.coefficient;
        return result;
    }

    Monom operator*(double scalar) const {
        Monom result = *this;
        result.coefficient *= scalar;
        return result;
    }

    Monom& operator*=(double scalar) {
        coefficient *= scalar;
        return *this;
    }

    Monom operator/(double scalar) const {
        if (scalar == 0) {
            throw std::logic_error("Деление на ноль!");
        }
        Monom result = *this;
        result.coefficient /= scalar;
        return result;
    }

    Monom& operator/=(double scalar) {
        if (scalar == 0) {
            throw std::logic_error("Деление на ноль!");
        }
        coefficient /= scalar;
        return *this;
    }

    bool operator>(const Monom& other) const {
        for (int i = 0; i < 3; i++) {
            if (powers[i] != other.powers[i]) {
                return powers[i] > other.powers[i];
            }
        }
        return coefficient > other.coefficient;
    }

    bool operator<(const Monom& other) const {
        return other > *this;
    }

    double evaluate_at_point(double x, double y, double z) const {
        return coefficient * pow(x, powers[0]) * pow(y, powers[1]) * pow(z, powers[2]);
    }

    void printMonom() const {
        if (coefficient == 0) return;

        if (coefficient != 1 || (powers[0] == 0 && powers[1] == 0 && powers[2] == 0)) {
            std::cout << coefficient;
        }

        char var_names[] = { 'x', 'y', 'z' };
        for (int i = 0; i < 3; i++) {
            if (powers[i] != 0) {
                std::cout << var_names[i];
                if (powers[i] != 1) {
                    std::cout << "^" << powers[i];
                }
            }
        }
    }

    friend Monom operator*(double value, const Monom& monom) {
        return monom * value;
    }

    friend Monom operator/(double value, const Monom& monom) {
        if (value == 0.0 || monom.coefficient == 0) {
            throw std::logic_error("Деление на ноль!");
        }
        return Monom(value / monom.coefficient,
            -monom.powers[0],
            -monom.powers[1],
            -monom.powers[2]);
    }

    friend std::ostream& operator<<(std::ostream& os, const Monom& m) {
        if (m.coefficient == 0.0) {
            os << "0";
            return os;
        }

        if (m.coefficient != 1.0 || m.get_variables().empty()) {
            os << m.coefficient;
        }

        std::string vars = m.get_variables();
        if (!vars.empty()) {
            os << vars;
        }

        return os;
    }

    friend std::istream& operator>>(std::istream& is, Monom& m) { 
        is >> std::ws;
        if (is.peek() == EOF) return is;

        double coeff = 1.0;
        int p[3] = { 0, 0, 0 };
        int sign = 1;

        if (is.peek() == '+' || is.peek() == '-') {
            char s;
            is >> s;
            if (s == '-') sign = -1;
            is >> std::ws;
        }
        if (std::isdigit(is.peek())) {
            is >> coeff;
        }
        coeff *= sign;

        char c;
        while (is >> std::ws && (is.peek() == 'x' || is.peek() == 'y' || is.peek() == 'z')) {
            is >> c;
            int idx = (c == 'x') ? 0 : (c == 'y') ? 1 : 2;

            if (is.peek() == '^') {
                is.ignore();
                is >> p[idx];
            }
            else {
                p[idx] = 1;
            }
        }

        m = Monom(coeff, p[0], p[1], p[2]);

        if (is.fail()) is.clear();

        return is;
    }
    friend class Polynom;
};