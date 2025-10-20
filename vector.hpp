#ifndef VECTOR_HPP
#define VECTOR_HPP

#include <stdexcept>
#include <utility>
#include <memory>
#include <initializer_list>

namespace my {
    template<typename T>
    class vector {
        size_t _size = 0, _capacity = 0;
        T* _buffer = nullptr;

        void _reallocate(size_t new_capacity);

    public:
        vector() = default;
        vector(const vector& other);
        vector(vector&& other) noexcept;
        explicit vector(size_t count);
        vector(size_t count, const T& value);
        vector(std::initializer_list<T> init);
        ~vector();

        vector& operator=(const vector& other);
        vector& operator=(vector&& other) noexcept;

        void swap(vector& other) noexcept;

        size_t size() const { return _size; }
        size_t capacity() const { return _capacity; }
        bool empty() const { return !_size; }

        T& operator[](size_t pos) { return _buffer[pos]; }
        const T& operator[](size_t pos) const { return _buffer[pos]; }

        T& at(size_t pos);
        const T& at(size_t pos) const;

        template<typename... Args>
        T& emplace(size_t pos, Args&&... args);
        T& insert(size_t pos, const T& value);
        T& insert(size_t pos, T&& value);

        template<typename... Args>
        T& emplace_back(Args&&... args);
        T& push_back(const T& value);
        T& push_back(T&& value);

        void erase(size_t pos);
        void pop_back();

        void reserve(size_t capacity);
        void resize(size_t count);
        void clear();
        void shrink_to_fit();
    };

    template<typename T>
    void vector<T>::_reallocate(size_t new_capacity) {
        T* new_buffer = static_cast<T*>(operator new(new_capacity * sizeof(T)));
        for (size_t i = 0; i < _size; i++) {
            std::construct_at(new_buffer + i, std::move(_buffer[i]));
            std::destroy_at(_buffer + i);
        }
        operator delete(_buffer);
        _buffer = new_buffer;
        _capacity = new_capacity;
    }

    template<typename T>
    void vector<T>::reserve(size_t capacity) {
        if (capacity > _capacity) {
            _reallocate(capacity);
        }
    }

    template<typename T>
    vector<T>::~vector() {
        for (size_t i = 0; i < _size; ++i) {
            std::destroy_at(_buffer + i);
        }
        operator delete(_buffer);
    }

    template<typename T>
    vector<T>::vector(const vector& other) :
        _size(other._size),
        _capacity(other._capacity) {
        if (_capacity > 0) {
            _buffer = static_cast<T*>(operator new(_capacity * sizeof(T)));
            for (size_t i = 0; i < _size; i++) {
                std::construct_at(_buffer + i, std::move(other._buffer[i]));
            }
        }
    }

    template<typename T>
    vector<T>::vector(vector&& other) noexcept :
        _size(other._size),
        _capacity(other._capacity),
        _buffer(other._buffer) {
        other._buffer = nullptr;
        other._size = 0;
        other._capacity = 0;
    }

    template<typename T>
    vector<T>::vector(size_t count) :
        _size(count),
        _capacity(count) {
        if (_capacity > 0) {
            _buffer = static_cast<T*>(operator new(_capacity * sizeof(T)));
            for (size_t i = 0; i < _size; i++) {
                std::construct_at(_buffer + i);
            }
        }
    }

    template<typename T>
    vector<T>::vector(size_t count, const T& value) :
        _size(count),
        _capacity(count) {
        if (_capacity > 0) {
            _buffer = static_cast<T*>(operator new(_capacity * sizeof(T)));
            for (size_t i = 0; i < _size; i++) {
                std::construct_at(_buffer + i, value);
            }
        }
    }

    template<typename T>
    vector<T>::vector(std::initializer_list<T> init) :
        _size(init.size()),
        _capacity(init.size()) {
        if (_capacity > 0) {
            _buffer = static_cast<T*>(operator new(_capacity * sizeof(T)));
            size_t i = 0;
            for (const T& item : init) {
                std::construct_at(_buffer + i, item);
                i++;
            }
        }
    }

    template<typename T>
    vector<T>& vector<T>::operator=(const vector& other) {
        vector temp(other);
        swap(temp);  // TODO: Consider not to use swap idiom here to avoid extra allocation
        return *this;
    }

    template<typename T>
    vector<T>& vector<T>::operator=(vector&& other) noexcept {
        swap(other);
        return *this;
    }

    template<typename T>
    void vector<T>::swap(vector& other) noexcept {
        std::swap(_size, other._size);
        std::swap(_capacity, other._capacity);
        std::swap(_buffer, other._buffer);
    }

    template<typename T>
    T& vector<T>::at(size_t pos) {
        if (pos >= _size) {
            throw std::out_of_range("Index is out of range");
        }
        return _buffer[pos];
    }

    template<typename T>
    const T& vector<T>::at(size_t pos) const {
        if (pos >= _size) {
            throw std::out_of_range("Index is out of range");
        }
        return _buffer[pos];
    }

    template<typename T>
    template<typename... Args>
    T& vector<T>::emplace(size_t pos, Args&&... args) {
        if (pos > _size) {
            throw std::out_of_range("Index is out of range");
        }
        if (_size >= _capacity) {
            _reallocate(_capacity ? _capacity * 2 : 1);
        }
        for (size_t i = _size; i > pos; i--) {
            std::construct_at(_buffer + i, std::move(_buffer[i - 1]));
            std::destroy_at(_buffer + i - 1);
        }
        T* ptr = std::construct_at(_buffer + pos, std::forward<Args>(args)...);
        _size++;
        return *ptr;
    }

    template<typename T>
    T& vector<T>::insert(size_t pos, const T& value) {
        return emplace(pos, value);
    }

    template<typename T>
    T& vector<T>::insert(size_t pos, T&& value) {
        return emplace(pos, std::move(value));
    }

    template<typename T>
    template<typename... Args>
    T& vector<T>::emplace_back(Args&&... args) {
        return emplace(_size, std::forward<Args>(args)...);
    }

    template<typename T>
    T& vector<T>::push_back(const T& value) {
        return emplace_back(value);
    }

    template<typename T>
    T& vector<T>::push_back(T&& value) {
        return emplace_back(std::move(value));
    }

    template<typename T>
    void vector<T>::erase(size_t pos) {
        if (pos >= _size) {
            throw std::out_of_range("Index is out of range");
        }
        for (size_t i = pos; i < _size - 1; i++) {
            _buffer[i] = std::move(_buffer[i + 1]);
        }
        std::destroy_at(_buffer + _size - 1);
        _size--;
    }

    template<typename T>
    void vector<T>::pop_back() {
        if (!_size) {
            throw std::out_of_range("The vector is empty");
        }
        std::destroy_at(_buffer + _size - 1);
        _size--;
    }

    template<typename T>
    void vector<T>::resize(size_t count) {
        if (count < _size) {
            for (size_t i = count; i < _size; i++) {
                std::destroy_at(_buffer + i);
            }
        } else if (count > _size) {
            if (count > _capacity) {
                _reallocate(count);
            }
            for (size_t i = _size; i < count; i++) {
                std::construct_at(_buffer + i);
            }
        }
        _size = count;
    }

    template<typename T>
    void vector<T>::clear() {
        for (size_t i = 0; i < _size; i++) {
            std::destroy_at(_buffer + i);
        }
        _size = 0;
    }

    template<typename T>
    void vector<T>::shrink_to_fit() {
        _reallocate(_size);
    }
}

#endif //VECTOR_HPP
