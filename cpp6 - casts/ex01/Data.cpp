#include "Data.hpp"

Data::Data() : id(0), name(""), value(0.0f), active(false) {
}

Data::Data(int id, const std::string& name, float value, bool active) 
	: id(id), name(name), value(value), active(active) {
}

Data::Data(const Data& other) 
	: id(other.id), name(other.name), value(other.value), active(other.active) {
}

Data& Data::operator=(const Data& other) {
	if (this != &other) {
		id = other.id;
		name = other.name;
		value = other.value;
		active = other.active;
	}
	return *this;
}

Data::~Data() {
}
