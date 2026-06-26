#ifndef AVLBST_H
#define AVLBST_H

#include <iostream>
#include <exception>
#include <cstdlib>
#include <cstdint>
#include <algorithm>
#include "bst.h"

struct KeyError { };

/**
* A special kind of node for an AVL tree, which adds the balance as a data member, plus
* other additional helper functions. You do NOT need to implement any functionality or
* add additional data members or helper functions.
*/
template <typename Key, typename Value>
class AVLNode : public Node<Key, Value>
{
public:
    // Constructor/destructor.
    AVLNode(const Key& key, const Value& value, AVLNode<Key, Value>* parent);
    virtual ~AVLNode();

    // Getter/setter for the node's height.
    int8_t getBalance () const;
    void setBalance (int8_t balance);
    void updateBalance(int8_t diff);

    // Getters for parent, left, and right. These need to be redefined since they
    // return pointers to AVLNodes - not plain Nodes. See the Node class in bst.h
    // for more information.
    virtual AVLNode<Key, Value>* getParent() const override;
    virtual AVLNode<Key, Value>* getLeft() const override;
    virtual AVLNode<Key, Value>* getRight() const override;

protected:
    int8_t balance_;    // effectively a signed char
};

/*
  -------------------------------------------------
  Begin implementations for the AVLNode class.
  -------------------------------------------------
*/

/**
* An explicit constructor to initialize the elements by calling the base class constructor
*/
template<class Key, class Value>
AVLNode<Key, Value>::AVLNode(const Key& key, const Value& value, AVLNode<Key, Value> *parent) :
    Node<Key, Value>(key, value, parent), balance_(0)
{

}

/**
* A destructor which does nothing.
*/
template<class Key, class Value>
AVLNode<Key, Value>::~AVLNode()
{

}

/**
* A getter for the balance of a AVLNode.
*/
template<class Key, class Value>
int8_t AVLNode<Key, Value>::getBalance() const
{
    return balance_;
}

/**
* A setter for the balance of a AVLNode.
*/
template<class Key, class Value>
void AVLNode<Key, Value>::setBalance(int8_t balance)
{
    balance_ = balance;
}

/**
* Adds diff to the balance of a AVLNode.
*/
template<class Key, class Value>
void AVLNode<Key, Value>::updateBalance(int8_t diff)
{
    balance_ += diff;
}

/**
* An overridden function for getting the parent since a static_cast is necessary to make sure
* that our node is a AVLNode.
*/
template<class Key, class Value>
AVLNode<Key, Value> *AVLNode<Key, Value>::getParent() const
{
    return static_cast<AVLNode<Key, Value>*>(this->parent_);
}

/**
* Overridden for the same reasons as above.
*/
template<class Key, class Value>
AVLNode<Key, Value> *AVLNode<Key, Value>::getLeft() const
{
    return static_cast<AVLNode<Key, Value>*>(this->left_);
}

/**
* Overridden for the same reasons as above.
*/
template<class Key, class Value>
AVLNode<Key, Value> *AVLNode<Key, Value>::getRight() const
{
    return static_cast<AVLNode<Key, Value>*>(this->right_);
}


/*
  -----------------------------------------------
  End implementations for the AVLNode class.
  -----------------------------------------------
*/


template <class Key, class Value>
class AVLTree : public BinarySearchTree<Key, Value>
{
public:
    virtual void insert (const std::pair<const Key, Value> &new_item); // TODO
    virtual void remove(const Key& key);  // TODO
protected:
    virtual void nodeSwap( AVLNode<Key,Value>* n1, AVLNode<Key,Value>* n2);

    void rotateLeft(AVLNode<Key, Value>* node);
    void rotateRight(AVLNode<Key, Value>* node);
    bool zigZig(const AVLNode<Key, Value>* node) const;
    void insertFix(AVLNode<Key, Value>* node1, AVLNode<Key, Value>* node2);
    void removeFix(AVLNode<Key, Value>* node, int8_t diff);
    static AVLNode<Key, Value>* predecessor(AVLNode<Key, Value>* node);
    static bool isRightAVLChild(const AVLNode<Key, Value>* current);
    static bool isLeftAVLChild(const AVLNode<Key, Value>* current);
    void removeZeroAVLChildren(AVLNode<Key, Value>* current);
    void removeWithLeftAVLChild(AVLNode<Key, Value>* current);
    void removeWithRightAVLChild(AVLNode<Key, Value>* current);

};

/*
 * Recall: If key is already in the tree, you should 
 * overwrite the current value with the updated value.
 */
template<class Key, class Value>
void AVLTree<Key, Value>::insert (const std::pair<const Key, Value> &new_item)
{
    const Key& insertKey = new_item.first;
    const Value& insertValue = new_item.second;

    if (this->root_ == NULL)
    {
        this->root_ = new AVLNode<Key, Value>(insertKey, insertValue, NULL);
        return;
    }

    AVLNode<Key, Value>* current = static_cast<AVLNode<Key, Value>*>(this->root_);
    while (true)
    {
        if (insertKey == current->getKey())
        {
            current->setValue(insertValue);
            return;
        }
        else if (insertKey < current->getKey())
        {
            if (current->getLeft() != NULL)
            {
                current = current->getLeft();
            }
            else
            {
                current->setLeft(new AVLNode<Key, Value>(insertKey, insertValue, current));
                current->setBalance(current->getBalance() - 1);
                current = current->getLeft();
                if (current->getParent()->getParent() != NULL &&
                    current->getParent()->getBalance() != 0)
                {
                    insertFix(current->getParent(), current);
                }
                return;
            }
        }
        else
        {
            if (current->getRight() != NULL)
            {
                current = current->getRight();
            }
            else
            {
                current->setRight(new AVLNode<Key, Value>(insertKey, insertValue, current));
                current->setBalance(current->getBalance() + 1);
                current = current->getRight();
                if (current->getParent()->getParent() != NULL &&
                    current->getParent()->getBalance() != 0)
                {
                    insertFix(current->getParent(), current);
                }
                return;
            }
        }
    }
}

template<class Key, class Value>
void AVLTree<Key, Value>::insertFix(AVLNode<Key, Value>* node1, AVLNode<Key, Value>* node2)
{
    if (node1 == NULL || node1->getParent() == NULL)
    {
        return;
    }

    AVLNode<Key, Value>* grand = node1->getParent();

    if (isLeftAVLChild(node1))
    {
        node1->getParent()->setBalance(node1->getParent()->getBalance() - 1);
        if (node1->getParent()->getBalance() == 0)
        {
            return;
        }
        else if (node1->getParent()->getBalance() == -1)
        {
            insertFix(node1->getParent(), node1);
        }
        else
        {
            if (zigZig(node2))
            {
                rotateRight(grand);
                node1->setBalance(0);
                grand->setBalance(0);
            }
            else
            {
                rotateLeft(node1);
                rotateRight(grand);
                if (node2->getBalance() == -1)
                {
                    node1->setBalance(0);
                    grand->setBalance(1);
                    node2->setBalance(0);
                }
                else if (node2->getBalance() == 0)
                {
                    node1->setBalance(0);
                    grand->setBalance(0);
                    node2->setBalance(0);
                }
                else
                {
                    node1->setBalance(-1);
                    grand->setBalance(0);
                    node2->setBalance(0);
                }
            }
        }
    }
    else
    {
        node1->getParent()->setBalance(node1->getParent()->getBalance() + 1);
        if (node1->getParent()->getBalance() == 0)
        {
            return;
        }
        else if (node1->getParent()->getBalance() == 1)
        {
            insertFix(node1->getParent(), node1);
        }
        else
        {
            if (zigZig(node2))
            {
                rotateLeft(grand);
                node1->setBalance(0);
                grand->setBalance(0);
            }
            else
            {
                rotateRight(node1);
                rotateLeft(grand);
                if (node2->getBalance() == 1)
                {
                    node1->setBalance(0);
                    grand->setBalance(-1);
                    node2->setBalance(0);
                }
                else if (node2->getBalance() == 0)
                {
                    node1->setBalance(0);
                    grand->setBalance(0);
                    node2->setBalance(0);
                }
                else
                {
                    node1->setBalance(1);
                    grand->setBalance(0);
                    node2->setBalance(0);
                }
            }
        }
    }
}

/*
 * Recall: The writeup specifies that if a node has 2 children you
 * should swap with the predecessor and then remove.
 */
template<class Key, class Value>
void AVLTree<Key, Value>:: remove(const Key& key)
{
    AVLNode<Key, Value>* toRemove = static_cast<AVLNode<Key, Value>*>(this->internalFind(key));

    if (this->root_ == NULL || toRemove == NULL)
    {
        return;
    }

    if (toRemove->getLeft() == NULL && toRemove->getRight() == NULL)
    {
        removeZeroAVLChildren(toRemove);
    }
    else if (toRemove->getLeft() != NULL && toRemove->getRight() == NULL)
    {
        removeWithLeftAVLChild(toRemove);
    }
    else if (toRemove->getLeft() == NULL && toRemove->getRight() != NULL)
    {
        removeWithRightAVLChild(toRemove);
    }
    else
    {
        AVLNode<Key, Value>* pred = predecessor(toRemove);
        nodeSwap(pred, toRemove);

        if (toRemove->getLeft() == NULL && toRemove->getRight() == NULL)
        {
            removeZeroAVLChildren(toRemove);
        }
        else if (toRemove->getLeft() != NULL && toRemove->getRight() == NULL)
        {
            removeWithLeftAVLChild(toRemove);
        }
        else
        {
            removeWithRightAVLChild(toRemove);
        }
    }
}

template<class Key, class Value>
void AVLTree<Key, Value>::removeFix(AVLNode<Key, Value>* node, int8_t diff)
{
    if (node == NULL)
    {
        return;
    }

    int8_t ndiff = isLeftAVLChild(node) ? 1 : -1;
    AVLNode<Key, Value>* parent = node->getParent();

    if (diff == -1)
    {
        if (node->getBalance() + diff == -2)
        {
            AVLNode<Key, Value>* left = node->getLeft();
            if (left->getBalance() == -1)
            {
                rotateRight(node);
                node->setBalance(0);
                left->setBalance(0);
                removeFix(parent, ndiff);
            }
            else if (left->getBalance() == 0)
            {
                rotateRight(node);
                node->setBalance(-1);
                left->setBalance(1);
            }
            else
            {
                AVLNode<Key, Value>* g = left->getRight();
                rotateLeft(left);
                rotateRight(node);
                if (g->getBalance() == 1)
                {
                    g->setBalance(0);
                    node->setBalance(0);
                    left->setBalance(-1);
                }
                else if (g->getBalance() == 0)
                {
                    g->setBalance(0);
                    node->setBalance(0);
                    left->setBalance(0);
                }
                else
                {
                    g->setBalance(0);
                    node->setBalance(1);
                    left->setBalance(0);
                }
                removeFix(parent, ndiff);
            }
        }
        else if (node->getBalance() + diff == -1)
        {
            node->setBalance(-1);
        }
        else if (node->getBalance() + diff == 0)
        {
            node->setBalance(0);
            removeFix(parent, ndiff);
        }
    }
    else
    {
        if (node->getBalance() + diff == 1)
        {
            node->setBalance(1);
        }
        else if (node->getBalance() + diff == 0)
        {
            node->setBalance(0);
            removeFix(parent, ndiff);
        }
        else
        {
            AVLNode<Key, Value>* right = node->getRight();
            if (right->getBalance() == 1)
            {
                rotateLeft(node);
                node->setBalance(0);
                right->setBalance(0);
                removeFix(parent, ndiff);
            }
            else if (right->getBalance() == 0)
            {
                rotateLeft(node);
                node->setBalance(1);
                right->setBalance(-1);
            }
            else
            {
                AVLNode<Key, Value>* g = right->getLeft();
                rotateRight(right);
                rotateLeft(node);
                if (g->getBalance() == -1)
                {
                    g->setBalance(0);
                    node->setBalance(0);
                    right->setBalance(1);
                }
                else if (g->getBalance() == 0)
                {
                    g->setBalance(0);
                    node->setBalance(0);
                    right->setBalance(0);
                }
                else
                {
                    g->setBalance(0);
                    node->setBalance(-1);
                    right->setBalance(0);
                }
                removeFix(parent, ndiff);
            }
        }
    }
}

template<class Key, class Value>
void AVLTree<Key, Value>::removeZeroAVLChildren(AVLNode<Key, Value>* toRemove)
{
    bool isRoot = (toRemove == this->root_);
    AVLNode<Key, Value>* parent = toRemove->getParent();
    int8_t diff = 0;

    if (parent != NULL)
    {
        if (isLeftAVLChild(toRemove))
        {
            diff = 1;
            parent->setLeft(NULL);
        }
        else
        {
            diff = -1;
            parent->setRight(NULL);
        }
    }

    delete toRemove;

    if (isRoot)
    {
        this->root_ = NULL;
    }

    removeFix(parent, diff);
}

template<class Key, class Value>
void AVLTree<Key, Value>::removeWithLeftAVLChild(AVLNode<Key, Value>* toRemove)
{
    bool isRoot = (toRemove == this->root_);
    AVLNode<Key, Value>* child = toRemove->getLeft();
    AVLNode<Key, Value>* parent = toRemove->getParent();
    int8_t diff = 0;
    bool wasLeftChild = isLeftAVLChild(toRemove);

    nodeSwap(child, toRemove);

    if (parent != NULL)
    {
        if (wasLeftChild)
        {
            diff = 1;
            parent->setLeft(child);
        }
        else
        {
            diff = -1;
            parent->setRight(child);
        }
    }

    child->setParent(parent);
    child->setLeft(toRemove->getLeft());
    child->setRight(toRemove->getRight());

    if (child->getLeft() != NULL)
    {
        child->getLeft()->setParent(child);
    }
    if (child->getRight() != NULL)
    {
        child->getRight()->setParent(child);
    }

    delete toRemove;

    if (isRoot)
    {
        this->root_ = child;
    }

    removeFix(parent, diff);
}

template<class Key, class Value>
void AVLTree<Key, Value>::removeWithRightAVLChild(AVLNode<Key, Value>* toRemove)
{
    bool isRoot = (toRemove == this->root_);
    AVLNode<Key, Value>* child = toRemove->getRight();
    AVLNode<Key, Value>* parent = toRemove->getParent();
    int8_t diff = 0;
    bool wasLeftChild = isLeftAVLChild(toRemove);

    nodeSwap(child, toRemove);

    if (parent != NULL)
    {
        if (wasLeftChild)
        {
            diff = 1;
            parent->setLeft(child);
        }
        else
        {
            diff = -1;
            parent->setRight(child);
        }
    }

    child->setParent(parent);
    child->setLeft(toRemove->getLeft());
    child->setRight(toRemove->getRight());

    if (child->getLeft() != NULL)
    {
        child->getLeft()->setParent(child);
    }
    if (child->getRight() != NULL)
    {
        child->getRight()->setParent(child);
    }

    delete toRemove;

    if (isRoot)
    {
        this->root_ = child;
    }

    removeFix(parent, diff);
}

template<class Key, class Value>
bool AVLTree<Key, Value>::zigZig(const AVLNode<Key, Value>* node) const
{
    if (node == NULL || node->getParent() == NULL || node->getParent()->getParent() == NULL)
    {
        return false;
    }

    return (isRightAVLChild(node) && isRightAVLChild(node->getParent())) ||
           (isLeftAVLChild(node) && isLeftAVLChild(node->getParent()));
}

template<class Key, class Value>
bool AVLTree<Key, Value>::isRightAVLChild(const AVLNode<Key, Value>* current)
{
    if (current == NULL || current->getParent() == NULL)
    {
        return false;
    }
    return current->getParent()->getRight() == current;
}

template<class Key, class Value>
bool AVLTree<Key, Value>::isLeftAVLChild(const AVLNode<Key, Value>* current)
{
    if (current == NULL || current->getParent() == NULL)
    {
        return false;
    }
    return current->getParent()->getLeft() == current;
}

template<class Key, class Value>
void AVLTree<Key, Value>::rotateLeft(AVLNode<Key, Value>* node)
{
    bool isRoot = (node == this->root_);
    AVLNode<Key, Value>* child = node->getRight();
    child->setParent(node->getParent());
    node->setRight(child->getLeft());
    if (node->getRight() != NULL)
    {
        node->getRight()->setParent(node);
    }

    child->setLeft(node);
    if (node->getParent() != NULL)
    {
        if (isLeftAVLChild(node))
        {
            node->getParent()->setLeft(child);
        }
        else
        {
            node->getParent()->setRight(child);
        }
    }

    node->setParent(child);

    if (isRoot)
    {
        this->root_ = child;
    }
}

template<class Key, class Value>
void AVLTree<Key, Value>::rotateRight(AVLNode<Key, Value>* node)
{
    bool isRoot = (node == this->root_);
    AVLNode<Key, Value>* child = node->getLeft();
    child->setParent(node->getParent());
    node->setLeft(child->getRight());
    if (node->getLeft() != NULL)
    {
        node->getLeft()->setParent(node);
    }

    child->setRight(node);
    if (node->getParent() != NULL)
    {
        if (isLeftAVLChild(node))
        {
            node->getParent()->setLeft(child);
        }
        else
        {
            node->getParent()->setRight(child);
        }
    }

    node->setParent(child);

    if (isRoot)
    {
        this->root_ = child;
    }
}

template<class Key, class Value>
AVLNode<Key, Value>* AVLTree<Key, Value>::predecessor(AVLNode<Key, Value>* current)
{
    if (current == NULL)
    {
        return NULL;
    }

    if (current->getLeft() != NULL)
    {
        AVLNode<Key, Value>* pred = current->getLeft();
        while (pred->getRight() != NULL)
        {
            pred = pred->getRight();
        }
        return pred;
    }

    while (current->getParent() != NULL)
    {
        if (isRightAVLChild(current))
        {
            return current->getParent();
        }
        current = current->getParent();
    }

    return NULL;
}

template<class Key, class Value>
void AVLTree<Key, Value>::nodeSwap( AVLNode<Key,Value>* n1, AVLNode<Key,Value>* n2)
{
    BinarySearchTree<Key, Value>::nodeSwap(n1, n2);
    int8_t tempB = n1->getBalance();
    n1->setBalance(n2->getBalance());
    n2->setBalance(tempB);
}


#endif
