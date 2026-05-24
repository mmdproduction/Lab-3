template<typename T, template<typename> class Container>

template<typename T, template<typename> class Container>

template<typename T, template<typename> class Container>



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
    container_->popAt(0);
}


template<typename T, template<typename> class Container>
auto Stack<T, Container<T>>::top() const{
    return container_->getLast();
}

template<typename T, template<typename> class Container>
auto Stack<T, Container<T>>::size() const{
    return container_->getLength();
}


