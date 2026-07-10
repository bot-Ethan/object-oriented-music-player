#ifndef LINK_LIST_H
#define LINK_LIST_H

#include <cstddef>
#include <memory>
#include <utility>

// A minimal singly linked list used to demonstrate ownership and traversal.
// Nodes are exclusively owned by std::unique_ptr, so cleanup is automatic.
template <typename T>
class LinkList {
public:
    LinkList() = default;
    ~LinkList() = default;

    LinkList(const LinkList&) = delete;
    LinkList& operator=(const LinkList&) = delete;
    LinkList(LinkList&&) = delete;
    LinkList& operator=(LinkList&&) = delete;

    void pushBack(const T& value) {
        auto node = std::make_unique<Node>(value);
        Node* newTail = node.get();

        if (tail_ == nullptr) {
            head_ = std::move(node);
        } else {
            tail_->next = std::move(node);
        }

        tail_ = newTail;
        ++size_;
    }

    template <typename Predicate>
    T* findIf(Predicate predicate) {
        Node* current = head_.get();
        while (current != nullptr) {
            if (predicate(current->data)) {
                return &current->data;
            }
            current = current->next.get();
        }
        return nullptr;
    }

    template <typename Predicate>
    const T* findIf(Predicate predicate) const {
        const Node* current = head_.get();
        while (current != nullptr) {
            if (predicate(current->data)) {
                return &current->data;
            }
            current = current->next.get();
        }
        return nullptr;
    }

    template <typename Predicate>
    bool eraseIf(Predicate predicate) {
        std::unique_ptr<Node>* link = &head_;
        Node* previous = nullptr;

        while (*link != nullptr) {
            Node* current = link->get();
            if (predicate(current->data)) {
                const bool deletingTail = current == tail_;
                *link = std::move(current->next);
                if (deletingTail) {
                    tail_ = previous;
                }
                --size_;
                return true;
            }
            previous = current;
            link = &current->next;
        }
        return false;
    }

    template <typename Function>
    void forEach(Function function) const {
        const Node* current = head_.get();
        while (current != nullptr) {
            function(current->data);
            current = current->next.get();
        }
    }

    [[nodiscard]] bool empty() const noexcept { return size_ == 0; }
    [[nodiscard]] std::size_t size() const noexcept { return size_; }

private:
    struct Node {
        explicit Node(const T& value) : data(value) {}

        T data;
        std::unique_ptr<Node> next;
    };

    std::unique_ptr<Node> head_;
    Node* tail_ = nullptr;
    std::size_t size_ = 0;
};

#endif
