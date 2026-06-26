#ifndef RECCHECK
//if you want to add any #includes like <iostream> you must do them here (before the next endif)

#endif

#include "equal-paths.h"
using namespace std;


// You may add any prototypes of helper functions here
int pathLengths(Node* root);


int pathLengths(Node* root)
{
    if (root->left == NULL && root->right == NULL)
    {
        return 0;
    }
    else if (root->left == NULL)
    {
        int rightLen = pathLengths(root->right);
        if (rightLen == -1)
        {
            return -1;
        }
        return 1 + rightLen;
    }
    else if (root->right == NULL)
    {
        int leftLen = pathLengths(root->left);
        if (leftLen == -1)
        {
            return -1;
        }
        return 1 + leftLen;
    }
    else
    {
        int leftLen = pathLengths(root->left);
        int rightLen = pathLengths(root->right);
        if (leftLen == -1 || rightLen == -1 || leftLen != rightLen)
        {
            return -1;
        }
        return 1 + leftLen;
    }
}


bool equalPaths(Node * root)
{
    if (root == NULL)
    {
        return true;
    }
    return pathLengths(root) != -1;
}
