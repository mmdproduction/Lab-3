template<typename T, template<typename> class Container>
requires Queueable<Container<T>, T>
Queue<T, Container<T>>::Queue(): container_(new Container()){}


template<typename T, template<typename> class Container>
requires Queueable<Container<T>, T>
Queue<T, Container<T>>::Queue(const std::initializer_list<T>& queueInit): container_(new Container(queueInit)){}

template<typename T, template<typename> class Container>
requires Queueable<Container<T>, T>
Queue<T, Container<T>>::Queue(const Queue<T, Container<T>>& other){
    container_ = new Container(other.container_);
}

template<typename T, template<typename> class Container>
requires Queueable<Container<T>, T>
Queue<T, Container<T>>::Queue(const Container<T>& container): container_(new Container(container)){}

template<typename T, template<typename> class Container>
requires Queueable<Container<T>, T>
void Queue<T, Container<T>>::push(T value){
    container_->append(value);
}
template<typename T, template<typename> class Container>
requires Queueable<Container<T>, T>
void Queue<T, Container<T>>::pop(){
    container_->popAt(0);
}


template<typename T, template<typename> class Container>
requires Queueable<Container<T>, T>
auto Queue<T, Container<T>>::front() const{
    return container_->getFirst();
}

template<typename T, template<typename> class Container>
requires Queueable<Container<T>, T>
auto Queue<T, Container<T>>::size() const{
    return container_->getLength();
}

template<typename U>
template<typename T, template<typename> class Container>
requires Queueable<Container<T>, T>
auto Queue<T, Container<T>>::map(std::function<U(const T&)> mapper){
    container_ = container_->map(mapper);

}

template<typename T, template<typename> class Container>
requires Queueable<Container<T>, T>
auto Queue<T, Container<T>>::where(std::function<bool(const T&)> filter){
    container_ = container_->where(filter);
}

template<typename U, typename F>
template<typename T, template<typename> class Container>
requires Queueable<Container<T>, T>
auto Queue<T, Container<T>>::reduce(F&& reducer, U initial) const{
    return container_->reduce(reducer, initial);
}

template<typename T, template<typename> class Container>
requires Queueable<Container<T>, T>
auto Queue<T, Container<T>>::concat(Queue<T, Container<T>>& other){
    container_ = container_->concat(other.container_);
}


template<typename T, template<typename> class Container>
requires Queueable<Container<T>, T>
bool Queue<T, Container<T>>::isEmpty() const{
    return container_->getLength() == 0;
}

template<typename T, template<typename> class Container>
requires Queueable<Container<T>, T>
auto Queue<T, Container<T>>::begin(){
    return container_->begin();
}


template<typename T, template<typename> class Container>
requires Queueable<Container<T>, T>
auto Queue<T, Container<T>>::end(){
    return container_->end();
}