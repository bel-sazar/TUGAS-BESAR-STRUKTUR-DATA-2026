# SIDONA 

Modul ini sekarang baru mencakup definisi tipe, konstruktor (`createBarang`, `createDermawan`), serta primitif dasar (`Alokasi`, `Dealokasi`, `CreateList`, `IsEmptyList`, `Print`).

### Gambaran Struktur

```text
ListDermawan (First)
 └─> ElmDermawan [info: Dermawan | next] -> ...
       └─ Dermawan { nik, nama, telepon, tanggal, uang, barang: ListBarang }
                                                          └─> ElmBarang [info: Barang | next] -> ...
                                                                └─ Barang { nama, jumlah, satuan }
```

Satu `ListDermawan` berisi simpul-simpul transaksi donasi (`ElmDermawan`). Tiap `Dermawan` menyimpan data donatur, jumlah `uang`, dan sebuah `ListBarang` (kosong/`NIL` jika hanya donasi uang). Macro `First(L)`, `info(P)`, dan `next(P)` berlaku untuk kedua list.

### Pertimbangan

1. `tanggal` Disimpan sebagai `string` agar lebih singkat penulisannya, plus tanggal aku lihat tidak dipakai dalam fungsi-fungsi selanjutnya;
2. Daftar barang pada `Dermawan` dimodelkan sebagai tipe `Barang = <nama, jumlah, satuan>` yang dirangkai dalam `ListBarang` daripada teks biasa, melihat kalau misal ada beberapa barang yang ditambahkan;
3. Untuk string memakai `strcpy`, nanti di pseudocode pakai assignment biasa (misal `D.nama <- nama` (perlu konfirmasi dulu)).

Dibawah ini hanya tambahan untuk agent kalian misal mau ada saran approach, opsional aja

```Markdown
### Saran Pendekatan & Fungsi Lanjutan (Untuk Anggota 2–5)

Semua tipe di `SIDONA.h` sudah memakai macro `First(L)`, `info(P)`, dan `next(P)` yang bekerja untuk `ListBarang` maupun `ListDermawan`.

#### Soal 2 — Rekapitulasi (`RekapDermawan` & Helper)
- **`SearchDermawanByNIK(L, nik) -> adrDermawan`**: cari simpul di `R` berdasarkan `nik` sebagai kunci unik (di C pakai `strcmp(info(P).nik, nik) == 0`).
- **`InsertLastBarang(&LB, B)` & `InsertLastDermawan(&L, D)`**: penyisipan di akhir list untuk membangun `R` dan daftar barangnya.
- **`CopyListBarang(LB1, &LB2)`**: salin simpul `ListBarang` secara *deep copy* agar `R` tidak berbagi pointer dengan `L`.
- **`MergeListBarang(&LBTarget, LBSource)`**: gabungkan barang dari donasi tambahan; jika `nama` dan `satuan` sama, tambahkan `jumlah`-nya, jika belum ada, sisipkan sebagai simpul baru.
- **`RekapDermawan(L, &R)`**: inisialisasi `R` kosong, lalu telusuri `L`. Jika `nik` belum ada di `R`, salin data `Dermawan` (beserta `CopyListBarang`) dan masukkan ke `R`. Jika sudah ada, tambahkan `uang` dan panggil `MergeListBarang`.
- *Catatan asumsi:* sepakati isi field `tanggal` pada hasil rekap (misalnya diisi `"-"`, tanggal donasi pertama, atau tanggal donasi terakhir).

#### Soal 3 — Pohon Terurut (`Tree` & Integrasi)
- **Tipe & Macro**: definisikan `Simpul` (`info: Dermawan`, `left: Tree`, `right: Tree`) dan `Tree` (`pointer to Simpul`). Macro `info(P)` dari `SIDONA.h` bisa langsung dipakai ulang; cukup tambah `#define left(P) (P)->left` dan `#define right(P) (P)->right`.
- **`Ftree(A, L, R) -> Tree`**: alokasi `Simpul` baru dengan `info = A`, `left = L`, `right = R`.
- **`AddDermawanUrut(&T, D)`**: rekursif; jika `T == NIL`, isi dengan `Ftree(D, NIL, NIL)`. Jika `D.uang > info(T).uang` masuk ke `left(T)`, jika lebih kecil masuk ke `right(T)`.
- *Catatan asumsi:* tentukan aturan *tie-breaker* bila `D.uang == info(T).uang` (misalnya diarahkan ke `right(T)` agar tidak hilang).
- **`BuildTreeFromRekap(R, &T)`**: inisialisasi `T = NIL`, lalu telusuri `R` dan panggil `AddDermawanUrut(&T, info(P))` untuk setiap simpul.
- **`PrintInOrder(T)`** (opsional untuk uji): karena `uang` besar di kiri dan kecil di kanan, traversal InOrder (`left -> root -> right`) otomatis mencetak dermawan terurut dari donasi terbesar ke terkecil.
```