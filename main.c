// test saja

#include "SIDONA.h"

void PrintInOrder(Tree T) // Ini buat nampilin BTS nya, biar kita tau isinya, ga cuman asal jalan aja
{
    if (T != NIL)
    {
        PrintInOrder(left(T));
        PrintDermawan(info(T));
        PrintInOrder(right(T));
    }
}

void DealokasiTree(Tree *T) // Ini buat nampilin BTS nya, biar kita tau isinya, ga cuman asal jalan aja
{
    if (*T != NIL)
    {
        DealokasiTree(&left(*T));
        DealokasiTree(&right(*T));
        free(*T);
        *T = NIL;
    }
}
int main(void)
{
    // kamus lokal
    ListDermawan L;
    ListBarang LB1, LB2, LB3;
    Dermawan D1, D2, D3;
    adrDermawan P1, P2, P3;
    adrBarang B1, B2;
    ListBarang LB4;
    Dermawan D4;
    Tree T;

    // algoritma
    CreateListDermawan(&L);
    printf("List awal kosong? %s\n\n", IsEmptyListDermawan(L) ? "true" : "false");

    /* Data 1: Arif Bijaksana (uang saja) */
    CreateListBarang(&LB1);
    D1 = createDermawan("337411005", "Arif Bijaksana", "081234567890",
                        "10-12-2025", 1000000, LB1);
    P1 = AlokasiDermawan(D1);

    /* Data 2: Budiman Luhur (barang: 120 kg beras + contoh barang kedua) */
    CreateListBarang(&LB2);
    B1 = AlokasiBarang(createBarang("beras", 120, "kg"));
    B2 = AlokasiBarang(createBarang("mie instan", 10, "dus"));
    First(LB2) = B1;
    next(B1) = B2;
    D2 = createDermawan("332112003", "Budiman Luhur", "081987654321",
                        "12-12-2025", 0, LB2);
    P2 = AlokasiDermawan(D2);

    /* Data 3: Arif Bijaksana (donasi kedua) */
    CreateListBarang(&LB3);
    D3 = createDermawan("337411005", "Arif Bijaksana", "081234567890",
                        "15-12-2025", 500000, LB3);
    P3 = AlokasiDermawan(D3);

    /* Rangkai simpul secara manual untuk uji struktur berkait */
    First(L) = P1;
    next(P1) = P2;
    next(P2) = P3;

    printf("=== DATA DONASI SENARAI DERMAWAN (SIDONA) ===\n");
    PrintListDermawan(L);

    /* Test PrintInOrder */
    PrintInOrder(left(T));
    PrintDermawan(info(T));
    PrintInOrder(right(T));
    
    /* Bersihkan memori */
    DealokasiBarang(&B1);
    DealokasiBarang(&B2);
    DealokasiDermawan(&P1);
    DealokasiDermawan(&P2);
    DealokasiDermawan(&P3);

    /* ================= UJI BAGIAN ANGGOTA 4 (BST) ================= */
    CreateListBarang(&LB4);
    D4 = createDermawan("337411099", "Citra Derma", "081111222333",
                        "16-12-2025", 2000000, LB4);

    T = NIL;
    AddDermawanUrut(&T, D1); /* 1.000.000 Root */
    AddDermawanUrut(&T, D2); /* 0 Kanan Root */
    AddDermawanUrut(&T, D3); /* 500.000  Kanan Root dan Kiri dari 0 */
    AddDermawanUrut(&T, D4); /* 2.000.000 Kiri Root */

    printf("\n=== UJI BST DERMAWAN (IN-ORDER: UANG TERBESAR -> TERKECIL) ===\n");
    PrintInOrder(T);
    
    return 0;
}
