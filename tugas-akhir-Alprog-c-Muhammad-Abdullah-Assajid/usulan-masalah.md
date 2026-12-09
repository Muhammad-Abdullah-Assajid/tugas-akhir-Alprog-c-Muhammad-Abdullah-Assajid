# Masalah:
Banyak pelari saat ini menggunakan aplikasi atau smartwatch untuk menghitung dan menyimpan data hasil lari mereka. Akan tetapi sebagian dari mereka hanya menyimpan datanya saja dan tidak melakukan evaluasi terhadap data lari mereka sebelum-sebelumnya, sehingga tidak banyak dari mereka yang bingung dengan progres lari mereka sendiri.

# Calon Pengguna:
Calon Penggguna program ini adalah para pelari khususnya pelari pemula yang masih bingung cara meningkatkan progres lari mereka.

# Bukti Konteks:
 Bersadarkan pengalaman pribadi saya saat pertama kali terjun dalam dunia lari, saya sempat bingung mengapa intensitas lari saya terasa seperti tidak ada perkembangan yang signifikan. Padahal saya cukup rutin berlatih setiap minggunya. 

# Solusi:
Program ini dapat menjadi solusi, karena dengan program ini kita bisa memasukkan data lari lalu mengurutkannya berdasarkan kriteria yang di inginkan. Selain itu, program ini juga dapat memberi saran serta  mencari data dengan target yang telah kita tetapkan.

# Batasan: 
Data hanya tersimpan selama program berjalan, maksimal 30 sesi lari, Pace yang di tampilkan dalam menit desimal (6.50 berarti 6 menit 30 detik), program tidak akan sesuai dengan kondisi kesehatan tertentu

# Rencana Data, Sorting, dan Searching
**Rencana data:** menggunakan array of struct `Sesi` (nomor sesi, jam, menit, jarak, pace, detak jantung), dengan kapasitas maksimal 30.
**Rencana sorting:** menggunakan bubble sort, dari terkecil ke terbesar, berdasarkan durasi/jarak/detak/pace.
**Rencana searching:** menggunakan linear search sesi yang memenuhi target (minimal untuk durasi/jarak/detak, maksimal untuk pace).