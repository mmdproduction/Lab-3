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
        MatrixProxy(size_t row, size_t size, Container<T>& proxyContainer): row_(row), size_(size), proxyContainer_(proxyContainer){}
        T operator[](size_t index){
            return proxyContainer_.get(row_ * size_ + index);
        }
    };


    Container<T>* mContainer_;
    size_t size_;

    size_t idx(size_t row, size_t col) const { return row * size_ + col; }

    static SquareMatrix buildMinor_(const SquareMatrix& m, size_t skipRow, size_t skipCol, size_t n) {
        SquareMatrix minor(n - 1);
        size_t mi = 0;
        for (size_t i = 0; i < n; ++i) {
            if (i == skipRow) continue;
            size_t mj = 0;
            for (size_t j = 0; j < n; ++j) {
                if (j == skipCol) continue;
                minor.set(m.get(i, j), mi, mj);
                ++mj;
            }
            ++mi;
        }
        return minor;
    }
 
    static T det_(const SquareMatrix& m, size_t n) {
        if (n == 1) return m.get(0, 0);
        if (n == 2)
            return m.get(0, 0) * m.get(1, 1) - m.get(0, 1) * m.get(1, 0);
 
        T result = T{};
        for (size_t col = 0; col < n; ++col) {
            SquareMatrix minor = buildMinor_(m, 0, col, n);
            T cofactor = m.get(0, col) * det_(minor, n - 1);
            result += (col % 2 == 0) ? cofactor : -cofactor;
        }
        return result;
    }

    public:

    SquareMatrix(size_t size) : size_(size) {
        mContainer_ = new Container<T>();
        for (size_t i = 0; i < size_ * size_; ++i)
            mContainer_->append(T{});
    }
 
    SquareMatrix(const std::initializer_list<T>& matrixInit) {
        size_t n = static_cast<size_t>(std::sqrt(matrixInit.size()));
        if (n * n != matrixInit.size())
            throw InvalidMatrixSize();
        size_ = n;
        mContainer_ = new Container<T>(matrixInit);
    }

    SquareMatrix(const SquareMatrix& other) : size_(other.size_) {
        mContainer_ = new Container<T>(*(other.mContainer_));
    }

    T get(size_t row, size_t column) const;
    void set(T value, size_t row, size_t column);

    T determinant() const;
    size_t rank() const;

    SquareMatrix inverseMatrix();




    
    MatrixProxy operator[](size_t index){
            return MatrixProxy(index, size, *mContainer_);
        }


};

#include"Matrix.tpp"