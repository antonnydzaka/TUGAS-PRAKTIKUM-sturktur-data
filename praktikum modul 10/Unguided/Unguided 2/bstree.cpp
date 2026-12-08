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

int hitungJumlahNode(address root)
{
    if (root == NULL)
    {
        return 0;
    }

    return 1 + hitungJumlahNode(root->left) + hitungJumlahNode(root->right);
}

int hitungTotalInfo(address root, int start)
{
    if (root == NULL)
    {
        return start;
    }

    start += root->info;
    start = hitungTotalInfo(root->left, start);
    return hitungTotalInfo(root->right, start);
}

int hitungKedalaman(address root, int start)
{
    if (root == NULL)
    {
        return start;
    }

    int kedalamanKiri = hitungKedalaman(root->left, start + 1);
    int kedalamanKanan = hitungKedalaman(root->right, start + 1);

    int kedalaman = (kedalamanKiri > kedalamanKanan) ? kedalamanKiri : kedalamanKanan;
    return kedalaman;
}