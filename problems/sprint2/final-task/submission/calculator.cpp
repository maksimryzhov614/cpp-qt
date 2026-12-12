#include "calculator.h"

#include <cmath>

void Calculator::Set(Number n) {
    number_ = n;
}

Number Calculator::GetNumber() const {
    return number_;
}

void Calculator::Add(Number n) {
    number_ += n;
}

void Calculator::Sub(Number n) {
    number_ -= n;
}

void Calculator::Mul(Number n) {
    number_ *= n;
}

void Calculator::Div(Number n) {
    number_ /= n;
}

void Calculator::Pow(Number n) {
    number_ = std::pow(number_, n);
}

void Calculator::Save() {
    memory_ = number_;
    has_mem_ = true;
}

void Calculator::Load() {
    number_ = memory_;
}

bool Calculator::GetHasMem() const {
    return has_mem_;
}
