template<typename T, template<typename> class Container>
Stack<T, Container<T>>::Stack(): container_(new Container()){}

template<typename T, template<typename> class Container>
Stack<T, Container<T>>::Stack(const std::initializer_list<T>& stackInit): container_(new Container(stackInit)){

}
template<typename T, template<typename> class Container>
Stack<T, Container<T>>::Stack(const Stack& other){
    container_ = new Container(other.container_);
}
template<typename T, template<typename> class Container>
Stack<T, Container<T>>::Stack(const Container<T>& container): container_(new Container(container)){
    
}


template<typename T, template<typename> class Container>
bool Stack<T, Container<T>>::isEmpty() const{
    return container_->getLength() == 0;
}

template<typename T, template<typename> class Container>
auto Stack<T, Container<T>>::begin(){
    return container_->begin();
}

template<typename T, template<typename> class Container>
auto Stack<T, Container<T>>::end(){
    return container_->end();
}


template<typename T, template<typename> class Container>
void Stack<T, Container<T>>::push(T value){
    container_->append(value);
}
template<typename T, template<typename> class Container>
void Stack<T, Container<T>>::pop(){
    container_->popAt(container_->getLength() - 1);
}


template<typename T, template<typename> class Container>
auto Stack<T, Container<T>>::top() const{
    return container_->getLast();
}

template<typename T, template<typename> class Container>
auto Stack<T, Container<T>>::size() const{
    return container_->getLength();
}


