#include<concepts>
#include<functional>
#include"Exception.hpp"


template<typename Container, typename T>
concept Queueable = requires(Container container, T value, size_t index){
    {container.getLast()} -> std::common_reference_with<T>;
    {container.begin()};
    {container.end()};
    {container.getLength()} -> std::convertible_to<size_t>;
    {container.append(value)};
    {container.popAt(index)};

};

template<typename T, template<typename> class Container>
requires Queueable<Container<T>, T>

class Queue{
    private:
    Container<T>* container_;


    public:

    Queue();
    Queue(const std::initializer_list<T>& queueInit);
    Queue(const Queue& other);
    Queue(const Container<T>& container);



    void push(T value);
    void pop();

    auto front() const;
    auto size() const;

    template<typename U>
    auto map(std::function<U(const T&)> mapper);
    auto where(std::function<bool(const T&)> filter);

    template<typename U, typename F>
    auto reduce(F&& reducer, U initial) const;

    auto concat(Queue<T, Container<T>>& other);

    bool isEmpty() const;

    auto begin();
    auto end();
    
}

include"Queue.tpp"