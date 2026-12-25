# Değişiklik günlüğü / Changelog

Bu dosya [Keep a Changelog](https://keepachangelog.com/tr/1.1.0/)
biçimini, sürüm numaraları ise [Semantic Versioning](https://semver.org/)
kurallarını izler.

## [1.2.0] - 2026-12-25

### Eklenenler

- **Müfredat 120 konuya çıktı.** Bölüm 11 (move semantics, rule of five,
  `shared_ptr`/`weak_ptr`, sınıf şablonları, `constexpr`, structured bindings,
  `optional`, `variant`, `string_view`, `chrono`) ve Bölüm 12 (concepts,
  ranges, `thread`, `mutex`, `async`, header/source ayrımı, CMake, hata
  ayıklama, birim testi, undefined behavior) eklendi.
- 580 yeni soru yazıldı; toplam 3.488 soru.
- Kod yazma alıştırmaları 25'ten 50'ye çıktı. Bilgisayarda bir C++ derleyicisi
  varsa çözüm derlenip test girdileriyle çalıştırılıyor, beklenen ve çıkan
  sonuç gösteriliyor. Çözümler `data/cozumler/` altına kaydediliyor.
- Zayıf konu çalışması, konu bazında başarı grafiği, günlük hedef ve seri,
  konu arama ve kopya kâğıdı ekranları eklendi.
- `CppMasterConsoleExerciseTests` hedefi her alıştırmanın örnek çözümünü kendi
  testleriyle doğruluyor.

### Değiştirilenler

- Şıklar her soruda karıştırılıyor. Önceden doğru cevapların %86'sı A veya
  B'deydi.
- Sınav soruları sabit listeden değil havuzdan rastgele seçiliyor.
- Günlük Tekrar aralıklı tekrara geçti: 1, 3, 7, 14 ve 30 gün. Eski yanlış
  kayıtları korunuyor ve hemen tekrar edilecek sayılıyor.
- Ana menü numaraları değişti (yeni ekranlar araya eklendi).
- Kod cevaplarında anlam taşımayan boşluklar artık yanlış sayılmıyor.

### Düzeltilenler

- "Ustalaşıldı" konu durumuna hiçbir zaman ulaşılamıyordu; konu testini en az
  %90 ile tekrar geçmek artık bu durumu veriyor.
- Açıklaması yalnızca "Doğru." veya kısa bir işlem olan 173 soruya gerçek
  açıklama yazıldı.
- `std::max` ve `std::min` için "yalnızca iki argüman alır" diyen hatalı soru
  düzeltildi.
- Tırnak içindeki parantezler kod alıştırmasında dengesiz parantez sayılıyordu.

## [1.1.0] - 2026-11-24

### Eklenenler

- Bölüm 1 içeriği genişletilerek toplam soru bankası 2.908 elle yazılmış soruya
  çıkarıldı.
- Ana menü 3 sütunlu düzene geçirildi ve terminal renk paleti tüm ekranlara
  yayıldı.
- Doğru/Yanlış sorularında `A`/`B` yanıtları kabul edilir hale getirildi; aynı
  konu bilgisinin art arda sorulması engellendi.
- `ConsoleUI` için birim testleri eklendi (toplam 259 birim testi).

### Düzeltilenler

- İlerleme, ayarlar, yanlışlar, başarımlar ve üretilen soru geçmişi artık geçici
  dosyaya yazılıp atomik yeniden adlandırma (`AtomicFileWrite`) ile kaydediliyor;
  yazma hataları sessizce yutulmak yerine kullanıcıya bildiriliyor.
- `ConsoleUI::clearScreen` içindeki `std::system("cls"/"clear")` çağrısı
  kaldırıldı; ANSI VT kaçış dizisi ve Windows için Win32 Console API yedeği
  eklendi.
- Windows tarafında MSVC `/utf-8` bayrağı eklendi, konsol UTF-8 kod sayfası
  çıkışta eski haline döndürülüyor ve etkileşimli Türkçe girdi `ReadConsoleW`
  ile okunuyor.
- Menü, test ve ayar ekranlarında `stdin` EOF/`badbit` durumları temiz şekilde
  ele alınıyor.
- `std::sto*` çağrıları ortak `std::from_chars` yardımcılarıyla değiştirildi;
  bozuk veya taşmış sayaç değerleri yükleme sırasında yakalanıyor.
- `QuizEngine::correctAnswerDisplay` boş `acceptedAnswers` koruması,
  `quizSize == 0` seçimi, `SortWithLambdaPredictGenerator` eşit uzaklık
  belirsizliği, `StringConcatPredictGenerator` geçersiz string birleştirme,
  üretilen soru ID çakışmaları, konu durumu düşüşleri ve günlük tekrarda kaçan
  başarım kontrolleri düzeltildi.

### İyileştirilenler

- `QuestionManager` ve `LessonManager` için kopyasız `std::span` / `const*`
  okuma yolları, `GeneratorScoring` için transparent lookup ve `MistakeTracker`
  için `O(1)` sayım eklendi.
- `Application.cpp` sorumluluklarına göre `MenuFormatting`, `SettingsScreen`,
  `CodeExerciseSession`, `QuizSession`, `ExamSession` ve `AppContext`
  dosyalarına bölündü.
- `clang-tidy-21` uyarıları temizlendi ve İngilizce/Türkçe `README.md` mevcut
  mimariyle eşitlendi.

## [1.0.0] — 2026-07-22

İlk sürüm. Uygulamanın tamamı bu sürümde hazır durumda.

### Eklenenler

- **Müfredat:** 10 bölüme ayrılmış 100 konu; her konuda açıklama,
  sözdizimi, örnek kod, satır satır açıklama ve yaygın hatalar.
- **Soru bankası:** 2.682 elle yazılmış soru, 9 farklı soru tipinde.
- **Dinamik soru üretimi:** 17 üretici ve 4 aşamalı üretim algoritması
  (Normal → Genişletilmiş Parametreler → Yapısal Varyasyon → Çapraz Konu);
  üretilen sorular exact/semantic imza karşılaştırmasıyla hiç tekrar
  etmiyor.
- **Sınavlar:** Her bölüm için 20 soruluk sınav ve 100 soruluk genel final
  sınavı (%70 geçme notu, konu tamamlama oranına göre kilitli).
- **Konu kilidi:** Konular sırayla açılır; ilk açılıştaki seviye seçimi
  başlangıç aralığını belirler. Ayarlar'dan kapatılabilir.
- **İpucu sistemi:** Test sırasında `ipucu`, `konu`, `ornek`, `gec` ve
  `cikis` komutları; her ipucu seviyesi kazanılan XP'yi %25 azaltır.
- **Adaptif zorluk:** Art arda doğru cevaplarda daha zor sorulara geçiş,
  art arda yanlışlarda otomatik ek yardım.
- **Kod yazma alıştırmaları:** 3 seviyede toplam 25 alıştırma.
- **İlerleme:** XP/seviye sistemi (10 seviye), başarımlar, yanlış-tekrar ve
  günlük tekrar akışları, dışa/içe aktarma.
- **Kişiselleştirme:** ANSI renkli çıktı, sesli uyarı, Hızlı Test soru
  sayısı ve diğer ayarlar.
- **Dağıtım:** Tek satırlık PowerShell kurulumu (`install.ps1`) ve her
  `master` push'unda otomatik derlenip yayınlanan bağımsız `.exe`.

### Teknik notlar

- C++20, CMake ≥ 3.20, üçüncü parti bağımlılık yok (birim test çatısı
  dahil).
- Windows/MSVC, Linux/GCC ve Linux/Clang yapılandırmalarının üçü de CI'da
  uyarısız derleniyor ve testleri geçiyor.
- Bozuk kalıcı veri dosyaları otomatik yedeklenip varsayılanlara
  dönülüyor.
