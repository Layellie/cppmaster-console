# Tam donanımlı öğrenme uygulaması: tasarım

## Neden

Uygulamada 100 konu ve 2.908 soru var, ancak ölçüm şunları gösterdi: 798 çoktan
seçmeli sorunun %86'sında doğru cevap A ya da B (şıklar karışmıyor), sınavlar
sabit id listesi soruyor, günlük tekrar her gün aynı en eski 20 yanlışı
getiriyor, kod alıştırmaları yalnızca anahtar kelime arıyor ve müfredat
`unique_ptr` ile bitiyor.

## Kapsam

1. **Ölçme düzeltmeleri**
   - Şıklar soru ekrana gelirken karışır. "Hepsi / Hiçbiri" gibi şıklar sonda
     kalır; başka bir şıkkın harfine atıf yapan sorular karıştırılmaz.
   - Bölüm sınavı konu başına 2, final sınavı rastgele 100 konudan 1'er soru
     seçer. Havuz: en az orta zorluk, kod yazma hariç.
   - Aralıklı tekrar: 1, 3, 7, 14, 30 gün. Yalnızca günü gelmiş soruya verilen
     doğru cevap ilerletir; beşinci doğru cevapta kayıt silinir; yanlış cevap
     başa döndürür. Gün hesabı yerel takvim gününe göredir.
2. **Çalışan alıştırmalar**
   - Derleyici aranır (PATH'te g++/clang++, sonra Visual Studio, sonra bilinen
     kurulum yolları). Bulunursa kod derlenir ve test girdileriyle çalıştırılır.
   - Süre ve çıktı boyutu sınırlıdır; süreç ağacı birlikte sonlandırılır. Kabuk
     üzerinden komut kurulmaz.
   - Derleyici yoksa eski anahtar kelime kontrolü kalır ve ekranda belirtilir.
   - 25 alıştırma 50'ye çıkar.
3. **İçerik**: Bölüm 11 ve 12 (20 konu, konu başına 29 soru), tek kelimelik
   açıklamaların yazılması. Kod sorularının cevapları derlenip çalıştırılarak
   doğrulanır.
4. **Özellikler**: zayıf konu çalışması, konu bazlı başarı grafiği, günlük hedef
   ve gün serisi, konu arama, kopya kâğıdı. Kilitli konular arama ve kopya
   kâğıdında da gizlidir.

## Kısıtlar

- Tek `.exe`, harici kütüphane yok, C++20, MSVC/GCC/Clang'de sıfır uyarı.
- Eski `data/` dosyaları kayıpsız yüklenir.
- Soru id'leri değişmez; yeniler 2909'dan devam eder.

## Değerlendirilen yaklaşımlar

- **İçeriği koda gömmeye devam (seçilen):** tek dosya dağıtım korunur.
- İçeriği harici dosyalara taşımak: düzenleme kolaylaşır, tek `.exe` bozulur.
- Hazır TUI kütüphanesi: görsel olarak zengin, bağımlılık getirir.
