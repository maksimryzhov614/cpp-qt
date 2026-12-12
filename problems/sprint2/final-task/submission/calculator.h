#pragma once

using Number = double;

// Калькулятор хранит одно число и умеет применять к нему арифметические операции.
class Calculator {
public:
    void Set(Number n);
    Number GetNumber() const;

    void Add(Number n);
    void Sub(Number n);
    void Mul(Number n);
    void Div(Number n);
    void Pow(Number n);

    // Память калькулятора.
    void Save();
    void Load();
    bool GetHasMem() const;

private:
    Number number_ = 0;
    Number memory_ = 0;
    bool has_mem_ = false;
};
