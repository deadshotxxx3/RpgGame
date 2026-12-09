#include "world/Cell.hpp"
#include <stdexcept>

Cell::Cell() : typeCell_(TypeCell::PASSABLE), cost_(1) {}

Cell::Cell(TypeCell typeCell, int cost, const std::vector<StatusType>& statuses)
	: typeCell_(typeCell), cost_(cost), statuses_(statuses) {
	if (cost <= 0) {
		throw std::invalid_argument("Cell: стоимость прохода должна быть > 0");
	}
	if (typeCell == TypeCell::IMPASSABLE && !statuses.empty()) {
		throw std::invalid_argument("Cell: у непроходимой клетки не может быть статусов");
	}
}

void Cell::removeStatus(int index) {
	if (index < 0 || index >= getStatusCount()) {
		throw std::out_of_range("Cell: неверный номер статуса");
	}
	statuses_.erase(statuses_.begin() + index);
}
