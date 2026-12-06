#ifndef LIST_HPP
#define LIST_HPP

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <iterator>
#include <stdexcept>

namespace sc {
    /**
     * @brief Implements a double linked list.
     *
     * Each element is stored is a node linked to its predecessor and
     * sucessor. Two sentinel nodes, m_head and m_tail, delimit the sequence.
     * 
     * @tparam T Type of the stored elements.
     */
template <typename T>
class list {
private:
  //=== the data node.
  /**
   * @brief Internal list node.
   *
   * Stores the value and pointers to the adjacent nodes.
   */
  struct Node {
    T data;
    Node* prev;
    Node* next;
  };

public:
  /**
   * @brief Bidirectional constant iterator.
   *
   * Allows running the list in both cirections without modifying the values
   * accessed through dereferencing.
   */
  class const_iterator {
  public:
    using value_type = T;              //!< The type of the value stored in the list.
    using pointer = T*;                //!< Pointer to the value.
    using reference = T&;              //!< reference to the value.
    using const_reference = const T&;  //!< const reference to the value.
    using const_pointer = const T*;                //!< Pointer to the value.
    using difference_type = std::ptrdiff_t;
    using iterator_category = std::bidirectional_iterator_tag;

    /**
     * @brief Allows list<T> to access the iterator private members.
     */

    // We need friendship so the list<T> class may access the private fields of the iterator.
    friend class list<T>;

  private:
    /** @brief Pointer to the currently referenced node. */
    const Node * m_ptr;

  public:
      /**
       * @brief Constructs a constant iterator from a node.
       * @param p Address of the referenced node; defaults to nullptr.
       */
      const_iterator(Node* p = nullptr) {
	  m_ptr = p;
      }
      
      /**
       * @brief Advances to the next node (pre-increment).
       * @return Reference to the iterator after advancing.
       */
      const_iterator& operator++() {
	  m_ptr = m_ptr->next;
	  return *this;
      }

      /**
       * @brief Advances to the next node (post-increment).
       * @return Copy to the iterator before advancing.
       */
      const_iterator operator++(int) {
	  auto n_ptr = *this;
	  m_ptr = m_ptr->next;
	  return n_ptr;
      }

      /**
       * @brief Moves to the previous node (pre-decrement).
       * @return Reference to the iterator after moving backward.
       */
      const_iterator& operator--() {
	  m_ptr = m_ptr->prev;
	  return *this;
      }

      /**
       * @brief Moves to the previous node (pre-decrement).
       * @return Copy to the iterator before moving backward.
       */
      const_iterator operator--(int) {
	  auto n_ptr = *this;
	  m_ptr = m_ptr->prev;
	  return n_ptr;
      }

      /**
       * @brief Accesses the value of the current node.
       * @return Constant reference to the element.
       */
      const_reference operator*() const {
	  return m_ptr->data;
      }
      
      /**
       * @brief Compares the positions of two constant iterators.
       * 
       * @param rhs Constant iterator used in the comparison.
       * 
       * @return true if both iterators point to the same node.
       */
      bool operator==(const const_iterator& rhs) const {
	  return m_ptr == rhs.m_ptr;
      }
	  
      /** 
       * @brief Checks wether two constant iterators point to different nodes.
       *
       * @param rhs Constant iterator used in the comparison.
       *
       * @return true if they point to different nodes.
       */
      bool operator!=(const const_iterator& rhs) const {
	  return m_ptr != rhs.m_ptr;
      }
  };


  /**
   * @brief Mutable bidirectional iterator.
   *
   * Allows traversing the list in both directions and modifying the value
   * accessed through dereferencing.
   */
  class iterator {
    //=== Some aliases to help writing a clearer code.
  public:
    using value_type = T;              //!< The type of the value stored in the list.
    using pointer = T*;                //!< Pointer to the value.
    using reference = T&;              //!< reference to the value.
    using const_reference = const T&;  //!< const reference to the value.
    using difference_type = std::ptrdiff_t;
    using iterator_category = std::bidirectional_iterator_tag;

    /**
     * @brief Allows list<T> to access the iterator private members.
     */
    // We need friendship so the list<T> class may access the private fields of the iterator.
    friend class list<T>;

    private:
      /** @brief Pointer to the currently referenced node. */
      Node * m_ptr;

    public:
     /**
      * @brief Constructs an iterator from a node.
      * @param p Address of the referenced node; defaults to nullptr.
      */
      iterator(Node* p = nullptr) {
	  m_ptr = p;
      }
     /**
      * @brief Advances to the next node (pre-increment).
      * @return Reference to the iterator after advancing.
      */
      iterator& operator++() {
	  m_ptr = m_ptr->next;
	  return *this;
      }
     /**
      * @brief Advances to the next node (post-increment).
      * @return Copy of the iterator before advancing.
      */
      iterator operator++(int) {
	  auto n_ptr = *this;
	  m_ptr = m_ptr->next;
	  return n_ptr;
      }

     /**
      * @brief Moves to the previous node (pre-decrement).
      * @return Reference to the iterator after moving backward.
      */
      iterator& operator--() {
	  m_ptr = m_ptr->prev;
	  return *this;
      }
     /**
      * @brief Moves to the previous node (post-decrement).
      * @return Copy of the iterator before moving backward.
      */
      iterator operator--(int) {
	  auto n_ptr = *this;
	  m_ptr = m_ptr->prev;
	  return n_ptr;
      }

     /**
      * @brief Accesses the value of the current node.
      * @return Mutable reference to the element.
      */ 
      reference operator*() const {
	  return m_ptr->data;
      }
      
     /**
      * @brief Compares the positions of two iterators.
      * @param rhs Iterator used in the comparison.
      * @return true if both iterators point to the same node.
      */
      bool operator==(const iterator& rhs) const {
	  return m_ptr == rhs.m_ptr;
      }
	  
     /**
      * @brief Checks whether two iterators point to different nodes.
      * @param rhs Iterator used in the comparison.
      * @return true if they point to different nodes.
      */
      bool operator!=(const iterator& rhs) const {
	  return m_ptr != rhs.m_ptr;
      }
  };

  //=== Private members.
private:
  size_t m_len;  //!< List length. 
  Node* m_head;  //!< Head node. 
  Node* m_tail;  //!< Tail node. 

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
  /**
   * @brief Default constructor.
   *
   * Creates an empty list and allocates the head and the tail sentinels.
   */
  list() {
      m_len = 0;
      
      m_head = new Node;
      m_tail = new Node;
      
      m_head->prev = nullptr;
      m_head->next = m_tail;

      m_tail->prev = m_head;
      m_tail->next = nullptr;
  }

  /**
   * @brief Constructs a list with a specified number of elements.
   *
   * @param count Number ofelements to create.
   *
   * The elements are initialized with T{}.
   */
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

  /**
   * @brief Constructs a list from an iterator range.
   *
   * @tparam InputIt Type of the input iterators.
   *
   * @param first Iterator to the first element.
   * @param last Iterator to the position after the last element.
   *
   * The values in the range are copied into the nodes of the new list.
   */
  template <typename InputIt>
  list(InputIt first, InputIt last) : list(std::distance(first,last)) { 
    Node * target = m_head->next;
    while(first != last) {
	target->data = *first;
	target = target->next;
	first++;
    }
  }

  /**
   * @brief Copy constructor
   *
   * @param clone_ List whose elements will be copied.
   */
  list(const list& clone_) : list(clone_.size()) { 
      const Node * target_copy = clone_.begin().m_ptr;
      Node * target = m_head->next;

      while(target_copy != clone_.m_tail) {
	  target->data = target_copy->data;
	  target = target->next;
	  target_copy = target_copy->next;
      }
  }

  /**
   * @brief Constructs a list from an initializer list.
   * @param ilist_ Values to be stored.
   */
  list(std::initializer_list<T> ilist_) : list(ilist_.begin(), ilist_.end()) {}

  ~list() {
    clear();
    delete m_head;
    delete m_tail;
  }

  /**
   * @brief Copy assignment operator.
   *
   * @param rhs List whose elements will be copied.
   *
   * @return Reference to this list.
   */
  list& operator=(const list& rhs) {
    if (this != &rhs) {
      clear();
      for (auto it = rhs.begin(); it != rhs.end(); it++) {
          push_back(*it);
      }
    }
    return *this;
  }

  /**
   * @brief Assigns the values from an initializer list.
   *
   * @param ilist_ Values that will be replace the current contents.
   * 
   * @return Reference to this list.
   */
  list& operator=(std::initializer_list<T> ilist_) { 
      assign(ilist_);
      return *this;
  }

  //=== [II] ITERATORS
  /**
   * @brief Returns an iterator to the first element.
   * @return Mutable iterator;
   */
  iterator begin() { 
      return iterator(m_head->next);
  }

  /**
   * @brief Returns a contant iterator to the first element.
   * @return Constant iterator.
   */
  const_iterator begin() const { 
      return const_iterator(m_head->next);
  }

  /**
   * @brief Returns a constant iterator to the first element.
   * @return Constant iterator to the beginning of the list.
   */
  const_iterator cbegin() const { 
      return const_iterator(m_head->next);
  }

  /**
   * @brief Returns an iterator to the position after the last element.
   * @return Iterator pointing to the tail sentinel.
   */
  iterator end() { 
      return iterator(m_tail);
  }

  /**
   * @brief Returns a constant iterator to the position after the last element.
   * @return Constant iterator pointing to the tail sentinel.
   */
  const_iterator end() const { 
      return const_iterator(m_tail);
  }

  /** 
   * @brief Returns a constant iterator to the position after the last element.
   * @return Constant iterator pointing to the tail sentinel.
   */
  const_iterator cend() const { 
      return const_iterator(m_tail); 
  }

  //=== [III] Capacity/Status
  /**
   * @brief Checks whether the list is empty.
   * @return true if there are no elements. Otherwise, false.
   */
  [[nodiscard]] bool empty() const { return size() == 0; }

  /** 
   * @brief Returns the number of stored elements.
   * @return Number of elements, sentinel nodes are not counted.
   */
  [[nodiscard]] size_t size() const { return m_len; }


  //=== [IV] Modifiers

  /**
   * @brief Removes all the elements from the list.
   *
   * Releases the data nodes, keeps the sentinels, and reset the size to zero.
   */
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

  /**
   * @brief Returns a copy of the first element.
   * 
   * @return Value stored in the first node.
   */
  T front() { 
      return T{*begin()}; 
  }
  
  /**
   * @brief Returns a copy of the first element in a constant list.
   * 
   * @return Value stored in the first node.
   */
  T front() const { 
      return T{*cbegin()}; 
  }

  /**
   * @brief Returns a copy of the last element.
   * 
   * @return Value stored in the last node.
   */
  T back() { 
      return T{*(--end())}; 
  }

  /**
   * @brief Returns a copy of the last element in a constant list.
   * 
   * @return Value stored in the last node.
   */
  T back() const { 
      return T{*(--cend())}; 
  }

  /**
   * @brief Inserts an element at the beginning of the list.
   *
   * @param value_ Value to be copied into the new node.
   */
  void push_front(const T& value_) { 
    Node* new_node = new Node;
    new_node->data = value_;
    new_node->next = m_head->next;
    new_node->prev = m_head;
    m_head->next->prev = new_node;
    m_head->next = new_node;
    ++m_len;  
  }

  /**
   * @brief Inserts an element at the end of the list.
   *
   * @param value_ Value to be copied into the new node.
   */
  void push_back(const T& value_) {
    Node* new_node = new Node;
    new_node->data = value_;
    new_node->next = m_tail;
    new_node->prev = m_tail->prev;
    m_tail->prev->next = new_node;
    m_tail->prev = new_node;
    ++m_len;
  }

  /**
   * @brief Removes the first element, if it exists.
   *
   * @note If the list is empty, no changes are made.
   */
  void pop_front() {
    Node* curr = m_head->next;
    if (curr != m_tail) {
      m_head->next = curr->next;
      curr->next->prev = m_head;
      delete curr;
      m_len--;
    }
  }

  /**
   * @brief Removes the last element, if it exists.
   *
   * @note If the list is empty, no changes are made.
   */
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

  /**
   * @brief Replaces the contents with a range of elements.
   *
   * @tparam InItr Type of the input iterators.
   *
   * @param first_ Iterator to the first element in the range.
   * @param last_ Iterator to the position after the last element in the range.
   *
   * The current contents are removed before the new values are inserted.
   */
  template <class InItr>
  void assign(InItr first_, InItr last_) {
    clear();
    while (first_ != last_) {
      push_back(*first_);
      first_++;
    }
  }
  /**
   * @brief Replaces the contents with an initializer list.
   * @param ilist_ Values to be stored in the list.
   */
  void assign(std::initializer_list<T> ilist_) {
    clear();
    for (auto it = ilist_.begin(); it != ilist_.end(); it++) {
      push_back(*it);
    }
  }

  /**
   * @brief Inserts an element before the specified position.
   * @param pos_ Position before which the new element will be inserted.
   * @param value_ Value to be copied into the new node.
   * @return Iterator to the inserted element.
   */
  iterator insert(iterator pos_, const T& value_) {
    Node* curr = pos_.m_ptr;
    Node* prev = curr->prev;
    Node* new_ = new Node{value_, prev, curr};
    prev->next = new_;
    curr->prev = new_;
    m_len++;

    return iterator{new_}; 
  }

  /**
   * @brief Inserts a range of elements before the specified position.
   *
   * @tparam InItr Type of the input iterators.
   * 
   * @param pos_ Position before which the elements will be inserted.
   * @param first_ Iterator to the first source element.
   * @param last_ Iterator to the position after the last source element.
   *
   * @return Iterator to the first inserted element.
   *
   * @note If empty, returns pos_.
   */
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

  /**
   * @brief Inserts the values from an initializer list.
   *
   * @param cpos_ Position before which the values will be inserted.
   * @param ilist_ Values to insert.
   * @return Iterator to the first inserted element.
   */
  iterator insert(iterator cpos_, std::initializer_list<T> ilist_) {
    return insert(cpos_, ilist_.begin(), ilist_.end());
  }

  /**
   * @brief Removes the element pointed to by the iterator.
   *
   * @param it_ Iterator to the element to be removed.
   *
   * @return Iterator to the element that followed the erased element.
   *
   * @throws std::out_of_range If the iterator points to one of the sentinel nodes.
   */
  iterator erase(iterator it_) {  
      Node * target = it_.m_ptr;
      if (target == m_head) {
	  throw std::out_of_range("HEAD cannot be erased.");
      }

      if (target == m_tail) {
	  throw std::out_of_range("TAIL cannot be erased.");
      }

      target->prev->next = target->next;
      target->next->prev = target->prev;
      Node * next = target->next;

      delete target;
      --m_len;

      return iterator(next); 
  }

  /**
   * @brief Removes all the elements in the range [start, end).
   *
   * @param start Iterator to the first element to remove.
   * @param end Iterator to the position after the last element to remove.
   *
   * @return Iterator to the end position.
   */
  iterator erase(iterator start, iterator end) { 
      while (start != end) {
	  erase(start++);
      }
      return end; 
  }

  //=== [V] UTILITY METHODS
  /**
   * @brief Merges another list into this list.
   *
   * @param other Sorted list whose nodes will be transferred.
   *
   * The elements are merged in ascending order according to operator <.
   * The nodes are relinked without copying values. At the end, other is empty.
   * @note If other is this list itself, the function makes no chancges.
   */
  void merge(list& other) {
    if (this == &other) {
	return;
    }
    Node* curr_a = m_head->next;
    Node* curr_b = other.m_head->next;

    while (curr_a != m_tail && curr_b != other.m_tail) {
      if (curr_b->data < curr_a->data) {
        Node* next_b = curr_b->next;

        curr_b->prev = curr_a->prev;
        curr_b->next = curr_a;
        curr_a->prev->next = curr_b;
        curr_a->prev = curr_b;

        curr_b = next_b;
      } else {
        curr_a = curr_a->next;
      }
    }

    if (curr_b != other.m_tail) {
      Node* last_b = other.m_tail->prev;

      m_tail->prev->next = curr_b;
      curr_b->prev = m_tail->prev;

      last_b->next = m_tail;
      m_tail->prev = last_b;
    }

    m_len += other.m_len;
    other.m_head->next = other.m_tail;
    other.m_tail->prev = other.m_head;
    other.m_len = 0;
  }

  /**
   * @brief Transfers all nodes from another list into this list.
   *
   * @param pos Position before which the nodes will be inserted.
   * @param other List whose nodes will be transferred.
   *
   * The order of the elements is preserved, and the values are not copied.
   * At the end, other is empty.
   *
   * @note Does nothing if other is this list itself or is empty.
   */
  void splice(const_iterator pos, list& other) {
      if (this == &other || other.empty()) {
	  return;
      }

      Node * first_other = other.m_head->next;
      Node * last_other = other.m_tail->prev;
      Node * before_pos = const_cast<Node*>(pos.m_ptr)->prev;
      Node * actual_pos = const_cast<Node*>(pos.m_ptr);
      m_len += other.m_len;

      before_pos->next = first_other;
      first_other->prev = before_pos;

      actual_pos->prev = last_other;
      last_other->next = actual_pos;

      other.m_head->next = other.m_tail;
      other.m_tail->prev = other.m_head;
      other.m_len = 0;
  }

  /**
   * @brief Reverses the order of the values stored in the list.
   *
   * Swaps the values of symmetric nodes. the links between the nodes remain unchanged. An empty is not modified.
   */
  void reverse() {
      if (empty()) {
	  return;
      }
      iterator first = begin();
      iterator last = --end();
      while (first != last) {
	  auto swap = first.m_ptr->data;
	  first.m_ptr->data = last.m_ptr->data;
	  last.m_ptr->data = swap;

	  if (++first == last) {
	      break;
	  }
	  --last;
      }
  }

  /**
   * @brief Removes consecutive duplicate elements.
   *
   * Compares each element with its predecessor and removes the current element when their values are equal.
   */
  void unique() {
      if (empty() || size() == 1) {
	  return;
      }
      iterator runner = ++begin();
      while (runner.m_ptr != m_tail) {
	  if (runner.m_ptr->data == runner.m_ptr->prev->data) {
	      runner = erase(runner);
	  } else {
	      ++runner;
	  }
      }
  }

  /**
   * @brief Returns a constant iterator to the middle position.
   *
   * @return Iterator to the position at offset size()/2 from the beginning.
   *
   * For an empty list, returns the begin/end position.
   */
  const_iterator middle() {
      const_iterator mid = cbegin();
      for (size_t i = 0; i < size()/2; ++i) {
	  ++mid;
      }
      return mid;
  }

  /**
   * @brief Transfers a range of nodes from another list into this list.
   *
   * @param pos Position in this list before which the range will be inserted.
   * @param other Source list for the nodes.
   * 
   * @param first Iterator to the first node in the range.
   * @param last Iterator to the position after the last node in the range.
   *
   * Transfers the half-open range [first, last), preserving the order and the nodes themselves without copying or destroying the elements. Updates the sizes of both lists.
   *
   * @note This function does not transfer nodes when this and other refer to the same object.
   */
  void splice(const_iterator pos, list& other, const_iterator first, const_iterator last) { // Built for merge_sort

      if (this == &other || first == last) {
	  return;
      }
      Node * first_node = const_cast<Node*>(first.m_ptr);
      Node * last_node = const_cast<Node*>(last.m_ptr->prev);

      Node * before_first = first_node->prev;
      Node * after_last = const_cast<Node*>(last.m_ptr);

      Node * before_pos = const_cast<Node*>(pos.m_ptr)->prev;
      Node * actual_pos = const_cast<Node*>(pos.m_ptr);

      size_t counter = 0;
      for (auto it = first; it != last; ++it) {
	  ++counter;
      }

      before_first->next = after_last;
      after_last->prev = before_first;

      before_pos->next = first_node;
      first_node->prev = before_pos;

      actual_pos->prev = last_node;
      last_node->next = actual_pos;

      m_len += counter;
      other.m_len -= counter;
  }
  
  /**
   * @brief Sorts the elements of the list in ascending order.
   *
   * Uses MergeSort: splits the list into two parts, recursively sorts each part
   * and merges the results using merde().
   * Splitting and merging transfer nodes between lists without copying their values.
   *
   * @post The elements are let in non-descending order.
   */
  void sort() {
      if (empty() || size() == 1) {
	  return;
      }

      list other;
      
      const_iterator mid = middle();

      other.splice(other.cend(), *this, mid, cend());

      this->sort();
      other.sort();

      this->merge(other);
  }
};

//=== [VI] OPETARORS
/**
 * @brief Compares two lists for equality.
 *
 * @tparam T Type of the stored elements.
 * @param l1_ First list.
 * @param l2_ Seconf list.
 * @return true if they have the same size and equal elements in the same positions. Otherwise, false.
 */
template <typename T>
inline bool operator==(const sc::list<T>& l1_, const sc::list<T>& l2_) {
  if (l1_.size() != l2_.size()) {
    return false;
  }

  auto it1 = l1_.begin();
  auto it2 = l2_.begin();

  while (it1 != l1_.end()) {
    if (!(*it1 == *it2)) {
      return false;
    }
    it1++;
    it2++;
  }

  return true;
}

/**
 * @brief Checks whether two lists are different.
 *
 * @tparam T Type of the stored elements.
 * @param l1_ First list.
 * @param l2_ Second list.
 *
 * @return true if the sizes differ or any pair of corresponding elements is different. Otherwise, false.
 */
template <typename T>
inline bool operator!=(const sc::list<T>& l1_, const sc::list<T>& l2_) {
  if (l1_.size() != l2_.size()) {
    return true;
  }

  auto it1 = l1_.begin();
  auto it2 = l2_.begin();

  while (it1 != l1_.end()) {
    if (!(*it1 == *it2)) {
      return true;
    }
    it1++;
    it2++;
  }

  return false;
}
}  // namespace sc
#endif
