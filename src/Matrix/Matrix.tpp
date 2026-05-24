template<typename T, template<typename> class Container>
T SquareMatrix<T, Container<T>>::get(size_t row, size_t column) const {
        return mContainer_->get(idx(row, column));
    }
 

template<typename T, template<typename> class Container>
void SquareMatrix<T, Container<T>>::set(T value, size_t row, size_t column) {
        mContainer_->set(value, idx(row, column));
    }


template<typename T, template<typename> class Container>
T SquareMatrix<T, Container<T>>::determinant() const {
        return det_(*this, size_);
    }


template<typename T, template<typename> class Container>
size_t SquareMatrix<T, Container<T>>::rank() const {
        size_t n = size_;
        ArraySequence<double> m;
        for (size_t i = 0; i < n * n; ++i)
            m.append(static_cast<double>(mContainer_->get(i)));
 
        auto mget = [&](size_t r, size_t c) -> double { return m.get(r * n + c); };
        auto mset = [&](size_t r, size_t c, double v) { m.set(v, r * n + c); };
 
        ArraySequence<bool> rowUsed;
        for (size_t i = 0; i < n; ++i) rowUsed.append(false);
 
        size_t rank = 0;
        for (size_t col = 0; col < n; ++col) {
            size_t pivot = n;
            for (size_t row = 0; row < n; ++row) {
                if (!rowUsed.get(row) && std::abs(mget(row, col)) > 1e-9) {
                    pivot = row;
                    break;
                }
            }
            if (pivot == n) continue;
            ++rank;
            rowUsed.set(true, pivot);
 
            for (size_t row = 0; row < n; ++row) {
                if (row == pivot || std::abs(mget(row, col)) < 1e-9) continue;
                double factor = mget(row, col) / mget(pivot, col);
                for (size_t k = col; k < n; ++k)
                    mset(row, k, mget(row, k) - factor * mget(pivot, k));
            }
        }
        return rank;
    }

template<typename T, template<typename> class Container>
SquareMatrix<double, Container> SquareMatrix<T, Container<T>>::inverseMatrix() const {
        if (std::abs(static_cast<double>(determinant())) < 1e-9)
            throw std::runtime_error("Matrix is singular, inverse does not exist");
 
        size_t n = size_;
        ArraySequence<double> aug;
        for (size_t i = 0; i < n; ++i) {
            for (size_t j = 0; j < n; ++j)
                aug.append(static_cast<double>(get(i, j)));
            for (size_t j = 0; j < n; ++j)
                aug.append(i == j ? 1.0 : 0.0);
        }
 
        auto aget = [&](size_t r, size_t c) -> double { return aug.get(r * 2 * n + c); };
        auto aset = [&](size_t r, size_t c, double v) { aug.set(v, r * 2 * n + c); };
 
        auto swapRows = [&](size_t r1, size_t r2) {
            for (size_t k = 0; k < 2 * n; ++k) {
                double tmp = aget(r1, k);
                aset(r1, k, aget(r2, k));
                aset(r2, k, tmp);
            }
        };
 
        for (size_t col = 0; col < n; ++col) {
            // Partial pivoting
            size_t maxRow = col;
            for (size_t row = col + 1; row < n; ++row)
                if (std::abs(aget(row, col)) > std::abs(aget(maxRow, col)))
                    maxRow = row;
            swapRows(col, maxRow);
 
            double pivot = aget(col, col);
            for (size_t k = col; k < 2 * n; ++k)
                aset(col, k, aget(col, k) / pivot);
 
            for (size_t row = 0; row < n; ++row) {
                if (row == col) continue;
                double factor = aget(row, col);
                for (size_t k = col; k < 2 * n; ++k)
                    aset(row, k, aget(row, k) - factor * aget(col, k));
            }
        }
 
        SquareMatrix<double, Container> result(n);
        for (size_t i = 0; i < n; ++i)
            for (size_t j = 0; j < n; ++j)
                result.set((aget(i, n + j)), i, j);
        return result;
    }
};