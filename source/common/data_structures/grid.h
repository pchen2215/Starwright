#ifndef __GRID_H
#define __GRID_H

namespace ds {

    /// <summary>
    /// ds::grid implements a set-size, row-major, two-dimensional
    /// array of elements on a contiguous block of memory.
    /// </summary>
    template <typename T>
    class grid {
    public:
        class iterator;
        class const_iterator;

        // Default constructor
        grid() = delete;

        // Value constructor
        grid(uint32 rows, uint32 cols):
            _data(new T[rows * cols]), _rows(rows), _cols(cols) { }

        // Copy constructor
        grid(const grid& g): _data(nullptr) { *this = g; }

        // Destructor
        ~grid() { delete[] _data; }

        /// <summary>
        /// Retrieves the underlying data array used to store elements.
        /// </summary>
        /// <returns>A pointer to the underlying data array.</returns>
        T* data() { return _data; }

        /// <summary>
        /// Retrieves the underlying data array used to store elements.
        /// </summary>
        /// <returns>A pointer to the underlying data array.</returns>
        const T* data() const { return _data; }

        /// <summary>
        /// Returns the number of elements in the container.
        /// </summary>
        /// <returns>The number of elements.</returns>
        uint32 size() const { return _rows * _cols; }

        /// <summary>
        /// Returns the number of rows in the grid.
        /// </summary>
        /// <returns>The number of rows.</returns>
        uint32 rows() const { return _rows; }

        /// <summary>
        /// Returns the number of columns in the grid.
        /// </summary>
        /// <returns>The number of columns.</returns>
        uint32 cols() const { return _cols; }

        /// <summary>
        /// Returns an iterator to the beginning of the container.
        /// </summary>
        /// <returns>The iterator.</returns>
        iterator begin() { return iterator(this, 0); }

        /// <summary>
        /// Returns an iterator to the beginning of the container.
        /// </summary>
        /// <returns>The iterator.</returns>
        const_iterator begin() const { return cbegin(); }

        /// <summary>
        /// Returns an iterator to the beginning of the container.
        /// </summary>
        /// <returns>The iterator.</returns>
        const_iterator cbegin() const { return const_iterator(this, 0); }

        /// <summary>
        /// Returns an iterator to the end of the container.
        /// </summary>
        /// <returns>The iterator.</returns>
        iterator end() { return iterator(this, size()); }

        /// <summary>
        /// Returns an iterator to the end of the container.
        /// </summary>
        /// <returns>The iterator.</returns>
        const_iterator end() const { return cend(); }

        /// <summary>
        /// Returns an iterator to the end of the container.
        /// </summary>
        /// <returns>The iterator.</returns>
        const_iterator cend() const { return const_iterator(this, size()); }

        // Assignment operator
        grid& operator=(const grid& g) {
            delete[] _data;
            _rows = g._rows;
            _cols = g._cols;
            uint32 size = _rows * _cols;
            _data = new T[size];
            for (uint32 i = 0; i < size; i++) { _data[i] = g._data[i]; }
            return *this;
        }

        // Subscript operator
        T& operator[](uint32 r, uint32 c) { return _data[to_idx(r, c)]; }
        const T& operator[](uint32 r, uint32 c) const { return _data[to_idx(r, c)]; }

    private:
        T* _data;
        uint32 _rows;
        uint32 _cols;

        /// <summary>
        /// Converts a cell location from its row and column to the
        /// corresponding index in the underlying data array.
        /// </summary>
        /// <param name="r">The row.</param>
        /// <param name="c">The column.</param>
        /// <returns>The index in the underlying data array.</returns>
        uint32 to_idx(uint32 r, uint32 c) const { return r * _cols + c; }
    };



    /// <summary>
    /// ds::grid::iterator implements a non-const random-access
    /// iterator over a ds::grid container.
    /// </summary>
    template <typename T>
    class grid<T>::iterator {
        friend class grid<T>;
        friend class grid<T>::const_iterator;
    public:
        // Default constructor
        iterator() = delete;

        // Copy constructor
        iterator(const iterator&) = default;

        // Assignment operator
        iterator& operator=(const iterator&) = default;

        // Addition assignment operator
        iterator& operator+=(uint32 val) {
            *this = *this + val;
            return *this;
        }

        // Subtraction assignment operator
        iterator& operator-=(uint32 val) {
            *this = *this - val;
            return *this;
        }

        // Increment operator
        iterator& operator++() {
            assert(*this != _grid->end());
            _idx++;
            return *this;
        }
        iterator operator++(int) {
            iterator old = *this;
            ++(*this);
            return old;
        }

        // Decrement operator
        iterator& operator--() {
            assert(*this != _grid->begin());
            _idx--;
            return *this;
        }
        iterator operator--(int) {
            iterator old = *this;
            --(*this);
            return old;
        }

        // Addition operator
        iterator operator+(uint32 val) const {
            assert(_idx + val < _grid->size());
            return iterator(_grid, _idx + val);
        }

        // Subtraction operator
        iterator operator-(uint32 val) const {
            assert(val <= _idx);
            return iterator(_grid, _idx + val);
        }

        // Equality operator
        bool operator==(const iterator&) const = default;

        // Inequality operator
        bool operator!=(const iterator&) const = default;

        // Subscript operator
        T& operator[](uint32 r, uint32 c) { return (*_grid)[r, c]; }
        const T& operator[](uint32 r, uint32 c) const { return (*_grid)[r, c]; }

        // Dereference operator
        T& operator*() { return _grid->_data[_idx]; }
        const T& operator*() const { return _grid->_data[_idx]; }

        // Arrow operator
        T* operator->() { return &(**this); }
        const T* operator->() const { return &(**this); }

    private:
        grid* _grid;
        uint32 _idx;

        // Value constructor
        iterator(grid* grid, uint32 idx): _grid(grid), _idx(idx) { }
    };



    /// <summary>
    /// ds::grid::iterator implements a const random-access
    /// iterator over a ds::grid container.
    /// </summary>
    template <typename T>
    class grid<T>::const_iterator {
        friend class grid<T>;
        friend class grid<T>::iterator;
    public:
        // Default constructor
        const_iterator() = delete;

        // Copy constructor
        const_iterator(const const_iterator&) = default;
        const_iterator(const iterator& it) { *this = it; }

        // Assignment operator
        const_iterator& operator=(const const_iterator&) = default;
        const_iterator& operator=(const iterator& it) {
            _grid = it._grid;
            _idx = it._idx;
        }

        // Addition assignment operator
        const_iterator& operator+=(uint32 val) {
            *this = *this + val;
            return *this;
        }

        // Subtraction assignment operator
        const_iterator& operator-=(uint32 val) {
            *this = *this - val;
            return *this;
        }

        // Increment operator
        const_iterator& operator++() {
            assert(*this != _grid->cend());
            _idx++;
            return *this;
        }
        const_iterator operator++(int) {
            const_iterator old = *this;
            ++(*this);
            return old;
        }

        // Decrement operator
        const_iterator& operator--() {
            assert(*this != _grid->cbegin());
            _idx--;
            return *this;
        }
        const_iterator operator--(int) {
            const_iterator old = *this;
            --(*this);
            return old;
        }

        // Addition operator
        const_iterator operator+(uint32 val) const {
            assert(_idx + val < _grid->size());
            return const_iterator(_grid, _idx + val);
        }

        // Subtraction operator
        const_iterator operator-(uint32 val) const {
            assert(val <= _idx);
            return const_iterator(_grid, _idx + val);
        }

        // Equality operator
        bool operator==(const const_iterator&) const = default;
        bool operator==(const iterator& it) const {
            return _grid == it._grid && _idx == it._idx;
        }

        // Inequality operator
        bool operator!=(const const_iterator&) const = default;
        bool operator!=(const iterator& it) const { return !(*this == it); }

        // Subscript operator
        const T& operator[](uint32 r, uint32 c) const { return (*_grid)[r, c]; }

        // Dereference operator
        const T& operator*() const { return _grid->_data[_idx]; }

        // Arrow operator
        const T* operator->() const { return &(**this); }

    private:
        const grid* _grid;
        uint32 _idx;

        // Value constructor
        const_iterator(const grid* grid, uint32 idx): _grid(grid), _idx(idx) { }
    };

}

#endif
