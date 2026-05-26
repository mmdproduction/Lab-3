#include<concepts>
#include<functional>
#include"Exception.hpp"


template<typename Container, typename T>
concept Stackable = requires(Container container, T value, size_t index){
    { container.getLast() } -> std::convertible_to<T>;
    {container.begin()};
    {container.end()};
    {container.getLength()} -> std::convertible_to<size_t>;
    {container.append(value)};
    {container.popAt(index)};

};

template<typename T, template<typename> class Container>
requires Stackable<Container<T>, T>

class Stack{
    private:
    Container<T>* container_;


    public:

    Stack();
    Stack(const std::initializer_list<T>& stackInit);
    Stack(const Stack& other);
    Stack(const Container<T>& container);



    void push(T value);
    void pop();
    void clear();

    T top() const;
    auto size() const;
    bool isEmpty() const;

    auto begin();
    auto end();


};

#include"Stack.tpp"
