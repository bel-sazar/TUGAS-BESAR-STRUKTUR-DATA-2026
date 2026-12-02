/* File : SIDONA.c */
/* Deskripsi : realisasi body ADT SIDONA (Sistem Donasi Bencana) */
/*             dengan representasi fisik berkait*/
/* Tanggal : 2026-12-01 */

#include "SIDONA.h"
#include <string.h>

/************************ REALISASI ADT BARANG ************************/
/* Function createBarang(nama: string, jumlah: integer, satuan: string) -> Barang
   {Mengkonstruksi sebuah objek Barang dari nilai-nilai masukan} */
Barang createBarang(const char *nama, int jumlah, const char *satuan)
{
    // kamus lokal
    Barang B;
    // algoritma
    strcpy(B.nama, nama);
    B.jumlah = jumlah;
    strcpy(B.satuan, satuan);
    return B;
}

/* Function AlokasiBarang(B: Barang) -> adrBarang
   {Mengembalikan alamat elemen Barang B bila berhasil, NIL bila gagal} */
adrBarang AlokasiBarang(Barang B)
{
    // kamus lokal
    adrBarang P;
    // algoritma
    P = (adrBarang)malloc(sizeof(ElmBarang));
    if (P != NIL)
    {
        info(P) = B;
        next(P) = NIL;
    }
    return P;
}

/* Procedure DealokasiBarang(input/output P: adrBarang)
   {I.S. P terdefinisi}
   {F.S. P didealokasi dan dikembalikan ke NIL}
   {Proses: Mengembalikan memori elemen Barang P ke sistem} */
void DealokasiBarang(adrBarang *P)
{
    // kamus lokal

    // algoritma
    if (*P != NIL)
    {
        free(*P);
        *P = NIL;
    }
}

/* Procedure CreateListBarang(output LB: ListBarang)
   {I.S. sembarang}
   {F.S. Terbentuk ListBarang kosong}
   {Proses: Menginisialisasi First(LB) menjadi NIL} */
void CreateListBarang(ListBarang *LB)
{
    // kamus lokal

    // algoritma
    First(*LB) = NIL;
}

/* Function IsEmptyListBarang(LB: ListBarang) -> boolean
   {Mengembalikan true bila ListBarang LB kosong} */
boolean IsEmptyListBarang(ListBarang LB)
{
    // kamus lokal

    // algoritma
    return First(LB) == NIL;
}

/* Procedure PrintListBarang(input LB: ListBarang)
   {I.S. LB terdefinisi}
   {F.S. -}
   {Proses: Menampilkan semua barang pada LB ke layar, atau "-" jika kosong} */
void PrintListBarang(ListBarang LB)
{
    // kamus lokal
    adrBarang P;
    // algoritma
    if (IsEmptyListBarang(LB))
    {
        printf("-");
    }
    else
    {
        P = First(LB);
        while (P != NIL)
        {
            printf("%d %s %s", info(P).jumlah, info(P).satuan, info(P).nama);
            if (next(P) != NIL)
            {
                printf(", ");
            }
            P = next(P);
        }
    }
}

/*********************** REALISASI ADT DERMAWAN ***********************/
/* Function createDermawan(nik: string, nama: string, telepon: string,
                           tanggal: string, uang: integer,
                           barang: ListBarang) -> Dermawan
   {Mengkonstruksi sebuah objek Dermawan dari nilai-nilai masukan} */
Dermawan createDermawan(const char *nik, const char *nama, const char *telepon,
                        const char *tanggal, long uang, ListBarang barang)
{
    // kamus lokal
    Dermawan D;
    // algoritma
    strcpy(D.nik, nik);
    strcpy(D.nama, nama);
    strcpy(D.telepon, telepon);
    strcpy(D.tanggal, tanggal);
    D.uang = uang;
    D.barang = barang;
    return D;
}

/* Function AlokasiDermawan(D: Dermawan) -> adrDermawan
   {Mengembalikan alamat elemen Dermawan D bila berhasil, NIL bila gagal} */
adrDermawan AlokasiDermawan(Dermawan D)
{
    // kamus lokal
    adrDermawan P;
    // algoritma
    P = (adrDermawan)malloc(sizeof(ElmDermawan));
    if (P != NIL)
    {
        info(P) = D;
        next(P) = NIL;
    }
    return P;
}

/* Procedure DealokasiDermawan(input/output P: adrDermawan)
   {I.S. P terdefinisi}
   {F.S. P didealokasi dan dikembalikan ke NIL}
   {Proses: Mengembalikan memori elemen Dermawan P ke sistem} */
void DealokasiDermawan(adrDermawan *P)
{
    // kamus lokal

    // algoritma
    if (*P != NIL)
    {
        free(*P);
        *P = NIL;
    }
}

/* Procedure CreateListDermawan(output L: ListDermawan)
   {I.S. sembarang}
   {F.S. Terbentuk ListDermawan kosong}
   {Proses: Menginisialisasi First(L) menjadi NIL} */
void CreateListDermawan(ListDermawan *L)
{
    // kamus lokal

    // algoritma
    First(*L) = NIL;
}

/* Function IsEmptyListDermawan(L: ListDermawan) -> boolean
   {Mengembalikan true bila ListDermawan L kosong} */
boolean IsEmptyListDermawan(ListDermawan L)
{
    // kamus lokal

    // algoritma
    return First(L) == NIL;
}

/* Procedure PrintDermawan(input D: Dermawan)
   {I.S. D terdefinisi}
   {F.S. -}
   {Proses: Menampilkan seluruh komponen Dermawan D ke layar} */
void PrintDermawan(Dermawan D)
{
    // kamus lokal

    // algoritma
    printf("%-12s | %-16s | %-13s | %-10s | %10ld | ",
           D.nik, D.nama, D.telepon, D.tanggal, D.uang);
    PrintListBarang(D.barang);
    printf("\n");
}

/* Procedure PrintListDermawan(input L: ListDermawan)
   {I.S. L terdefinisi}
   {F.S. -}
   {Proses: Menampilkan seluruh elemen ListDermawan L dalam format tabel} */
void PrintListDermawan(ListDermawan L)
{
    // kamus lokal
    adrDermawan P;
    int no;
    // algoritma
    if (IsEmptyListDermawan(L))
    {
        printf("List Dermawan kosong.\n");
    }
    else
    {
        printf("%-3s | %-12s | %-16s | %-13s | %-10s | %10s | %s\n",
               "No", "NIK", "Nama Lengkap", "Telepon", "Tanggal", "Uang (Rp)", "Barang");
        printf("----+--------------+------------------+---------------+------------+------------+---------------------\n");
        P = First(L);
        no = 1;
        while (P != NIL)
        {
            printf("%-3d | ", no);
            PrintDermawan(info(P));
            P = next(P);
            no++;
        }
    }
}

/*********************** REALISASI ADT TREE ***********************/
/* Function Ftree(A: Dermawan, L: Tree, R: Tree) -> Tree
   {Menghasilkan pohon baru dengan info A, anak kiri L, anak kanan R} */
Tree Ftree(Dermawan A, Tree L, Tree R)
{
    // kamus lokal
    Tree P;
    // algoritma
    P = (Tree)malloc(sizeof(Simpul));
    if (P != NIL)
    {
        info(P) = A;
        left(P) = L;
        right(P) = R;
    }
    return P;
}

/* Procedure AddDermawanUrut(input/output T: Tree, input D: Dermawan)
   {I.S. T dan D terdefinisi}
   {F.S. T bertambah 1 daun}
   {Proses: Menambahkan D ke posisi kiri jika D.uang > info(T).uang,
            atau ke kanan jika D.uang <= info(T).uang} */
void AddDermawanUrut(Tree *T, Dermawan D)
{
    // kamus lokal

    // algoritma
    if (*T == NIL)
    {
        *T = Ftree(D, NIL, NIL);
    }
    else
    {
        if (D.uang > info(*T).uang)
        {
            AddDermawanUrut(&left(*T), D);
        }
        else
        {
            AddDermawanUrut(&right(*T), D);
        }
    }
}
