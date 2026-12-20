# CPU Zamanlama Simülasyonu

İşletim Sistemleri dersi final projesi.

Bu program C dilinde yazılmış bir konsol simülasyonudur. FCFS, SJF ve Round Robin
CPU zamanlama algoritmalarını aynı süreçler üzerinde çalıştırır ve karşılaştırır.

## Program ne yapıyor?

- Kullanıcıdan süreç sayısını (1-10), her sürecin çalışma süresini ve Round Robin için quantum değerini alır.
- Bütün süreçlerin 0. anda geldiği kabul edilir.
- Her algoritma için Gantt şemasını, ortalama bekleme süresini ve ortalama dönüş süresini yazdırır.
- En son, ortalama bekleme süresi en az olan algoritmayı söyler.

## Çalıştırma

```
gcc cpu_zamanlama.c -o cpu_zamanlama
./cpu_zamanlama
```

Dev-C++ veya Code::Blocks ile de açılıp çalıştırılabilir.

## Örnek çıktı

5 süreç (5, 3, 8, 6, 2) ve quantum = 3 ile:

![Ekran görüntüsü](ekran_goruntusu.png)

Lina Alchati - B2481.010136
