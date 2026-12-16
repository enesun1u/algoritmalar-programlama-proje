# Isıl Deney Laboratuvarı

C ile yazılmış bu konsol programı aynı deneyi alüminyum, bakır, demir, gümüş, altın, kurşun, titanyum ve cam için hesaplar. Her tutanakta sekiz sonuç, en yüksek ve en düşük değer ile kısa bir fiziksel yorum bulunur.

## Çalıştırma

UTF-8 destekleyen bir terminalde main.c dosyasının bulunduğu klasöre geçin. GCC veya Clang yeterlidir.

```sh
cc -std=c11 -Wall -Wextra -pedantic main.c -o deney
./deney
```

Windows'ta MinGW ile aynı komutta çıktı adını deney.exe yapın ve PowerShell'de `.\deney.exe` çalıştırın.

## Kullanım

Ad soyad ve sicil numarasını girin. Menüden bir deney seçin. Ondalık sayılarda nokta kullanılır. Her deneyden sonra menü açılır. 0 ile oturum özeti yazdırılır.

| Seçim | Deney | Girdiler (sırayla) | Sonuç |
|---|---|---|---|
|1|Isı miktarı|kg, °C farkı|J|
|2|Sıcaklık değişimi|J, kg|°C farkı|
|3|Kütle ölçümü|m³|kg|
|4|Isı sığası|m³|J/K|
|5|Boyca uzama|m, °C farkı|mm ve m|
|6|Hacimce genleşme|m³, °C farkı|cm³|
|7|Isı iletimi|m², m, °C, °C|W|
|8|Isıtıcı süresi|kg, °C artışı, W|s ve dk:sn|
|9|Isıl denge|kg, °C, kg, °C|°C|

Örneğin 1. deneyde 1 kg ve -10 °C girildiğinde kurşun -1280 J, alüminyum -9000 J verir. İşaretli karşılaştırmada en yüksek değer kurşuna aittir. Eşitlikte listedeki ilk malzeme seçilir.

Malzeme katsayıları ödev föyündeki yaklaşık değerlerdir. Isıtıcı kayıpsız kabul edilir. Kalorimetrede kap ve hâl değişimleri hesaba katılmaz.

## Kaynak ve destek

Algoritmalar ve Programlama 2026–2027 güz dönemi proje föyü ve [OpenStax University Physics Volume 2](https://openstax.org/books/university-physics-volume-2/pages/1-key-equations) kullanıldı. Kodun, testlerin ve belgelerin hazırlanmasında OpenAI ChatGPT desteği alındı.
