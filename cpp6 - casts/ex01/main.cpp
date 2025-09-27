#include <iostream>
#include "Serializer.hpp"
#include "Data.hpp"

int main() {
	// Create a Data object
	Data originalData(42, "Test Data", 3.14f, true);
	
	std::cout << "=== Original Data ===" << std::endl;
	std::cout << "Address: " << &originalData << std::endl;
	std::cout << "ID: " << originalData.id << std::endl;
	std::cout << "Name: " << originalData.name << std::endl;
	std::cout << "Value: " << originalData.value << std::endl;
	std::cout << "Active: " << (originalData.active ? "true" : "false") << std::endl;
	
	// Test serialization
	uintptr_t serialized = Serializer::serialize(&originalData);
	std::cout << "\n=== Serialization ===" << std::endl;
	std::cout << "Serialized value (uintptr_t): " << serialized << std::endl;
	
	// Test deserialization
	Data* deserializedPtr = Serializer::deserialize(serialized);
	std::cout << "\n=== Deserialization ===" << std::endl;
	std::cout << "Deserialized address: " << deserializedPtr << std::endl;
	
	// Verify the pointers are equal
	std::cout << "\n=== Verification ===" << std::endl;
	std::cout << "Original pointer == Deserialized pointer: " << 
		(&originalData == deserializedPtr ? "YES" : "NO") << std::endl;
	
	// Test accessing data through deserialized pointer
	if (deserializedPtr) {
		std::cout << "\n=== Deserialized Data ===" << std::endl;
		std::cout << "ID: " << deserializedPtr->id << std::endl;
		std::cout << "Name: " << deserializedPtr->name << std::endl;
		std::cout << "Value: " << deserializedPtr->value << std::endl;
		std::cout << "Active: " << (deserializedPtr->active ? "true" : "false") << std::endl;
		
		// Verify data integrity
		bool dataIntact = (deserializedPtr->id == originalData.id &&
						   deserializedPtr->name == originalData.name &&
						   deserializedPtr->value == originalData.value &&
						   deserializedPtr->active == originalData.active);
		std::cout << "Data integrity check: " << (dataIntact ? "PASSED" : "FAILED") << std::endl;
	}
	
	return 0;
}
