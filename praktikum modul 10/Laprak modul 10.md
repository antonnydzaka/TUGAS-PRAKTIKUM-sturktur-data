# <h1 align="center">Laporan Praktikum Modul 10 - TREE (Bagian Pertama)</h1>
<p align="center">Antonny Dzaka Fadhillah - 109082500038</p>

## Guided

### 1. Binary Search Tree

Program Guided mengimplementasikan Binary Search Tree (BST) untuk menyimpan bilangan bulat. Setiap node memiliki data, pointer ke anak kiri, dan pointer ke anak kanan. Nilai yang lebih kecil dari node saat ini ditempatkan pada subtree kiri, sedangkan nilai yang lebih besar ditempatkan pada subtree kanan. Nilai duplikat tidak ditambahkan.

#### Struktur node pada `bst.h`

```cpp
typedef struct BST *node;

struct BST {
    int angka;
    node left, right;
};

typedef node BinTree;
```

`BinTree` merupakan pointer ke root. Tree kosong direpresentasikan dengan `Nil`, yang didefinisikan sebagai `NULL`.

#### Penyisipan node

```cpp
void insertNode(BinTree &tree, node nodeBaru) {
    if (tree == Nil) {
        tree = nodeBaru;
        cout << "Node " << nodeBaru->angka
             << " berhasil ditambahkan ke dalam tree!" << endl;
        return;
    } else if (nodeBaru->angka < tree->angka) {
        insertNode(tree->left, nodeBaru);
    } else if (nodeBaru->angka > tree->angka) {
        insertNode(tree->right, nodeBaru);
    }
}
```

Fungsi membandingkan nilai baru dengan node yang sedang diperiksa secara rekursif hingga menemukan posisi kosong. Nilai yang sama dengan node yang sudah ada tidak masuk ke cabang kiri maupun kanan.

#### Traversal dan operasi tree

Program menyediakan traversal preorder (root-kiri-kanan), inorder (kiri-root-kanan), dan postorder (kiri-kanan-root). Fungsi `searchByData` mencari angka dan menampilkan parent, sibling, serta child jika ditemukan. `mostLeft` dan `mostRight` memperoleh nilai terkecil dan terbesar pada tree. `size` menghitung jumlah node, sedangkan `height` menghitung tinggi tree dengan tinggi tree kosong bernilai `-1`.

```cpp
bool deleteNode(BinTree &tree, int angka) {
    if (tree == Nil) {
        return false;
    }
    if (angka < tree->angka) {
        return deleteNode(tree->left, angka);
    }
    if (angka > tree->angka) {
        return deleteNode(tree->right, angka);
    }

    if (tree->left == Nil && tree->right == Nil) {
        node tmp = tree;
        tree = Nil;
        dealokasi(tmp);
    } else if (tree->left == Nil) {
        node tmp = tree;
        tree = tree->right;
        dealokasi(tmp);
    } else if (tree->right == Nil) {
        node tmp = tree;
        tree = tree->left;
        dealokasi(tmp);
    } else {
        node successor = mostLeft(tree->right);
        tree->angka = successor->angka;
        return deleteNode(tree->right, successor->angka);
    }
    return true;
}
```

Penghapusan menangani node daun, node dengan satu anak, dan node dengan dua anak. Untuk node dengan dua anak, nilai node terkecil pada subtree kanan (successor) menggantikan nilai node yang dihapus. `deleteTree` menghapus semua node secara rekursif.

Program dijalankan melalui menu interaktif yang tersedia di [`Guided/main.cpp`](<Guided/main.cpp>). Deklarasi fungsi dan implementasinya terdapat pada [`Guided/bst.h`](<Guided/bst.h>) dan [`Guided/bst.cpp`](<Guided/bst.cpp>).

#### Hasil pengujian

Tree contoh dibentuk dengan memasukkan 50, 30, dan 70:

```text
       50
      /  \
     30  70
```

Hasil traversal dan informasi tree:

```text
PreOrder : 50 - 30 - 70 -
InOrder : 30 - 50 - 70 -
PostOrder : 30 - 70 - 50 -
Size Tree = 3
Height Tree = 1
Mostright : 70
Mostleft : 30
```

Pencarian nilai 30 menampilkan parent 50, sibling 70, dan tidak memiliki child. Selanjutnya, penghapusan root 50 menguji kasus node dengan dua anak. Nilai successor 70 menggantikan root, sehingga traversal preorder setelah penghapusan menjadi `70 - 30 -`.

## Unguided

Ketiga latihan Unguided menggunakan BST untuk menyimpan angka. Data contoh dimasukkan berurutan: 1, 2, 6, 4, 5, 3, 6, dan 7. Karena BST tidak menambahkan nilai duplikat, angka 6 hanya muncul satu kali.

### 1. Menyisipkan dan menampilkan BST secara inorder

Latihan pertama menyediakan operasi alokasi, penyisipan, pencarian, dan traversal inorder. Pada traversal inorder, subtree kiri dikunjungi sebelum root dan subtree kanan. Akibatnya, nilai pada BST tampil terurut menaik.

```cpp
void printInorder(address root) {
    if (root == NULL) {
        return;
    }

    printInorder(root->left);
    cout << root->info << " ";
    printInorder(root->right);
}
```

#### Hasil dan penjelasan

```text
Hello World
Node 1 berhasil ditambahkan ke dalam root!
Node 2 berhasil ditambahkan ke dalam root!
Node 6 berhasil ditambahkan ke dalam root!
Node 4 berhasil ditambahkan ke dalam root!
Node 5 berhasil ditambahkan ke dalam root!
Node 3 berhasil ditambahkan ke dalam root!
Node 7 berhasil ditambahkan ke dalam root!
1 2 3 4 5 6 7
```

Angka 6 yang dimasukkan untuk kedua kalinya tidak menghasilkan node baru, sehingga terdapat tujuh node unik. Berkas program berada di [`Unguided/Unguided 1/bstree.h`](<Unguided/Unguided 1/bstree.h>), [`Unguided/Unguided 1/bstree.cpp`](<Unguided/Unguided 1/bstree.cpp>), dan [`Unguided/Unguided 1/main.cpp`](<Unguided/Unguided 1/main.cpp>).

![Output Unguided 1](<Unguided/Unguided 1/Screenshot 2026-12-08 223423.png>)

### 2. Menghitung jumlah node, total nilai, dan kedalaman

Latihan kedua menambahkan tiga operasi rekursif. `hitungJumlahNode` menjumlahkan root dan jumlah node pada kedua subtree. `hitungTotalInfo` mengakumulasikan nilai seluruh node. `hitungKedalaman` membandingkan kedalaman subtree kiri dan kanan, lalu mengambil nilai yang lebih besar.

```cpp
int hitungJumlahNode(address root) {
    if (root == NULL) {
        return 0;
    }
    return 1 + hitungJumlahNode(root->left)
             + hitungJumlahNode(root->right);
}

int hitungTotalInfo(address root, int start) {
    if (root == NULL) {
        return start;
    }
    start += root->info;
    start = hitungTotalInfo(root->left, start);
    return hitungTotalInfo(root->right, start);
}
```

Program menampilkan hasil berikut:

```text
1 2 3 4 5 6 7
kedalaman : 5
jumlah Node : 7
total : 28
```

Jumlah tujuh node dan total 28 sesuai dengan data unik `1 + 2 + 3 + 4 + 5 + 6 + 7`. Fungsi kedalaman pada program menghitung jumlah level sampai cabang terdalam; hasil untuk tree contoh adalah 5. Berkas program berada di [`Unguided/Unguided 2/bstree.h`](<Unguided/Unguided 2/bstree.h>), [`Unguided/Unguided 2/bstree.cpp`](<Unguided/Unguided 2/bstree.cpp>), dan [`Unguided/Unguided 2/main.cpp`](<Unguided/Unguided 2/main.cpp>).

![Output Unguided 2](<Unguided/Unguided 2/Screenshot 2026-12-08 223536.png>)

### 3. Menampilkan preorder, inorder, dan postorder

Latihan ketiga menambahkan tiga fungsi traversal. Preorder mengunjungi root sebelum subtree, inorder mengunjungi root di antara subtree kiri dan kanan, sedangkan postorder mengunjungi root setelah kedua subtree.

```cpp
void printPreorder(address root) {
    if (root == NULL) {
        return;
    }
    cout << root->info << " ";
    printPreorder(root->left);
    printPreorder(root->right);
}

void printPostorder(address root) {
    if (root == NULL) {
        return;
    }
    printPostorder(root->left);
    printPostorder(root->right);
    cout << root->info << " ";
}
```

#### Hasil dan penjelasan

```text
Preorder: 1 2 6 4 3 5 7
Inorder: 1 2 3 4 5 6 7
Postorder: 3 5 4 7 6 2 1
```

Perbedaan urutan menunjukkan posisi kunjungan root pada setiap traversal. Hasil inorder tetap terurut menaik karena struktur BST menempatkan nilai yang lebih kecil di kiri dan nilai yang lebih besar di kanan. Berkas program berada di [`Unguided/Unguided 3/bstree.h`](<Unguided/Unguided 3/bstree.h>), [`Unguided/Unguided 3/bstree.cpp`](<Unguided/Unguided 3/bstree.cpp>), dan [`Unguided/Unguided 3/main.cpp`](<Unguided/Unguided 3/main.cpp>).

![Output Unguided 3](<Unguided/Unguided 3/Screenshot 2026-12-08 223627.png>)

## Kesimpulan

Binary Search Tree menyimpan data dengan aturan nilai lebih kecil berada di subtree kiri dan nilai lebih besar berada di subtree kanan. Aturan ini memungkinkan penyisipan dan pencarian mengikuti cabang yang sesuai. Traversal inorder menghasilkan data terurut, sementara preorder dan postorder menghasilkan urutan kunjungan berbeda. Praktikum ini juga menerapkan penghitungan jumlah node, total nilai, kedalaman, pencarian, penghapusan node dengan beberapa kondisi, serta penghapusan seluruh tree.

## Referensi

[1] Triase. (2020). *Diktat Edisi Revisi: Struktur Data*. Medan: Universitas Islam Negeri Sumatera Utara Medan.

[2] Indahyati, Uce, dan Rahmawati Yunianita. (2020). *Buku Ajar Algoritma dan Pemrograman dalam Bahasa C++*. Sidoarjo: Umsida Press. https://doi.org/10.21070/2020/978-623-6833-67-4
