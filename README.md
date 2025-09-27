# Table of Content
- [Exceptions](#exceptions)
- [Casts](#casts)
	- [Static Class](#static-class)
	- [Main cast operators in C++](#main-cast-operators-in-c)
		- [static_cast](#static-class)
		- [reinterpret_cast](#reinterpret_cast)
		- [dynamic_cast](#dynamic_cast)
- [Templates](#templates)
- [Containers](#containers)
	- [Sequence Containers](#sequence-containers)
	- [Associative Containers](#associative-containers)
	- [Container Adapters](#container-adapters)

All the code here follows the C++ standard of 1998.

# Exceptions
- In C++ you can only throw objects, not functions.
- The convention is to make small custom exception classes that inherit from `std::exception` and override `what()`.

```cpp
#include <exception>

class myClass {
public:
	// Nested exception class
	class customException : public std::exception {
		virtual const char* what() const throw();
	};
	void check(bool error);
}

const char* myclass::customException::what() const throw() {
	return "Custom Exception!";
}

void myClass::check(bool error) {
	if (error)
		throw customException();
};

int main()
{
	myClass obj;
	try {
		check(true);
	}
	catch (const exception& e) {
		return e.what();
	}
	return 0;
}
```

- `throw()` at the end of a function is a promise that this function will never throw any exception
- if the promise is broken, the compiler lets you compile (C++98 wasn’t strict). But at runtime, the runtime calls `std::unexpected()` which by default calls `std::terminate()` → program ends.
```cpp
void g() throw();		// promises not to throw
void h() throw(int);	// promises it may throw int, but nothing else
void k();				// may throw anything
```

# Casts
## Static Class
- A "static class" in cpp often just means a class that only has static methods and can’t be instantiated. You can enforce that by making the constructor private.
- Static members belong to the class itself, not any object. So you can call MyClass::sayHello() without making a MyClass object.

## Main cast operators in C++

### static_cast
`static_cast<T>()` is used for compile-time conversions between related types
- Converting between numeric types
- Up-casting in inheritance hierarchies (derived to base)
- Down-casting when you're certain of the type
- Converting void* to specific pointer types
```cpp
// Numeric conversions
int i = 42;
double d = static_cast<double>(i);

// Inheritance (safe up-cast)
class Base {};
class Derived : public Base {};

Derived* derived = new Derived();
Base* base = static_cast<Base*>(derived);

// Down-cast (dangerous - no runtime check!)
Base* base = new Derived();
Derived* derived = static_cast<Derived*>(base);  // Assumes base points to Derived
```

### reinterpret_cast
`reinterpret_cast<T>()` is used for low-level reinterpretation of bit patterns
- Converting between unrelated pointer types
- Converting pointers to integers and vice versa
- When you need to reinterpret memory layout
- Use with extreme caution!
```cpp
// Pointer to integer conversion
int* ptr = new int(42);
uintptr_t addr = reinterpret_cast<uintptr_t>(ptr);
int* ptr2 = reinterpret_cast<int*>(addr);  // ptr == ptr2

// Unrelated pointer types
struct Data { int x, y; };
Data data = {10, 20};
int* intPtr = reinterpret_cast<int*>(&data);  // Access data.x as int

// Converting between function pointers
void func1();
void (*funcPtr)() = func1;
void* voidPtr = reinterpret_cast<void*>(funcPtr);
```

### dynamic_cast
`dynamic_cast<T>()` is used for runtime type conversions in polymorphic hierarchies
- Safe down-casting in inheritance hierarchies
- Cross-casting in multiple inheritance
- When you need runtime type checking
- Only works with polymorphic types (classes with virtual functions)
```cpp
class Base {
public:
    virtual ~Base() {}  // Makes class polymorphic
};
class Derived : public Base {};

Base* base = new Derived();

// Safe down-cast with runtime checking
Derived* derived = dynamic_cast<Derived*>(base);
if (derived != nullptr) {
    // Cast succeeded - base actually points to Derived
} else {
    // Cast failed - base doesn't point to Derived
}

// With references (throws exception on failure)
try {
    Derived& derivedRef = dynamic_cast<Derived&>(*base);
    // Cast succeeded
} catch (std::bad_cast&) {
    // Cast failed
}
```

# Templates
- Templates let you write code once and reuse it for different types.
- Instead of writing multiple versions of the same function or class (say, one for int, one for double, etc.), you write a template and the compiler generates the right version when you use it.
- Resolved at compile-time.
```cpp
// templated class
template <typename T1, typename T2> // we can have multiple parameters
	class Pair {
	    T1 first;
		T2 second;
	public:
	    Pair(T1 v1, T2 v2) : first(v1), second(v2) {}
};

// usage in main
int main() {
	Pair<int, double> p1(10, 3.14);
}
```

# Containers
- Containers are classes from the Standard Template Library (STL) that store collections of objects in a specific way
- They manage memory, provide iteration, and offer algorithms to manipulate data efficiently.
- You really need to work with each one individually to get a full understanding of their workings, here's a general overview:

## Sequence Containers
- These store elements in a linear sequence
- `std::array` → introduced in C++11, fixed-size array (compile-time size)
- `std::vector` → dynamic array, as the size grows, the adress of first pointer is changed when needed to keep a sequential memory
- `std::deque` → double-ended queue, fast insert/remove at both ends, sequential blocks of memory (4 by default) connected to each other
- `std::list` → doubly linked list, fast insert/remove anywhere, but no random access.
- `std::forward_list` → singly linked list, lighter than list

## Associative Containers
- These are balanced binary tree (usually red-black tree). They store and retrieve elements based on keys, rather than by sequential position or index
- `std::set` → unique elements, automatically sorted
- `std::map` → key–value pairs, keys unique, ordered
- `std::multiset`, `std::multimap` → duplicate keys allowed
- `std::unordered_set`, `std::unordered_multiset`, `std::unordered_map`, `std::unordered_multimap`

## Container Adapters
- These are wrappers providing restricted interfaces
- `std::stack` → LIFO (last in, first out).
- `std::queue` → FIFO (first in, first out).
- `std::priority_queue` → elements always come out sorted by priority.
- like other container adapters, `std::stack` doesn't store elements directly, instead, it wraps around another container (by default std::deque, but you can specify vector or list) and provides a stack interface on top of it.

```cpp
// the logic behind a stack
template < class T, class Container = std::deque<T> >
class stack {
public:
    typedef Container container_type;
protected:
    Container c;
};
```
```cpp
// default stack uses deque
std::stack<int> defaultStack;
std::cout << "Default stack container: " << typeid(std::stack<int>::container_type).name() << std::endl; // St5dequeIiSaIiEE
// we can also specify the underlying container explicitly
std::stack<int, std::vector<int> > vectorStack;
std::cout << "Vector stack container: " << typeid(std::stack<int, std::vector<int> >::container_type).name() << std::endl; // St6vectorIiSaIiEE
```