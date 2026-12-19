
#ifndef TREE_H
#define TREE_H

#include <iostream>
#include <string>
using namespace std;

struct TreeNode
{
    int id;
    string name;
    TreeNode* left;
    TreeNode* right;
};

class StationTree
{
private:
    TreeNode* root;

    TreeNode* insertNode(TreeNode* node, int id, string name);
    TreeNode* searchNode(TreeNode* node, int id);
    void inorderTraversal(TreeNode* node);
    void preorderTraversal(TreeNode* node);
    void deleteTree(TreeNode* node);

public:
    StationTree();
    ~StationTree();

    void insertStation(int id, string name);
    void searchStation(int id);
    void displayInorder();
    void displayPreorder();
};

#endif
