#include "bookavltree.h"

#include <stdexcept>

BookAVLTree::Node::Node(const QString& k, Book* v) : key(k), value(v), left(nullptr), right(nullptr), height(1) {}

BookAVLTree::Node::~Node() { delete value; }

BookAVLTree::BookAVLTree() : root(nullptr), count(0) {}

BookAVLTree::~BookAVLTree() { clear(); }

int BookAVLTree::height(Node* n) const { return n ? n->height : 0; }

int BookAVLTree::getBalance(Node* n) const { return n ? height(n->left) - height(n->right) : 0; }

void BookAVLTree::updateHeight(Node* n) {
    if (n) n->height = 1 + std::max(height(n->left), height(n->right));
}

BookAVLTree::Node* BookAVLTree::rotateRight(Node* y) {
    Node* x = y->left;
    Node* T2 = x->right;
    x->right = y;
    y->left = T2;
    updateHeight(y);
    updateHeight(x);
    return x;
}

BookAVLTree::Node* BookAVLTree::rotateLeft(Node* x) {
    Node* y = x->right;
    Node* T2 = y->left;
    y->left = x;
    x->right = T2;
    updateHeight(x);
    updateHeight(y);
    return y;
}

BookAVLTree::Node* BookAVLTree::balance(Node* n) {
    int b = getBalance(n);
    if (b > 1) {
        if (getBalance(n->left) < 0) n->left = rotateLeft(n->left);
        return rotateRight(n);
    }
    if (b < -1) {
        if (getBalance(n->right) > 0) n->right = rotateRight(n->right);
        return rotateLeft(n);
    }
    return n;
}

BookAVLTree::Node* BookAVLTree::insert(Node* n, const QString& key, const Book& value) {
    if (!n) {
        count++;
        return new Node(key, new Book(value));
    }
    if (key == n->key) throw std::logic_error("Книга с таким шифром уже существует");
    if (key < n->key)
        n->left = insert(n->left, key, value);
    else
        n->right = insert(n->right, key, value);

    updateHeight(n);
    return balance(n);
}

void BookAVLTree::insert(const QString& key, const Book& value) { root = insert(root, key, value); }

BookAVLTree::Node* BookAVLTree::minValueNode(Node* n) {
    Node* current = n;
    while (current && current->left) current = current->left;
    return current;
}

BookAVLTree::Node* BookAVLTree::remove(Node* n, const QString& key, bool& found) {
    if (!n) return nullptr;
    if (key < n->key)
        n->left = remove(n->left, key, found);
    else if (key > n->key)
        n->right = remove(n->right, key, found);
    else {
        found = true;
        count--;
        if (!n->left || !n->right) {
            Node* tmp = n->left ? n->left : n->right;
            delete n;
            return tmp;
        } else {
            Node* tmp = minValueNode(n->right);
            n->key = tmp->key;
            if (n->value) delete n->value;
            n->value = new Book(*(tmp->value));
            n->right = remove(n->right, tmp->key, found);
        }
    }
    updateHeight(n);
    return balance(n);
}

void BookAVLTree::remove(const QString& key) {
    bool found = false;
    root = remove(root, key, found);
    if (!found) throw std::logic_error("Книга с таким шифром не найдена");
}

Book* BookAVLTree::find(const QString& key) {
    Node* n = root;
    while (n) {
        if (key == n->key) return n->value;
        if (key < n->key)
            n = n->left;
        else
            n = n->right;
    }
    return nullptr;
}

void BookAVLTree::clear(Node* n) {
    if (!n) return;
    clear(n->left);
    clear(n->right);
    delete n;
}

void BookAVLTree::clear() {
    clear(root);
    root = nullptr;
    count = 0;
}

int BookAVLTree::size() const { return count; }

void BookAVLTree::inOrder(Node* n, std::function<void(Book&)> func) {
    if (!n) return;
    inOrder(n->left, func);
    if (n->value) func(*(n->value));
    inOrder(n->right, func);
}

void BookAVLTree::inOrder(std::function<void(Book&)> func) { inOrder(root, func); }

// Реализация Боуера-Мура (только плохой символ, для поиска подстроки)
bool BookAVLTree::boyerMooreSearch(const QString& text, const QString& pattern) const {
    int n = text.size();
    int m = pattern.size();
    if (m == 0) return true;
    QMap<QChar, int> badChar;
    for (int i = 0; i < m - 1; ++i) badChar[pattern[i]] = m - 1 - i;
    int s = 0;
    while (s <= n - m) {
        int j = m - 1;
        while (j >= 0 && pattern[j] == text[s + j]) --j;
        if (j < 0) return true;
        int shift = badChar.value(text[s + j], m);
        s += qMax(1, shift);
    }
    return false;
}

// Симметричный обход и поиск по фрагменту автора или названия
QList<Book*> BookAVLTree::searchByAuthorOrTitleBM(const QString& pattern) const {
    QList<Book*> result;
    QString lowerPattern = pattern.toLower();
    std::function<void(Node*)> inOrder = [&](Node* n) {
        if (!n) return;
        inOrder(n->left);
        if (n->value) {
            QString author = n->value->author.toLower();
            QString title = n->value->title.toLower();
            if (boyerMooreSearch(author, lowerPattern) || boyerMooreSearch(title, lowerPattern)) {
                result.append(n->value);
            }
        }
        inOrder(n->right);
    };
    inOrder(root);
    return result;
}
