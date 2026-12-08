#include "bstree.h"
#include <iostream>
using namespace std;

address alokasi(infotype x)
{
    address nodeBaru = new node;
    nodeBaru->info = x;
    nodeBaru->left = NULL;
    nodeBaru->right = NULL;
    return nodeBaru;
}

void insertNode(address &root, infotype x)
{
    address nodeBaru = alokasi(x);
    if (root == NULL)
    {
        root = nodeBaru;
        cout << "Node " << nodeBaru->info << " berhasil ditambahkan ke dalam root!" << endl;
        return;
    }
    else if (nodeBaru->info < root->info)
    {
        insertNode(root->left, nodeBaru->info);
    }
    else if (nodeBaru->info > root->info)
    {
        insertNode(root->right, nodeBaru->info);
    }
}

address findNode(infotype x, address &root)
{
    if (root == NULL)
    {
        return NULL;
    }
    else if (x < root->info)
    {
        return findNode(x, root->left);
    }
    else if (x > root->info)
    {
        return findNode(x, root->right);
    }
    else
    {
        return root;
    }
}

void printInorder(address root)
{
    if (root == NULL)
    {
        return;
    }

    printInorder(root->left);
    cout << root->info << " ";
    printInorder(root->right);
}

void printPreorder(address root)
{
    if (root == NULL)
    {
        return;
    }

    cout << root->info << " ";
    printPreorder(root->left);
    printPreorder(root->right);
}

void printPostorder(address root)
{
    if (root == NULL)
    {
        return;
    }

    printPostorder(root->left);
    printPostorder(root->right);
    cout << root->info << " ";
}

void deleteNode(address &root, infotype x)
{
    if (root == NULL)
    {
        return;
    }

    if (x < root->info)
    {
        deleteNode(root->left, x);
    }
    else if (x > root->info)
    {
        deleteNode(root->right, x);
    }
    else
    {
        if (root->left == NULL)
        {
            address hapus = root;
            root = root->right;
            delete hapus;
        }
        else if (root->right == NULL)
        {
            address hapus = root;
            root = root->left;
            delete hapus;
        }
        else
        {
            address pengganti = root->right;
            while (pengganti->left != NULL)
            {
                pengganti = pengganti->left;
            }

            root->info = pengganti->info;
            deleteNode(root->right, pengganti->info);
        }
    }
}

