#include "LessonContent.h"

#include "Lesson.h"

void applySection12LessonContent(std::vector<Lesson>& lessons) {
    // Index 110 = topic id 111, index 119 = topic id 120 — same
    // positional convention as the other sections.

    // Topic 111: Concepts
    lessons[110].explanation =
        "Concept, bir şablon parametresinin karşılaması gereken koşullara isim verir (C++20). "
        "template <typename T> yerine template <std::integral T> yazınca yalnızca tam sayı "
        "türleri kabul edilir. Koşul sağlanmazsa hata şablonun derinliklerinde değil, çağrı "
        "satırında ve okunaklı biçimde çıkar. Kendi concept'ini requires ifadesiyle "
        "yazabilirsin: içindeki ifadeler o tür için derlenebiliyorsa concept true olur. Aynı "
        "isimli iki şablondan koşulu daha dar olan (more constrained) tercih edilir.";
    lessons[110].syntax =
        "template <typename T>\n"
        "concept Ad = requires(T a) { a + a; };\n"
        "\n"
        "template <Ad T> T f(T x);\n"
        "auto g(std::integral auto x);";
    lessons[110].exampleCode =
        "#include <concepts>\n"
        "#include <iostream>\n"
        "#include <string>\n"
        "\n"
        "template <typename T>\n"
        "concept Toplanabilir = requires(T a, T b) {\n"
        "    { a + b } -> std::convertible_to<T>;\n"
        "};\n"
        "\n"
        "template <Toplanabilir T>\n"
        "T topla(T a, T b) {\n"
        "    return a + b;\n"
        "}\n"
        "\n"
        "int main() {\n"
        "    std::cout << topla(2, 3) << topla(std::string(\"a\"), std::string(\"b\"));\n"
        "    std::cout << Toplanabilir<int*>;\n"
        "    return 0;\n"
        "}";
    lessons[110].lineExplanations = {
        "requires(T a, T b) { ... } : süslü ayraç içindeki ifadelerin T için derlenip "
        "derlenmediğini sorar.",
        "{ a + b } -> std::convertible_to<T> : ifade geçerli olmalı ve sonucu T'ye "
        "dönüşebilmelidir.",
        "Toplanabilir<int*> : iki pointer toplanamaz, bu yüzden false (0) yazar.",
        "Çıktı \"5ab0\" olur."};
    lessons[110].commonMistakes = {
        "requires ifadesinin içindeki kod çalıştırılmaz; yalnızca derlenebilirliği denetlenir.",
        "requires { x > 0; } koşulun doğruluğunu değil, ifadenin geçerliliğini sınar; değer için "
        "iç içe requires gerekir."};

    // Topic 112: Ranges
    lessons[111].explanation =
        "Ranges (C++20), algoritmaları begin/end çifti yerine doğrudan konteynerle çağırmayı "
        "sağlar: std::ranges::sort(v). View'lar verinin üstünde tembel (lazy) dönüşümlerdir: | "
        "ile zincirlenir, eleman kopyalamaz ve ancak üzerinde gezildikçe hesaplanır. Projeksiyon "
        "sayesinde bir algoritma elemanın belirli bir üyesine göre çalıştırılabilir: "
        "std::ranges::sort(kisiler, {}, &Kisi::yas).";
    lessons[111].syntax =
        "std::ranges::sort(v);\n"
        "auto g = v | std::views::filter(kosul) | std::views::transform(islem);\n"
        "for (auto x : g) { }";
    lessons[111].exampleCode =
        "#include <algorithm>\n"
        "#include <iostream>\n"
        "#include <ranges>\n"
        "#include <vector>\n"
        "\n"
        "int main() {\n"
        "    std::vector<int> v = {5, 2, 8, 1, 4};\n"
        "    std::ranges::sort(v);\n"
        "    auto ciftKareler = v\n"
        "        | std::views::filter([](int x) { return x % 2 == 0; })\n"
        "        | std::views::transform([](int x) { return x * x; });\n"
        "    for (int x : ciftKareler) std::cout << x << \" \";\n"
        "    return 0;\n"
        "}";
    lessons[111].lineExplanations = {
        "std::ranges::sort(v) : v.begin(), v.end() yazmaya gerek yoktur.",
        "views::filter : yalnızca çift sayıları geçirir; yeni bir vector oluşmaz.",
        "views::transform : geçen her elemanın karesini, okunduğu anda hesaplar.",
        "Çıktı \"4 16 64 \" olur."};
    lessons[111].commonMistakes = {
        "View veriye sahip değildir; konteyner yok olursa view geçersiz kalır.",
        "View'ı tanımlamak hiçbir şey hesaplamaz; yan etkisi olan lambda'lar beklenmedik anda "
        "çalışabilir."};

    // Topic 113: std::thread
    lessons[112].explanation =
        "std::thread, verilen fonksiyonu ayrı bir iş parçacığında çalıştırır. Aynı anda "
        "ilerleyen thread'lerin hangi sırayla çalışacağı garanti değildir. Her thread nesnesi "
        "yok olmadan önce join() (bitmesini bekle) veya detach() (bağımsız bırak) çağrılmış "
        "olmalıdır; yoksa program std::terminate ile sonlanır. Argümanlar thread'e kopyalanarak "
        "geçirilir; referans geçirmek için std::ref gerekir. C++20'nin std::jthread'i "
        "destructor'ında kendiliğinden join yapar ve durdurma isteğini destekler.";
    lessons[112].syntax =
        "std::thread t(fonksiyon, arguman);\n"
        "t.join();\n"
        "\n"
        "std::jthread j([](std::stop_token s) { /* s.stop_requested() */ });";
    lessons[112].exampleCode =
        "#include <functional>\n"
        "#include <iostream>\n"
        "#include <thread>\n"
        "\n"
        "void topla(int a, int b, int& sonuc) {\n"
        "    sonuc = a + b;\n"
        "}\n"
        "\n"
        "int main() {\n"
        "    int x = 0;\n"
        "    int y = 0;\n"
        "    std::thread t1(topla, 1, 2, std::ref(x));\n"
        "    std::thread t2(topla, 3, 4, std::ref(y));\n"
        "    t1.join();\n"
        "    t2.join();\n"
        "    std::cout << x << \" \" << y;\n"
        "    return 0;\n"
        "}";
    lessons[112].lineExplanations = {
        "std::ref(x) : argümanlar varsayılan olarak kopyalanır; std::ref asıl değişkeni geçirir.",
        "t1.join() : thread bitene kadar main'i bekletir. x ancak bundan sonra güvenle okunur.",
        "Her thread kendi değişkenine yazdığı için kilit gerekmez. Çıktı \"3 7\" olur."};
    lessons[112].commonMistakes = {
        "join veya detach çağırmadan thread'in kapsamdan çıkması programı sonlandırır.",
        "detach edilen thread'in yerel değişkenlere referansla erişmesi, main bitince tanımsız "
        "davranıştır."};

    // Topic 114: std::mutex
    lessons[113].explanation =
        "Birden fazla thread aynı veriye erişiyor ve en az biri yazıyorsa erişim korunmalıdır; "
        "yoksa data race oluşur ve davranış tanımsızdır. std::mutex karşılıklı dışlama sağlar: "
        "kilidi alan thread işini bitirene kadar diğerleri bekler. lock/unlock elle çağrılmaz; "
        "std::lock_guard veya std::scoped_lock kapsam bitince (istisna durumunda bile) kilidi "
        "bırakır. Birden fazla mutex gerekiyorsa hepsi tek bir std::scoped_lock ile alınmalıdır; "
        "farklı sırayla almak deadlock'a yol açar. Tek bir sayaç için std::atomic daha basittir.";
    lessons[113].syntax =
        "std::mutex m;\n"
        "{\n"
        "    std::lock_guard<std::mutex> kilit(m);\n"
        "    // paylaşılan veriye eriş\n"
        "}\n"
        "std::scoped_lock ikisi(m1, m2);";
    lessons[113].exampleCode =
        "#include <iostream>\n"
        "#include <mutex>\n"
        "#include <thread>\n"
        "#include <vector>\n"
        "\n"
        "int main() {\n"
        "    int sayac = 0;\n"
        "    std::mutex m;\n"
        "    std::vector<std::thread> isler;\n"
        "    for (int i = 0; i < 4; ++i) {\n"
        "        isler.emplace_back([&] {\n"
        "            for (int j = 0; j < 1000; ++j) {\n"
        "                std::lock_guard<std::mutex> kilit(m);\n"
        "                ++sayac;\n"
        "            }\n"
        "        });\n"
        "    }\n"
        "    for (auto& t : isler) t.join();\n"
        "    std::cout << sayac;\n"
        "    return 0;\n"
        "}";
    lessons[113].lineExplanations = {
        "std::lock_guard<std::mutex> kilit(m); : kurulurken kilitler, blok bitince kilidi "
        "bırakır.",
        "++sayac; : aynı anda yalnızca bir thread çalıştırabilir.",
        "Kilit olmasaydı sonuç 4000'den küçük çıkabilirdi. Çıktı \"4000\" olur."};
    lessons[113].commonMistakes = {
        "m.lock() ile m.unlock() arasında return veya istisna olursa kilit hiç bırakılmaz; "
        "lock_guard kullan.",
        "Veriyi her erişen yerin aynı mutex'i kullanması gerekir; okuma yapan da kilitlemelidir."};

    // Topic 115: std::async ve future
    lessons[114].explanation =
        "std::async bir işi başlatır ve sonucunu ileride verecek bir std::future döndürür. get() "
        "iş bitene kadar bekler, sonucu verir; iş istisna fırlattıysa aynı istisna get() "
        "çağrısında yeniden fırlatılır. std::launch::async işin hemen ayrı bir thread'de "
        "başlamasını, std::launch::deferred ise get() çağrılana kadar beklemesini ister. "
        "Belirtilmezse seçim kütüphaneye kalır. get() yalnızca bir kez çağrılabilir. "
        "std::promise ise sonucu elle göndermek için future'ın diğer ucudur.";
    lessons[114].syntax =
        "std::future<int> f = std::async(std::launch::async, islem, arguman);\n"
        "int sonuc = f.get();";
    lessons[114].exampleCode =
        "#include <future>\n"
        "#include <iostream>\n"
        "\n"
        "int kareToplami(int n) {\n"
        "    int t = 0;\n"
        "    for (int i = 1; i <= n; ++i) t += i * i;\n"
        "    return t;\n"
        "}\n"
        "\n"
        "int main() {\n"
        "    std::future<int> a = std::async(std::launch::async, kareToplami, 3);\n"
        "    std::future<int> b = std::async(std::launch::async, kareToplami, 4);\n"
        "    std::cout << a.get() << \" \" << b.get();\n"
        "    return 0;\n"
        "}";
    lessons[114].lineExplanations = {
        "std::async(std::launch::async, ...) : iki hesap aynı anda ilerleyebilir.",
        "a.get() : gerekirse bekler ve int sonucu döndürür.",
        "Sonuç paylaşılan değişken olmadan geldiği için mutex gerekmez. Çıktı \"14 30\" olur."};
    lessons[114].commonMistakes = {
        "Döndürülen future saklanmazsa geçici nesnenin destructor'ı işin bitmesini bekler; kod "
        "sıralı çalışır.",
        "Aynı future üzerinde get()'i ikinci kez çağırmak geçersizdir; birden çok okuyucu için "
        "shared_future gerekir."};

    // Topic 116: Header ve source ayrımı
    lessons[115].explanation =
        "Bildirim (declaration) bir ismin var olduğunu ve türünü söyler; tanım (definition) "
        "gövdesini veya belleğini verir. Bir isim istenildiği kadar bildirilebilir ama program "
        "genelinde yalnızca bir kez tanımlanır (One Definition Rule). Bildirimler .h dosyasına, "
        "gövdeler .cpp dosyasına yazılır. Her .cpp ayrı derlenir (translation unit), sonra "
        "bağlayıcı (linker) parçaları birleştirir. #include metni olduğu gibi kopyalar; aynı "
        "header iki kez girmesin diye #pragma once veya include guard kullanılır. Şablonlar, "
        "inline fonksiyonlar ve sınıf içinde yazılan metotlar header'da tanımlanabilir.";
    lessons[115].syntax =
        "// topla.h\n"
        "#pragma once\n"
        "int topla(int a, int b);\n"
        "\n"
        "// topla.cpp\n"
        "#include \"topla.h\"\n"
        "int topla(int a, int b) { return a + b; }";
    lessons[115].exampleCode =
        "// --- topla.h ---\n"
        "// #pragma once\n"
        "int topla(int a, int b);\n"
        "\n"
        "// --- main.cpp --- (#include \"topla.h\")\n"
        "#include <iostream>\n"
        "\n"
        "int main() {\n"
        "    std::cout << topla(2, 3);\n"
        "    return 0;\n"
        "}\n"
        "\n"
        "// --- topla.cpp --- (#include \"topla.h\")\n"
        "int topla(int a, int b) {\n"
        "    return a + b;\n"
        "}";
    lessons[115].lineExplanations = {
        "int topla(int a, int b); : bildirimdir; derleyiciye fonksiyonun varlığını ve imzasını "
        "söyler.",
        "main.cpp yalnızca bildirimi görerek derlenir; gövdeyi bağlayıcı topla.cpp'den bulur.",
        "Çıktı \"5\" olur."};
    lessons[115].commonMistakes = {
        "Fonksiyon gövdesini inline olmadan header'a yazmak, iki .cpp dahil edince \"multiple "
        "definition\" hatası verir.",
        "Header içinde using namespace std; yazmak, onu dahil eden her dosyayı etkiler."};

    // Topic 117: CMake temelleri
    lessons[116].explanation =
        "CMake derleyici değildir; CMakeLists.txt dosyasını okuyup Ninja, Make veya Visual "
        "Studio için derleme dosyaları üretir. Çalışma iki adımdır: cmake -S . -B build "
        "yapılandırır, cmake --build build derler. Üretilen dosyalar kaynak klasörünü "
        "kirletmesin diye ayrı bir build klasörü kullanılır. Modern CMake hedef (target) "
        "odaklıdır: add_executable ve add_library hedef oluşturur, target_link_libraries ve "
        "target_include_directories o hedefin gereksinimlerini belirtir. PRIVATE yalnızca "
        "hedefin kendisi, INTERFACE yalnızca onu kullananlar, PUBLIC ise ikisi için geçerlidir.";
    lessons[116].syntax =
        "cmake_minimum_required(VERSION 3.20)\n"
        "project(Uygulama LANGUAGES CXX)\n"
        "set(CMAKE_CXX_STANDARD 20)\n"
        "add_executable(uygulama main.cpp topla.cpp)";
    lessons[116].exampleCode =
        "cmake_minimum_required(VERSION 3.20)\n"
        "project(Hesap LANGUAGES CXX)\n"
        "\n"
        "set(CMAKE_CXX_STANDARD 20)\n"
        "set(CMAKE_CXX_STANDARD_REQUIRED ON)\n"
        "\n"
        "add_library(matematik topla.cpp)\n"
        "target_include_directories(matematik PUBLIC include)\n"
        "\n"
        "add_executable(hesap main.cpp)\n"
        "target_link_libraries(hesap PRIVATE matematik)\n"
        "\n"
        "enable_testing()\n"
        "add_test(NAME hesap_calisiyor COMMAND hesap)";
    lessons[116].lineExplanations = {
        "set(CMAKE_CXX_STANDARD 20) : hedefler C++20 ile derlenir; REQUIRED ON eski sürüme "
        "düşmeyi engeller.",
        "PUBLIC include : hem matematik hem onu bağlayan hedefler include klasörünü görür.",
        "target_link_libraries(hesap PRIVATE matematik) : kütüphaneyi ve onun PUBLIC "
        "gereksinimlerini hesap'a ekler.",
        "add_test : ctest komutuyla çalıştırılacak testi kaydeder."};
    lessons[116].commonMistakes = {
        "Yeni eklenen .cpp dosyasını add_executable listesine yazmayı unutmak \"undefined "
        "reference\" hatası verir.",
        "include_directories gibi global komutlar bütün hedefleri etkiler; target_ ile "
        "başlayanlar tercih edilmelidir."};

    // Topic 118: Hata ayıklama
    lessons[117].explanation =
        "Hata ayıklama tahmin değil, daraltma işidir: hatayı güvenilir biçimde yeniden üret, en "
        "küçük örneğe indir, bir varsayım kur ve onu sınayan tek bir değişiklik yap. Debugger'da "
        "breakpoint programı durdurur; step over satırı çalıştırıp geçer, step into çağrılan "
        "fonksiyona girer, call stack buraya hangi yoldan gelindiğini gösterir. assert, "
        "programcının varsayımını denetler ve NDEBUG tanımlıysa (genellikle Release) tamamen "
        "kaldırılır. Bellek ve tanımsız davranış hatalarını AddressSanitizer ile UBSan, hatanın "
        "oluştuğu yerde yakalar.";
    lessons[117].syntax =
        "#include <cassert>\n"
        "assert(kosul && \"aciklama\");\n"
        "\n"
        "// g++ -g -fsanitize=address,undefined main.cpp";
    lessons[117].exampleCode =
        "#include <cassert>\n"
        "#include <iostream>\n"
        "#include <vector>\n"
        "\n"
        "double ortalama(const std::vector<int>& v) {\n"
        "    assert(!v.empty() && \"bos listenin ortalamasi olmaz\");\n"
        "    int toplam = 0;\n"
        "    for (int x : v) {\n"
        "        toplam += x;\n"
        "        std::cerr << \"[iz] toplam=\" << toplam << '\\n';\n"
        "    }\n"
        "    return static_cast<double>(toplam) / static_cast<double>(v.size());\n"
        "}\n"
        "\n"
        "int main() {\n"
        "    std::cout << ortalama({4, 5});\n"
        "    return 0;\n"
        "}";
    lessons[117].lineExplanations = {
        "assert(...) : koşul yanlışsa program dosya ve satır bilgisini yazıp durur.",
        "std::cerr : hata ayıklama izi ayrı akıma yazılır, programın asıl çıktısına karışmaz.",
        "static_cast<double> : tam sayı bölmesi yüzünden 4 çıkmasını önler.",
        "Standart çıktı \"4.5\" olur."};
    lessons[117].commonMistakes = {
        "assert içine yan etkisi olan kod yazmak: Release'te o kod hiç çalışmaz.",
        "Belirtiyi gizlemek (örneğin çöken yeri if ile atlamak) nedeni ortadan kaldırmaz."};

    // Topic 119: Birim testi
    lessons[118].explanation =
        "Birim testi, kodun küçük bir parçasını diğerlerinden bağımsız olarak otomatik sınar. "
        "İyi bir test hızlıdır, her çalıştırmada aynı sonucu verir ve başarısız olunca neyin "
        "bozulduğunu adıyla söyler. Düzeni genellikle üç adımdır: hazırla (arrange), çalıştır "
        "(act), doğrula (assert). Yalnızca olağan durumu değil sınırları da sına: boş girdi, tek "
        "eleman, en büyük değer, hatalı girdi. Zaman, rastgelelik ve dosya gibi dış etkenler "
        "parametre olarak verilirse test kararlı kalır. GoogleTest ve Catch2 yaygın çatılardır; "
        "küçük projede kendi CHECK makron da yeter.";
    lessons[118].syntax =
        "// Hazırla - Çalıştır - Doğrula\n"
        "TEST(Ortalama, BosListeSifirDoner) {\n"
        "    std::vector<int> v;\n"
        "    EXPECT_EQ(ortalama(v), 0);\n"
        "}";
    lessons[118].exampleCode =
        "#include <iostream>\n"
        "#include <vector>\n"
        "\n"
        "int basarisiz = 0;\n"
        "#define CHECK(kosul) \\\n"
        "    do { \\\n"
        "        if (!(kosul)) { \\\n"
        "            ++basarisiz; \\\n"
        "            std::cout << \"HATA satir \" << __LINE__ << \": \" << #kosul << \"\\n\"; \\\n"
        "        } \\\n"
        "    } while (false)\n"
        "\n"
        "int enBuyuk(const std::vector<int>& v) {\n"
        "    int sonuc = v.front();\n"
        "    for (int x : v) if (x > sonuc) sonuc = x;\n"
        "    return sonuc;\n"
        "}\n"
        "\n"
        "int main() {\n"
        "    CHECK(enBuyuk({3, 9, 2}) == 9);\n"
        "    CHECK(enBuyuk({-5, -2}) == -2);\n"
        "    CHECK(enBuyuk({7}) == 7);\n"
        "    std::cout << \"basarisiz: \" << basarisiz;\n"
        "    return basarisiz;\n"
        "}";
    lessons[118].lineExplanations = {
        "#kosul : koşulun metnini verir; hata iletisinde hangi denetimin bozulduğu görünür.",
        "enBuyuk({-5, -2}) : başlangıcı 0 alan hatalı bir çözüm bu testte yakalanırdı.",
        "return basarisiz; : 0 dışındaki çıkış kodu, ctest ve CI için \"test başarısız\" "
        "demektir.",
        "Çıktı \"basarisiz: 0\" olur."};
    lessons[118].commonMistakes = {
        "Yalnızca beklenen girdiyi sınamak: hatalar çoğunlukla boş, tek ve negatif değerlerde "
        "çıkar.",
        "Testlerin birbirinin sonucuna veya çalışma sırasına bağlı olması, nedensiz görünen "
        "hatalar üretir."};

    // Topic 120: Undefined behavior
    lessons[119].explanation =
        "Undefined behavior (UB, tanımsız davranış), C++ standardının hiçbir garanti vermediği "
        "durumdur: program çökebilir, yanlış sonuç verebilir ya da doğru çalışıyor gibi "
        "görünebilir. Tehlikesi, derleyicinin UB hiç olmaz varsayımıyla eniyileme yapmasıdır; bu "
        "yüzden denetimler silinebilir ve hata yalnızca Release'te ortaya çıkabilir. Yaygın "
        "örnekler: sınır dışı erişim, silinmiş belleği okumak, işaretli tam sayı taşması, "
        "ilklendirilmemiş değişkeni okumak, data race, null pointer okumak. Unspecified "
        "davranışta olasılıklardan biri seçilir; implementation-defined davranış ise derleyici "
        "tarafından belgelenir. Bunlar UB değildir.";
    lessons[119].syntax =
        "// UB yerine tanımlı seçenekler\n"
        "v.at(i);                       // sınır denetimli\n"
        "int x = 0;                     // ilklendirilmiş\n"
        "std::numeric_limits<int>::max() // taşmadan önce denetle";
    lessons[119].exampleCode =
        "#include <iostream>\n"
        "#include <limits>\n"
        "#include <optional>\n"
        "\n"
        "std::optional<int> guvenliTopla(int a, int b) {\n"
        "    if (b > 0 && a > std::numeric_limits<int>::max() - b) return std::nullopt;\n"
        "    if (b < 0 && a < std::numeric_limits<int>::min() - b) return std::nullopt;\n"
        "    return a + b;\n"
        "}\n"
        "\n"
        "int main() {\n"
        "    const int enBuyuk = std::numeric_limits<int>::max();\n"
        "    std::cout << guvenliTopla(2, 3).value_or(-1) << \" \";\n"
        "    std::cout << guvenliTopla(enBuyuk, 1).has_value();\n"
        "    return 0;\n"
        "}";
    lessons[119].lineExplanations = {
        "a > max - b : taşma, toplamadan ÖNCE denetlenir; taştıktan sonra bakmak için geçtir.",
        "std::nullopt : sonucun gösterilemediğini türle bildirir.",
        "Çıktı \"5 0\" olur."};
    lessons[119].commonMistakes = {
        "\"Bende çalışıyor\" UB olmadığını kanıtlamaz; başka derleyici veya ayarda bozulabilir.",
        "if (a + b < a) ile işaretli taşma sınanamaz; derleyici bu koşulu silebilir."};
}
