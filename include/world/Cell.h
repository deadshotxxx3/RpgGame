#pragma once

enum class TypeCell {
    ORDINARY,
    IMPASSABLE,
    SLOWING,
};


class Cell{
public:
    Cell(): type_(TypeCell::ORDINARY) {} 
    Cell(TypeCell type): type_(type) {}
    ~Cell() = default;
    bool isImpassable() const { return type_ == TypeCell::IMPASSABLE; }
    bool isSlowing() const { return type_ == TypeCell::SLOWING; }

private:
    TypeCell type_;
};