#pragma once
#include "../Monom/monom.h"
#include <cctype>
#include <stdexcept>
#include <sstream>
#include <iostream>
#include <cmath>
#include <utility> 

class Polynom {
private:
    Monom* head;

public:
    Polynom() : head(nullptr) {}

    Polynom(const Monom& monom) : head(nullptr) {
        addMonom(monom);
    }

    Polynom(std::string str) : head(nullptr) {
        int n = static_cast<int>(str.length());
        int i = 0;

        while (i < n) {
            auto is_delim = [](unsigned char c) {
                return std::isspace(c) || c == '+' || c == '-';
                };

            const int term_begin = i;

            while (i < n && (str[i] == ' ' || str[i] == '\t' || str[i] == '\n' || str[i] == '\r')) {
                i++;
            }
            if (i >= n) break;

            double sign = 1.0;
            if (str[i] == '-') {
                sign = -1.0;
                i++;
            }
            else if (str[i] == '+') {
                i++;
            }

            while (i < n && (str[i] == ' ' || str[i] == '\t')) {
                i++;
            }

            double coeff = 0;
            int digit_count = 0;
            while (i < n && str[i] >= '0' && str[i] <= '9') {
                coeff = coeff * 10 + (str[i] - '0');
                i++;
                digit_count++;
            }
            if (digit_count == 0) {
                coeff = 1.0;
            }
            coeff = coeff * sign;

            int powers[3] = { 0, 0, 0 };

            while (i < n && (str[i] == 'x' || str[i] == 'y' || str[i] == 'z')) {
                int var_index;
                if (str[i] == 'x') var_index = 0;
                else if (str[i] == 'y') var_index = 1;
                else var_index = 2;
                i++;

                if (i < n && str[i] == '^') {
                    i++;
                    int power = 0;
                    while (i < n && str[i] >= '0' && str[i] <= '9') {
                        power = power * 10 + (str[i] - '0');
                        i++;
                    }
                    powers[var_index] = power;
                }
                else {
                    powers[var_index] = 1;
                }
            }

            if (i == term_begin) {
                throw std::invalid_argument("Invalid polynomial string: cannot parse term");
            }

            if (i < n && !is_delim(static_cast<unsigned char>(str[i]))) {
                throw std::invalid_argument("Invalid polynomial string: unexpected character");
            }

            Monom m(coeff, powers[0], powers[1], powers[2]);
            addMonom(m);
        }
    }

    Polynom(const Polynom& other) : head(nullptr) {
        Monom* curr = other.head;
        while (curr != nullptr) {
            this->addMonom(*curr);
            curr = curr->next;
        }
    }

    Polynom& operator=(const Polynom& other) {
        if (this == &other) return *this;

        while (head != nullptr) {
            Monom* tmp = head;
            head = head->next;
            delete tmp;
        }

        Monom* curr = other.head;
        while (curr != nullptr) {
            this->addMonom(*curr);
            curr = curr->next;
        }
        return *this;
    }

    ~Polynom() {
        while (head != nullptr) {
            Monom* tmp = head;
            head = head->next;
            delete tmp;
        }
    }

    void addMonom(const Monom& m) {
        if (m.get_coeff() == 0) return;

        Monom* curr = head;
        Monom* prev = nullptr;

        while (curr != nullptr) {
            if (curr->is_like(m)) {
                *curr += m;

                if (curr->get_coeff() == 0) {
                    if (prev == nullptr) {
                        head = curr->next;
                    }
                    else {
                        prev->next = curr->next;
                    }
                    delete curr;
                }
                return;
            }

            if (*curr < m) {
                Monom* newMonom = new Monom(m);
                newMonom->next = curr;
                if (prev == nullptr) {
                    head = newMonom;
                }
                else {
                    prev->next = newMonom;
                }
                return;
            }

            prev = curr;
            curr = curr->next;
        }

        Monom* newMonom = new Monom(m);
        newMonom->next = nullptr;
        if (prev == nullptr) {
            head = newMonom;
        }
        else {
            prev->next = newMonom;
        }
    }

    Polynom& operator+=(const Monom& other) {
        addMonom(other);
        return *this;
    }

    Polynom& operator-=(const Monom& other) {
        Monom negated = -other;
        return (*this) += negated;
    }

    Polynom& operator*=(const Monom& other) {
        if (other.get_coeff() == 0.0) {
            while (head != nullptr) {
                Monom* tmp = head;
                head = head->next;
                delete tmp;
            }
            return *this;
        }

        Monom* curr = head;
        while (curr != nullptr) {
            *curr *= other;
            curr = curr->next;
        }
        return *this;
    }

    Polynom& operator/=(const Monom& other) {
        if (other.get_coeff() == 0.0) {
            throw std::invalid_argument("Division by zero");
        }

        Polynom result;
        Monom* curr = head;

        while (curr != nullptr) {
            bool can_divide = true;
            for (int i = 0; i < 3; i++) {
                if (curr->get_power(i) < other.get_power(i)) {
                    can_divide = false;
                    break;
                }
            }

            if (can_divide) {
                Monom quotient = (*curr) / other;
                if (quotient.get_coeff() != 0) {
                    result.addMonom(quotient);
                }
            }
            curr = curr->next;
        }

        *this = result;
        return *this;
    }

    bool operator==(const Monom& other) const {
        if (head == nullptr || head->next != nullptr) return false;
        return *head == other;
    }

    bool operator!=(const Monom& other) const {
        return !(*this == other);
    }

    bool operator==(const Polynom& other) const {
        Monom* curr1 = head;
        Monom* curr2 = other.head;

        while (curr1 != nullptr && curr2 != nullptr) {
            if (*curr1 != *curr2) return false;
            curr1 = curr1->next;
            curr2 = curr2->next;
        }
        return (curr1 == nullptr && curr2 == nullptr);
    }

    bool operator!=(const Polynom& other) const {
        return !(*this == other);
    }

    Polynom operator+(const Polynom& other) const {
        Polynom result(*this);
        Monom* curr = other.head;
        while (curr != nullptr) {
            result.addMonom(*curr);
            curr = curr->next;
        }
        return result;
    }

    Polynom operator-(const Polynom& other) const {
        Polynom result = *this;
        Monom* curr = other.head;

        while (curr != nullptr) {
            result += (-(*curr));
            curr = curr->next;
        }

        return result;
    }

    Polynom operator*(const Polynom& other) const {
        Polynom result;
        Monom* curr1 = head;
        while (curr1 != nullptr) {
            Monom* curr2 = other.head;
            while (curr2 != nullptr) {
                Monom product = (*curr1) * (*curr2);
                result.addMonom(product);
                curr2 = curr2->next;
            }
            curr1 = curr1->next;
        }
        return result;
    }

    std::pair<Polynom, Polynom> divideWithRemainder(const Polynom& other) const {
        if (other.head == nullptr) {
            throw std::invalid_argument("Деление на ноль (пустой полином)");
        }

        Polynom quotient;
        Polynom remainder = *this;
        Monom divisor_first = *(other.head);

        int maxSteps = 50; 
        int step = 0;

        while (remainder.head != nullptr && step < maxSteps) {
            step++;
            Monom remainder_first = *(remainder.head);

            bool can_divide = true;
            for (int i = 0; i < 3; i++) {
                if (remainder_first.get_power(i) < divisor_first.get_power(i)) {
                    can_divide = false;
                    break;
                }
            }

            if (!can_divide) {
                break;
            }

            Monom quotient_term = remainder_first / divisor_first;
            quotient.addMonom(quotient_term);

            Polynom to_subtract;
            Monom* curr = other.head;
            while (curr != nullptr) {
                Monom product = (*curr) * quotient_term;
                to_subtract.addMonom(product);
                curr = curr->next;
            }

            Polynom old_remainder = remainder;
            remainder = remainder - to_subtract;

            if (remainder == old_remainder) {
                break;
            }
        }

        return { quotient, remainder };
    }

    Polynom operator/(const Polynom& other) const {
        auto result = divideWithRemainder(other);

        std::cout << "Частное: ";
        result.first.print();
        std::cout << "Остаток: ";
        if (result.second.head == nullptr) {
            std::cout << "0" << std::endl;
        }
        else {
            result.second.print();
        }

        return result.first;
    }

    Polynom operator*(double scalar) const {
        Polynom result(*this);
        result *= scalar;
        return result;
    }

    Polynom operator/(double scalar) const {
        Polynom result(*this);
        result /= scalar;
        return result;
    }

    Polynom& operator*=(double scalar) {
        if (scalar == 0.0) {
            while (head != nullptr) {
                Monom* tmp = head;
                head = head->next;
                delete tmp;
            }
            return *this;
        }

        Monom* curr = head;
        while (curr != nullptr) {
            *curr *= scalar;
            curr = curr->next;
        }
        return *this;
    }

    Polynom& operator/=(double scalar) {
        Monom* curr = head;
        while (curr != nullptr) {
            *curr /= scalar;
            curr = curr->next;
        }
        return *this;
    }

    bool operator<(const Polynom& other) const {
        Monom* curr1 = head;
        Monom* curr2 = other.head;

        while (curr1 != nullptr && curr2 != nullptr) {
            if (*curr1 < *curr2) return true;
            if (*curr2 < *curr1) return false;
            curr1 = curr1->next;
            curr2 = curr2->next;
        }

        return false;
    }

    void print() const {
        if (head == nullptr) {
            std::cout << "0\n";
            return;
        }
        Monom* curr = head;
        bool first = true;
        while (curr != nullptr) {
            double coeff = curr->get_coeff();
            if (!first && coeff > 0) std::cout << " + ";
            else if (!first && coeff < 0) std::cout << " - ";
            else if (first && coeff < 0) std::cout << "-";

            Monom printMonom = *curr;
            if (!first) {
                printMonom.set_coeff(std::abs(coeff));
            }
            printMonom.printMonom();

            first = false;
            curr = curr->next;
        }
        std::cout << std::endl;
    }

    void input() {
        int numMonoms;
        std::cout << "Enter number of monomials: ";
        std::cin >> numMonoms;

        for (int i = 0; i < numMonoms; ++i) {
            double k;
            int px, py, pz;

            std::cout << "\n--- Monomial " << i + 1 << " ---\n";
            std::cout << "Coefficient: ";
            std::cin >> k;

            if (k == 0) {
                std::cout << "Coefficient is 0, monomial skipped.\n";
                continue;
            }

            std::cout << "Power for x: ";
            std::cin >> px;
            std::cout << "Power for y: ";
            std::cin >> py;
            std::cout << "Power for z: ";
            std::cin >> pz;

            Monom m(k, px, py, pz);
            this->addMonom(m);
        }
    }

    friend std::ostream& operator<<(std::ostream& os, const Polynom& p) {
        if (p.head == nullptr) return os << "0";

        Monom* curr = p.head;
        bool first = true;
        while (curr != nullptr) {
            double coeff = curr->get_coeff();
            if (!first && coeff > 0) os << " + ";
            else if (!first && coeff < 0) os << " - ";
            else if (first && coeff < 0) os << "-";

            Monom printMonom = *curr;
            if (!first) {
                printMonom.set_coeff(std::abs(coeff));
            }

            std::stringstream ss;
            if (printMonom.get_coeff() != 1.0 || printMonom.get_variables().empty()) {
                ss << printMonom.get_coeff();
            }
            std::string vars = printMonom.get_variables();
            if (!vars.empty()) {
                ss << vars;
            }
            os << ss.str();

            first = false;
            curr = curr->next;
        }
        return os;
    }

    friend std::istream& operator>>(std::istream& is, Polynom& p) {
        while (p.head != nullptr) {
            Monom* tmp = p.head;
            p.head = p.head->next;
            delete tmp;
        }

        Monom m;
        while (is >> m) {
            p += m;
        }

        is.clear();
        return is;
    }
};