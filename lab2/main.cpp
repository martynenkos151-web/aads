#include <iostream>
#include <stdexcept>
#include <cstdlib>
#include <ctime>

template <typename T>
struct Node {
    T data;
    Node* next;
    Node* prev;
    
    Node(const T& value) : data(value), next(nullptr), prev(nullptr) {}
};

template <typename T>
class LinkedList {
private:
    Node<T>* head_;
    size_t size_;

public:
    LinkedList() : head_(nullptr), size_(0) {}

    explicit LinkedList(size_t count) : head_(nullptr), size_(0) {
        std::srand(static_cast<unsigned>(std::time(nullptr)));
        for (size_t i = 0; i < count; ++i) {
            T value = static_cast<T>(std::rand() % 100);
            push_tail(value);
        }
    }

    LinkedList(const LinkedList& other) : head_(nullptr), size_(0) {
        if (other.head_ == nullptr) return;
        Node<T>* cur = other.head_;
        do {
            push_tail(cur->data);
            cur = cur->next;
        } while (cur != other.head_);
    }

    LinkedList& operator=(const LinkedList& other) {
        if (this == &other) return *this;
        clear();
        if (other.head_ == nullptr) return *this;
        Node<T>* cur = other.head_;
        do {
            push_tail(cur->data);
            cur = cur->next;
        } while (cur != other.head_);
        return *this;
    }

    ~LinkedList() {
        clear();
    }

    void clear() {
        if (head_ == nullptr) {
            size_ = 0;
            return;
        }
        Node<T>* cur = head_->next;
        while (cur != head_) {
            Node<T>* tmp = cur;
            cur = cur->next;
            delete tmp;
        }
        delete head_;
        head_ = nullptr;
        size_ = 0;
    }

    size_t size() const { return size_; }
    bool empty() const { return size_ == 0; }

    void push_tail(const T& value) {
        Node<T>* node = new Node<T>(value);
        if (head_ == nullptr) {
            head_ = node;
            head_->next = head_;
            head_->prev = head_;
        } else {
            Node<T>* tail = head_->prev;
            tail->next = node;
            node->prev = tail;
            node->next = head_;
            head_->prev = node;
        }
        ++size_;
    }

    void push_tail(const LinkedList& other) {
        if (other.head_ == nullptr) return;
        Node<T>* cur = other.head_;
        do {
            push_tail(cur->data);
            cur = cur->next;
        } while (cur != other.head_);
    }

    void push_head(const T& value) {
        push_tail(value);
        head_ = head_->prev;
    }

    void push_head(const LinkedList& other) {
        if (other.head_ == nullptr) return;
        Node<T>* cur = other.head_->prev;  // хвост
        do {
            push_head(cur->data);
            cur = cur->prev;
        } while (cur != other.head_->prev);
    }

    void pop_heads() {
        if (head_ == nullptr)
            throw std::out_of_range("pop_heads: list is empty");
        Node<T>* old = head_;
        if (size_ == 1) {
            head_ = nullptr;
        } else {
            Node<T>* newHead = head_->next;
            Node<T>* tail = head_->prev;
            newHead->prev = tail;
            tail->next = newHead;
            head_ = newHead;
        }
        delete old;
        --size_;
    }

    void pop_tails() {
        if (head_ == nullptr)
            throw std::out_of_range("pop_tails: list is empty");
        if (size_ == 1) {
            delete head_;
            head_ = nullptr;
        } else {
            Node<T>* tail = head_->prev;
            Node<T>* newTail = tail->prev;
            newTail->next = head_;
            head_->prev = newTail;
            delete tail;
        }
        --size_;
    }

    void delete_node(const T& value) {
        if (head_ == nullptr) return;
        Node<T>* cur = head_;
        size_t remaining = size_;
        while (remaining > 0) {
            Node<T>* next = cur->next;
            if (cur->data == value) {
                if (size_ == 1) {
                    delete head_;
                    head_ = nullptr;
                    size_ = 0;
                    return;
                }
                cur->prev->next = cur->next;
                cur->next->prev = cur->prev;
                if (cur == head_) head_ = cur->next;
                delete cur;
                --size_;
            }
            cur = next;
            --remaining;
            if (size_ == 0) return;
        }
    }

    const T& operator[](long long index) const {
        if (head_ == nullptr)
            throw std::out_of_range("operator[]: list is empty");
        long long n = static_cast<long long>(size_);
        long long idx = ((index % n) + n) % n;
        Node<T>* cur = head_;
        for (long long i = 0; i < idx; ++i) cur = cur->next;
        return cur->data;
    }

    T& operator[](long long index) {
        if (head_ == nullptr)
            throw std::out_of_range("operator[]: list is empty");
        long long n = static_cast<long long>(size_);
        long long idx = ((index % n) + n) % n;
        Node<T>* cur = head_;
        for (long long i = 0; i < idx; ++i) cur = cur->next;
        return cur->data;
    }

    friend std::ostream& operator<<(std::ostream& os, const LinkedList& list) {
        if (list.head_ == nullptr) {
            os << "[]";
            return os;
        }
        os << "[";
        Node<T>* cur = list.head_;
        do {
            os << cur->data;
            cur = cur->next;
            if (cur != list.head_) os << ", ";
        } while (cur != list.head_);
        os << "]";
        return os;
    }
};

template <typename T>
void reverse_list(LinkedList<T>& list) {
    if (list.size() < 2) return;
    LinkedList<T> tmp;
    while (!list.empty()) {
        tmp.push_head(list[0]);
        list.pop_heads();
    }
    list = tmp;
}

int main() {
    try {
        std::cout << "\n=== Reversed list ===" << std::endl;
        LinkedList<int> s(5);
        std::cout << "s = " << s << std::endl;
        reverse_list(s);
        std::cout << "reversed s = " << s << std::endl;

    } catch (const std::exception& e) {
        std::cout << "Unexpected: " << e.what() << std::endl;
    }
}
