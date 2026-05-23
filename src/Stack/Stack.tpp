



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