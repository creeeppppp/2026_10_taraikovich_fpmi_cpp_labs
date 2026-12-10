#include "forward_list_impl.h"

ForwardList::Iterator ForwardList::begin() {
    return Iterator(head_);
}
ForwardList::Iterator ForwardList::end() {
    return Iterator(nullptr);
}
ForwardList::ConstIterator ForwardList::begin() const {
    return ConstIterator(head_);
}
ForwardList::ConstIterator ForwardList::end() const {
    return ConstIterator(nullptr);
}
ForwardList::ConstIterator ForwardList::cbegin() const {
    return ConstIterator(head_);
}
ForwardList::ConstIterator ForwardList::cend() const {
    return ConstIterator(nullptr);
}
ForwardList::Iterator ForwardList::before_begin() {
    return Iterator(nullptr);
};
ForwardList::ConstIterator ForwardList::before_begin() const {
    return ConstIterator(nullptr);
};
ForwardList::ConstIterator ForwardList::cbefore_begin() const {
    return ConstIterator(nullptr);
};

ForwardList::ForwardList(const ForwardList& other) : head_(nullptr), size_(0) {
    if (other.head_ == nullptr) {
        return;
    }
    head_ = new Node(other.head_->value_);
    Node* current = head_;
    Node* next = other.head_->next_;
    while (next != nullptr) {
        current->next_ = new Node(next->value_);
        current = current->next_;
        next = next->next_;
    }
    size_ = other.size_;
}
ForwardList::ForwardList(size_t count, int32_t value) : head_(nullptr), size_(0) {
    for (size_t i = 0; i < count; i++) {
        PushFront(value);
    }
}
ForwardList::ForwardList(std::initializer_list<int32_t> init) : head_(nullptr), size_(0) {
    for (auto it = std::rbegin(init); it != std::rend(init); it++) {
        PushFront(*it);
    }
};
ForwardList& ForwardList::operator=(const ForwardList& other) {
    if (this == &other) {
        return *this;
    }
    Clear();
    if (other.head_ == nullptr) {
        return *this;
    }
    head_ = new Node(other.head_->value_);
    Node* current = head_;
    Node* next = other.head_->next_;
    while (next != nullptr) {
        current->next_ = new Node(next->value_);
        current = current->next_;
        next = next->next_;
    }
    size_ = other.size_;
    return *this;
}
ForwardList::~ForwardList() {
    Clear();
};

void ForwardList::PushFront(int32_t value) {
    Node* node = new Node(value);
    node->next_ = head_;
    head_ = node;
    ++size_;
}
void ForwardList::PopFront() {
    if (head_ == nullptr) {
        return;
    }
    Node* old_head = head_;
    head_ = head_->next_;
    delete old_head;
    size_--;
}
void ForwardList::Remove(int32_t value) {
    Node** current = &head_;
    while (*current != nullptr) {
        if ((*current)->value_ == value) {
            Node* to_del = *current;
            *current = (*current)->next_;
            delete to_del;
            size_--;
        } else {
            current = &((*current)->next_);
        }
    }
}
void ForwardList::Clear() {
    while (head_ != nullptr) {
        PopFront();
    }
}
bool ForwardList::FindByValue(int32_t value) {
    bool flag = false;
    Node* current = head_;
    while (current != nullptr) {
        if (current->value_ == value) {
            flag = true;
            break;
        }
        current = current->next_;
    }
    return flag;
}
void ForwardList::Print(std::ostream& os) {
    Node* current = head_;
    while (current != nullptr) {
        os << current->value_;
        if (current->next_ != nullptr) {
            os << " ";
        }
        current = current->next_;
    }
}
int32_t ForwardList::Front() const {
    return head_->value_;
};
size_t ForwardList::Size() const {
    return size_;
};

void ForwardList::SpliceAfter(ConstIterator pos, ForwardList& other) {
    if (this == &other || other.head_ == nullptr) {
        return;
    }
    Node* last = other.head_;
    while (last->next_ != nullptr) {
        last = last->next_;
    }
    Node* pos_node = pos.GetNode();
    if (pos_node == nullptr) {
        last->next_ = head_;
        head_ = other.head_;
    } else {
        last->next_ = pos_node->next_;
        pos_node->next_ = other.head_;
    }
    size_ += other.size_;
    other.head_ = nullptr;
    other.size_ = 0;
}
void ForwardList::SpliceAfter(ConstIterator pos, ForwardList& other, ConstIterator it) {
    Node* it_node = it.GetNode();
    Node* moved = (it_node == nullptr) ? other.head_ : it_node->next_;
    if (moved == nullptr) {
        return;
    }
    Node* pos_node = pos.GetNode();
    if (this == &other && (pos == it || pos_node == moved)) {
        return;
    }
    if (it_node == nullptr) {
        other.head_ = moved->next_;
    } else {
        it_node->next_ = moved->next_;
    }
    if (pos_node == nullptr) {
        moved->next_ = head_;
        head_ = moved;
    } else {
        moved->next_ = pos_node->next_;
        pos_node->next_ = moved;
    }
    --other.size_;
    ++size_;
}
void ForwardList::SpliceAfter(ConstIterator pos, ForwardList& other, ConstIterator first,
                              ConstIterator last) {
    Node* first_node = first.GetNode();
    Node* last_node = last.GetNode();
    Node* first_move = (first_node == nullptr) ? other.head_ : first_node->next_;
    if (first_move == nullptr || first_move == last_node) {
        return;
    }
    Node* last_move = first_move;
    size_t counter = 1;
    while (last_move->next_ != last_node) {
        last_move = last_move->next_;
        counter++;
    }
    if (first_node == nullptr) {
        other.head_ = last_move->next_;
    } else {
        first_node->next_ = last_move->next_;
    }
    Node* pos_node = pos.GetNode();
    if (pos_node == nullptr) {
        last_move->next_ = head_;
        head_ = first_move;
    } else {
        last_move->next_ = pos_node->next_;
        pos_node->next_ = first_move;
    }

    other.size_ -= counter;
    size_ += counter;
};