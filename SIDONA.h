/* File : SIDONA.h */
/* Deskripsi : definisi dan spesifikasi ADT SIDONA (Sistem Donasi Bencana) */
/*             dengan representasi fisik berkait*/
/* Tanggal : 2026-12-01 */

#ifndef SIDONA_H
#define SIDONA_H

#include "boolean.h"
#include <stdio.h>
#include <stdlib.h>

/* pendefinisian macro */
#define NIL NULL
#define First(L) (L).First
#define info(P) (P)->info
#define next(P) (P)->next
/* Tambahan untuk Tree */
#define left(P) (P)->left
#define right(P) (P)->right
/****************** DEFINISI TYPE BARANG & LISTBARANG ******************/
/* Type Barang = < nama: string, jumlah: integer, satuan: string > */
typedef struct
{
    char nama[50];
    int jumlah;
    char satuan[20];
} Barang;

/* Type adrBarang = pointer to ElmBarang */
typedef struct tElmBarang *adrBarang;

/* Type ElmBarang = < info: Barang, next: adrBarang > */
typedef struct tElmBarang
{
    Barang info;
    adrBarang next;
} ElmBarang;

/* Type ListBarang = < First: adrBarang > */
typedef struct
{
    adrBarang First;
} ListBarang;

/****************** DEFINISI TYPE DERMAWAN & LISTDERMAWAN ******************/
/* Type Dermawan = < nik: string, nama: string, telepon: string,
                     tanggal: string, uang: integer, barang: ListBarang > */
typedef struct
{
    char nik[20];
    char nama[50];
    char telepon[20];
    char tanggal[15];
    long uang;
    ListBarang barang;
} Dermawan;

/* Type adrDermawan = pointer to ElmDermawan */
typedef struct tElmDermawan *adrDermawan;

/* Type ElmDermawan = < info: Dermawan, next: adrDermawan > */
typedef struct tElmDermawan
{
    Dermawan info;
    adrDermawan next;
} ElmDermawan;

/* Type ListDermawan = < First: adrDermawan > */
typedef struct
{
    adrDermawan First;
} ListDermawan;

/************************ DEFINISI TYPE SIMPUL & TREE *****************/
/* Type Tree = pointer to Simpul */
    typedef struct tSimpul *Tree;

/* Type SImpul = < info : Dermawan, left:Tree, right: Tree> */
typedef struct tSimpul
{
    Dermawan info;
    Tree left;
    Tree right;
} Simpul;
/************************ PROTOTYPE ADT BARANG ************************/
/* Function createBarang(nama: string, jumlah: integer, satuan: string) -> Barang
   {Mengkonstruksi sebuah objek Barang dari nilai-nilai masukan} */
Barang createBarang(const char *nama, int jumlah, const char *satuan);

/* Function AlokasiBarang(B: Barang) -> adrBarang
   {Mengembalikan alamat elemen Barang B bila berhasil, NIL bila gagal} */
adrBarang AlokasiBarang(Barang B);

/* Procedure DealokasiBarang(input/output P: adrBarang)
   {I.S. P terdefinisi}
   {F.S. P didealokasi dan dikembalikan ke NIL}
   {Proses: Mengembalikan memori elemen Barang P ke sistem} */
void DealokasiBarang(adrBarang *P);

/* Procedure CreateListBarang(output LB: ListBarang)
   {I.S. sembarang}
   {F.S. Terbentuk ListBarang kosong}
   {Proses: Menginisialisasi First(LB) menjadi NIL} */
void CreateListBarang(ListBarang *LB);

/* Function IsEmptyListBarang(LB: ListBarang) -> boolean
   {Mengembalikan true bila ListBarang LB kosong} */
boolean IsEmptyListBarang(ListBarang LB);

/* Procedure PrintListBarang(input LB: ListBarang)
   {I.S. LB terdefinisi}
   {F.S. -}
   {Proses: Menampilkan semua barang pada LB ke layar, atau "-" jika kosong} */
void PrintListBarang(ListBarang LB);

/*********************** PROTOTYPE ADT DERMAWAN ***********************/
/* Function createDermawan(nik: string, nama: string, telepon: string,
                           tanggal: string, uang: integer,
                           barang: ListBarang) -> Dermawan
   {Mengkonstruksi sebuah objek Dermawan dari nilai-nilai masukan} */
Dermawan createDermawan(const char *nik, const char *nama, const char *telepon,
                        const char *tanggal, long uang, ListBarang barang);

/* Function AlokasiDermawan(D: Dermawan) -> adrDermawan
   {Mengembalikan alamat elemen Dermawan D bila berhasil, NIL bila gagal} */
adrDermawan AlokasiDermawan(Dermawan D);

/* Procedure DealokasiDermawan(input/output P: adrDermawan)
   {I.S. P terdefinisi}
   {F.S. P didealokasi dan dikembalikan ke NIL}
   {Proses: Mengembalikan memori elemen Dermawan P ke sistem} */
void DealokasiDermawan(adrDermawan *P);

/* Procedure CreateListDermawan(output L: ListDermawan)
   {I.S. sembarang}
   {F.S. Terbentuk ListDermawan kosong}
   {Proses: Menginisialisasi First(L) menjadi NIL} */
void CreateListDermawan(ListDermawan *L);

/* Function IsEmptyListDermawan(L: ListDermawan) -> boolean
   {Mengembalikan true bila ListDermawan L kosong} */
boolean IsEmptyListDermawan(ListDermawan L);

/* Procedure PrintDermawan(input D: Dermawan)
   {I.S. D terdefinisi}
   {F.S. -}
   {Proses: Menampilkan seluruh komponen Dermawan D ke layar} */
void PrintDermawan(Dermawan D);

/* Procedure PrintListDermawan(input L: ListDermawan)
   {I.S. L terdefinisi}
   {F.S. -}
   {Proses: Menampilkan seluruh elemen ListDermawan L dalam format tabel} */
void PrintListDermawan(ListDermawan L);

/*----------Prototype ADT  TREE ----------------*/
/*Function Ftree(A: Dermawan, L: Tree, R: Tree) -> Tree
    { Mengehasilkan Pohon baru dengan info A, Anak kiri L, anak kanan R} */
Tree Ftree(Dermawan A, Tree L, Tree R);

/*Procedure AddDermawanUrut(input/output T: Tree, input D:Dermawan)
    {I.S. T dan D Terdefinisi}
    {F.S. T bertambah 1 daun}
    {Proses : Menambahkan D ke Posisi Terkhir jika D.Uang > info(T).Uang, atau 
              ke kanan jika D.Uang <= info(T).uang} */
void AddDermawanUrut(Tree *T, Dermawan D);
#endif
