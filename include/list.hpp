#ifndef LIST_HPP
#define LIST_HPP

#include <cassert>
#include <cstddef>
#include <iterator>

namespace sc {
template <typename T>
class list {
private:
  //=== the data node.
  struct Node {
    T data;
    Node* prev;
    Node* next;
  };

public:
  class const_iterator {
  public:
    using value_type = T;              //!< The type of the value stored in the list.
    using pointer = T*;                //!< Pointer to the value.
    using reference = T&;              //!< reference to the value.
    using const_reference = const T&;  //!< const reference to the value.
    using const_pointer = const T*;                //!< Pointer to the value.
    using difference_type = std::ptrdiff_t;
    using iterator_category = std::bidirectional_iterator_tag;

    // We need friendship so the list<T> class may access the private fields of the iterator.
    friend class list<T>;

  private:
    const Node * m_ptr;

  public:
      const_iterator(Node* p = nullptr) {
	  m_ptr = p;
      }
      
      const_iterator& operator++() {
	  m_ptr = m_ptr->next;
	  return *this;
      }

      const_iterator operator++(int) {
	  auto n_ptr = *this;
	  m_ptr = m_ptr->next;
	  return n_ptr;
      }

      const_iterator& operator--() {
	  m_ptr = m_ptr->prev;
	  return *this;
      }

      const_iterator operator--(int) {
	  auto n_ptr = *this;
	  m_ptr = m_ptr->prev;
	  return n_ptr;
      }

      const_reference operator*() const {
	  return m_ptr->data;
      }
      
      bool operator==(const const_iterator& rhs) const {
	  return m_ptr == rhs.m_ptr;
      }
	  
      bool operator!=(const const_iterator& rhs) const {
	  return m_ptr != rhs.m_ptr;
      }
  };

  class iterator {
    //=== Some aliases to help writing a clearer code.
  public:
    using value_type = T;              //!< The type of the value stored in the list.
    using pointer = T*;                //!< Pointer to the value.
    using reference = T&;              //!< reference to the value.
    using const_reference = const T&;  //!< const reference to the value.
    using difference_type = std::ptrdiff_t;
    using iterator_category = std::bidirectional_iterator_tag;

    // We need friendship so the list<T> class may access the private fields of the iterator.
    friend class list<T>;

    private:
      Node * m_ptr;

    public:
      iterator(Node* p = nullptr) {
	  m_ptr = p;
      }
      
      iterator& operator++() {
	  m_ptr = m_ptr->next;
	  return *this;
      }

      iterator operator++(int) {
	  auto n_ptr = *this;
	  m_ptr = m_ptr->next;
	  return n_ptr;
      }

      iterator& operator--() {
	  m_ptr = m_ptr->prev;
	  return *this;
      }

      iterator operator--(int) {
	  auto n_ptr = *this;
	  m_ptr = m_ptr->prev;
	  return n_ptr;
      }

      reference operator*() const {
	  return m_ptr->data;
      }
      
      bool operator==(const iterator& rhs) const {
	  return m_ptr == rhs.m_ptr;
      }
	  
      bool operator!=(const iterator& rhs) const {
	  return m_ptr != rhs.m_ptr;
      }
  };

  //=== Private members.
private:
  size_t m_len;  // comprimento da lista.
  Node* m_head;  // nó cabeça.
  Node* m_tail;  // nó calda.

public:
    /*  Head & tail nodes.
     *     +---+    +---+
     *     |   |--->|   |--+
     *     | H |    | T |  |
     *  +--|   |<---|   |  |
     *  |  +---+    +---+  |
     *  |                  |
     * ===                ===
     *  =                  =
     */
  //=== Public interface

  //=== [I] Special members
  list() {
      m_len = 0;
      
      m_head = new Node;
      m_tail = new Node;
      
      m_head->prev = nullptr;
      m_head->next = m_tail;

      m_tail->prev = m_head;
      m_tail->next = nullptr;
  }

  explicit list(size_t count) : list() { 
      for (size_t i = 0; i < count; ++i) {
	  Node * n_node = new Node;
	  n_node->data = T{};

	  n_node->next = m_tail;
	  n_node->prev = m_tail->prev;

	  m_tail->prev->next = n_node;
	  m_tail->prev = n_node;
	  m_len++;
      }
  }

  template <typename InputIt>
  list(InputIt first, InputIt last) : list(std::distance(first,last)) { 
    Node * target = m_head->next;
    while(first != last) {
	target->data = *first;
	target = target->next;
	first++;
    }
  }

  list(const list& clone_) : list(clone_.size()) { 
      const Node * target_copy = clone_.begin().m_ptr;
      Node * target = m_head->next;

      while(target_copy != clone_.m_tail) {
	  target->data = target_copy->data;
	  target = target->next;
	  target_copy = target_copy->next;
      }
  }

  list(std::initializer_list<T> ilist_) : list(ilist_.begin(), ilist_.end()) {}


  ~list() { /* TODO */ }

  list& operator=(const list& rhs) {
    if (this != &rhs) {
      clear();
      for (auto it = rhs.begin(); it != rhs.end(); it++) {
          push_back(*it);
      }
    }
    return *this;
  }

  list& operator=(std::initializer_list<T> ilist_) { /* TODO */ return *this; }

  //=== [II] ITERATORS
  iterator begin() { 
      return iterator(m_head->next);
  }
  const_iterator begin() const { 
      return const_iterator(m_head->next);
  }
  const_iterator cbegin() const { 
      return const_iterator(m_head->next);
  }
  iterator end() { 
      return iterator(m_tail);
  }
  const_iterator end() const { 
      return const_iterator(m_tail);
  }
  const_iterator cend() const { 
      return const_iterator(m_tail); 
  }
  //=== [III] Capacity/Status
  [[nodiscard]] bool empty() const { return size() == 0; }
  [[nodiscard]] size_t size() const { return m_len; }
  //=== [IV] Modifiers
  void clear() { 
    Node* curr = m_head->next;
    while (curr != m_tail) {
      Node* next = curr->next;
      delete curr;
      curr = next;
    }
    m_head->next = m_tail;
    m_tail->prev = m_head;
    m_len = 0;
  }

  T front() { 
      return T{*begin()}; 
  }
  T front() const { 
      return T{*cbegin()}; 
  }
  T back() { 
      return T{*(--end())}; 
  }
  T back() const { 
      return T{*(--cend())}; 
  }

  void push_front(const T& value_) { 
    Node* new_node = new Node;
    new_node->data = value_;
    new_node->next = m_head->next;
    new_node->prev = m_head;
    m_head->next->prev = new_node;
    m_head->next = new_node;
    ++m_len;  
  }
  void push_back(const T& value_) {
    Node* new_node = new Node;
    new_node->data = value_;
    new_node->next = m_tail;
    new_node->prev = m_tail->prev;
    m_tail->prev->next = new_node;
    m_tail->prev = new_node;
    ++m_len;
  }
  void pop_front() {
    Node* curr = m_head->next;
    if (curr != m_tail) {
      m_head->next = curr->next;
      curr->next->prev = m_head;
      delete curr;
      m_len--;
    }
  }
  void pop_back() {
    Node* curr = m_tail->prev;
    if (curr != m_head) {
      m_tail->prev = curr->prev;
      curr->prev->next = m_tail;
      delete curr;
      m_len--;
    }
  }

  //=== [IV-a] MODIFIERS W/ ITERATORS
  template <class InItr>
  void assign(InItr first_, InItr last_) {
    clear();
    while (first_ != last_) {
      push_back(*first_);
      first_++;
    }
  }
  void assign(std::initializer_list<T> ilist_) {
    clear();
    for (auto it = ilist_.begin(); it != ilist_.end(); it++) {
      push_back(*it);
    }
  }

  iterator insert(iterator pos_, const T& value_) {
    Node* curr = pos_.m_ptr;
    Node* prev = curr->prev;
    Node* new_ = new Node{value_, prev, curr};
    prev->next = new_;
    curr->prev = new_;
    m_len++;

    return iterator{new_}; 
  }
  template <typename InItr>
  iterator insert(iterator pos_, InItr first_, InItr last_) {
    iterator first_inserted = pos_;
    bool inserted = false;
    while (first_ != last_) {
      iterator it = insert(pos_, *first_);
      if (!inserted) {
        first_inserted = it;
        inserted = true;
      }
      ++first_;
    }

    return first_inserted;
  }
  iterator insert(iterator cpos_, std::initializer_list<T> ilist_) {
    return insert(cpos_, ilist_.begin(), ilist_.end());
  }

  iterator erase(iterator it_) { /* TODO */ return iterator{}; }
  iterator erase(iterator start, iterator end) { /* TODO */ return iterator{}; }

  //=== [V] UTILITY METHODS
  void merge(list& other) {}
  void splice(const_iterator pos, list& other) {}
  void reverse() {}
  void unique() {}
  void sort() {}
};

//=== [VI] OPETARORS
template <typename T>
inline bool operator==(const sc::list<T>& l1_, const sc::list<T>& l2_) {
  if (l1_.size() != l2_.size()) {
    return false;
  }

  auto it1 = l1_.begin();
  auto it2 = l2_.begin();

  while (it1 != l1_.end()) {
    if (*it1 != *it2) {
      return false;
    }
    it1++;
    it2++;
  }

  return true;
}

template <typename T>
inline bool operator!=(const sc::list<T>& l1_, const sc::list<T>& l2_) {
  if (l1_.size() != l2_.size()) {
    return true;
  }

  auto it1 = l1_.begin();
  auto it2 = l2_.begin();

  while (it1 != l1_.end()) {
    if (*it1 != *it2) {
      return true;
    }
    it1++;
    it2++;
  }

  return false;
}
}  // namespace sc
#endif
