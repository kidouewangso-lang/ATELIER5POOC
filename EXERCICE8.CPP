// /home/wang/Bureau/DOSSIER.CPP/EXERCICE8.CPP
#include <iostream>
#include <stdexcept>
#include <algorithm>
#include <cstdlib>

class Stack {
    int *data;
    int cap;
    int top; // number of elements, next push goes to data[top]
public:
    // constructor with default capacity 20
    explicit Stack(int capacity = 20) : data(nullptr), cap(capacity), top(0) {
        if (cap <= 0) throw std::invalid_argument("Capacity must be positive");
        data = new int[cap]; // may throw std::bad_alloc
    }

    // copy constructor: allow passing by value (deep copy)
    Stack(const Stack &other) : data(nullptr), cap(other.cap), top(other.top) {
        data = new int[cap];
        std::copy(other.data, other.data + top, data);
    }

    // assignment between stacks is forbidden and will stop execution
    Stack& operator=(const Stack&) {
        std::cerr << "Assignment between Stack objects is prohibited. Terminating.\n";
        std::terminate(); // immediate stop of execution
    }

    ~Stack() { delete[] data; }

    // push: p << n adds n if not full (does nothing if full)
    Stack& operator<<(int n) {
        if (top < cap) {
            data[top++] = n;
        }
        return *this;
    }

    // pop: p >> n stores top value into n and removes it; if empty, n is not modified
    Stack& operator>>(int &n) {
        if (top > 0) {
            n = data[--top];
        }
        return *this;
    }

    // postfix ++ : returns 1 if full, 0 otherwise
    int operator++(int) const {
        return (top >= cap) ? 1 : 0;
    }

    // postfix -- : returns 1 if empty, 0 otherwise
    int operator--(int) const {
        return (top == 0) ? 1 : 0;
    }

    // extra helpers (optional)
    int size() const noexcept { return top; }
    int capacity() const noexcept { return cap; }
    bool empty() const noexcept { return top == 0; }
    bool full() const noexcept { return top >= cap; }
};

// small demonstration
int main() {
    try {
        Stack s(3); // small capacity for testing

        // push chain: last push (4) ignored because stack will be full
        s << 1 << 2 << 3 << 4;

        std::cout << "size after pushes: " << s.size() << " (cap " << s.capacity() << ")\n";
        std::cout << "p++ (is full?): " << (s++ ) << "\n"; // should print 1

        int a = -1, b = -1, c = -1, d = -1;
        s >> a >> b >> c >> d; // d remains -1 because stack becomes empty before last >>
        std::cout << "popped values: " << a << " " << b << " " << c << " " << d << "\n";

        std::cout << "p-- (is empty?): " << (s-- ) << "\n"; // should print 1

        // passing by value (copy constructor) is allowed
        auto func = [](Stack local) {
            local << 42;
            int x = 0;
            local >> x;
            std::cout << "inside copy: popped " << x << "\n";
        };
        func(s);

        // The following line would terminate the program (demonstrates forbidden assignment)
        // Stack s2(2);
        // s2 = s; // will call terminate()

    } catch (const std::exception &e) {
        std::cerr << "Exception: " << e.what() << "\n";
        return 1;
    }
    return 0;
}