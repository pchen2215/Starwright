#pragma once

namespace util {

    template <typename T = u32>
    class id_recycler {
    public:

        T get() {
            if (_stack.empty()) {
                return _count++;
            } else {
                T id = _stack.top();
                _stack.pop();
                return id;
            }
        }

        void recycle(T id) {
            assert(id < _count);
            _stack.push(id);
        }

        T peek() const {
            return _stack.empty() ? _count : _stack.top();
        }

    private:
        T _count = 0;
        std::stack<T> _stack;
    };

}
