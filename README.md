# Malzemelerin Isıl Özelliklerinin Simülasyonu

## Proje Hakkında

Bu projeyi Bursa Teknik Üniversitesi Algoritmalar ve Programlama dersi kapsamında C dilini kullanarak hazırladım. Projede sekiz farklı malzeme üzerinde dokuz farklı deney yapılabilmektedir. Amacım aynı koşullar altında farklı malzemelerin nasıl sonuçlar verdiğini gözlemlemek ve karşılaştırmaktı.

## Kullanılan Malzemeler

- Alüminyum
- Bakır
- Demir
- Gümüş
- Altın
- Kurşun
- Titanyum
- Cam

## Deneyler ve Örnek Girişler

| Deney | İstenen Değerler | Örnek Giriş |
|---|---|---|
| Isı Miktarı | m (kg), ΔT (°C) | `1 10` |
| Sıcaklık Değişimi | m (kg), Q (J) | `1 9000` |
| Kütle Ölçümü | V (m³) | `0.01` |
| Isı Sığası | V (m³) | `0.01` |
| Boyca Uzama | L₀ (m), ΔT (°C) | `2 100` |
| Hacimce Genleşme | V₀ (m³), ΔT (°C) | `0.01 100` |
| Isı İletimi | A (m²), d (m), T₁ (°C), T₂ (°C) | `1 0.5 30 20` |
| Isıtıcı Süresi | m (kg), ΔT (°C), P (W) | `2 10 100` |
| Isıl Denge | m₁ (kg), T₁ (°C), m₂ (kg), T₂ (°C) | `1 100 1 20` |

## Programın Kullanımı

1. Program çalıştırıldığında mühendis adı, soyadı ve laboratuvar sicil numarası girilir.
2. Menüden yapılmak istenen deney seçilir.
3. Deney için gerekli değerler aralarında boşluk olacak şekilde girilir.
4. Sekiz malzeme için hesaplanan sonuçlar deney tutanağı şeklinde ekrana yazdırılır.
5. En yüksek ve en düşük sonucu veren malzemeler gösterilir.
6. Her deney sonrasında tekrar menüye dönülür.
7. Menüye 0 girildiğinde toplam deney sayısı gösterilir ve program sonlandırılır.

Ondalıklı değerler girilirken virgül yerine nokta kullanılmalıdır.

## Kullanılan Programlama Yapıları

- Fonksiyonlar
- Diziler
- Döngüler
- Koşullu ifadeler
- Switch-case
- Pointer ve pointer aritmetiği
- Dinamik bellek yönetimi (malloc ve free)
- Ternary operatörü

## Girdi Kontrolleri

- Negatif girilen kütle, uzunluk, hacim, alan, kalınlık ve güç değerleri pozitife çevrilir.
- Sıfıra bölme hatası oluşturabilecek değerler tekrar istenir.
- Isıtıcı süresi deneyinde negatif sıcaklık artışı kabul edilmez.
- Menü dışında bir seçim yapıldığında kullanıcı uyarılır.

## Programın Çalıştırılması

Program Code::Blocks kullanılarak geliştirilmiştir. Kaynak kodunu Code::Blocks üzerinden açıp F9 tuşuna basarak derleyebilir ve çalıştırabilirsiniz.

## Yararlanılan Kaynaklar

- Algoritmalar ve Programlama Proje Ödevi Dokümanı
- ChatGPT (kodlama, hata çözümü, test ve raporlama desteği)

## Hazırlayan

**Bora Uğur Tilki**  
Bursa Teknik Üniversitesi  
Bilgisayar Mühendisliği  
Şube 2  
2026-2027 Güz Dönemi
