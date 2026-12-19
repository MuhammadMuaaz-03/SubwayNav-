
#include "../Include/tree.h"

StationTree::StationTree()
{
    root = nullptr;
}

StationTree::~StationTree()
{
    deleteTree(root);
}

TreeNode* StationTree::insertNode(TreeNode* node, int id, string name)
{
    if (node == nullptr)
    {
        TreeNode* newNode = new TreeNode;
        newNode->id = id;
        newNode->name = name;
        newNode->left = nullptr;
        newNode->right = nullptr;
        return newNode;
    }

    if (id < node->id)
        node->left = insertNode(node->left, id, name);
    else if (id > node->id)
        node->right = insertNode(node->right, id, name);
    else
        cout << "Duplicate station ID: " << id << endl;

    return node;
}

void StationTree::insertStation(int id, string name)
{
    if (id <= 0)
    {
        cout << "Invalid station ID!\n";
        return;
    }

    root = insertNode(root, id, name);
}

TreeNode* StationTree::searchNode(TreeNode* node, int id)
{
    if (node == nullptr || node->id == id)
        return node;

    if (id < node->id)
        return searchNode(node->left, id);

    return searchNode(node->right, id);
}

void StationTree::searchStation(int id)
{
    TreeNode* result = searchNode(root, id);

    if (result == nullptr)
        cout << "Station not found!\n";
    else
    {
        cout << "\nStation Found!\n";
        cout << "Station ID: " << result->id << endl;
        cout << "Station Name: " << result->name << endl;
    }
}

void StationTree::inorderTraversal(TreeNode* node)
{
    if (node == nullptr)
        return;

    inorderTraversal(node->left);
    cout << node->id << " - " << node->name << endl;
    inorderTraversal(node->right);
}

void StationTree::displayInorder()
{
    cout << "\n===== STATIONS IN SORTED ORDER =====\n";
    inorderTraversal(root);
}

void StationTree::preorderTraversal(TreeNode* node)
{
    if (node == nullptr)
        return;

    cout << node->id << " - " << node->name << endl;
    preorderTraversal(node->left);
    preorderTraversal(node->right);
}

void StationTree::displayPreorder()
{
    cout << "\n===== TREE PREORDER TRAVERSAL =====\n";
    preorderTraversal(root);
}

void StationTree::deleteTree(TreeNode* node)
{
    if (node == nullptr)
        return;

    deleteTree(node->left);
    deleteTree(node->right);
    delete node;
}
