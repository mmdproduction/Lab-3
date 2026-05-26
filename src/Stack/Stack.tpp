template<typename T, template<typename> class Container>
requires Stackable<Container<T>, T>
Stack<T, Container>::Stack(): container_(new Container<T>()){}

template<typename T, template<typename> class Container>
requires Stackable<Container<T>, T>
Stack<T, Container>::Stack(const std::initializer_list<T>& stackInit): container_(new Container<T>(stackInit)){

}
template<typename T, template<typename> class Container>
requires Stackable<Container<T>, T>
Stack<T, Container>::Stack(const Stack& other){
    container_ = new Container(*(other.container_));
}
template<typename T, template<typename> class Container>
requires Stackable<Container<T>, T>
Stack<T, Container>::Stack(const Container<T>& container): container_(new Container<T>(container)){
    
}


template<typename T, template<typename> class Container>
requires Stackable<Container<T>, T>
bool Stack<T, Container>::isEmpty() const{
    return container_->getLength() == 0;
}

template<typename T, template<typename> class Container>
requires Stackable<Container<T>, T>
auto Stack<T, Container>::begin(){
    return container_->begin();
}

template<typename T, template<typename> class Container>
requires Stackable<Container<T>, T>
auto Stack<T, Container>::end(){
    return container_->end();
}


template<typename T, template<typename> class Container>
requires Stackable<Container<T>, T>
void Stack<T, Container>::push(T value){
    container_->append(value);
}
template<typename T, template<typename> class Container>
requires Stackable<Container<T>, T>
void Stack<T, Container>::pop(){
    container_->popAt(container_->getLength() - 1);
}

template<typename T, template<typename> class Container>
requires Stackable<Container<T>, T>
void Stack<T, Container>::clear(){
    delete container_;
    container_ = new Container<T>();
}


template<typename T, template<typename> class Container>
requires Stackable<Container<T>, T>
T Stack<T, Container>::top() const{
    return container_->getLast();
}

template<typename T, template<typename> class Container>
requires Stackable<Container<T>, T>
auto Stack<T, Container>::size() const{
    return container_->getLength();
}


