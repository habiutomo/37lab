# Event Queue (C)

Implementasi tugas pada workbook Excel. Event disimpan sebagai singly linked list dan diproses dengan urutan FIFO.

## Berkas

- `event_queue.h` — definisi `Event` dan deklarasi API.
- `event_queue.c` — implementasi fungsi queue.

## Build

Kompilasi sebagai object file dengan compiler C:

```sh
cc -std=c99 -Wall -Wextra -pedantic -c event_queue.c
```

## API

- `PushEvent(id, data)` menambahkan event ke ekor queue. Karena spesifikasi menetapkan return type `void`, kegagalan `malloc` membuat queue tetap tidak berubah.
- `PopEvent(&event)` menyalin dan menghapus event paling lama; hasilnya `1` jika berhasil, `0` jika queue kosong atau pointer output `NULL`.
- `GetEventCount()` mengembalikan jumlah event.
- `ClearEvent()` membebaskan seluruh node dan mengosongkan queue.

Semua node dibuat dengan `malloc` dan dibebaskan setelah di-pop atau saat `ClearEvent` dipanggil.

## Verifikasi

Program uji di `tests/test_event_queue.c` memeriksa urutan FIFO, jumlah event, dan kondisi queue kosong:

```sh
cc -std=c99 -Wall -Wextra -pedantic event_queue.c tests/test_event_queue.c -o test_event_queue
./test_event_queue
```
