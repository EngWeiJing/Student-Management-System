#include <iostream>
#include <fstream>
#include <algorithm>
#include "BST.h"

using namespace std;

BST::BST() {
    root = NULL;
    count = 0;
}

bool BST::empty() {
    if (count == 0) return true;
    return false;
}

int BST::size() {
    return count;
}

void BST::preOrderPrint() {
    if (root == NULL) return;
    else preOrderPrint2(root);
    cout << endl;
}

void BST::preOrderPrint2(BTNode* cur) {
    if (cur == NULL) return;
    cur->item.print(cout);
    preOrderPrint2(cur->left);
    preOrderPrint2(cur->right);
}

void BST::inOrderPrint() {
    if (root == NULL) return;
    else inOrderPrint2(root);
    cout << endl;
}

void BST::inOrderPrint2(BTNode* cur) {
    if (cur == NULL) return;
    inOrderPrint2(cur->left);
    cur->item.print(cout);
    inOrderPrint2(cur->right);
}

void BST::postOrderPrint() {
    if (root == NULL) return;
    else postOrderPrint2(root);
    cout << endl;
}

void BST::postOrderPrint2(BTNode* cur) {
    if (cur == NULL) return;
    postOrderPrint2(cur->left);
    postOrderPrint2(cur->right);
    cur->item.print(cout);
}

int BST::countNode() {
    int counter = 0;
    if (root == NULL) return 0;
    countNode2(root, counter);
    return counter;
}

void BST::countNode2(BTNode* cur, int& count) {
    if (cur == NULL) return;
    countNode2(cur->left, count);
    countNode2(cur->right, count);
    count++;
}

bool BST::findGrandsons(type grandFather) {
    if (root == NULL) return false;
    return (fGS2(grandFather, root));
}

bool BST::fGS2(type grandFather, BTNode* cur) {
    if (cur == NULL) return false;
    if (cur->item.compare2(grandFather)) {
        fGS3(cur, 0);
        return true;
    }
    if (fGS2(grandFather, cur->left)) return true;
    return fGS2(grandFather, cur->right);
}

void BST::fGS3(BTNode* cur, int level) {
    if (cur == NULL) return;
    if (level == 2) {
        cur->item.print(cout);
        return;
    }
    fGS3(cur->left, level + 1);
    fGS3(cur->right, level + 1);
}

void BST::topDownLevelTraversal() {
    BTNode* cur;
    Queue q;
    if (empty()) return;
    q.enqueue(root);
    while (!q.empty()) {
        q.dequeue(cur);
        if (cur != NULL) {
            cur->item.print(cout);
            if (cur->left != NULL)
                q.enqueue(cur->left);
            if (cur->right != NULL)
                q.enqueue(cur->right);
        }
    }
}

bool BST::insert(type newItem) {
    BTNode* cur = new BTNode(newItem);
    if (!cur) return false;
    if (root == NULL) {
        root = cur;
        count++;
        return true;
    }
    insert2(root, cur);
    count++;
    return true;
}

void BST::insert2(BTNode* cur, BTNode* newNode) {
    if (cur->item.compare1(newNode->item)) {
        if (cur->left == NULL)
            cur->left = newNode;
        else
            insert2(cur->left, newNode);
    }
    else {
        if (cur->right == NULL)
            cur->right = newNode;
        else
            insert2(cur->right, newNode);
    }
}

bool BST::remove(type item) {
    if (root == NULL) return false;
    return remove2(root, root, item);
}

bool BST::remove2(BTNode* pre, BTNode* cur, type item) {
    if (cur == NULL) return false;
    if (cur->item.compare2(item)) {
        if (cur->left == NULL || cur->right == NULL)
            case2(pre, cur);
        else
            case3(cur);
        count--;
        return true;
    }
    if (cur->item.compare1(item))
        return remove2(cur, cur->left, item);
    return remove2(cur, cur->right, item);
}

void BST::case2(BTNode* pre, BTNode* cur) {
    if (pre == cur) {
        if (cur->left != NULL)
            root = cur->left;
        else
            root = cur->right;
        free(cur);
        return;
    }
    if (pre->right == cur) {
        if (cur->left == NULL)
            pre->right = cur->right;
        else
            pre->right = cur->left;
    }
    else {
        if (cur->left == NULL)
            pre->left = cur->right;
        else
            pre->left = cur->left;
    }
    free(cur);
}

void BST::case3(BTNode* cur) {
    BTNode* is, * isFather;
    is = isFather = cur->right;
    while (is->left != NULL) {
        isFather = is;
        is = is->left;
    }
    cur->item = is->item;
    if (is == isFather)
        cur->right = is->right;
    else
        isFather->left = is->right;
    free(is);
}


BTNode* BST::findNode(BTNode* cur, type item) {
    if (cur == nullptr) return nullptr;

    if (cur->item.compare2(item)) return cur;

    BTNode* leftResult = findNode(cur->left, item);
    if (leftResult != nullptr) return leftResult;

    return findNode(cur->right, item);
}

BTNode* BST::cloneSubtree(BTNode* cur) {
    if (cur == nullptr) return nullptr;
    BTNode* newNode = new BTNode(cur->item);
    newNode->left = cloneSubtree(cur->left);
    newNode->right = cloneSubtree(cur->right);
    return newNode;
}

int BST::countNodes(BTNode* cur) {
    if (cur == nullptr) return 0;
    return 1 + countNodes(cur->left) + countNodes(cur->right);
}

bool BST::CloneSubtree(BST& t1, type item) {
    if (t1.root == nullptr) {
        cout << "Cannot clone subtree." << endl;
        return false;
    }

    if (this->root != nullptr) {  // must be empty before cloning
        cout << "Cannot clone subtree." << endl;
        return false;
    }

    BTNode* foundNode = findNode(t1.root, item);

    if (foundNode == nullptr) {
        cout << "Cannot clone subtree." << endl;
        return false;
    }

    // Clone subtree
    this->root = cloneSubtree(foundNode);

    // Update count of nodes in cloned subtree
    this->count = countNodes(this->root);

    // Display both trees using preOrderPrint()
    cout << "Original tree (t1):" << endl;
    t1.preOrderPrint();

    cout << "\nCloned subtree (t2):\n";
    this->preOrderPrint();

    return true;
}



int BST::height(BTNode* cur) {
    if (cur == NULL) return 0;
    int lh = height(cur->left);
    int rh = height(cur->right);
    return (lh > rh ? lh : rh) + 1;
}

void BST::printDeepest(BTNode* cur, int level, int targetLevel) {
    if (cur == NULL) return;
    if (level == targetLevel) {
        cout << cur->item.id << " ";
    }
    else {
        printDeepest(cur->left, level + 1, targetLevel);
        printDeepest(cur->right, level + 1, targetLevel);
    }
}

bool BST::deepestNodes() {
    if (root == NULL) return false;
    int h = height(root);
    printDeepest(root, 1, h);
    cout << endl;
    return true;
}

bool BST::printPath() {
    if (root == NULL) return false;
    cout << "Below are all the external paths for the tree:" << endl;
    int path[100];
    printPath2(root, path, 0);
    return true;
}

void BST::printPath2(BTNode* cur, int path[], int pathLen) {
    if (cur == NULL) return;
    path[pathLen] = cur->item.id;
    pathLen++;
    if (cur->left == NULL && cur->right == NULL) {
        for (int i = 0; i < pathLen; i++) {
            cout << path[i] << "   ";
        }
        cout << endl;
    }
    else {
        printPath2(cur->left, path, pathLen);
        printPath2(cur->right, path, pathLen);
    }
}

bool BST::display(int order, int source) {
    if (root == NULL) return false;   // empty tree

    if (source == 1) {  // print to screen
        displayRecursive(root, order, cout);
    }
    else if (source == 2) { // print to file
        ofstream fout("student-info.txt");
        if (!fout) {
            cerr << "Error opening file!" << endl;
            return false;
        }
        displayRecursive(root, order, fout);
        fout.close();
    }
    return true;
}

// helper recursive traversal
void BST::displayRecursive(BTNode* cur, int order, ostream& out) {
    if (cur == NULL) return;

    if (order == 1) {  // ascending order 
        displayRecursive(cur->left, order, out);
        cur->item.print(out);
        displayRecursive(cur->right, order, out);
    }
    else if (order == 2) {  // descending order 
        displayRecursive(cur->right, order, out);
        cur->item.print(out);
        displayRecursive(cur->left, order, out);
    }
}

bool BST::printLevelNodes() {
    if (root == NULL) {
        return false;  // empty tree
    }

    Queue q;
    q.enqueue(root);

    int level = 1;

    while (!q.empty()) {
        int nodeCount = q.size();  // number of nodes in this level
        cout << "Level " << level << " nodes: ";

        while (nodeCount > 0) {
            BTNode* cur;
            q.dequeue(cur);

            cout << cur->item.id << "   ";

            if (cur->left != NULL) q.enqueue(cur->left);
            if (cur->right != NULL) q.enqueue(cur->right);

            nodeCount--;
        }

        cout << endl;
        level++;
    }

    return true;
}