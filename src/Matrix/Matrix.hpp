#include<concepts>
#include<functional>
#include"Exception.hpp"


template<typename Container, typename T>
concept Matrixable = requires(Container container, T value, size_t index){
    {container.get(index)} -> std::common_reference_with<T>;
    {container.begin()};
    {container.end()};
    {container.getLength()} -> std::convertible_to<size_t>;
    {container.set(value, index)};

};

template<typename T>
concept arithmetical = std::integral<T> || std::floating_point<T>;
template<arithmetical T, template<typename> class Container>
requires Matrixable<Container<T>, T>

class SquareMatrix{
    private:

    class MatrixProxy{
        private:
        Container<T>& proxyContainer_;
        size_t row_;
        size_t size_;
        public:
        MatrixProxy(size_t row, size_t size, Container<T>& proxyContainer_): row_(row), size_(size), proxyContainer_(proxyContainer){}
        T operator[](size_t index){
            return proxyContainer_.get(row_ * size_ + index);
        }
    };


    Container<T>* mContainer_;
    size_t size;

    public:

    SquareMatrix(size_t size);
    SquareMatrix(const std::initializer_list<T>& matrixInit);
    SquareMatrix(const SquareMatrix& other);

    T get(size_t row, size_t column);
    void set(T value, size_t row, size_t column);

    T determinant() const;
    size_t rank() const;

    SquareMatrix<T> inverseMatrix();




    
    MatrixProxy operator[](size_t index){
            return MatrixProxy(index, size, *mContainer_));
        }


};