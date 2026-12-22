#include "forward_list_impl.h"
#include <utility>

ForwardList::Iterator ForwardList::begin() {
    return Iterator(before_begin_.next_);
}

ForwardList::Iterator ForwardList::end() {
    return Iterator(nullptr);
}


ForwardList::ConstIterator ForwardList::begin() const {
    return ConstIterator(before_begin_.next_);
}

ForwardList::ConstIterator ForwardList::end() const {
    return ConstIterator(nullptr);
}

ForwardList::ConstIterator ForwardList::cbegin() const {
    return ConstIterator(before_begin_.next_);
}

ForwardList::ConstIterator ForwardList::cend() const {
    return ConstIterator(nullptr);
}


ForwardList::Iterator ForwardList::before_begin() {
    return Iterator(&before_begin_);
}

ForwardList::ConstIterator ForwardList::before_begin() const {
    return ConstIterator(&before_begin_);
}

ForwardList::ConstIterator ForwardList::cbefore_begin() const {
    return ConstIterator(&before_begin_);
}


ForwardList::ForwardList() : before_begin_(0), size_(0) {
}

ForwardList::ForwardList(const ForwardList& other) : before_begin_(0), size_(0) {
    Node* tail = &before_begin_;
    for (Node* curr = other.before_begin_.next_; curr != nullptr; curr = curr->next_) {
        tail->next_ = new Node(curr->value_);
        tail = tail->next_;
        ++size_;
    }
}
ForwardList::ForwardList(size_t count, int32_t value) : before_begin_(0), size_(0) {
    for (size_t i = 0; i < count; ++i) {
        PushFront(value);
    }
}
ForwardList::ForwardList(std::initializer_list<int32_t> init) : before_begin_(0), size_(0) {
    Node* tail = &before_begin_;
    for (int32_t value : init) {
        tail->next_ = new Node(value);
        tail = tail->next_;
        ++size_;
    }
}
ForwardList& ForwardList::operator=(const ForwardList& other) {
    if (this == &other) {
        return *this;
    }
    ForwardList temp(other);
    std::swap(before_begin_.next_, temp.before_begin_.next_);
    std::swap(size_, temp.size_);
    return *this;
}
ForwardList::~ForwardList() {
    Clear();
}


void ForwardList::PushFront(int32_t value) {
    Node* new_node = new Node(value);
    new_node->next_ = before_begin_.next_;
    before_begin_.next_ = new_node;
    ++size_;
}

void ForwardList::PopFront() {
    if (before_begin_.next_ == nullptr) {
        return;
    }
    Node* to_delete = before_begin_.next_;
    before_begin_.next_ = to_delete->next_;
    delete to_delete;
    --size_;
}

void ForwardList::Remove(int32_t value) {
    Node* prev = &before_begin_;
    while (prev->next_ != nullptr) {
        if (prev->next_->value_ == value) {
            Node* to_delete = prev->next_;
            prev->next_ = to_delete->next_;
            delete to_delete;
            --size_;
        }
        else {
            prev = prev->next_;
        }
    }
}

void ForwardList::Clear() {
    while (before_begin_.next_ != nullptr) {
        PopFront();
    }
}

bool ForwardList::FindByValue(int32_t value) {
    for (Node* curr = before_begin_.next_; curr != nullptr; curr = curr->next_) {
        if (curr->value_ == value) {
            return true;
        }
    }
    return false;
}

void ForwardList::Print(std::ostream& out) {
    for (Node* curr = before_begin_.next_; curr != nullptr; curr = curr->next_) {
        out << curr->value_;
        if (curr->next_ != nullptr) {
            out << ' ';
        }
    }
}

int32_t ForwardList::Front() const {
    return before_begin_.next_->value_;
}

size_t ForwardList::Size() const {
    return size_;
}


void ForwardList::SpliceAfter(ConstIterator pos, ForwardList& other) {
    if (this == &other || other.before_begin_.next_ == nullptr) {
        return;
    }

    Node* pos_node = pos.position_;
    Node* other_first = other.before_begin_.next_;
    Node* other_last = other_first;

    while (other_last->next_ != nullptr) {
        other_last = other_last->next_;
    }

    other_last->next_ = pos_node->next_;
    pos_node->next_ = other_first;

    size_ += other.size_;
    other.before_begin_.next_ = nullptr;
    other.size_ = 0;
}

void ForwardList::SpliceAfter(ConstIterator pos, ForwardList& other, ConstIterator it) {
    Node* pos_node = pos.position_;
    Node* it_node = it.position_;

    if (it_node == nullptr || it_node->next_ == nullptr) {
        return;
    }

    Node* target = it_node->next_;
    if (pos_node == it_node || pos_node == target) {
        return;
    }

    it_node->next_ = target->next_;
    target->next_ = pos_node->next_;
    pos_node->next_ = target;

    if (this != &other) {
        ++size_;
        --other.size_;
    }
}

void ForwardList::SpliceAfter(ConstIterator pos, ForwardList& other, ConstIterator first, ConstIterator last) {
    Node* pos_node = pos.position_;
    Node* first_node = first.position_;
    Node* last_node = last.position_;

    if (first_node == nullptr || first_node == last_node || first_node->next_ == last_node) {
        return;
    }

    Node* range_first = first_node->next_;
    Node* range_last = range_first;
    size_t moved_count = 1;

    while (range_last->next_ != last_node) {
        range_last = range_last->next_;
        ++moved_count;
    }

    first_node->next_ = last_node;
    range_last->next_ = pos_node->next_;
    pos_node->next_ = range_first;

    if (this != &other) {
        size_ += moved_count;
        other.size_ -= moved_count;
    }
}
