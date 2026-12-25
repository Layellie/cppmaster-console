#include "LessonContent.h"

#include "Lesson.h"

void applySection11LessonContent(std::vector<Lesson>& lessons) {
    // Index 100 = topic id 101, index 109 = topic id 110 — same
    // positional convention as the other sections.

    // Topic 101: Move semantics
    lessons[100].explanation =
        "Taşıma (move), bir nesnenin sahip olduğu kaynağı (bellek, dosya, bağlantı) kopyalamak "
        "yerine başka bir nesneye devretmektir. std::move aslında hiçbir şey taşımaz; yalnızca "
        "ifadeyi rvalue referansına (T&&) çevirir ve \"bu nesnenin içi boşaltılabilir\" der. "
        "Asıl işi, bunu gören move constructor veya move assignment yapar. Taşınan nesne geçerli "
        "ama içeriği belirsiz bir durumda kalır: yok edilebilir ve yeniden atanabilir, ama eski "
        "değerine güvenilmez.";
    lessons[100].syntax =
        "Tur hedef = std::move(kaynak);\n"
        "void al(Tur&& gecici);";
    lessons[100].exampleCode =
        "#include <iostream>\n"
        "#include <string>\n"
        "#include <utility>\n"
        "#include <vector>\n"
        "\n"
        "int main() {\n"
        "    std::vector<int> a = {1, 2, 3};\n"
        "    std::vector<int> b = std::move(a);\n"
        "    std::cout << b.size() << \" \" << a.size();\n"
        "    return 0;\n"
        "}";
    lessons[100].lineExplanations = {
        "std::vector<int> b = std::move(a); : a'nın bellek bloğu b'ye devredilir, elemanlar tek "
        "tek kopyalanmaz.",
        "a.size() : taşıma kurucusundan sonra vector'ün boş kalması standartta garantidir; bu "
        "yüzden 0 yazar.",
        "Çıktı \"3 0\" olur."};
    lessons[100].commonMistakes = {
        "std::move kendi başına taşımaz; yalnızca rvalue'ya çevirir. const bir nesneye "
        "uygulanırsa sessizce kopya yapılır.",
        "return std::move(yerel); yazmak gereksizdir ve derleyicinin kopyayı tamamen "
        "kaldırmasını (NRVO) engeller."};

    // Topic 102: Rule of five
    lessons[101].explanation =
        "Bir sınıf bir kaynağı kendisi yönetiyorsa (örneğin new ile ayırdığı bellek) şu beş özel "
        "üye birlikte düşünülmelidir: destructor, copy constructor, copy assignment, move "
        "constructor, move assignment. Birini elle yazman gerekiyorsa büyük olasılıkla hepsini "
        "yazman gerekir. Derleyicinin ürettiği kopya yalnızca pointer'ı kopyalar (sığ kopya) ve "
        "aynı bellek iki kez silinir. En iyi çözüm çoğu zaman rule of zero'dur: kaynağı "
        "std::vector, std::string veya std::unique_ptr gibi bir üyeye bırak, hiçbirini yazma.";
    lessons[101].syntax =
        "~T();\n"
        "T(const T& diger);\n"
        "T& operator=(const T& diger);\n"
        "T(T&& diger) noexcept;\n"
        "T& operator=(T&& diger) noexcept;";
    lessons[101].exampleCode =
        "#include <iostream>\n"
        "#include <utility>\n"
        "\n"
        "class Kutu {\n"
        "public:\n"
        "    explicit Kutu(int d) : veri_(new int(d)) {}\n"
        "    ~Kutu() { delete veri_; }\n"
        "    Kutu(const Kutu& k) : veri_(new int(*k.veri_)) {}\n"
        "    Kutu(Kutu&& k) noexcept : veri_(std::exchange(k.veri_, nullptr)) {}\n"
        "    Kutu& operator=(Kutu k) noexcept {\n"
        "        std::swap(veri_, k.veri_);\n"
        "        return *this;\n"
        "    }\n"
        "    int deger() const { return *veri_; }\n"
        "\n"
        "private:\n"
        "    int* veri_;\n"
        "};\n"
        "\n"
        "int main() {\n"
        "    Kutu a(5);\n"
        "    Kutu b = a;\n"
        "    Kutu c = std::move(a);\n"
        "    std::cout << b.deger() << c.deger();\n"
        "    return 0;\n"
        "}";
    lessons[101].lineExplanations = {
        "Kutu(const Kutu& k) : yeni bellek ayırıp değeri kopyalar (derin kopya).",
        "std::exchange(k.veri_, nullptr) : pointer'ı alır, kaynağı nullptr yapar; böylece aynı "
        "bellek iki kez silinmez.",
        "operator=(Kutu k) : parametre değerle alındığından hem kopya hem taşıma atamasını tek "
        "fonksiyon karşılar (copy-and-swap).",
        "Çıktı \"55\" olur."};
    lessons[101].commonMistakes = {
        "Yalnızca destructor yazıp kopyayı derleyiciye bırakmak, aynı belleğin iki kez "
        "silinmesine (double delete) yol açar.",
        "Move constructor'da kaynağın pointer'ını nullptr yapmayı unutmak da aynı hatayı üretir."};

    // Topic 103: shared_ptr ve weak_ptr
    lessons[102].explanation =
        "std::shared_ptr, bir nesnenin birden fazla sahibi olmasını sağlar. Her kopya ortak bir "
        "sayacı artırır; son sahip yok olunca nesne silinir. std::weak_ptr aynı nesneyi "
        "gözlemler ama sahip olmaz, sayacı artırmaz. Nesneye erişmek için lock() çağrılır; nesne "
        "silinmişse boş shared_ptr döner. İki nesne birbirini shared_ptr ile tutarsa sayaç hiç "
        "sıfırlanmaz ve bellek sızar; döngü, bir yön weak_ptr yapılarak kırılır. Tek sahip "
        "yetiyorsa unique_ptr daha basit ve daha ucuzdur.";
    lessons[102].syntax =
        "auto p = std::make_shared<Tur>(argumanlar);\n"
        "std::weak_ptr<Tur> w = p;\n"
        "if (auto s = w.lock()) { /* s kullan */ }";
    lessons[102].exampleCode =
        "#include <iostream>\n"
        "#include <memory>\n"
        "\n"
        "int main() {\n"
        "    auto a = std::make_shared<int>(10);\n"
        "    std::weak_ptr<int> gozlemci = a;\n"
        "    {\n"
        "        auto b = a;\n"
        "        std::cout << a.use_count() << \" \";\n"
        "    }\n"
        "    std::cout << a.use_count() << \" \";\n"
        "    a.reset();\n"
        "    std::cout << gozlemci.expired();\n"
        "    return 0;\n"
        "}";
    lessons[102].lineExplanations = {
        "auto b = a; : kopya, sahip sayısını 2 yapar.",
        "İç kapsam bitince b yok olur ve sayaç 1'e düşer.",
        "a.reset(); : son sahip bırakınca int silinir; expired() true (1) döner.",
        "Çıktı \"2 1 1\" olur."};
    lessons[102].commonMistakes = {
        "Aynı ham pointer'dan iki ayrı shared_ptr oluşturmak iki ayrı sayaç demektir ve nesne "
        "iki kez silinir.",
        "Birbirini shared_ptr ile tutan nesneler asla silinmez; döngünün bir tarafı weak_ptr "
        "olmalıdır."};

    // Topic 104: Sınıf şablonları
    lessons[103].explanation =
        "Sınıf şablonu, türü parametre olarak alan bir sınıf tarifidir. std::vector<int> ve "
        "std::vector<std::string> aynı şablondan üretilen iki ayrı sınıftır. Derleyici, her "
        "kullanılan tür için ayrı bir sınıf üretir (instantiation). Parametre tür olabileceği "
        "gibi bir sayı da olabilir: std::array<int, 5>. Şablonun gövdesi kullanıldığı yerde "
        "görünmek zorundadır; bu yüzden genellikle tamamı header dosyasına yazılır. Belirli bir "
        "tür için farklı davranış gerekiyorsa şablon özelleştirilir (specialization).";
    lessons[103].syntax =
        "template <typename T>\n"
        "class Ad { T uye; };\n"
        "\n"
        "template <typename T, int N>\n"
        "class Dizi { T veri[N]; };";
    lessons[103].exampleCode =
        "#include <iostream>\n"
        "#include <string>\n"
        "\n"
        "template <typename T>\n"
        "class Kutu {\n"
        "public:\n"
        "    explicit Kutu(T deger) : deger_(deger) {}\n"
        "    T al() const { return deger_; }\n"
        "\n"
        "private:\n"
        "    T deger_;\n"
        "};\n"
        "\n"
        "int main() {\n"
        "    Kutu<int> sayi(5);\n"
        "    Kutu<std::string> yazi(\"abc\");\n"
        "    std::cout << sayi.al() << yazi.al();\n"
        "    return 0;\n"
        "}";
    lessons[103].lineExplanations = {
        "template <typename T> : T, sınıf kullanılırken belirlenecek türdür.",
        "Kutu<int> ve Kutu<std::string> : birbirinden bağımsız iki sınıf üretilir.",
        "Çıktı \"5abc\" olur."};
    lessons[103].commonMistakes = {
        "Şablon üyelerini .cpp dosyasında tanımlamak genellikle \"unresolved external\" "
        "bağlayıcı hatası verir.",
        "Kutu<int> ile Kutu<double> farklı türlerdir; birbirine atanamaz."};

    // Topic 105: constexpr
    lessons[104].explanation =
        "constexpr bir değişkenin değeri derleme zamanında bilinir. constexpr bir fonksiyon ise "
        "argümanları sabitse derleme zamanında, değilse normal bir fonksiyon gibi çalışma "
        "zamanında çalışır. Derleme zamanı değerleri dizi boyutu, şablon argümanı, case etiketi "
        "ve static_assert içinde kullanılabilir. const yalnızca \"değiştirilemez\" der; değeri "
        "çalışma zamanında belirlenmiş olabilir. C++20'nin consteval'i ise fonksiyonun yalnızca "
        "derleme zamanında çalışmasını zorunlu kılar.";
    lessons[104].syntax =
        "constexpr int kBoyut = 10;\n"
        "constexpr int kare(int x) { return x * x; }\n"
        "static_assert(kare(4) == 16);";
    lessons[104].exampleCode =
        "#include <array>\n"
        "#include <iostream>\n"
        "\n"
        "constexpr int faktoriyel(int n) {\n"
        "    return n <= 1 ? 1 : n * faktoriyel(n - 1);\n"
        "}\n"
        "\n"
        "int main() {\n"
        "    static_assert(faktoriyel(5) == 120);\n"
        "    std::array<int, faktoriyel(3)> dizi{};\n"
        "    int n = 4;\n"
        "    std::cout << dizi.size() << \" \" << faktoriyel(n);\n"
        "    return 0;\n"
        "}";
    lessons[104].lineExplanations = {
        "static_assert(...) : koşul derleme sırasında denetlenir; yanlışsa program derlenmez.",
        "std::array<int, faktoriyel(3)> : fonksiyonun sonucu dizi boyutu olarak kullanılır.",
        "faktoriyel(n) : n değişken olduğundan aynı fonksiyon çalışma zamanında çalışır.",
        "Çıktı \"6 24\" olur."};
    lessons[104].commonMistakes = {
        "const ile constexpr aynı değildir: const int x = oku(); geçerlidir ama derleme zamanı "
        "sabiti değildir.",
        "constexpr fonksiyonun her çağrısı derleme zamanında çalışmaz; bunu garanti etmek için "
        "sonuç constexpr değişkene atanır."};

    // Topic 106: Structured bindings
    lessons[105].explanation =
        "Structured binding, bir pair, tuple, dizi veya yalnızca public üyeleri olan struct'ı "
        "tek satırda parçalara ayırıp her parçaya isim verir. auto [a, b] = deger; bir kopya "
        "oluşturur ve a ile b bu kopyanın parçalarına verilen isimlerdir. auto& yazılırsa "
        "parçalar asıl nesneye bağlanır ve değişiklik ona yansır. En çok map üzerinde gezerken "
        "ve birden fazla değer döndüren fonksiyonlarda işe yarar. İsim sayısı parça sayısına tam "
        "olarak eşit olmalıdır.";
    lessons[105].syntax =
        "auto [a, b] = cift;\n"
        "for (const auto& [anahtar, deger] : harita) { }";
    lessons[105].exampleCode =
        "#include <iostream>\n"
        "#include <map>\n"
        "#include <string>\n"
        "\n"
        "int main() {\n"
        "    std::map<std::string, int> notlar = {{\"Ada\", 90}, {\"Can\", 75}};\n"
        "    for (const auto& [isim, puan] : notlar) {\n"
        "        std::cout << isim << \"=\" << puan << \" \";\n"
        "    }\n"
        "    return 0;\n"
        "}";
    lessons[105].lineExplanations = {
        "const auto& [isim, puan] : map'in her elemanı bir pair'dir; first ve second yerine "
        "anlamlı isimler verilir.",
        "& sayesinde anahtar ve değer her turda kopyalanmaz.",
        "Çıktı \"Ada=90 Can=75 \" olur."};
    lessons[105].commonMistakes = {
        "auto [a, b] = p; kopyayla çalışır; p'yi değiştirmek için auto& [a, b] = p; yazılmalıdır.",
        "İsim sayısı eksik veya fazla olamaz; kullanılmayan parça için yine de bir isim verilir."};

    // Topic 107: std::optional
    lessons[106].explanation =
        "std::optional<T>, bir değerin olabileceğini ya da olmayabileceğini türün kendisiyle "
        "anlatır. \"Bulunamadı\" için -1 veya boş metin gibi sihirli değerler kullanmaya gerek "
        "bırakmaz. Boş hâli std::nullopt ile gösterilir. Değere * veya value() ile erişilir: "
        "value() boşsa std::bad_optional_access fırlatır, * ise denetim yapmaz ve boşken "
        "kullanılması tanımsız davranıştır. value_or(x), değer yoksa x döndürür. optional değeri "
        "kendi içinde tutar; heap'te yer ayırmaz.";
    lessons[106].syntax =
        "std::optional<int> bul();\n"
        "if (auto s = bul()) { kullan(*s); }\n"
        "int x = bul().value_or(0);";
    lessons[106].exampleCode =
        "#include <iostream>\n"
        "#include <optional>\n"
        "#include <vector>\n"
        "\n"
        "std::optional<int> ilkCift(const std::vector<int>& v) {\n"
        "    for (int x : v) {\n"
        "        if (x % 2 == 0) return x;\n"
        "    }\n"
        "    return std::nullopt;\n"
        "}\n"
        "\n"
        "int main() {\n"
        "    if (auto s = ilkCift({3, 8, 5})) std::cout << *s << \" \";\n"
        "    std::cout << ilkCift({1, 3}).value_or(-1);\n"
        "    return 0;\n"
        "}";
    lessons[106].lineExplanations = {
        "return x; : int, kendiliğinden dolu bir optional'a dönüşür.",
        "return std::nullopt; : \"değer yok\" anlamına gelir.",
        "if (auto s = ...) : optional, doluysa true sayılır; *s içindeki değeri verir.",
        "Çıktı \"8 -1\" olur."};
    lessons[106].commonMistakes = {
        "Boş optional'ı * ile okumak hata fırlatmaz, tanımsız davranıştır.",
        "optional<bool> için if (o) değeri değil, doluluğu denetler; değer için *o gerekir."};

    // Topic 108: std::variant
    lessons[107].explanation =
        "std::variant<A, B, C>, listedeki türlerden tam olarak birini tutan tür güvenli bir "
        "union'dır. Hangi türün tutulduğunu kendisi bilir. std::get<T>(v) o anda T tutulmuyorsa "
        "std::bad_variant_access fırlatır; std::get_if<T>(&v) ise nullptr döndürür. index() "
        "etkin türün sırasını verir. Bütün olasılıkları ele almanın en güvenli yolu "
        "std::visit'tir: bir tür unutulursa kod derlenmez. Varsayılan kurulan variant, listedeki "
        "ilk türün varsayılan değerini tutar.";
    lessons[107].syntax =
        "std::variant<int, std::string> v = 5;\n"
        "std::visit([](const auto& x) { std::cout << x; }, v);";
    lessons[107].exampleCode =
        "#include <iostream>\n"
        "#include <string>\n"
        "#include <variant>\n"
        "\n"
        "int main() {\n"
        "    std::variant<int, std::string> v = 42;\n"
        "    std::cout << v.index() << \" \";\n"
        "    v = std::string(\"metin\");\n"
        "    if (std::holds_alternative<std::string>(v)) {\n"
        "        std::cout << std::get<std::string>(v) << \" \";\n"
        "    }\n"
        "    std::visit([](const auto& x) { std::cout << x; }, v);\n"
        "    return 0;\n"
        "}";
    lessons[107].lineExplanations = {
        "v = 42 : etkin tür int'tir, index() 0 döner.",
        "v = std::string(...) : etkin tür değişir, eski int yok edilir.",
        "std::visit(...) : lambda, o anda tutulan türle çağrılır.",
        "Çıktı \"0 metin metin\" olur."};
    lessons[107].commonMistakes = {
        "Tutulmayan türü std::get ile istemek std::bad_variant_access fırlatır; önce "
        "holds_alternative veya get_if kullan.",
        "union'dan farklı olarak variant, içindeki nesnenin destructor'ını kendisi çağırır."};

    // Topic 109: std::string_view
    lessons[108].explanation =
        "std::string_view, var olan bir karakter dizisine bakan hafif bir görünümdür: bir "
        "pointer ve bir uzunluk. Metni kopyalamaz ve ona sahip değildir. Yalnızca okuyacağın "
        "metin parametreleri için idealdir; hem std::string hem \"...\" sabiti hiçbir kopya "
        "olmadan geçirilebilir. substr() da yeni bir metin değil, yeni bir görünüm döndürür. "
        "Sahip olmadığı için baktığı metin yok olursa görünüm geçersiz kalır (dangling). Ayrıca "
        "sonunda '\\0' olmak zorunda değildir; C fonksiyonlarına doğrudan verilmemelidir.";
    lessons[108].syntax =
        "void yaz(std::string_view metin);\n"
        "std::string_view parca = metin.substr(0, 3);";
    lessons[108].exampleCode =
        "#include <iostream>\n"
        "#include <string>\n"
        "#include <string_view>\n"
        "\n"
        "std::string_view ilkKelime(std::string_view metin) {\n"
        "    return metin.substr(0, metin.find(' '));\n"
        "}\n"
        "\n"
        "int main() {\n"
        "    std::string cumle = \"merhaba dunya\";\n"
        "    std::cout << ilkKelime(cumle) << \" \" << ilkKelime(\"tek\");\n"
        "    return 0;\n"
        "}";
    lessons[108].lineExplanations = {
        "std::string_view metin : hem std::string hem \"...\" kabul eder, kopya yapılmaz.",
        "metin.substr(0, ...) : aynı belleğe bakan daha kısa bir görünüm döndürür.",
        "find bulamazsa npos döner; substr bunu \"sona kadar\" olarak yorumlar.",
        "Çıktı \"merhaba tek\" olur."};
    lessons[108].commonMistakes = {
        "Yerel bir std::string'e bakan string_view döndürmek dangling görünüm üretir.",
        "string_view'ı sınıf üyesi olarak saklarken metnin daha uzun yaşadığından emin "
        "olunmalıdır; şüphede std::string sakla."};

    // Topic 110: std::chrono
    lessons[109].explanation =
        "std::chrono, zamanı tür güvenli biçimde ele alır. Üç temel kavram vardır: süre "
        "(duration), zaman noktası (time_point) ve saat (clock). Süreler birimleriyle birlikte "
        "taşınır: 2 saniye + 500 milisaniye doğru hesaplanır. Bilgi kaybetmeyen dönüşümler "
        "kendiliğinden yapılır; kayıplı olanlar için duration_cast gerekir. Geçen süreyi ölçmek "
        "için steady_clock kullanılır, çünkü geriye gitmez. system_clock ise takvim zamanı "
        "içindir ve kullanıcı saati değiştirince sıçrayabilir.";
    lessons[109].syntax =
        "using namespace std::chrono_literals;\n"
        "auto t0 = std::chrono::steady_clock::now();\n"
        "auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(\n"
        "    std::chrono::steady_clock::now() - t0);";
    lessons[109].exampleCode =
        "#include <chrono>\n"
        "#include <iostream>\n"
        "\n"
        "int main() {\n"
        "    using namespace std::chrono_literals;\n"
        "    const auto sure = 1min + 30s;\n"
        "    std::cout << sure.count() << \" \";\n"
        "    const std::chrono::milliseconds ms = 2s;\n"
        "    std::cout << ms.count() << \" \";\n"
        "    const auto dakika = std::chrono::duration_cast<std::chrono::minutes>(sure);\n"
        "    std::cout << dakika.count();\n"
        "    return 0;\n"
        "}";
    lessons[109].lineExplanations = {
        "1min + 30s : sonuç, daha ince birim olan saniye cinsindendir (90).",
        "milliseconds ms = 2s; : kayıpsız olduğu için kendiliğinden dönüşür (2000).",
        "duration_cast<minutes> : 90 saniye, aşağı kırpılarak 1 dakika olur.",
        "Çıktı \"90 2000 1\" olur."};
    lessons[109].commonMistakes = {
        "Süre ölçümünde system_clock kullanmak, saat ayarlanınca eksi süre ölçmeye yol açabilir.",
        "duration_cast yuvarlamaz, sıfıra doğru kırpar; yuvarlama için std::chrono::round "
        "kullanılır."};
}
