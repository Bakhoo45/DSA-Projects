# Online Bookstore (AVL Tree) - Technical Documentation

## Standard Libraries Used

- **`<iostream>`**: Console I/O for user prompts and menu display.
- **`<string>`**: String manipulation for book titles and authors.
- **`<algorithm>`**: Utility functions like `max()` for height comparison.
- **`<vector>`**: Dynamic array for storing range search results.

---

## Core Data Structures

### `Book` Struct
```cpp
struct Book {
    long long isbn;         // Unique identifier (key)
    string title;           // Book title
    string author;          // Book author
};
```

### `AVLNode` Struct
```cpp
struct AVLNode {
    Book book;              // Book data stored in node
    AVLNode* left;          // Left child pointer
    AVLNode* right;         // Right child pointer
    int height;             // Height of subtree rooted at this node
};
```

### `Bookstore` Class
Main class encapsulating all AVL tree operations for bookstore management.

---

## Private Members

| Member | Type | Purpose |
|--------|------|---------|
| `root` | `AVLNode*` | Pointer to root node of AVL tree |

---

## Private Helper Methods

### `getHeight(AVLNode* node) -> int`
- **Purpose**: Retrieve height of a subtree
- **Logic**: 
  - Return `node->height` if node exists
  - Return 0 if node is NULL
- **Use case**: Balance factor calculation, rebalancing decisions

---

### `getBalance(AVLNode* node) -> int`
- **Purpose**: Calculate balance factor
- **Formula**: `leftHeight - rightHeight`
- **Logic**:
  - Get height of left subtree
  - Get height of right subtree
  - Return difference
- **Balance ranges**:
  - -1, 0, 1: Balanced
  - > 1 or < -1: Imbalanced (needs rotation)

---

### `updateHeight(AVLNode* node)`
- **Purpose**: Recalculate node height after changes
- **Logic**:
  ```
  node->height = 1 + max(getHeight(node->left), getHeight(node->right))
  ```
- **Why needed**: Heights must reflect actual subtree structure after rotations

---

### `rotateRight(AVLNode* oldRoot) -> AVLNode*`
- **Purpose**: Perform right rotation to fix Left-Left imbalance
- **Visualization**:
  ```
       oldRoot          newRoot
      /                /     \
   newRoot    -->     A    oldRoot
    /   \                  /    \
   A   subtree        subtree   C
  ```
- **Logic**:
  1. Save left child as newRoot
  2. Save newRoot's right child as subtree
  3. Make newRoot's right point to oldRoot
  4. Make oldRoot's left point to subtree
  5. Update both heights
  6. Return new root (newRoot)

---

### `rotateLeft(AVLNode* oldRoot) -> AVLNode*`
- **Purpose**: Perform left rotation to fix Right-Right imbalance
- **Visualization**:
  ```
    oldRoot              newRoot
       \                /       \
      newRoot  -->  oldRoot      C
      /   \         /    \
     B   C        A      B
  ```
- **Logic**:
  1. Save right child as newRoot
  2. Save newRoot's left child as subtree
  3. Make newRoot's left point to oldRoot
  4. Make oldRoot's right point to subtree
  5. Update both heights
  6. Return new root (newRoot)

---

### `insert(AVLNode* node, Book book) -> AVLNode*` (Recursive)
- **Purpose**: Insert book into AVL tree maintaining balance
- **Logic**:
  ```
  IF node is NULL:
    Create and return new node with book
  
  IF book.isbn < node.isbn:
    Recursively insert in left subtree
  ELSE IF book.isbn > node.isbn:
    Recursively insert in right subtree
  ELSE (duplicate ISBN):
    Update book details at this node
    Return node
  
  Update node height
  
  Calculate balance factor:
    balance = getBalance(node)
  
  PERFORM ROTATIONS AS NEEDED:
    1. Left-Left case (balance > 1, new isbn < left.isbn):
       rotateRight(node)
    
    2. Right-Right case (balance < -1, new isbn > right.isbn):
       rotateLeft(node)
    
    3. Left-Right case (balance > 1, new isbn > left.isbn):
       rotateLeft(node->left), then rotateRight(node)
    
    4. Right-Left case (balance < -1, new isbn < right.isbn):
       rotateRight(node->right), then rotateLeft(node)
  
  Return node
  ```
- **Time Complexity**: O(log n) - balanced tree height is logarithmic

---

### `findMin(AVLNode* node) -> AVLNode*`
- **Purpose**: Find node with smallest ISBN in subtree
- **Logic**: 
  - Traverse left pointers until nullptr
  - Return leftmost node (smallest value)
- **Use case**: Finding inorder successor during deletion (two-child case)

---

### `remove(AVLNode* node, long long isbn) -> AVLNode*` (Recursive)
- **Purpose**: Remove book by ISBN and maintain balance
- **Logic**:
  ```
  IF node is NULL:
    Return NULL (not found)
  
  IF isbn < node.isbn:
    Recursively remove from left subtree
  ELSE IF isbn > node.isbn:
    Recursively remove from right subtree
  ELSE (node found):
    CASE 1 - No children (leaf):
      Delete node, return NULL
    
    CASE 2 - One child:
      Save child pointer, delete node, return child
    
    CASE 3 - Two children:
      Find minimum in right subtree (inorder successor)
      Copy successor's book to this node
      Recursively delete successor from right subtree
  
  Update height
  
  Calculate balance and perform rotations:
    1. Left-Left: rotateRight(node)
    2. Left-Right: rotateLeft(left), rotateRight(node)
    3. Right-Right: rotateLeft(node)
    4. Right-Left: rotateRight(right), rotateLeft(node)
  
  Return node
  ```
- **Time Complexity**: O(log n) - balanced tree structure

---

### `search(AVLNode* node, long long isbn) -> AVLNode*` (Recursive)
- **Purpose**: Find book node by ISBN
- **Logic**:
  ```
  IF node is NULL:
    Return NULL (not found)
  
  IF isbn < node.isbn:
    Recursively search left subtree
  ELSE IF isbn > node.isbn:
    Recursively search right subtree
  ELSE:
    Return node (found)
  ```
- **Time Complexity**: O(log n) - binary search in balanced tree

---

### `inorderTraversal(AVLNode* node)` (Recursive)
- **Purpose**: Display all books in sorted order (ascending ISBN)
- **Logic**:
  ```
  IF node is NULL:
    Return
  
  Recursively traverse left subtree
  Print current book details
  Recursively traverse right subtree
  ```
- **Order**: Left → Root → Right = ascending ISBN order
- **Time Complexity**: O(n) - visits all nodes

---

### `rangeSearch(AVLNode* node, long long minISBN, long long maxISBN, vector<Book>& results)` (Recursive)
- **Purpose**: Find all books within ISBN range
- **Logic**:
  ```
  IF node is NULL:
    Return
  
  IF minISBN < node.isbn:
    Recursively search left subtree (may contain values in range)
  
  IF node.isbn >= minISBN AND node.isbn <= maxISBN:
    Add current book to results
  
  IF maxISBN > node.isbn:
    Recursively search right subtree (may contain values in range)
  ```
- **Efficiency**: Prunes branches outside range, not O(n)
- **Time Complexity**: O(k + log n) where k = results found

---

### `cleanup(AVLNode* node)` (Recursive)
- **Purpose**: Deallocate all tree nodes (destructor helper)
- **Logic**:
  ```
  IF node is NULL:
    Return
  
  Recursively cleanup left subtree
  Recursively cleanup right subtree
  Delete current node
  ```
- **Order**: Post-order traversal ensures children deleted before parent

---

## Public Methods

### Constructor: `Bookstore()`
- **Logic**: Initialize `root = nullptr`
- **Purpose**: Create empty bookshelf

---

### Destructor: `~Bookstore()`
- **Logic**: Call `cleanup(root)`
- **Purpose**: Free all allocated memory when object destroyed

---

### `addBook(long long isbn, string title, string author)`
- **Purpose**: Add or modify a book
- **Validation**:
  - ISBN must be positive
  - Title and author cannot be empty
- **Logic**:
  ```
  IF validation fails:
    Print error, return
  
  IF book with same ISBN exists:
    Print "Book has modified!"
  ELSE:
    Print "Book added successfully!"
  
  Create Book object
  Call insert(root, book)
  ```
- **Outcome**: 
  - New ISBN: Book inserted and tree rebalanced
  - Existing ISBN: Book details updated, tree unchanged

---

### `removeBook(long long isbn)`
- **Purpose**: Remove book by ISBN
- **Validation**:
  - ISBN must be positive
  - ISBN must exist in tree
- **Logic**:
  ```
  IF validation fails:
    Print error, return
  
  Search for book
  IF not found:
    Print error, return
  
  Call remove(root, isbn)
  Print success message
  ```
- **Outcome**: Book removed and tree rebalanced

---

### `findBook(long long isbn)`
- **Purpose**: Search and display single book details
- **Logic**:
  ```
  IF isbn invalid:
    Print error, return
  
  Call search(root, isbn)
  IF found:
    Print book details (ISBN, Title, Author)
  ELSE:
    Print not found error
  ```
- **Time Complexity**: O(log n)

---

### `displayAllBooks()`
- **Purpose**: Show all books sorted by ISBN
- **Logic**:
  ```
  IF tree empty:
    Print "Bookshelf is empty!"
    Return
  
  Print header
  Call inorderTraversal(root)
  Print footer
  ```
- **Output**: All books in ascending ISBN order

---

### `displayBooksInRange(long long minISBN, long long maxISBN)`
- **Purpose**: Display books within ISBN range
- **Validation**:
  - minISBN <= maxISBN
  - Both ISBNs positive
- **Logic**:
  ```
  IF validation fails:
    Print error, return
  
  Create empty results vector
  Call rangeSearch(root, minISBN, maxISBN, results)
  
  IF no results:
    Print no books found
  ELSE:
    Print all result books
  ```
- **Efficiency**: Prunes branches outside range

---

## Main Menu Loop

**File**: `main()` function

**Input Validation**:
- Read choice with `cin >> choice`
- If read fails: `cin.clear()` and `cin.ignore(10000, '\n')` to flush buffer
- Check range: `1 <= choice <= 6`
- Print error on invalid input, loop continues

**Menu Options**:

| Choice | Action |
|--------|--------|
| 1 | Add book: read ISBN, title, author; call `addBook()` |
| 2 | Remove book: read ISBN; call `removeBook()` |
| 3 | Search book: read ISBN; call `findBook()` |
| 4 | Display all: call `displayAllBooks()` |
| 5 | Range search: read min/max ISBN; call `displayBooksInRange()` |
| 6 | Exit: return 0 |

**Error Handling**:
- Try-catch block catches unexpected exceptions
- Input validation prevents crashes from non-numeric or out-of-range inputs
- Empty title/author entries rejected

---

## Data Flow Summary

```
Add Book (1)
  ↓
Validate ISBN, title, author
  ↓
Check if ISBN exists
  ↓
Call insert(root, book)
  ↓
[Recursively find position in BST]
  ↓
[Rebalance tree if needed (up to 2 rotations max)]
  ↓
Print "Book added successfully!" or "Book has modified!"

Remove Book (2)
  ↓
Validate ISBN
  ↓
Search for book
  ↓
Call remove(root, isbn)
  ↓
[Delete node: leaf/one-child/two-child case]
  ↓
[Rebalance tree if needed]
  ↓
Print success message

Search Book (3)
  ↓
Validate ISBN
  ↓
Call search(root, isbn)
  ↓
[Binary search through tree]
  ↓
Display book or print error

Display All (4)
  ↓
Call inorderTraversal(root)
  ↓
[Visit all nodes in sorted order]
  ↓
Print each book

Range Search (5)
  ↓
Validate min/max ISBN
  ↓
Call rangeSearch(root, minISBN, maxISBN, results)
  ↓
[Prune branches outside range, collect matching books]
  ↓
Display results
```

---

## Time Complexities

| Operation | Complexity | Reason |
|-----------|-----------|--------|
| Insert | O(log n) | Balanced tree height is log n; 1-2 rotations max |
| Delete | O(log n) | Find node + rebalance, both O(log n) |
| Search | O(log n) | Binary search in balanced tree |
| Inorder display | O(n) | Must visit all n nodes |
| Range search | O(k + log n) | k = results found; prunes other branches |
| Find min | O(h) | h = height; worst case log n in balanced tree |

---

## Space Complexities

| Operation | Complexity | Reason |
|-----------|-----------|--------|
| Tree storage | O(n) | One node per book |
| Recursion stack | O(log n) | Tree height for insert/delete/search |
| Range results | O(k) | k = books in range |

---

## AVL Tree Properties Maintained

1. **BST Property**: 
   - Left subtree ISBNs < Node ISBN < Right subtree ISBNs
   
2. **Height Balancing**:
   - For every node: |height(left) - height(right)| ≤ 1
   - Ensures O(log n) height even worst case
   
3. **Rotation Invariants**:
   - Every insertion triggers at most 1 rebalancing pass (up to 2 rotations)
   - Every deletion may need rebalancing up tree path (multiple rotations possible)

---

## Key Design Decisions

- **ISBN as Primary Key**: Unique and sortable identifier
- **Recursive Implementation**: Natural fit for tree operations
- **Inorder Traversal**: Gives sorted output (ascending ISBN)
- **Duplicate ISBN Handling**: Update rather than reject (business requirement)
- **Range Search Pruning**: Skip branches definitely outside range for efficiency
- **Two-child deletion**: Use inorder successor (smallest in right subtree) to maintain BST property

---

## Edge Cases Handled

- Empty tree operations (search, display)
- Single node tree
- Duplicate ISBN insertion (update behavior)
- Non-existent ISBN removal (error message)
- Invalid ISBN values (negative or zero)
- Empty title/author strings
- Range queries with no results
- Invalid range (min > max)
