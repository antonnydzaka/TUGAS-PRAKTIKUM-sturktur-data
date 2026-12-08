#ifndef BSTREE_H_INCLUDE
#define BSTREE_H_INCLUDE
#include <iostream>
using namespace std;

typedef int infotype;
typedef struct node *address;

struct node
{
    infotype info;
    address left,right ;
};
address alokasi(infotype x);
void insertNode(address &root,infotype x);
address findNode(infotype x, address &root);
void printInorder(address root);
int hitungJumlahNode(address root);
int hitungTotalInfo(address root, int start);
int hitungKedalaman(address root, int start);
#endif