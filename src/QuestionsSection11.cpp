#include "QuestionContent.h"

#include "Question.h"

void appendSection11Questions(std::vector<Question>& questions) {
    // Topic 101: Move semantics
    questions.push_back(Question{
        .id = 2909, .topicId = 101,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Easy,
        .prompt =
            "std::vector<int> a = {1, 2, 3};\n"
            "std::vector<int> b = std::move(a);\n"
            "std::cout << b.size() << a.size();\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"30"},
        .explanation =
            "Taşıma kurucusu bloğu b'ye devreder; vector için kaynağın boş kalması garantidir. b "
            "3, a 0 elemanlıdır.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 2910, .topicId = 101,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Easy,
        .prompt = "std::move(x) ifadesi tam olarak ne yapar?",
        .options = {
            "x'i rvalue referansına dönüştürür, kendisi hiçbir şey taşımaz",
            "x'in belleğini serbest bırakır",
            "x'in bir kopyasını oluşturur",
            "x'i heap'e taşır"},
        .acceptedAnswers = {"a"},
        .explanation =
            "std::move yalnızca bir tür dönüşümüdür; taşımayı, seçilen kurucu veya atama "
            "operatörü yapar.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 2911, .topicId = 101,
        .type = QuestionType::TrueFalse, .difficulty = Difficulty::Easy,
        .prompt = "std::move çağrısı tek başına çalışma zamanında veri taşır.",
        .acceptedAnswers = {"2"},
        .explanation =
            "std::move yalnızca static_cast<T&&> yapar; veriyi taşıyan, move constructor veya "
            "move assignment'tır.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 2912, .topicId = 101,
        .type = QuestionType::FillBlank, .difficulty = Difficulty::Easy,
        .prompt =
            "Bir nesneyi rvalue referansına çeviren standart fonksiyon std::_____ fonksiyonudur.",
        .acceptedAnswers = {"move", "std::move"},
        .explanation = "std::move, <utility> başlığındadır.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 2913, .topicId = 101,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Medium,
        .prompt =
            "void f(const std::string&) { std::cout << \"kopya\"; }\n"
            "void f(std::string&&) { std::cout << \"tasi\"; }\n"
            "int main() {\n"
            "    std::string s = \"x\";\n"
            "    f(s);\n"
            "    f(std::move(s));\n"
            "}\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"kopyatasi"},
        .explanation =
            "s isimli bir nesne olduğundan lvalue'dur ve const& sürümü seçilir. std::move(s) "
            "rvalue'dur, && sürümü çalışır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 2914, .topicId = 101,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Medium,
        .prompt =
            "void f(int&) { std::cout << \"L\"; }\n"
            "void f(int&&) { std::cout << \"R\"; }\n"
            "int main() {\n"
            "    int x = 1;\n"
            "    f(x);\n"
            "    f(5);\n"
            "    f(x + 1);\n"
            "}\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"LRR"},
        .explanation =
            "x bir lvalue'dur. 5 ve x + 1 ise adı olmayan geçici değerlerdir, yani rvalue'dur.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 2915, .topicId = 101,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Medium,
        .prompt =
            "std::string s = \"merhaba\";\n"
            "std::string t = std::move(s);\n"
            "\n"
            "Bu satırlardan sonra s hakkında hangisi doğrudur?",
        .options = {
            "s artık yok edilmiştir, kullanmak derleme hatasıdır",
            "Geçerli ama içeriği belirsizdir; yeni değer atanabilir",
            "s kesinlikle hâlâ \"merhaba\" değerini taşır",
            "s otomatik olarak nullptr olur"},
        .acceptedAnswers = {"b"},
        .explanation =
            "Standart, taşınan kütüphane nesnelerinin geçerli ama belirsiz durumda kalacağını "
            "söyler. Güvenli kullanım, yeni değer atamak veya clear() çağırmaktır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 2916, .topicId = 101,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Medium,
        .prompt =
            "std::unique_ptr<int> a = std::make_unique<int>(5);\n"
            "std::unique_ptr<int> b = a;\n"
            "\n"
            "Bu kod neden derlenmez?",
        .options = {
            "make_unique int ile kullanılamaz",
            "b için new kullanılmalıdır",
            "unique_ptr kopyalanamaz; std::move(a) gerekir",
            "a const olmadığı için"},
        .acceptedAnswers = {"c"},
        .explanation =
            "unique_ptr tek sahiplidir ve kopya kurucusu silinmiştir. Sahiplik ancak std::move "
            "ile devredilir.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 2917, .topicId = 101,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Medium,
        .prompt = "int&& r = 5; satırında r nedir?",
        .options = {
            "Pointer'a pointer",
            "İki kez referans alınmış lvalue",
            "Derleme hatası",
            "Geçici değere bağlanan rvalue referansı"},
        .acceptedAnswers = {"d"},
        .explanation = "&& tür bildiriminde rvalue referansıdır ve geçici nesnelere bağlanabilir.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 2918, .topicId = 101,
        .type = QuestionType::Scenario, .difficulty = Difficulty::Medium,
        .prompt =
            "Büyük bir std::vector'ü bir sınıfın üyesine aktaracaksın ve yerel değişkene bir "
            "daha ihtiyacın yok. En uygun yol hangisi?",
        .options = {
            "veri_ = std::move(yerel);",
            "veri_ = yerel;",
            "Elemanları for döngüsüyle tek tek kopyalamak",
            "veri_ = &yerel;"},
        .acceptedAnswers = {"a"},
        .explanation =
            "Kaynağa bir daha ihtiyaç yoksa taşıma, elemanları kopyalamadan bellek bloğunu "
            "devreder.",
        .baseXp = 25,
    });
    questions.push_back(Question{
        .id = 2919, .topicId = 101,
        .type = QuestionType::Scenario, .difficulty = Difficulty::Medium,
        .prompt =
            "Bir unique_ptr'yi fabrika fonksiyonundan alıp bir vector'e koyman gerekiyor. "
            "Hangisi derlenir?",
        .options = {
            "v.push_back(p);",
            "v.push_back(std::move(p));",
            "v.push_back(*p);",
            "v.push_back(&p);"},
        .acceptedAnswers = {"b"},
        .explanation =
            "unique_ptr kopyalanamadığından sahiplik std::move ile vector'e devredilmelidir.",
        .baseXp = 25,
    });
    questions.push_back(Question{
        .id = 2920, .topicId = 101,
        .type = QuestionType::TrueFalse, .difficulty = Difficulty::Medium,
        .prompt = "Taşınmış bir std::vector'e yeniden değer atamak güvenlidir.",
        .acceptedAnswers = {"1"},
        .explanation =
            "Taşınan nesne geçerli bir durumda kalır; atama, clear() ve yok etme her zaman "
            "güvenlidir.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 2921, .topicId = 101,
        .type = QuestionType::TrueFalse, .difficulty = Difficulty::Medium,
        .prompt =
            "int gibi temel türlerde std::move kullanmak kopyalamaya göre performans kazandırır.",
        .acceptedAnswers = {"2"},
        .explanation =
            "Temel türlerde devredilecek bir kaynak yoktur; taşıma ile kopya aynı işlemdir.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 2922, .topicId = 101,
        .type = QuestionType::FillBlank, .difficulty = Difficulty::Medium,
        .prompt =
            "Bir sınıfın Tur(Tur&&) imzalı kurucusuna _____ constructor denir (İngilizce tek "
            "kelime).",
        .acceptedAnswers = {"move"},
        .explanation = "Rvalue referansı alan kurucu, kaynağı devralan move constructor'dır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 2923, .topicId = 101,
        .type = QuestionType::CompleteLine, .difficulty = Difficulty::Medium,
        .prompt =
            "std::unique_ptr<int> a = std::make_unique<int>(9);\n"
            "std::unique_ptr<int> b = _____;\n"
            "std::cout << *b;\n"
            "\n"
            "Sahipliği a'dan b'ye devretmek için boşluğa ne yazılmalı?",
        .acceptedAnswers = {"std::move(a)"},
        .explanation = "unique_ptr yalnızca taşınabilir.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 2924, .topicId = 101,
        .type = QuestionType::CompleteLine, .difficulty = Difficulty::Medium,
        .prompt =
            "void al(_____ metin) { std::cout << metin; }\n"
            "int main() {\n"
            "    al(std::string(\"gecici\"));\n"
            "}\n"
            "\n"
            "Fonksiyonun yalnızca rvalue std::string kabul etmesi için parametre türü ne olmalı?",
        .acceptedAnswers = {"std::string&&", "std::string &&"},
        .explanation = "T&& (şablon olmayan bir türle) yalnızca rvalue'lara bağlanır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 2925, .topicId = 101,
        .type = QuestionType::FindError, .difficulty = Difficulty::Medium,
        .prompt =
            "1: #include <string>\n"
            "2: #include <utility>\n"
            "3: void al(std::string&& s) {}\n"
            "4: int main() {\n"
            "5:     std::string ad = \"Ada\";\n"
            "6:     al(std::move(ad));\n"
            "7:     al(ad);\n"
            "8: }\n"
            "\n"
            "Hata kaçıncı satırda? (yalnızca satır numarasını yazın)",
        .acceptedAnswers = {"7"},
        .explanation = "ad bir lvalue'dur ve std::string&& parametresine bağlanamaz.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 2926, .topicId = 101,
        .type = QuestionType::FindError, .difficulty = Difficulty::Medium,
        .prompt =
            "1: #include <memory>\n"
            "2: int main() {\n"
            "3:     auto p = std::make_unique<int>(1);\n"
            "4:     auto q = std::move(p);\n"
            "5:     auto r = q;\n"
            "6:     return 0;\n"
            "7: }\n"
            "\n"
            "Hata kaçıncı satırda? (yalnızca satır numarasını yazın)",
        .acceptedAnswers = {"5"},
        .explanation = "unique_ptr'nin kopya kurucusu silinmiştir; r = std::move(q) yazılmalıdır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 2927, .topicId = 101,
        .type = QuestionType::FixCode, .difficulty = Difficulty::Medium,
        .prompt =
            "Aşağıdaki kodu düzeltin:\n"
            "\n"
            "int x = 10;\n"
            "int&& r = x;\n"
            "std::cout << r;\n"
            "\n"
            "Rvalue referansı bir lvalue'ya bağlanamaz. Satırı std::move kullanarak düzelt. Düzeltilmiş satırı yazın.",
        .acceptedAnswers = {"int&& r = std::move(x);"},
        .explanation = "std::move(x), x'i rvalue'ya çevirir ve bağlama geçerli olur.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 2928, .topicId = 101,
        .type = QuestionType::OrderCode, .difficulty = Difficulty::Medium,
        .prompt =
            "Çıktısı \"kaynakyeni\" olacak şekilde satırları sırala. (numaraları boşlukla "
            "ayırarak yazın)",
        .options = {
            "std::string b = std::move(a);",
            "std::string a = \"kaynak\";",
            "std::cout << b << a;",
            "a = \"yeni\";"},
        .acceptedAnswers = {"2 1 4 3"},
        .explanation =
            "Önce kaynak oluşturulur, taşınır, ardından taşınmış nesneye güvenle yeni değer "
            "atanır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 2929, .topicId = 101,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Hard,
        .prompt =
            "struct K {\n"
            "    K() = default;\n"
            "    K(const K&) { std::cout << \"K\"; }\n"
            "    K(K&&) noexcept { std::cout << \"M\"; }\n"
            "};\n"
            "int main() {\n"
            "    K a;\n"
            "    K b = a;\n"
            "    K c = std::move(b);\n"
            "}\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"KM"},
        .explanation = "K b = a; kopya kurucusunu, K c = std::move(b); taşıma kurucusunu çağırır.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 2930, .topicId = 101,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Hard,
        .prompt =
            "void f(int&) { std::cout << \"L\"; }\n"
            "void f(int&&) { std::cout << \"R\"; }\n"
            "void g(int&& r) { f(r); f(std::move(r)); }\n"
            "int main() {\n"
            "    g(7);\n"
            "}\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"LR"},
        .explanation =
            "r'nin türü int&& olsa da bir adı vardır, bu yüzden ifade olarak lvalue'dur. Yeniden "
            "rvalue yapmak için std::move gerekir.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 2931, .topicId = 101,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Hard,
        .prompt =
            "struct K {\n"
            "    K() = default;\n"
            "    K(const K&) { std::cout << \"K\"; }\n"
            "    K(K&&) noexcept { std::cout << \"M\"; }\n"
            "};\n"
            "int main() {\n"
            "    const K a;\n"
            "    K b = std::move(a);\n"
            "}\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"K"},
        .explanation =
            "a const olduğu için std::move(a) const K&& üretir. Taşıma kurucusu const olmayan "
            "K&& ister; geriye kopya kurucusu kalır.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 2932, .topicId = 101,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Hard,
        .prompt =
            "std::vector<std::string> v;\n"
            "std::string s = \"uzun bir metin\";\n"
            "v.push_back(std::move(s));\n"
            "\n"
            "std::move burada ne kazandırır?",
        .options = {
            "vector'ün kapasitesi artmaz",
            "s'nin ömrü uzar",
            "Metnin karakterleri kopyalanmak yerine vector'deki elemana devredilir",
            "push_back hiç eleman oluşturmaz"},
        .acceptedAnswers = {"c"},
        .explanation =
            "push_back'in rvalue sürümü seçilir ve yeni eleman s'nin belleğini devralır.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 2933, .topicId = 101,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Hard,
        .prompt =
            "std::string olustur() {\n"
            "    std::string sonuc = \"veri\";\n"
            "    return std::move(sonuc);\n"
            "}\n"
            "int main() { std::cout << olustur(); }\n"
            "\n"
            "return satırındaki std::move için hangisi doğrudur?",
        .options = {
            "Zorunludur, yoksa kopya yapılır",
            "Tanımsız davranıştır",
            "Derleme hatasıdır",
            "Gereksizdir ve NRVO'yu engelleyebilir"},
        .acceptedAnswers = {"d"},
        .explanation =
            "Yerel değişken döndürülürken derleyici nesneyi doğrudan hedefte kurabilir ya da "
            "kendiliğinden taşır. std::move bu eniyilemeyi bozar.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 2934, .topicId = 101,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Hard,
        .prompt =
            "std::vector büyürken elemanlarını taşıyabilmek için move constructor'dan ne bekler?",
        .options = {
            "noexcept olmasını, yoksa kopyalamayı seçer",
            "virtual olmasını",
            "explicit olmasını",
            "private olmasını"},
        .acceptedAnswers = {"a"},
        .explanation =
            "Taşıma yarıda istisna fırlatırsa eski durum geri getirilemez. Bu yüzden vector, "
            "noexcept olmayan taşıma yerine kopyalamayı tercih eder.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 2935, .topicId = 101,
        .type = QuestionType::Scenario, .difficulty = Difficulty::Hard,
        .prompt =
            "Bir fonksiyona geçtiğin std::string'i std::move ile verdin, ama sonraki satırda "
            "aynı değişkeni log'a yazıyorsun ve bazen boş çıkıyor. Neden?",
        .options = {
            "Log kütüphanesi bozuktur",
            "Taşınan nesnenin içeriği belirsizdir; log satırı taşımadan önce olmalı",
            "std::string değer olarak yazdırılamaz",
            "std::move değişkeni const yapar"},
        .acceptedAnswers = {"b"},
        .explanation =
            "Taşınmış nesnenin eski değerine güvenilemez. Değer gerekiyorsa önce kullanılmalı ya "
            "da kopya verilmeli.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 2936, .topicId = 101,
        .type = QuestionType::TrueFalse, .difficulty = Difficulty::Hard,
        .prompt =
            "Adı olan bir rvalue referansı değişkeni, ifade içinde kullanıldığında lvalue'dur.",
        .acceptedAnswers = {"1"},
        .explanation =
            "Bir ifadenin değer kategorisini türü değil, adlandırılmış olup olmadığı belirler.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 2937, .topicId = 101,
        .type = QuestionType::FillBlank, .difficulty = Difficulty::Hard,
        .prompt =
            "std::vector'ün yeniden yer ayırırken taşımayı seçmesi için move constructor _____ "
            "olarak işaretlenmelidir (anahtar kelime).",
        .acceptedAnswers = {"noexcept"},
        .explanation = "noexcept olmayan taşımada vector güçlü istisna garantisi için kopyalar.",
        .baseXp = 30,
    });
    // Topic 102: Rule of five
    questions.push_back(Question{
        .id = 2938, .topicId = 102,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Easy,
        .prompt = "Rule of five'ın beşlisi hangisidir?",
        .options = {
            "Constructor, destructor, getter, setter, operator==",
            "new, delete, malloc, free, realloc",
            "Destructor, copy/move constructor, copy/move assignment",
            "public, private, protected, friend, virtual"},
        .acceptedAnswers = {"c"},
        .explanation = "Kaynağın ömrünü belirleyen beş özel üye birlikte ele alınır.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 2939, .topicId = 102,
        .type = QuestionType::TrueFalse, .difficulty = Difficulty::Easy,
        .prompt =
            "Bir üye fonksiyonu = delete ile işaretlemek, onu çağıran kodun derlenmesini "
            "engeller.",
        .acceptedAnswers = {"1"},
        .explanation =
            "Silinmiş fonksiyon aşırı yük çözümüne girer ama seçilirse derleme hatası verir.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 2940, .topicId = 102,
        .type = QuestionType::FillBlank, .difficulty = Difficulty::Easy,
        .prompt = "Kopya kurucusunu yasaklamak için imzanın sonuna = _____ yazılır.",
        .acceptedAnswers = {"delete"},
        .explanation = "= delete, C++11 ile gelen açık yasaklama sözdizimidir.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 2941, .topicId = 102,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Medium,
        .prompt =
            "struct A {\n"
            "    A() { std::cout << \"C\"; }\n"
            "    ~A() { std::cout << \"D\"; }\n"
            "};\n"
            "int main() {\n"
            "    A x;\n"
            "    { A y; }\n"
            "}\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"CCDD"},
        .explanation = "x ve y kurulur (CC). y iç kapsam bitince, x main bitince yok edilir (DD).",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 2942, .topicId = 102,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Medium,
        .prompt =
            "struct A {\n"
            "    A() = default;\n"
            "    A(const A&) { std::cout << \"k\"; }\n"
            "    A& operator=(const A&) { std::cout << \"a\"; return *this; }\n"
            "};\n"
            "int main() {\n"
            "    A x;\n"
            "    A y = x;\n"
            "    y = x;\n"
            "}\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"ka"},
        .explanation =
            "A y = x; yeni nesne kurduğu için copy constructor'dır. y = x; var olan nesneye "
            "atamadır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 2943, .topicId = 102,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Medium,
        .prompt =
            "struct A {\n"
            "    std::vector<int> v = {1, 2};\n"
            "};\n"
            "int main() {\n"
            "    A x;\n"
            "    A y = x;\n"
            "    y.v.push_back(3);\n"
            "    std::cout << x.v.size() << y.v.size();\n"
            "}\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"23"},
        .explanation =
            "vector derin kopyalanır. Hiçbir özel üye yazmadan doğru davranış elde edilir: rule "
            "of zero.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 2944, .topicId = 102,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Medium,
        .prompt =
            "class Dosya {\n"
            "public:\n"
            "    Dosya() = default;\n"
            "    Dosya(const Dosya&) = delete;\n"
            "};\n"
            "int main() {\n"
            "    Dosya a;\n"
            "    Dosya b = a;\n"
            "}\n"
            "\n"
            "Ne olur?",
        .options = {
            "b boş bir Dosya olur",
            "Çalışır, a ve b aynı nesneyi paylaşır",
            "Çalışma zamanı hatası oluşur",
            "Derlenmez, çünkü kopya kurucusu silinmiştir"},
        .acceptedAnswers = {"d"},
        .explanation = "= delete, çağrıyı derleme zamanında yasaklar.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 2945, .topicId = 102,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Medium,
        .prompt = "Rule of zero ne önerir?",
        .options = {
            "Kaynak yönetimini hazır türlere bırakıp özel üye yazmamayı",
            "Hiç sınıf yazmamayı",
            "Bütün üyeleri sıfırla ilklendirmeyi",
            "Destructor'ı her zaman boş yazmayı"},
        .acceptedAnswers = {"a"},
        .explanation =
            "unique_ptr, vector, string gibi üyeler doğru kopya ve taşıma davranışını kendileri "
            "sağlar.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 2946, .topicId = 102,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Medium,
        .prompt = "T(const T&) = default; ne anlama gelir?",
        .options = {
            "Kopyalama yasaklansın",
            "Derleyici varsayılan kopya kurucusunu üretsin",
            "Kopya kurucusu sanal olsun",
            "Parametresiz kurucu üretilsin"},
        .acceptedAnswers = {"b"},
        .explanation = "= default, üretimi açıkça ister ve niyeti belgeler; = delete ise yasaklar.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 2947, .topicId = 102,
        .type = QuestionType::Scenario, .difficulty = Difficulty::Medium,
        .prompt =
            "Sınıfında yalnızca std::string ve std::vector üyeleri var. Hangi özel üyeleri "
            "yazmalısın?",
        .options = {
            "Yalnızca destructor'ı",
            "Beşini de",
            "Hiçbirini",
            "Yalnızca kopya kurucusunu"},
        .acceptedAnswers = {"c"},
        .explanation =
            "Üyeler kendi kopya, taşıma ve temizliklerini doğru yapar; ekstra kod yalnızca hata "
            "riski ekler.",
        .baseXp = 25,
    });
    questions.push_back(Question{
        .id = 2948, .topicId = 102,
        .type = QuestionType::TrueFalse, .difficulty = Difficulty::Medium,
        .prompt = "Destructor yazan bir sınıf için derleyici taşıma kurucusu üretmez.",
        .acceptedAnswers = {"1"},
        .explanation =
            "Elle bildirilen destructor, örtük taşıma üyelerini kaldırır; taşıma istekleri "
            "kopyaya düşer.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 2949, .topicId = 102,
        .type = QuestionType::TrueFalse, .difficulty = Difficulty::Medium,
        .prompt =
            "Move constructor'da kaynak nesnenin pointer'ını nullptr yapmak yalnızca bir stil "
            "tercihidir.",
        .acceptedAnswers = {"2"},
        .explanation =
            "Yapılmazsa kaynağın destructor'ı devredilen belleği siler ve double delete oluşur.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 2950, .topicId = 102,
        .type = QuestionType::FillBlank, .difficulty = Difficulty::Medium,
        .prompt =
            "Yalnızca pointer'ın adresini kopyalayan, gösterdiği veriyi kopyalamayan kopyaya "
            "_____ kopya denir (Türkçe tek kelime).",
        .acceptedAnswers = {"sığ", "sig"},
        .explanation =
            "Sığ kopyada iki nesne aynı belleği gösterir; derin kopya ise yeni bellek ayırır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 2951, .topicId = 102,
        .type = QuestionType::FillBlank, .difficulty = Difficulty::Medium,
        .prompt =
            "Hiçbir özel üye yazmayıp kaynakları hazır türlere bırakma ilkesine rule of _____ "
            "denir (İngilizce).",
        .acceptedAnswers = {"zero"},
        .explanation = "Rule of zero, modern C++'ta varsayılan tercihtir.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 2952, .topicId = 102,
        .type = QuestionType::CompleteLine, .difficulty = Difficulty::Medium,
        .prompt =
            "struct Tekil {\n"
            "    Tekil() = default;\n"
            "    Tekil(const Tekil&) = _____;\n"
            "};\n"
            "int main() { std::cout << std::is_copy_constructible_v<Tekil>; }\n"
            "\n"
            "Çıktının 0 olması için boşluğa ne yazılmalı?",
        .acceptedAnswers = {"delete"},
        .explanation = "Silinen kopya kurucusu türü kopyalanamaz yapar.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 2953, .topicId = 102,
        .type = QuestionType::FindError, .difficulty = Difficulty::Medium,
        .prompt =
            "1: struct Baglanti {\n"
            "2:     Baglanti() = default;\n"
            "3:     Baglanti(const Baglanti&) = delete;\n"
            "4:     Baglanti(Baglanti&&) = default;\n"
            "5: };\n"
            "6: void kullan(Baglanti b) {}\n"
            "7: int main() {\n"
            "8:     Baglanti x;\n"
            "9:     kullan(x);\n"
            "10: }\n"
            "\n"
            "Hata kaçıncı satırda? (yalnızca satır numarasını yazın)",
        .acceptedAnswers = {"9"},
        .explanation =
            "Değerle geçirmek kopya ister, kopya ise silinmiştir. kullan(std::move(x)) derlenir.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 2954, .topicId = 102,
        .type = QuestionType::FixCode, .difficulty = Difficulty::Medium,
        .prompt =
            "Aşağıdaki kodu düzeltin:\n"
            "\n"
            "struct A {\n"
            "    A() = default;\n"
            "    A(A&&) noexcept = default;\n"
            "};\n"
            "int main() {\n"
            "    A x;\n"
            "    A y = x;\n"
            "}\n"
            "\n"
            "Taşıma kurucusu bildirilince kopya kurucusu silinir. Satırı taşıma yapacak şekilde düzelt. Düzeltilmiş satırı yazın.",
        .acceptedAnswers = {"A y = std::move(x);"},
        .explanation = "std::move(x) rvalue üretir ve taşıma kurucusu seçilir.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 2955, .topicId = 102,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Hard,
        .prompt =
            "struct A {\n"
            "    A() = default;\n"
            "    A(A&&) noexcept { std::cout << \"M\"; }\n"
            "    A& operator=(A&&) noexcept { std::cout << \"m\"; return *this; }\n"
            "};\n"
            "int main() {\n"
            "    A x;\n"
            "    A y = std::move(x);\n"
            "    x = A();\n"
            "}\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"Mm"},
        .explanation =
            "İlk satır taşıma kurucusunu, var olan x'e geçici nesne atamak ise taşıma atamasını "
            "çağırır.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 2956, .topicId = 102,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Hard,
        .prompt =
            "int* p = new int(4);\n"
            "int* q = std::exchange(p, nullptr);\n"
            "std::cout << *q << (p == nullptr);\n"
            "delete q;\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"41"},
        .explanation =
            "std::exchange eski değeri döndürür ve p'ye nullptr yazar. Karşılaştırma true, yani "
            "1 basar.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 2957, .topicId = 102,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Hard,
        .prompt =
            "struct A {\n"
            "    ~A() {}\n"
            "};\n"
            "int main() {\n"
            "    std::cout << std::is_copy_constructible_v<A>\n"
            "              << std::is_trivially_destructible_v<A>;\n"
            "}\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"10"},
        .explanation =
            "Destructor yazılsa da kopya kurucusu hâlâ üretilir (1); ama gövdesi boş bile olsa "
            "elle yazılmış destructor trivial değildir (0).",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 2958, .topicId = 102,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Hard,
        .prompt =
            "class Kutu {\n"
            "    int* p;\n"
            "public:\n"
            "    Kutu() : p(new int(1)) {}\n"
            "    ~Kutu() { delete p; }\n"
            "};\n"
            "int main() {\n"
            "    Kutu a;\n"
            "    Kutu b = a;\n"
            "}\n"
            "\n"
            "Bu programdaki sorun nedir?",
        .options = {
            "Kutu kopyalanamadığı için derlenmez",
            "Bellek hiç silinmez",
            "p private olduğu için destructor erişemez",
            "a ve b aynı belleği gösterir, iki kez delete edilir"},
        .acceptedAnswers = {"d"},
        .explanation =
            "Üretilen kopya kurucusu yalnızca adresi kopyalar. İki destructor aynı adresi siler; "
            "bu tanımsız davranıştır.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 2959, .topicId = 102,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Hard,
        .prompt =
            "struct A {\n"
            "    A() = default;\n"
            "    A(const A&) { std::cout << \"k\"; }\n"
            "};\n"
            "int main() {\n"
            "    A x;\n"
            "    A y = std::move(x);\n"
            "}\n"
            "\n"
            "Çıktı nedir ve neden?",
        .options = {
            "k, çünkü kopya kurucusu yazılınca taşıma kurucusu üretilmez",
            "Boş, çünkü üretilen taşıma kurucusu çalışır",
            "Derleme hatası, çünkü taşıma kurucusu yok",
            "kk, çünkü std::move ayrıca kopyalar"},
        .acceptedAnswers = {"a"},
        .explanation =
            "Kopya kurucusu bildirildiğinde derleyici taşıma kurucusunu üretmez; const A& "
            "rvalue'yu da kabul eder.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 2960, .topicId = 102,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Hard,
        .prompt =
            "T& operator=(const T& d) {\n"
            "    delete p_;\n"
            "    p_ = new int(*d.p_);\n"
            "    return *this;\n"
            "}\n"
            "\n"
            "a = a; yazılırsa bu atama operatöründe ne ters gider?",
        .options = {
            "Sonsuz özyineleme olur",
            "Silinen bellekten okunur",
            "return *this geçersiz olur",
            "Sorun yoktur"},
        .acceptedAnswers = {"b"},
        .explanation =
            "Kendine atamada d.p_ ile p_ aynıdır; önce silinip sonra okunur. Çözüm, this != &d "
            "kontrolü veya copy-and-swap'tir.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 2961, .topicId = 102,
        .type = QuestionType::Scenario, .difficulty = Difficulty::Hard,
        .prompt =
            "Ağ bağlantısını temsil eden bir sınıf yazıyorsun. Aynı bağlantının iki nesnede "
            "olması anlamsız, ama nesneyi fonksiyondan döndürebilmek istiyorsun. Ne yaparsın?",
        .options = {
            "İkisini de silerim",
            "İkisini de üretilen hâliyle bırakırım",
            "Kopyayı = delete yapar, taşımayı yazarım",
            "Yalnızca destructor yazarım"},
        .acceptedAnswers = {"c"},
        .explanation =
            "Taşınabilir ama kopyalanamaz türler tek sahipli kaynaklar için standart çözümdür "
            "(unique_ptr, thread gibi).",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 2962, .topicId = 102,
        .type = QuestionType::Scenario, .difficulty = Difficulty::Hard,
        .prompt =
            "Program çıkışta \"double free\" hatası veriyor. Sınıfında new ile ayrılan bir üye "
            "ve onu silen bir destructor var. İlk neye bakarsın?",
        .options = {
            "main'in return değerine",
            "Header dosyasının adına",
            "cout'un flush edilmesine",
            "Kopya kurucusu ve atamanın yazılıp yazılmadığına"},
        .acceptedAnswers = {"d"},
        .explanation =
            "Sığ kopya, iki nesnenin aynı belleği silmesine yol açan en yaygın nedendir.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 2963, .topicId = 102,
        .type = QuestionType::TrueFalse, .difficulty = Difficulty::Hard,
        .prompt = "Copy-and-swap yöntemi kendine atamayı (a = a) güvenli hâle getirir.",
        .acceptedAnswers = {"1"},
        .explanation =
            "Atama önce ayrı bir kopya oluşturur, sonra yer değiştirir; eski veri okunmadan "
            "silinmez.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 2964, .topicId = 102,
        .type = QuestionType::CompleteLine, .difficulty = Difficulty::Hard,
        .prompt =
            "struct Kutu {\n"
            "    int* p;\n"
            "    explicit Kutu(int d) : p(new int(d)) {}\n"
            "    ~Kutu() { delete p; }\n"
            "    Kutu(Kutu&& k) noexcept : p(std::exchange(k.p, _____)) {}\n"
            "};\n"
            "int main() {\n"
            "    Kutu a(6);\n"
            "    Kutu b = std::move(a);\n"
            "    std::cout << *b.p;\n"
            "}\n"
            "\n"
            "Kaynağın belleği iki kez silinmesin diye boşluğa ne yazılmalı?",
        .acceptedAnswers = {"nullptr"},
        .explanation =
            "delete nullptr; zararsızdır, bu yüzden boşaltılan kaynak güvenle yok edilir.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 2965, .topicId = 102,
        .type = QuestionType::FindError, .difficulty = Difficulty::Hard,
        .prompt =
            "1: #include <memory>\n"
            "2: struct Kaynak {\n"
            "3:     std::unique_ptr<int> p = std::make_unique<int>(1);\n"
            "4: };\n"
            "5: int main() {\n"
            "6:     Kaynak a;\n"
            "7:     Kaynak b = std::move(a);\n"
            "8:     b = a;\n"
            "9: }\n"
            "\n"
            "Hata kaçıncı satırda? (yalnızca satır numarasını yazın)",
        .acceptedAnswers = {"8"},
        .explanation =
            "unique_ptr üyesi kopyalanamadığı için Kaynak'ın kopya ataması da silinmiş sayılır.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 2966, .topicId = 102,
        .type = QuestionType::OrderCode, .difficulty = Difficulty::Hard,
        .prompt =
            "Derin kopya yapan bir sınıf ve onu kullanan main oluşacak şekilde sırala (üyeler: "
            "önce veri, sonra destructor, sonra kurucular). (numaraları boşlukla ayırarak yazın)",
        .options = {
            "int* p = new int(3);",
            "struct A {",
            "    A() = default;\n"
            "    A(const A& d) : p(new int(*d.p)) {}\n"
            "};",
            "int main() {\n"
            "    A x;\n"
            "    A y = x;\n"
            "    std::cout << *y.p;\n"
            "}",
            "~A() { delete p; }"},
        .acceptedAnswers = {"2 1 5 3 4"},
        .explanation = "Sınıf tanımı tamamlanmadan main içinde kullanılamaz.",
        .baseXp = 30,
    });
    // Topic 103: shared_ptr ve weak_ptr
    questions.push_back(Question{
        .id = 2967, .topicId = 103,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Easy,
        .prompt =
            "auto a = std::make_shared<int>(1);\n"
            "auto b = a;\n"
            "auto c = b;\n"
            "std::cout << a.use_count();\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"3"},
        .explanation = "a, b ve c aynı nesnenin sahibidir; sayaç ortaktır.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 2968, .topicId = 103,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Easy,
        .prompt = "std::shared_ptr'nin gösterdiği nesne ne zaman silinir?",
        .options = {
            "Son sahibi yok olduğunda veya bıraktığında",
            "İlk sahibi yok olduğunda",
            "delete çağrıldığında",
            "Program bittiğinde"},
        .acceptedAnswers = {"a"},
        .explanation = "Sahip sayısı sıfıra inince nesne otomatik silinir.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 2969, .topicId = 103,
        .type = QuestionType::TrueFalse, .difficulty = Difficulty::Easy,
        .prompt = "shared_ptr kopyalamak gösterilen nesneyi de kopyalar.",
        .acceptedAnswers = {"2"},
        .explanation = "Yalnızca pointer ve sayaç paylaşılır; nesne tektir.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 2970, .topicId = 103,
        .type = QuestionType::FillBlank, .difficulty = Difficulty::Easy,
        .prompt =
            "Bir shared_ptr'nin kaç sahibi olduğunu veren üye fonksiyon _____() fonksiyonudur.",
        .acceptedAnswers = {"use_count"},
        .explanation = "use_count() ortak sayacı döndürür; daha çok hata ayıklamada işe yarar.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 2971, .topicId = 103,
        .type = QuestionType::CompleteLine, .difficulty = Difficulty::Easy,
        .prompt =
            "auto p = _____<int>(12);\n"
            "auto q = p;\n"
            "std::cout << *q << p.use_count();\n"
            "\n"
            "Paylaşılan sahipli bir int oluşturmak için boşluğa ne yazılmalı?",
        .acceptedAnswers = {"std::make_shared", "make_shared"},
        .explanation = "make_shared nesneyi ve sayacı birlikte oluşturur.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 2972, .topicId = 103,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Medium,
        .prompt =
            "auto a = std::make_shared<int>(1);\n"
            "std::weak_ptr<int> w = a;\n"
            "std::cout << a.use_count() << w.use_count();\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"11"},
        .explanation =
            "weak_ptr sahip sayısını artırmaz; use_count() her ikisinde de shared_ptr sayısını "
            "verir.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 2973, .topicId = 103,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Medium,
        .prompt =
            "std::weak_ptr<int> w;\n"
            "{\n"
            "    auto p = std::make_shared<int>(8);\n"
            "    w = p;\n"
            "}\n"
            "if (auto s = w.lock()) std::cout << *s;\n"
            "else std::cout << \"yok\";\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"yok"},
        .explanation = "p kapsamdan çıkınca nesne silinir ve lock() boş shared_ptr döndürür.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 2974, .topicId = 103,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Medium,
        .prompt =
            "auto a = std::make_shared<int>(1);\n"
            "auto b = a;\n"
            "*b = 5;\n"
            "std::cout << *a;\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"5"},
        .explanation = "İki shared_ptr aynı nesneyi gösterir; kopyalanan nesne değil, sahipliktir.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 2975, .topicId = 103,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Medium,
        .prompt =
            "auto p = std::make_shared<int>(4);\n"
            "std::weak_ptr<int> w = p;\n"
            "std::cout << *w;\n"
            "\n"
            "Neden derlenmez?",
        .options = {
            "w const olmalıdır",
            "weak_ptr doğrudan dereference edilemez, önce lock() gerekir",
            "make_shared int ile çalışmaz",
            "weak_ptr yalnızca sınıflarla kullanılır"},
        .acceptedAnswers = {"b"},
        .explanation =
            "Nesne o anda silinmiş olabilir. lock() geçici bir sahiplik vererek erişimi güvenli "
            "yapar.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 2976, .topicId = 103,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Medium,
        .prompt =
            "std::unique_ptr<int> u = std::make_unique<int>(7);\n"
            "std::shared_ptr<int> s = std::move(u);\n"
            "std::cout << *s << (u == nullptr);\n"
            "\n"
            "Bu kod için hangisi doğrudur?",
        .options = {
            "unique_ptr shared_ptr'ye çevrilemez",
            "Çıktı 70 olur",
            "Geçerlidir; çıktı 71 olur",
            "Bellek iki kez silinir"},
        .acceptedAnswers = {"c"},
        .explanation = "unique_ptr'den shared_ptr'ye taşıma desteklenir; ters yön desteklenmez.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 2977, .topicId = 103,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Medium,
        .prompt = "std::weak_ptr ne işe yarar?",
        .options = {
            "shared_ptr'den daha hızlı sahiplik sağlar",
            "Nesnenin silinmesini engeller",
            "Yalnızca okuma izni verir",
            "Sahip olmadan gözlemler ve döngüleri kırar"},
        .acceptedAnswers = {"d"},
        .explanation = "weak_ptr sayacı artırmadığından nesnenin ömrünü uzatmaz.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 2978, .topicId = 103,
        .type = QuestionType::Scenario, .difficulty = Difficulty::Medium,
        .prompt =
            "Bir nesnenin tam olarak tek sahibi var ve sahiplik hiç paylaşılmıyor. Hangisi en "
            "uygun?",
        .options = {
            "std::unique_ptr",
            "std::shared_ptr",
            "std::weak_ptr",
            "Ham pointer ve delete"},
        .acceptedAnswers = {"a"},
        .explanation =
            "Paylaşım yoksa sayaç maliyetine gerek yoktur; unique_ptr niyeti de açıkça gösterir.",
        .baseXp = 25,
    });
    questions.push_back(Question{
        .id = 2979, .topicId = 103,
        .type = QuestionType::TrueFalse, .difficulty = Difficulty::Medium,
        .prompt = "weak_ptr::lock() her zaman dolu bir shared_ptr döndürür.",
        .acceptedAnswers = {"2"},
        .explanation = "Nesne silinmişse boş shared_ptr döner; sonuç kontrol edilmelidir.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 2980, .topicId = 103,
        .type = QuestionType::TrueFalse, .difficulty = Difficulty::Medium,
        .prompt = "shared_ptr'nin sahip sayacı birden fazla thread'den güvenle değiştirilebilir.",
        .acceptedAnswers = {"1"},
        .explanation = "Sayaç atomiktir. Ancak gösterilen nesneye erişim ayrıca korunmalıdır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 2981, .topicId = 103,
        .type = QuestionType::FillBlank, .difficulty = Difficulty::Medium,
        .prompt =
            "weak_ptr üzerinden nesneye erişmek için çağrılan üye fonksiyon _____() "
            "fonksiyonudur.",
        .acceptedAnswers = {"lock"},
        .explanation = "lock() geçici bir shared_ptr verir ya da boş döner.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 2982, .topicId = 103,
        .type = QuestionType::FillBlank, .difficulty = Difficulty::Medium,
        .prompt =
            "Gözlenen nesnenin silinip silinmediğini söyleyen weak_ptr üyesi _____() "
            "fonksiyonudur.",
        .acceptedAnswers = {"expired"},
        .explanation = "expired() yalnızca bilgi verir; erişim için yine lock() kullanılmalıdır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 2983, .topicId = 103,
        .type = QuestionType::CompleteLine, .difficulty = Difficulty::Medium,
        .prompt =
            "auto p = std::make_shared<int>(3);\n"
            "std::weak_ptr<int> w = p;\n"
            "if (auto s = _____) std::cout << *s;\n"
            "\n"
            "Nesneye güvenle erişmek için boşluğa ne yazılmalı?",
        .acceptedAnswers = {"w.lock()"},
        .explanation = "lock() başarılıysa s nesneyi if bloğu boyunca hayatta tutar.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 2984, .topicId = 103,
        .type = QuestionType::FindError, .difficulty = Difficulty::Medium,
        .prompt =
            "1: #include <memory>\n"
            "2: int main() {\n"
            "3:     auto a = std::make_shared<int>(1);\n"
            "4:     std::weak_ptr<int> w = a;\n"
            "5:     std::shared_ptr<int> b = w.lock();\n"
            "6:     int x = *w;\n"
            "7:     return x + *b;\n"
            "8: }\n"
            "\n"
            "Hata kaçıncı satırda? (yalnızca satır numarasını yazın)",
        .acceptedAnswers = {"6"},
        .explanation = "weak_ptr'nin operator* fonksiyonu yoktur; lock() sonucu kullanılmalıdır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 2985, .topicId = 103,
        .type = QuestionType::FindError, .difficulty = Difficulty::Medium,
        .prompt =
            "1: #include <memory>\n"
            "2: int main() {\n"
            "3:     std::shared_ptr<int> a = std::make_shared<int>(1);\n"
            "4:     std::shared_ptr<int> b = a;\n"
            "5:     std::unique_ptr<int> c = a;\n"
            "6:     return 0;\n"
            "7: }\n"
            "\n"
            "Hata kaçıncı satırda? (yalnızca satır numarasını yazın)",
        .acceptedAnswers = {"5"},
        .explanation = "shared_ptr'den unique_ptr oluşturulamaz.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 2986, .topicId = 103,
        .type = QuestionType::FixCode, .difficulty = Difficulty::Medium,
        .prompt =
            "Aşağıdaki kodu düzeltin:\n"
            "\n"
            "std::shared_ptr<int> p = new int(5);\n"
            "std::cout << *p;\n"
            "\n"
            "Ham pointer'dan örtük dönüşüm yoktur. Satırı std::make_shared kullanarak düzelt. Düzeltilmiş satırı yazın.",
        .acceptedAnswers = {"std::shared_ptr<int> p = std::make_shared<int>(5);", "auto p = std::make_shared<int>(5);", "std::shared_ptr<int> p(new int(5));"},
        .explanation =
            "shared_ptr'nin ham pointer alan kurucusu explicit'tir; make_shared en temiz yoldur.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 2987, .topicId = 103,
        .type = QuestionType::OrderCode, .difficulty = Difficulty::Medium,
        .prompt =
            "Çıktısı 02 olacak şekilde satırları sırala. (numaraları boşlukla ayırarak yazın)",
        .options = {
            "p.reset();",
            "std::weak_ptr<int> w = p;",
            "std::cout << w.expired() + 1;",
            "auto p = std::make_shared<int>(1);",
            "std::cout << w.expired();"},
        .acceptedAnswers = {"4 2 5 1 3"},
        .explanation = "Sahip yaşarken expired() 0, son sahip bırakınca 1 olur (1 + 1 = 2).",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 2988, .topicId = 103,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Hard,
        .prompt =
            "struct A {\n"
            "    ~A() { std::cout << \"D\"; }\n"
            "};\n"
            "int main() {\n"
            "    auto p = std::make_shared<A>();\n"
            "    auto q = p;\n"
            "    p.reset();\n"
            "    std::cout << \"x\";\n"
            "    q.reset();\n"
            "    std::cout << \"y\";\n"
            "}\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"xDy"},
        .explanation = "p bırakınca hâlâ q sahibidir. Nesne ancak q da bırakınca silinir.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 2989, .topicId = 103,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Hard,
        .prompt =
            "auto a = std::make_shared<int>(2);\n"
            "auto b = std::move(a);\n"
            "std::cout << b.use_count() << (a == nullptr);\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"11"},
        .explanation =
            "Taşıma sayacı değiştirmez, sahipliği devreder; taşınan shared_ptr boş kalır.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 2990, .topicId = 103,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Hard,
        .prompt =
            "struct Dugum {\n"
            "    std::shared_ptr<Dugum> diger;\n"
            "    ~Dugum() { std::cout << \"D\"; }\n"
            "};\n"
            "int main() {\n"
            "    auto a = std::make_shared<Dugum>();\n"
            "    auto b = std::make_shared<Dugum>();\n"
            "    a->diger = b;\n"
            "    b->diger = a;\n"
            "}\n"
            "\n"
            "Bu programın çıktısı nedir?",
        .options = {
            "DD",
            "Hiçbir şey yazmaz, iki düğüm de sızar",
            "D",
            "Çalışma zamanında çöker"},
        .acceptedAnswers = {"b"},
        .explanation =
            "Her düğümü diğeri tuttuğundan sayaçlar 1'de kalır ve destructor hiç çalışmaz.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 2991, .topicId = 103,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Hard,
        .prompt =
            "int* ham = new int(3);\n"
            "std::shared_ptr<int> a(ham);\n"
            "std::shared_ptr<int> b(ham);\n"
            "\n"
            "Buradaki sorun nedir?",
        .options = {
            "Sorun yoktur, sayaç 2 olur",
            "shared_ptr ham pointer kabul etmez",
            "a ve b ayrı sayaçlara sahiptir, bellek iki kez silinir",
            "b, a'yı otomatik olarak boşaltır"},
        .acceptedAnswers = {"c"},
        .explanation =
            "Sayaç, shared_ptr kopyalanınca paylaşılır; aynı ham pointer'dan yeniden "
            "oluşturulunca paylaşılmaz.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 2992, .topicId = 103,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Hard,
        .prompt = "std::make_shared, std::shared_ptr<T>(new T) yerine neden tercih edilir?",
        .options = {
            "Nesneyi stack'te oluşturur",
            "Sayaç kullanmaz",
            "Nesneyi const yapar",
            "Nesne ile sayacı tek bellek ayırmada birleştirir"},
        .acceptedAnswers = {"d"},
        .explanation =
            "Tek ayırma daha ucuzdur ve new ile shared_ptr kurulumu arasında istisna yüzünden "
            "sızıntı olasılığı kalmaz.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 2993, .topicId = 103,
        .type = QuestionType::Scenario, .difficulty = Difficulty::Hard,
        .prompt =
            "Ağaç yapısında ebeveyn çocuklarını tutuyor, çocuk da ebeveynine ulaşmak istiyor. "
            "Sızıntı olmaması için hangisi uygun?",
        .options = {
            "Ebeveyn→çocuk shared_ptr, çocuk→ebeveyn weak_ptr",
            "İki yön de shared_ptr",
            "İki yön de unique_ptr",
            "Çocuk ebeveyni delete etsin"},
        .acceptedAnswers = {"a"},
        .explanation = "Sahiplik tek yönde akmalıdır; geri bağlantı gözlemci olmalıdır.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 2994, .topicId = 103,
        .type = QuestionType::Scenario, .difficulty = Difficulty::Hard,
        .prompt =
            "Bir önbellek (cache), nesneleri başkaları kullandığı sürece hatırlasın ama tek "
            "başına hayatta tutmasın istiyorsun. Önbellek ne saklamalı?",
        .options = {
            "std::shared_ptr",
            "std::weak_ptr",
            "std::unique_ptr",
            "Nesnenin kopyası"},
        .acceptedAnswers = {"b"},
        .explanation =
            "weak_ptr, nesne hâlâ yaşıyorsa lock() ile erişim verir; yaşamıyorsa önbellek onu "
            "diriltmez.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 2995, .topicId = 103,
        .type = QuestionType::TrueFalse, .difficulty = Difficulty::Hard,
        .prompt = "Bir unique_ptr, bir shared_ptr'den taşınarak oluşturulabilir.",
        .acceptedAnswers = {"2"},
        .explanation =
            "Başka sahipler olabileceği için shared_ptr sahipliği tek kişiye devredilemez.",
        .baseXp = 30,
    });
    // Topic 104: Sınıf şablonları
    questions.push_back(Question{
        .id = 2996, .topicId = 104,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Easy,
        .prompt =
            "template <typename T>\n"
            "struct Cift { T a; T b; T topla() const { return a + b; } };\n"
            "int main() {\n"
            "    Cift<int> c{2, 3};\n"
            "    std::cout << c.topla();\n"
            "}\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"5"},
        .explanation = "T int olarak belirlenir ve 2 + 3 hesaplanır.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 2997, .topicId = 104,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Easy,
        .prompt = "template <typename T> satırındaki T nedir?",
        .options = {
            "Bir makro",
            "Sınıfın adı",
            "Kullanım sırasında belirlenecek tür",
            "Bir int değişkeni"},
        .acceptedAnswers = {"c"},
        .explanation = "T bir yer tutucudur; her kullanımda gerçek türle değiştirilir.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 2998, .topicId = 104,
        .type = QuestionType::TrueFalse, .difficulty = Difficulty::Easy,
        .prompt = "std::vector bir sınıf şablonudur.",
        .acceptedAnswers = {"1"},
        .explanation = "std::vector<T>, eleman türünü parametre alır.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 2999, .topicId = 104,
        .type = QuestionType::FillBlank, .difficulty = Difficulty::Easy,
        .prompt = "Sınıf şablonu tanımı _____ anahtar kelimesiyle başlar.",
        .acceptedAnswers = {"template"},
        .explanation = "template <typename T> şablon parametrelerini tanıtır.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3000, .topicId = 104,
        .type = QuestionType::CompleteLine, .difficulty = Difficulty::Easy,
        .prompt =
            "_____\n"
            "struct Kutu { T deger; };\n"
            "int main() {\n"
            "    Kutu<int> k{4};\n"
            "    std::cout << k.deger;\n"
            "}\n"
            "\n"
            "Boşluğa, T adlı tek tür parametresini tanıtan satırı yaz.",
        .acceptedAnswers = {"template <typename T>", "template<typename T>", "template <class T>", "template<class T>"},
        .explanation = "Şablon bildirimi sınıf tanımının hemen önüne yazılır.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3001, .topicId = 104,
        .type = QuestionType::FindError, .difficulty = Difficulty::Easy,
        .prompt =
            "1: template <typename T>\n"
            "2: struct Kutu { T deger; };\n"
            "3: int main() {\n"
            "4:     Kutu<int> a{1};\n"
            "5:     Kutu<int> b = a;\n"
            "6:     b.deger = \"iki\";\n"
            "7:     return b.deger;\n"
            "8: }\n"
            "\n"
            "Hata kaçıncı satırda? (yalnızca satır numarasını yazın)",
        .acceptedAnswers = {"6"},
        .explanation = "b.deger int türündedir; metin atanamaz.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3002, .topicId = 104,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Medium,
        .prompt =
            "template <typename T, int N>\n"
            "struct Dizi {\n"
            "    T veri[N];\n"
            "    int boyut() const { return N; }\n"
            "};\n"
            "int main() {\n"
            "    Dizi<char, 6> d;\n"
            "    std::cout << d.boyut();\n"
            "}\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"6"},
        .explanation = "N, tür olmayan şablon parametresidir ve değeri derleme zamanında bellidir.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3003, .topicId = 104,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Medium,
        .prompt =
            "template <typename T>\n"
            "struct Sayac { static inline int adet = 0; Sayac() { ++adet; } };\n"
            "int main() {\n"
            "    Sayac<int> a, b;\n"
            "    Sayac<double> c;\n"
            "    std::cout << Sayac<int>::adet << Sayac<double>::adet;\n"
            "}\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"21"},
        .explanation = "Her tür için ayrı sınıf üretildiğinden statik üyeler de ayrıdır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3004, .topicId = 104,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Medium,
        .prompt =
            "template <typename T = int>\n"
            "struct Kutu { T deger{}; };\n"
            "int main() {\n"
            "    Kutu<> k;\n"
            "    std::cout << k.deger;\n"
            "}\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"0"},
        .explanation = "Varsayılan parametre int'tir; {} ile değer 0'dan başlar.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3005, .topicId = 104,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Medium,
        .prompt =
            "template <typename T>\n"
            "struct Kutu { T deger; };\n"
            "int main() {\n"
            "    Kutu<int> a{1};\n"
            "    Kutu<double> b = a;\n"
            "}\n"
            "\n"
            "Neden derlenmez?",
        .options = {
            "double int'ten oluşturulamaz",
            "Şablonlar kopyalanamaz",
            "deger private'tır",
            "Kutu<int> ve Kutu<double> ilişkisiz iki türdür"},
        .acceptedAnswers = {"d"},
        .explanation =
            "int'ten double'a dönüşüm olsa da bu, sınıflar arasında otomatik dönüşüm sağlamaz.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3006, .topicId = 104,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Medium,
        .prompt =
            "template <typename T>\n"
            "class Kutu {\n"
            "public:\n"
            "    Kutu(T d) : deger(d) {}\n"
            "    T deger;\n"
            "};\n"
            "int main() {\n"
            "    Kutu k(3.5);\n"
            "    std::cout << k.deger;\n"
            "}\n"
            "\n"
            "Tür yazılmadan Kutu k(3.5) nasıl çalışır?",
        .options = {
            "C++17 sınıf şablonu argüman çıkarımı (CTAD) T'yi double yapar",
            "T varsayılan olarak int olur",
            "Derlenmez",
            "T auto olur"},
        .acceptedAnswers = {"a"},
        .explanation = "C++17'den beri kurucu argümanlarından şablon parametresi çıkarılabilir.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3007, .topicId = 104,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Medium,
        .prompt = "Sınıf şablonlarının tanımı neden genellikle header dosyasında olur?",
        .options = {
            "Header dosyaları daha hızlı derlenir",
            "Derleyici, türü bilince gövdeyi üretebilmek için tanımı görmelidir",
            "Şablonlar .cpp dosyasında yasaktır",
            "Bağlayıcı şablonları header'dan okur"},
        .acceptedAnswers = {"b"},
        .explanation =
            "Gövde görünmezse o tür için kod üretilmez ve bağlama aşamasında hata çıkar.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3008, .topicId = 104,
        .type = QuestionType::Scenario, .difficulty = Difficulty::Medium,
        .prompt =
            "int, double ve std::string için aynı işi yapan üç ayrı Yigin sınıfın var. Kodu "
            "nasıl sadeleştirirsin?",
        .options = {
            "Hepsini void* tutan tek sınıfa çeviririm",
            "Üçünü de kalıtımla int sürümünden türetirim",
            "Tek bir template <typename T> class Yigin yazarım",
            "Makroyla kopyalarım"},
        .acceptedAnswers = {"c"},
        .explanation = "Şablon hem tür güvenliğini korur hem tekrarı kaldırır.",
        .baseXp = 25,
    });
    questions.push_back(Question{
        .id = 3009, .topicId = 104,
        .type = QuestionType::Scenario, .difficulty = Difficulty::Medium,
        .prompt =
            "Boyutu derleme zamanında belli, heap kullanmayan bir tampon sınıfı istiyorsun ve "
            "boyut her kullanımda farklı olabilir. Hangisi uygun?",
        .options = {
            "class Tampon ve kurucuda new char[n]",
            "Her boyut için ayrı sınıf",
            "Global bir dizi",
            "template <std::size_t N> class Tampon"},
        .acceptedAnswers = {"d"},
        .explanation =
            "Tür olmayan parametre, boyutu türün parçası yapar ve belleği nesnenin içinde tutar.",
        .baseXp = 25,
    });
    questions.push_back(Question{
        .id = 3010, .topicId = 104,
        .type = QuestionType::TrueFalse, .difficulty = Difficulty::Medium,
        .prompt = "Kutu<int> ile Kutu<long> aynı sınıftır, çünkü ikisi de tam sayı tutar.",
        .acceptedAnswers = {"2"},
        .explanation = "Her farklı şablon argümanı ayrı bir tür üretir.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3011, .topicId = 104,
        .type = QuestionType::TrueFalse, .difficulty = Difficulty::Medium,
        .prompt = "Şablon parametresi bir tam sayı değeri de olabilir.",
        .acceptedAnswers = {"1"},
        .explanation = "std::array<int, 5> örneğindeki 5 böyle bir parametredir.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3012, .topicId = 104,
        .type = QuestionType::FillBlank, .difficulty = Difficulty::Medium,
        .prompt =
            "Kurucu argümanlarından şablon türünün çıkarılması (CTAD) C++_____ ile geldi (iki "
            "haneli sayı).",
        .acceptedAnswers = {"17"},
        .explanation = "C++17'den önce Kutu<double> k(3.5); yazmak gerekiyordu.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3013, .topicId = 104,
        .type = QuestionType::CompleteLine, .difficulty = Difficulty::Medium,
        .prompt =
            "template <typename T>\n"
            "struct Kutu { T deger; };\n"
            "int main() {\n"
            "    _____ k{\"abc\"};\n"
            "    std::cout << k.deger.size();\n"
            "}\n"
            "\n"
            "k'nın std::string tutan bir Kutu olması için boşluğa ne yazılmalı?",
        .acceptedAnswers = {"Kutu<std::string>"},
        .explanation = "Tür, şablon adından sonra açılı ayraç içinde verilir.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3014, .topicId = 104,
        .type = QuestionType::FixCode, .difficulty = Difficulty::Medium,
        .prompt =
            "Aşağıdaki kodu düzeltin:\n"
            "\n"
            "template <typename T>\n"
            "struct Kutu { T deger; };\n"
            "int main() {\n"
            "    Kutu<int> a{1};\n"
            "    Kutu<double> b{a};\n"
            "}\n"
            "\n"
            "İki ayrı tür arasında dönüşüm yoktur. a'nın deger üyesini static_cast ile double'a çevirerek b'yi oluştur. Düzeltilmiş satırı yazın.",
        .acceptedAnswers = {"Kutu<double> b{static_cast<double>(a.deger)};"},
        .explanation = "Nesnenin kendisi değil, içindeki değer dönüştürülür.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3015, .topicId = 104,
        .type = QuestionType::OrderCode, .difficulty = Difficulty::Medium,
        .prompt =
            "Geçerli bir program oluşacak şekilde sırala. (numaraları boşlukla ayırarak yazın)",
        .options = {
            "struct Kutu {",
            "};",
            "template <typename T>",
            "T deger;",
            "int main() {\n"
            "    Kutu<int> k{9};\n"
            "    std::cout << k.deger;\n"
            "}"},
        .acceptedAnswers = {"3 1 4 2 5"},
        .explanation = "Şablon başlığı, sınıf gövdesi ve kullanım bu sırayla gelir.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3016, .topicId = 104,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Hard,
        .prompt =
            "template <typename T>\n"
            "struct Ad { static std::string ver() { return \"genel\"; } };\n"
            "template <>\n"
            "struct Ad<int> { static std::string ver() { return \"int\"; } };\n"
            "int main() {\n"
            "    std::cout << Ad<int>::ver() << Ad<char>::ver();\n"
            "}\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"intgenel"},
        .explanation = "Ad<int> için tam özelleştirme seçilir; char için genel şablon kullanılır.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3017, .topicId = 104,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Hard,
        .prompt =
            "template <typename T>\n"
            "struct Tip { static constexpr int no = 1; };\n"
            "template <typename T>\n"
            "struct Tip<T*> { static constexpr int no = 2; };\n"
            "int main() {\n"
            "    std::cout << Tip<int>::no << Tip<int*>::no;\n"
            "}\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"12"},
        .explanation = "T* için yazılan kısmi özelleştirme, bütün pointer türlerini yakalar.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3018, .topicId = 104,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Hard,
        .prompt =
            "template <typename T>\n"
            "struct Kutu {\n"
            "    T deger;\n"
            "    void yazdir() const { std::cout << deger; }\n"
            "};\n"
            "struct Bos {};\n"
            "int main() {\n"
            "    Kutu<Bos> k;\n"
            "}\n"
            "\n"
            "Bos için operator<< yok. Program derlenir mi?",
        .options = {
            "Evet, yazdir() çağrılmadığı için gövdesi üretilmez",
            "Hayır, yazdir() derlenemez",
            "Hayır, Bos şablonda kullanılamaz",
            "Evet, ama çalışırken çöker"},
        .acceptedAnswers = {"a"},
        .explanation = "Sınıf şablonunun üye fonksiyonları yalnızca kullanıldıklarında üretilir.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3019, .topicId = 104,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Hard,
        .prompt =
            "int n = 5;\n"
            "std::array<int, n> a;\n"
            "\n"
            "Hata neden oluşur?",
        .options = {
            "std::array int tutamaz",
            "Şablon argümanı derleme zamanı sabiti olmalıdır",
            "n büyük harf olmalıdır",
            "std::array en az 10 eleman ister"},
        .acceptedAnswers = {"b"},
        .explanation = "n çalışma zamanı değişkenidir. constexpr int n = 5; yazılırsa derlenir.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3020, .topicId = 104,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Hard,
        .prompt = "template <> struct Ad<int> { ... }; ifadesi nedir?",
        .options = {
            "Kısmi özelleştirme",
            "Şablon bildirimi",
            "Tam özelleştirme",
            "Türetme"},
        .acceptedAnswers = {"c"},
        .explanation =
            "Boş <> ve somut tür, şablonun yalnızca int için geçerli ayrı bir tanımıdır.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3021, .topicId = 104,
        .type = QuestionType::Scenario, .difficulty = Difficulty::Hard,
        .prompt =
            "Şablon sınıfının metotlarını kutu.cpp dosyasına taşıdın; derleme geçti ama "
            "bağlayıcı \"unresolved external symbol\" verdi. Çözüm?",
        .options = {
            "main.cpp'yi silmek",
            "Metotları private yapmak",
            "Derleyiciyi Release moduna almak",
            "Tanımları header'a taşımak"},
        .acceptedAnswers = {"d"},
        .explanation =
            "kutu.cpp derlenirken hangi türlerin gerektiği bilinmez, bu yüzden kod üretilmez.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3022, .topicId = 104,
        .type = QuestionType::TrueFalse, .difficulty = Difficulty::Hard,
        .prompt =
            "Şablon parametresi listesinde typename yerine class yazmak yalnızca sınıf türlerini "
            "kabul ettirir.",
        .acceptedAnswers = {"2"},
        .explanation = "Bu bağlamda ikisi eş anlamlıdır; int gibi türler de kabul edilir.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3023, .topicId = 104,
        .type = QuestionType::FillBlank, .difficulty = Difficulty::Hard,
        .prompt =
            "Şablonun belirli bir tür için ayrıca tanımlanmasına template _____ denir "
            "(İngilizce).",
        .acceptedAnswers = {"specialization"},
        .explanation = "Özelleştirme, genel tanımın yerine o tür için kullanılır.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3024, .topicId = 104,
        .type = QuestionType::FindError, .difficulty = Difficulty::Hard,
        .prompt =
            "1: template <typename T, int N>\n"
            "2: struct Dizi { T veri[N]; };\n"
            "3: int main() {\n"
            "4:     constexpr int sabit = 3;\n"
            "5:     int degisken = 3;\n"
            "6:     Dizi<int, sabit> a;\n"
            "7:     Dizi<int, degisken> b;\n"
            "8: }\n"
            "\n"
            "Hata kaçıncı satırda? (yalnızca satır numarasını yazın)",
        .acceptedAnswers = {"7"},
        .explanation = "degisken derleme zamanı sabiti değildir.",
        .baseXp = 30,
    });
    // Topic 105: constexpr
    questions.push_back(Question{
        .id = 3025, .topicId = 105,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Easy,
        .prompt =
            "constexpr int kare(int x) { return x * x; }\n"
            "int main() {\n"
            "    constexpr int a = kare(6);\n"
            "    std::cout << a;\n"
            "}\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"36"},
        .explanation = "kare(6) derleme zamanında hesaplanır ve a'ya 36 yazılır.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3026, .topicId = 105,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Easy,
        .prompt = "constexpr bir değişken için hangisi doğrudur?",
        .options = {
            "Değeri derleme zamanında bilinir ve değiştirilemez",
            "Değeri çalışma zamanında bir kez değişebilir",
            "Yalnızca global olabilir",
            "Yalnızca int olabilir"},
        .acceptedAnswers = {"a"},
        .explanation = "constexpr aynı zamanda const'tur.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3027, .topicId = 105,
        .type = QuestionType::TrueFalse, .difficulty = Difficulty::Easy,
        .prompt = "constexpr bir değişken sonradan değiştirilebilir.",
        .acceptedAnswers = {"2"},
        .explanation = "constexpr değişken const'tur.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3028, .topicId = 105,
        .type = QuestionType::FillBlank, .difficulty = Difficulty::Easy,
        .prompt =
            "Değeri derleme zamanında bilinen değişkenler _____ anahtar kelimesiyle tanımlanır.",
        .acceptedAnswers = {"constexpr"},
        .explanation = "constexpr C++11 ile gelmiştir.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3029, .topicId = 105,
        .type = QuestionType::CompleteLine, .difficulty = Difficulty::Easy,
        .prompt =
            "_____ int kBoyut = 4;\n"
            "std::array<int, kBoyut> d{};\n"
            "std::cout << d.size();\n"
            "\n"
            "kBoyut'u derleme zamanı sabiti yapan anahtar kelimeyi yaz.",
        .acceptedAnswers = {"constexpr"},
        .explanation = "Şablon argümanı sabit ifade olmalıdır.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3030, .topicId = 105,
        .type = QuestionType::FindError, .difficulty = Difficulty::Easy,
        .prompt =
            "1: int main() {\n"
            "2:     constexpr int a = 5;\n"
            "3:     int b = a;\n"
            "4:     b = 6;\n"
            "5:     a = 7;\n"
            "6:     return b;\n"
            "7: }\n"
            "\n"
            "Hata kaçıncı satırda? (yalnızca satır numarasını yazın)",
        .acceptedAnswers = {"5"},
        .explanation = "constexpr değişkene atama yapılamaz.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3031, .topicId = 105,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Medium,
        .prompt =
            "constexpr int topla(int n) {\n"
            "    int t = 0;\n"
            "    for (int i = 1; i <= n; ++i) t += i;\n"
            "    return t;\n"
            "}\n"
            "int main() {\n"
            "    std::array<int, topla(4)> d{};\n"
            "    std::cout << d.size();\n"
            "}\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"10"},
        .explanation =
            "C++14'ten beri constexpr fonksiyonlarda döngü kullanılabilir; 1+2+3+4 = 10.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3032, .topicId = 105,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Medium,
        .prompt =
            "constexpr int f(int x) { return x + 1; }\n"
            "int main() {\n"
            "    int n = 1;\n"
            "    n = f(f(n));\n"
            "    std::cout << n;\n"
            "}\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"3"},
        .explanation = "Argüman sabit değilse constexpr fonksiyon normal şekilde çalışır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3033, .topicId = 105,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Medium,
        .prompt =
            "constexpr std::array<int, 4> k = {2, 4, 6, 8};\n"
            "constexpr int son = k.back();\n"
            "std::cout << son + k[0];\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"10"},
        .explanation = "constexpr array'in üyeleri derleme zamanında okunabilir: 8 + 2.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3034, .topicId = 105,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Medium,
        .prompt =
            "int n;\n"
            "std::cin >> n;\n"
            "constexpr int k = n * 2;\n"
            "\n"
            "Neden derlenmez?",
        .options = {
            "constexpr int ile kullanılamaz",
            "n'nin değeri derleme zamanında bilinmez",
            "Çarpma constexpr içinde yasaktır",
            "n const& olmalıdır"},
        .acceptedAnswers = {"b"},
        .explanation =
            "constexpr değişken, sabit ifadeyle ilklendirilmelidir. Burada const yeterlidir.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3035, .topicId = 105,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Medium,
        .prompt =
            "constexpr int kare(int x) { return x * x; }\n"
            "static_assert(kare(3) == 10);\n"
            "\n"
            "Bu kodu derlemeye çalışınca ne olur?",
        .options = {
            "Program çalışırken durur",
            "Uyarı verilir ama derlenir",
            "static_assert başarısız olur ve program derlenmez",
            "kare(3) 10 kabul edilir"},
        .acceptedAnswers = {"c"},
        .explanation =
            "static_assert derleme sırasında denetlenir; çalışma zamanına hiç ulaşılmaz.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3036, .topicId = 105,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Medium,
        .prompt =
            "const int a = 5;\n"
            "int d[a];\n"
            "d[0] = 1;\n"
            "std::cout << sizeof(d) / sizeof(int);\n"
            "\n"
            "a constexpr değil ama kod derleniyor. Neden?",
        .options = {
            "C++ değişken boyutlu dizilere izin verir",
            "Derleyici a'yı otomatik global yapar",
            "d heap'te oluşturulur",
            "Sabitle ilklendirilen const int de sabit ifade sayılır"},
        .acceptedAnswers = {"d"},
        .explanation =
            "Tam sayı türündeki const değişken, sabit ifadeyle ilklendirilmişse derleme zamanı "
            "sabiti olarak kullanılabilir.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3037, .topicId = 105,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Medium,
        .prompt = "if constexpr normal if'ten nasıl ayrılır?",
        .options = {
            "Seçilmeyen dal şablonda hiç üretilmez",
            "Daha hızlı çalışan aynı şeydir",
            "Yalnızca bool değişkenle çalışır",
            "else içeremez"},
        .acceptedAnswers = {"a"},
        .explanation =
            "Bu sayede yalnızca bazı türlerde geçerli olan kod, diğer türlerde derleme hatası "
            "vermez.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3038, .topicId = 105,
        .type = QuestionType::Scenario, .difficulty = Difficulty::Medium,
        .prompt =
            "Kodda 86400 sayısı birçok yerde geçiyor ve dizi boyutu olarak da kullanılıyor. En "
            "iyi çözüm?",
        .options = {
            "#define GUN 86400",
            "constexpr int kGunSaniye = 24 * 60 * 60;",
            "int gunSaniye = 86400;",
            "Her yere yorum eklemek"},
        .acceptedAnswers = {"b"},
        .explanation =
            "constexpr türlüdür, kapsamı vardır ve sabit gereken her yerde kullanılabilir.",
        .baseXp = 25,
    });
    questions.push_back(Question{
        .id = 3039, .topicId = 105,
        .type = QuestionType::Scenario, .difficulty = Difficulty::Medium,
        .prompt =
            "Yapının boyutunun 16 byte'ı geçmediğinden, geçerse derlemenin durmasından emin "
            "olmak istiyorsun. Ne kullanırsın?",
        .options = {
            "assert(sizeof(T) <= 16);",
            "if (sizeof(T) > 16) throw 1;",
            "static_assert(sizeof(T) <= 16);",
            "std::cout << sizeof(T);"},
        .acceptedAnswers = {"c"},
        .explanation =
            "static_assert koşulu derleme sırasında denetler; assert ise yalnızca çalışırken.",
        .baseXp = 25,
    });
    questions.push_back(Question{
        .id = 3040, .topicId = 105,
        .type = QuestionType::TrueFalse, .difficulty = Difficulty::Medium,
        .prompt = "constexpr bir fonksiyon çalışma zamanı değerleriyle de çağrılabilir.",
        .acceptedAnswers = {"1"},
        .explanation = "Argümanlar sabit değilse sıradan bir fonksiyon gibi davranır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3041, .topicId = 105,
        .type = QuestionType::TrueFalse, .difficulty = Difficulty::Medium,
        .prompt = "const ile işaretlenen her değişken derleme zamanı sabitidir.",
        .acceptedAnswers = {"2"},
        .explanation = "const int x = oku(); geçerlidir ama değeri ancak çalışırken bellidir.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3042, .topicId = 105,
        .type = QuestionType::FillBlank, .difficulty = Difficulty::Medium,
        .prompt = "Derleme zamanında koşul denetleyen anahtar kelime _____ 'dir.",
        .acceptedAnswers = {"static_assert"},
        .explanation = "Koşul yanlışsa derleme durur.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3043, .topicId = 105,
        .type = QuestionType::FindError, .difficulty = Difficulty::Medium,
        .prompt =
            "1: constexpr int iki(int x) { return 2 * x; }\n"
            "2: int main() {\n"
            "3:     int n = 3;\n"
            "4:     int a = iki(n);\n"
            "5:     constexpr int b = iki(4);\n"
            "6:     constexpr int c = iki(n);\n"
            "7:     return a + b + c;\n"
            "8: }\n"
            "\n"
            "Hata kaçıncı satırda? (yalnızca satır numarasını yazın)",
        .acceptedAnswers = {"6"},
        .explanation =
            "n sabit olmadığından iki(n) sabit ifade değildir. 4. satır ise normal bir çalışma "
            "zamanı çağrısıdır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3044, .topicId = 105,
        .type = QuestionType::FixCode, .difficulty = Difficulty::Medium,
        .prompt =
            "Aşağıdaki kodu düzeltin:\n"
            "\n"
            "int boyut = 3;\n"
            "std::array<int, boyut> d{};\n"
            "std::cout << d.size();\n"
            "\n"
            "std::array boyutu derleme zamanında bilinmelidir. İlk satırı düzelt. Düzeltilmiş satırı yazın.",
        .acceptedAnswers = {"constexpr int boyut = 3;", "const int boyut = 3;"},
        .explanation = "constexpr, değeri sabit ifade yapar.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3045, .topicId = 105,
        .type = QuestionType::OrderCode, .difficulty = Difficulty::Medium,
        .prompt =
            "Fonksiyonu tanımlayan, derleme zamanında sınayan ve kullanan programı sırala. "
            "(numaraları boşlukla ayırarak yazın)",
        .options = {
            "static_assert(iki(4) == 8);",
            "constexpr int iki(int x) {",
            "int main() {\n"
            "    std::cout << iki(5);\n"
            "}",
            "return 2 * x;",
            "}"},
        .acceptedAnswers = {"2 4 5 1 3"},
        .explanation = "static_assert, fonksiyonun tanımını görmek zorundadır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3046, .topicId = 105,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Hard,
        .prompt =
            "template <typename T>\n"
            "int tur() {\n"
            "    if constexpr (std::is_integral_v<T>) return 1;\n"
            "    else return 2;\n"
            "}\n"
            "int main() {\n"
            "    std::cout << tur<int>() << tur<double>() << tur<char>();\n"
            "}\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"121"},
        .explanation = "if constexpr dalı derleme zamanında seçer. char de tam sayı türü sayılır.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3047, .topicId = 105,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Hard,
        .prompt =
            "constexpr int us(int t, int n) { return n == 0 ? 1 : t * us(t, n - 1); }\n"
            "int main() {\n"
            "    switch (8) {\n"
            "        case us(2, 2): std::cout << \"a\"; break;\n"
            "        case us(2, 3): std::cout << \"b\"; break;\n"
            "        default: std::cout << \"c\";\n"
            "    }\n"
            "}\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"b"},
        .explanation = "case etiketleri derleme zamanı sabiti olmalıdır; us(2, 3) 8'dir.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3048, .topicId = 105,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Hard,
        .prompt =
            "consteval int kare(int x) { return x * x; }\n"
            "int main() {\n"
            "    int n = 4;\n"
            "    std::cout << kare(n);\n"
            "}\n"
            "\n"
            "Sonuç nedir?",
        .options = {
            "16",
            "Çalışma zamanı hatası",
            "0",
            "Derlenmez, consteval yalnızca derleme zamanında çağrılabilir"},
        .acceptedAnswers = {"d"},
        .explanation = "consteval fonksiyonun argümanları sabit ifade olmalıdır; n değildir.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3049, .topicId = 105,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Hard,
        .prompt = "constinit neyi garanti eder?",
        .options = {
            "Statik değişkenin derleme zamanında ilklendirilmesini",
            "Değişkenin hiç değişmemesini",
            "Fonksiyonun yalnızca derleme zamanında çalışmasını",
            "Değişkenin 0 olmasını"},
        .acceptedAnswers = {"a"},
        .explanation =
            "constinit değişkeni const yapmaz; statik ilklendirme sırası sorununu önler.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3050, .topicId = 105,
        .type = QuestionType::Scenario, .difficulty = Difficulty::Hard,
        .prompt =
            "Bir şablon fonksiyonunda, tür std::string ise size(), sayı ise kendisini döndürmek "
            "istiyorsun; normal if derleme hatası veriyor. Neden ve çözüm?",
        .options = {
            "Şablonlarda if yasaktır; switch kullanılmalı",
            "Her iki dal da derlenir; if constexpr kullanılmalı",
            "std::string şablonda kullanılamaz",
            "Dönüş türü void olmalı"},
        .acceptedAnswers = {"b"},
        .explanation = "Normal if'te seçilmeyen dal da her tür için geçerli olmak zorundadır.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3051, .topicId = 105,
        .type = QuestionType::TrueFalse, .difficulty = Difficulty::Hard,
        .prompt = "static_assert programın çalışma süresini uzatır.",
        .acceptedAnswers = {"2"},
        .explanation = "Yalnızca derleme sırasında değerlendirilir, çalışan programda iz bırakmaz.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3052, .topicId = 105,
        .type = QuestionType::FillBlank, .difficulty = Difficulty::Hard,
        .prompt =
            "Yalnızca derleme zamanında çalışabilen fonksiyonlar C++20'de _____ ile işaretlenir.",
        .acceptedAnswers = {"consteval"},
        .explanation = "consteval, her çağrının sabit ifade olmasını zorunlu kılar.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3053, .topicId = 105,
        .type = QuestionType::CompleteLine, .difficulty = Difficulty::Hard,
        .prompt =
            "template <typename T>\n"
            "std::string ad(T) {\n"
            "    if _____ (std::is_floating_point_v<T>) return \"ondalik\";\n"
            "    else return \"diger\";\n"
            "}\n"
            "int main() { std::cout << ad(1.5) << ad(1); }\n"
            "\n"
            "Dalın derleme zamanında seçilmesi için boşluğa ne yazılmalı?",
        .acceptedAnswers = {"constexpr"},
        .explanation = "if constexpr koşulu derleme zamanında değerlendirir.",
        .baseXp = 30,
    });
    // Topic 106: Structured bindings
    questions.push_back(Question{
        .id = 3054, .topicId = 106,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Easy,
        .prompt =
            "std::pair<int, int> p(3, 8);\n"
            "auto [a, b] = p;\n"
            "std::cout << b - a;\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"5"},
        .explanation = "a first'e (3), b second'a (8) karşılık gelir.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3055, .topicId = 106,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Easy,
        .prompt = "auto [ad, yas] = kisi; satırı ne yapar?",
        .options = {
            "ad ve yas adında iki elemanlı dizi oluşturur",
            "kisi'yi siler",
            "kisi'nin parçalarına ad ve yas isimlerini verir",
            "Lambda tanımlar"},
        .acceptedAnswers = {"c"},
        .explanation =
            "Köşeli ayraç içindeki isimler, nesnenin parçalarına sırayla karşılık gelir.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3056, .topicId = 106,
        .type = QuestionType::TrueFalse, .difficulty = Difficulty::Easy,
        .prompt = "Structured binding C++17 ile gelmiştir.",
        .acceptedAnswers = {"1"},
        .explanation = "Önceki sürümlerde aynı iş için std::tie veya first/second kullanılırdı.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3057, .topicId = 106,
        .type = QuestionType::FillBlank, .difficulty = Difficulty::Easy,
        .prompt =
            "Structured binding'de parçaların isimleri hangi ayraçlar arasına yazılır? auto "
            "_____a, b] = p; (tek karakter)",
        .acceptedAnswers = {"["},
        .explanation = "Sözdizimi auto [a, b] biçimindedir.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3058, .topicId = 106,
        .type = QuestionType::CompleteLine, .difficulty = Difficulty::Easy,
        .prompt =
            "std::pair<std::string, int> kisi(\"Ada\", 30);\n"
            "auto _____ = kisi;\n"
            "std::cout << ad << yas;\n"
            "\n"
            "Boşluğa isimleri ad ve yas olan parçalama ifadesini yaz.",
        .acceptedAnswers = {"[ad, yas]", "[ad,yas]"},
        .explanation = "İlk isim first'e, ikincisi second'a karşılık gelir.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3059, .topicId = 106,
        .type = QuestionType::FindError, .difficulty = Difficulty::Easy,
        .prompt =
            "1: #include <tuple>\n"
            "2: int main() {\n"
            "3:     std::tuple<int, int> t(1, 2);\n"
            "4:     auto [a, b] = t;\n"
            "5:     auto [x, y, z] = t;\n"
            "6:     return a + b;\n"
            "7: }\n"
            "\n"
            "Hata kaçıncı satırda? (yalnızca satır numarasını yazın)",
        .acceptedAnswers = {"5"},
        .explanation = "İki parçalı tuple'a üç isim verilemez.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3060, .topicId = 106,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Medium,
        .prompt =
            "std::pair<int, int> p(1, 2);\n"
            "auto [a, b] = p;\n"
            "a = 9;\n"
            "std::cout << p.first << a;\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"19"},
        .explanation = "auto ile kopya oluşur; a'yı değiştirmek p'yi etkilemez.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3061, .topicId = 106,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Medium,
        .prompt =
            "std::pair<int, int> p(1, 2);\n"
            "auto& [a, b] = p;\n"
            "a = 9;\n"
            "std::cout << p.first << b;\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"92"},
        .explanation = "auto& ile a, p.first'ün kendisidir; atama p'ye yansır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3062, .topicId = 106,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Medium,
        .prompt =
            "struct Nokta { int x; int y; };\n"
            "Nokta uret() { return {4, 6}; }\n"
            "int main() {\n"
            "    const auto [x, y] = uret();\n"
            "    std::cout << x * y;\n"
            "}\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"24"},
        .explanation = "Public üyeli struct'lar bildirim sırasına göre parçalanır: x 4, y 6.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3063, .topicId = 106,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Medium,
        .prompt =
            "std::tuple<int, int, int> t(1, 2, 3);\n"
            "auto [a, b] = t;\n"
            "\n"
            "Neden derlenmez?",
        .options = {
            "tuple parçalanamaz",
            "auto yerine int yazılmalıdır",
            "t const olmalıdır",
            "Üç parça için iki isim verilmiştir"},
        .acceptedAnswers = {"d"},
        .explanation = "İsim sayısı parça sayısına eşit olmak zorundadır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3064, .topicId = 106,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Medium,
        .prompt =
            "int d[3] = {5, 6, 7};\n"
            "auto [x, y, z] = d;\n"
            "x = 0;\n"
            "std::cout << d[0] << z;\n"
            "\n"
            "Çıktı için hangisi doğrudur?",
        .options = {
            "57, çünkü dizi kopyalanır",
            "07, çünkü x d[0]'ın kendisidir",
            "Derlenmez, diziler parçalanamaz",
            "00"},
        .acceptedAnswers = {"a"},
        .explanation = "auto ile dizi eleman eleman kopyalanır; asıl dizi değişmez.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3065, .topicId = 106,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Medium,
        .prompt = "Hangisi structured binding ile parçalanamaz?",
        .options = {
            "std::pair<int, int>",
            "std::vector<int>",
            "std::array<int, 3>",
            "std::tuple<int, char>"},
        .acceptedAnswers = {"b"},
        .explanation =
            "vector'ün eleman sayısı derleme zamanında bilinmez, bu yüzden parçalanamaz.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3066, .topicId = 106,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Medium,
        .prompt = "Döngüde büyük değerleri yalnızca okuyacaksın. En uygun yazım hangisi?",
        .options = {
            "for (auto [k, v] : m)",
            "for (auto [&k, &v] : m)",
            "for (const auto& [k, v] : m)",
            "for (int [k, v] : m)"},
        .acceptedAnswers = {"c"},
        .explanation = "const auto& hem kopyayı önler hem yanlışlıkla değiştirmeyi engeller.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3067, .topicId = 106,
        .type = QuestionType::Scenario, .difficulty = Difficulty::Medium,
        .prompt =
            "Bir fonksiyon hem en küçük hem en büyük değeri döndürmeli. Çağıran kod da okunaklı "
            "olsun istiyorsun. Ne yaparsın?",
        .options = {
            "İki global değişkene yazarım",
            "Değerleri virgülle birleştirip string döndürürüm",
            "Fonksiyonu iki kez çağırırım",
            "{enKucuk, enBuyuk} üyeli struct döndürüp auto [mn, mx] ile alırım"},
        .acceptedAnswers = {"d"},
        .explanation =
            "Struct döndürmek değerlere isim verir, structured binding de çağrı yerini kısaltır.",
        .baseXp = 25,
    });
    questions.push_back(Question{
        .id = 3068, .topicId = 106,
        .type = QuestionType::Scenario, .difficulty = Difficulty::Medium,
        .prompt =
            "map.insert sonucunda elemanın gerçekten eklenip eklenmediğini öğrenmek istiyorsun. "
            "En okunaklı yol?",
        .options = {
            "auto [konum, eklendi] = m.insert({k, v});",
            "m.insert({k, v}); sonra m.size()'ı elle saymak",
            "m.insert'ü iki kez çağırmak",
            "try-catch kullanmak"},
        .acceptedAnswers = {"a"},
        .explanation =
            "insert, iterator ve bool'dan oluşan bir pair döndürür; ikinci parça eklenme "
            "bilgisidir.",
        .baseXp = 25,
    });
    questions.push_back(Question{
        .id = 3069, .topicId = 106,
        .type = QuestionType::TrueFalse, .difficulty = Difficulty::Medium,
        .prompt = "auto [a, b] = p; satırında a ve b, p'nin üyelerine bağlı referanslardır.",
        .acceptedAnswers = {"2"},
        .explanation = "Önce p'nin gizli bir kopyası oluşur; a ve b o kopyanın parçalarıdır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3070, .topicId = 106,
        .type = QuestionType::TrueFalse, .difficulty = Difficulty::Medium,
        .prompt = "İstenmeyen parça için isim yazmadan boş bırakmak mümkündür: auto [a, ] = p;",
        .acceptedAnswers = {"2"},
        .explanation =
            "Her parçaya isim verilmelidir; kullanılmayacaksa _ gibi bir isim seçilebilir.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3071, .topicId = 106,
        .type = QuestionType::FillBlank, .difficulty = Difficulty::Medium,
        .prompt = "Parçaların asıl nesneye bağlanması için auto'dan sonra _____ işareti yazılır.",
        .acceptedAnswers = {"&"},
        .explanation = "auto& [a, b], kopya yerine referans oluşturur.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3072, .topicId = 106,
        .type = QuestionType::FillBlank, .difficulty = Difficulty::Medium,
        .prompt =
            "map elemanını parçalamadan okumak için anahtara .first, değere ._____ ile erişilir.",
        .acceptedAnswers = {"second"},
        .explanation =
            "Structured binding, first ve second yerine anlamlı isimler kullanmayı sağlar.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3073, .topicId = 106,
        .type = QuestionType::CompleteLine, .difficulty = Difficulty::Medium,
        .prompt =
            "std::pair<int, int> p(1, 1);\n"
            "_____ [a, b] = p;\n"
            "a = 7;\n"
            "std::cout << p.first;\n"
            "\n"
            "Çıktının 7 olması için boşluğa ne yazılmalı?",
        .acceptedAnswers = {"auto&", "auto &"},
        .explanation = "Atamanın p'ye yansıması için referans gerekir.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3074, .topicId = 106,
        .type = QuestionType::FindError, .difficulty = Difficulty::Medium,
        .prompt =
            "1: #include <utility>\n"
            "2: int main() {\n"
            "3:     std::pair<int, int> p(1, 2);\n"
            "4:     const auto [a, b] = p;\n"
            "5:     int c = a + b;\n"
            "6:     a = 5;\n"
            "7:     return c;\n"
            "8: }\n"
            "\n"
            "Hata kaçıncı satırda? (yalnızca satır numarasını yazın)",
        .acceptedAnswers = {"6"},
        .explanation = "const auto ile oluşan parçalar değiştirilemez.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3075, .topicId = 106,
        .type = QuestionType::FixCode, .difficulty = Difficulty::Medium,
        .prompt =
            "Aşağıdaki kodu düzeltin:\n"
            "\n"
            "std::array<int, 3> d = {1, 2, 3};\n"
            "auto [a, b] = d;\n"
            "std::cout << a + b;\n"
            "\n"
            "Dizinin üç elemanı var. Üçüncü parçaya c adını vererek satırı düzelt. Düzeltilmiş satırı yazın.",
        .acceptedAnswers = {"auto [a, b, c] = d;"},
        .explanation = "İsim sayısı eleman sayısına eşit olmalıdır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3076, .topicId = 106,
        .type = QuestionType::OrderCode, .difficulty = Difficulty::Medium,
        .prompt =
            "Önce map tanımlanmak üzere, değerlerin toplamını yazdıran kodu sırala. (numaraları "
            "boşlukla ayırarak yazın)",
        .options = {
            "int t = 0;",
            "t += v;",
            "std::map<int, int> m = {{1, 5}, {2, 6}};",
            "for (const auto& [k, v] : m) {",
            "}\n"
            "std::cout << t;"},
        .acceptedAnswers = {"3 1 4 2 5"},
        .explanation = "Map ve sayaç hazırlanır, döngüde her elemanın değeri toplanır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3077, .topicId = 106,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Hard,
        .prompt =
            "std::map<std::string, int> m = {{\"a\", 1}, {\"b\", 2}};\n"
            "for (auto& [k, v] : m) v *= 10;\n"
            "std::cout << m[\"a\"] + m[\"b\"];\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"30"},
        .explanation = "auto& ile v, map içindeki değerin kendisidir; 10 + 20 = 30.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3078, .topicId = 106,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Hard,
        .prompt =
            "std::set<int> s = {1};\n"
            "auto [it1, eklendi1] = s.insert(2);\n"
            "auto [it2, eklendi2] = s.insert(1);\n"
            "std::cout << *it1 << eklendi1 << *it2 << eklendi2;\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"2110"},
        .explanation =
            "insert bir pair döndürür: elemanı gösteren iterator ve eklenip eklenmediği. 1 zaten "
            "vardı, bu yüzden son değer 0'dır.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3079, .topicId = 106,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Hard,
        .prompt =
            "class Gizli {\n"
            "    int a = 1;\n"
            "    int b = 2;\n"
            "};\n"
            "int main() {\n"
            "    auto [x, y] = Gizli();\n"
            "}\n"
            "\n"
            "Hatanın nedeni nedir?",
        .options = {
            "class anahtar kelimesiyle hiç kullanılamaz",
            "Üyeler private olduğu için erişilemez",
            "Varsayılan değerler yüzünden",
            "Gizli kopyalanamaz"},
        .acceptedAnswers = {"b"},
        .explanation =
            "Parçalanacak sınıfın üyeleri erişilebilir olmalıdır; class'ta varsayılan erişim "
            "private'tır.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3080, .topicId = 106,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Hard,
        .prompt =
            "std::map<int, int> m = {{1, 1}};\n"
            "for (auto& [k, v] : m) {\n"
            "    k = 5;\n"
            "}\n"
            "\n"
            "Neden derlenmez?",
        .options = {
            "v kullanılmamıştır",
            "auto& map ile kullanılamaz",
            "map anahtarları const'tur",
            "k int değildir"},
        .acceptedAnswers = {"c"},
        .explanation = "map elemanı std::pair<const K, V> türündedir; anahtar değiştirilemez.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3081, .topicId = 106,
        .type = QuestionType::Scenario, .difficulty = Difficulty::Hard,
        .prompt =
            "for (auto [isim, puan] : notlar) puan += 5; yazdın ama map'teki puanlar değişmedi. "
            "Neden?",
        .options = {
            "map değerleri her zaman const'tur",
            "+= operatörü int'te çalışmaz",
            "Döngü hiç çalışmadı",
            "Her turda elemanın kopyası değişti; auto& gerekir"},
        .acceptedAnswers = {"d"},
        .explanation = "Referans olmadan parçalar geçici bir kopyaya aittir.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3082, .topicId = 106,
        .type = QuestionType::TrueFalse, .difficulty = Difficulty::Hard,
        .prompt = "Dönüş türü std::tuple olan bir fonksiyonun sonucu doğrudan parçalanabilir.",
        .acceptedAnswers = {"1"},
        .explanation = "auto [a, b, c] = f(); en yaygın kullanımdır.",
        .baseXp = 30,
    });
    // Topic 107: std::optional
    questions.push_back(Question{
        .id = 3083, .topicId = 107,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Easy,
        .prompt =
            "std::optional<int> a = 4;\n"
            "std::optional<int> b;\n"
            "std::cout << a.has_value() << b.has_value();\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"10"},
        .explanation = "a doludur (1), değer verilmeyen b boştur (0).",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3084, .topicId = 107,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Easy,
        .prompt =
            "std::optional<int> a;\n"
            "std::cout << a.value_or(7);\n"
            "a = 3;\n"
            "std::cout << a.value_or(7);\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"73"},
        .explanation = "Boşken yedek değer 7, doluyken içindeki 3 döner.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3085, .topicId = 107,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Easy,
        .prompt = "std::nullopt neyi ifade eder?",
        .options = {
            "Değeri olmayan optional'ı",
            "0 değerini",
            "Boş pointer'ı",
            "Hata kodunu"},
        .acceptedAnswers = {"a"},
        .explanation = "nullopt, optional'ın boş hâlini belirtir; nullptr pointer'lar içindir.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3086, .topicId = 107,
        .type = QuestionType::TrueFalse, .difficulty = Difficulty::Easy,
        .prompt = "std::optional<int> bir int değeri ya da hiçbir şey tutabilir.",
        .acceptedAnswers = {"1"},
        .explanation = "Tür, değerin bulunmayabileceğini açıkça gösterir.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3087, .topicId = 107,
        .type = QuestionType::FillBlank, .difficulty = Difficulty::Easy,
        .prompt = "Boş bir optional döndürmek için return std::_____; yazılır.",
        .acceptedAnswers = {"nullopt", "std::nullopt"},
        .explanation = "nullopt, <optional> başlığında tanımlıdır.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3088, .topicId = 107,
        .type = QuestionType::CompleteLine, .difficulty = Difficulty::Easy,
        .prompt =
            "std::optional<int> o = 6;\n"
            "if (o._____) std::cout << *o;\n"
            "\n"
            "Optional'ın dolu olup olmadığını soran çağrıyı yaz.",
        .acceptedAnswers = {"has_value()"},
        .explanation = "has_value() doluysa true döner; if (o) da aynı anlama gelir.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3089, .topicId = 107,
        .type = QuestionType::FindError, .difficulty = Difficulty::Easy,
        .prompt =
            "1: #include <optional>\n"
            "2: int main() {\n"
            "3:     std::optional<int> a = 5;\n"
            "4:     int b = a.value_or(0);\n"
            "5:     int c = a;\n"
            "6:     return b + c;\n"
            "7: }\n"
            "\n"
            "Hata kaçıncı satırda? (yalnızca satır numarasını yazın)",
        .acceptedAnswers = {"5"},
        .explanation = "optional'dan int'e örtük dönüşüm yoktur.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3090, .topicId = 107,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Medium,
        .prompt =
            "std::optional<int> bol(int a, int b) {\n"
            "    if (b == 0) return std::nullopt;\n"
            "    return a / b;\n"
            "}\n"
            "int main() {\n"
            "    if (auto s = bol(9, 3)) std::cout << *s;\n"
            "    if (!bol(1, 0)) std::cout << \"yok\";\n"
            "}\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"3yok"},
        .explanation = "İlk çağrı 3 içeren optional, ikincisi boş optional döndürür.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3091, .topicId = 107,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Medium,
        .prompt =
            "std::optional<std::string> ad = \"Ada\";\n"
            "std::cout << ad->size();\n"
            "ad.reset();\n"
            "std::cout << ad.has_value();\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"30"},
        .explanation = "-> ile içteki nesnenin üyesine erişilir; reset() optional'ı boşaltır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3092, .topicId = 107,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Medium,
        .prompt =
            "std::optional<int> a = 5;\n"
            "std::optional<int> b;\n"
            "std::cout << (a > b) << (b == std::nullopt);\n"
            "\n"
            "Çıktı ve nedeni?",
        .options = {
            "01; boş optional en büyüktür",
            "11; boş optional her değerden küçük sayılır",
            "Derlenmez; optional'lar karşılaştırılamaz",
            "bad_optional_access fırlatılır"},
        .acceptedAnswers = {"b"},
        .explanation = "Karşılaştırmada boş optional, dolu olandan küçüktür ve nullopt'a eşittir.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3093, .topicId = 107,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Medium,
        .prompt =
            "std::optional<int> o = 5;\n"
            "int x = o;\n"
            "\n"
            "Neden derlenmez?",
        .options = {
            "o const değildir",
            "5 bir optional'a atanamaz",
            "optional<int> kendiliğinden int'e dönüşmez",
            "x auto olmalıdır"},
        .acceptedAnswers = {"c"},
        .explanation =
            "Değerin yokluğu göz ardı edilmesin diye dönüşüm açıkça yapılır: *o, value() veya "
            "value_or().",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3094, .topicId = 107,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Medium,
        .prompt =
            "int döndüren bul() fonksiyonunda -1 yerine std::optional<int> döndürmenin asıl "
            "yararı nedir?",
        .options = {
            "Fonksiyonu daha hızlı yapar",
            "Belleği heap'e taşır",
            "İstisnaları yasaklar",
            "-1'in geçerli bir değer olma olasılığını ortadan kaldırır ve yokluğu türde gösterir"},
        .acceptedAnswers = {"d"},
        .explanation = "Çağıran, imzaya bakınca değerin olmayabileceğini görür.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3095, .topicId = 107,
        .type = QuestionType::Scenario, .difficulty = Difficulty::Medium,
        .prompt =
            "Ayar dosyasında \"tema\" anahtarı olmayabilir; yoksa \"acik\" kullanılacak. ayarOku "
            "std::optional<std::string> döndürüyor. En kısa doğru yazım?",
        .options = {
            "ayarOku(\"tema\").value_or(\"acik\")",
            "*ayarOku(\"tema\")",
            "ayarOku(\"tema\").value()",
            "ayarOku(\"tema\") + \"acik\""},
        .acceptedAnswers = {"a"},
        .explanation = "value_or yokluk durumunda yedek değeri döndürür.",
        .baseXp = 25,
    });
    questions.push_back(Question{
        .id = 3096, .topicId = 107,
        .type = QuestionType::Scenario, .difficulty = Difficulty::Medium,
        .prompt =
            "Kullanıcının ikinci adı olmayabilir, ama boş metin girmiş de olabilir; iki durumu "
            "ayırt etmen gerekiyor. Alanın türü ne olmalı?",
        .options = {
            "std::string",
            "std::optional<std::string>",
            "const char",
            "bool"},
        .acceptedAnswers = {"b"},
        .explanation =
            "optional ile \"hiç girilmedi\" (nullopt) ve \"boş girildi\" (\"\") ayrı durumlardır.",
        .baseXp = 25,
    });
    questions.push_back(Question{
        .id = 3097, .topicId = 107,
        .type = QuestionType::TrueFalse, .difficulty = Difficulty::Medium,
        .prompt = "std::optional içindeki değer heap'te saklanır.",
        .acceptedAnswers = {"2"},
        .explanation = "Değer optional nesnesinin içinde durur; bellek ayırması yapılmaz.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3098, .topicId = 107,
        .type = QuestionType::TrueFalse, .difficulty = Difficulty::Medium,
        .prompt = "value_or, optional boşken içine yedek değeri yazar.",
        .acceptedAnswers = {"2"},
        .explanation = "Yalnızca yedek değeri döndürür; optional boş kalmaya devam eder.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3099, .topicId = 107,
        .type = QuestionType::FillBlank, .difficulty = Difficulty::Medium,
        .prompt =
            "optional doluysa değeri, boşsa verilen yedeği döndüren üye fonksiyon _____ 'dur.",
        .acceptedAnswers = {"value_or", "value_or()"},
        .explanation = "value_or, if-else yazmadan yedek değer sağlar.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3100, .topicId = 107,
        .type = QuestionType::FillBlank, .difficulty = Difficulty::Medium,
        .prompt = "Bir optional'ı boşaltan üye fonksiyon _____() fonksiyonudur.",
        .acceptedAnswers = {"reset"},
        .explanation = "o = std::nullopt; yazmak da aynı işi görür.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3101, .topicId = 107,
        .type = QuestionType::CompleteLine, .difficulty = Difficulty::Medium,
        .prompt =
            "_____ bul(int x) {\n"
            "    if (x > 0) return x;\n"
            "    return std::nullopt;\n"
            "}\n"
            "int main() { std::cout << bul(3).value() << bul(-1).has_value(); }\n"
            "\n"
            "Fonksiyonun dönüş türü ne olmalı?",
        .acceptedAnswers = {"std::optional<int>"},
        .explanation = "Hem int hem nullopt döndürebilen tür std::optional<int>'tir.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3102, .topicId = 107,
        .type = QuestionType::FindError, .difficulty = Difficulty::Medium,
        .prompt =
            "1: #include <optional>\n"
            "2: std::optional<int> f(bool b) {\n"
            "3:     if (b) return 1;\n"
            "4:     return nullptr;\n"
            "5: }\n"
            "6: int main() {\n"
            "7:     return f(true).value();\n"
            "8: }\n"
            "\n"
            "Hata kaçıncı satırda? (yalnızca satır numarasını yazın)",
        .acceptedAnswers = {"4"},
        .explanation = "Boş optional std::nullopt ile gösterilir; nullptr int'e dönüşmez.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3103, .topicId = 107,
        .type = QuestionType::FixCode, .difficulty = Difficulty::Medium,
        .prompt =
            "Aşağıdaki kodu düzeltin:\n"
            "\n"
            "std::optional<std::string> ad = \"Ada\";\n"
            "std::cout << ad.size();\n"
            "\n"
            "size() optional'ın değil, içindeki string'in üyesidir. Satırı -> kullanarak düzelt. Düzeltilmiş satırı yazın.",
        .acceptedAnswers = {"std::cout << ad->size();", "std::cout << (*ad).size();", "std::cout << ad.value().size();"},
        .explanation = "-> operatörü optional'ın içindeki nesneye ulaşır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3104, .topicId = 107,
        .type = QuestionType::OrderCode, .difficulty = Difficulty::Medium,
        .prompt =
            "Sıfıra bölmeyi güvenle ele alan programı sırala. (numaraları boşlukla ayırarak "
            "yazın)",
        .options = {
            "std::optional<int> bol(int a, int b) {",
            "return a / b;",
            "if (b == 0) return std::nullopt;",
            "int main() {\n"
            "    std::cout << bol(8, 2).value_or(0);\n"
            "}",
            "}"},
        .acceptedAnswers = {"1 3 2 5 4"},
        .explanation = "Bölmeden önce sıfır denetimi yapılmalıdır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3105, .topicId = 107,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Hard,
        .prompt =
            "std::optional<bool> o = false;\n"
            "if (o) std::cout << \"dolu\";\n"
            "if (o && !*o) std::cout << \"yanlis\";\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"doluyanlis"},
        .explanation =
            "if (o) doluluğu denetler, içindeki false değerini değil. Değer için *o gerekir.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3106, .topicId = 107,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Hard,
        .prompt =
            "std::optional<int> o;\n"
            "try {\n"
            "    std::cout << o.value();\n"
            "} catch (const std::bad_optional_access&) {\n"
            "    std::cout << \"bos\";\n"
            "}\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"bos"},
        .explanation = "value() boş optional'da std::bad_optional_access fırlatır.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3107, .topicId = 107,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Hard,
        .prompt =
            "std::optional<int> o;\n"
            "int x = *o;\n"
            "\n"
            "Bu kod için hangisi doğrudur?",
        .options = {
            "bad_optional_access fırlatır",
            "x kesinlikle 0 olur",
            "Tanımsız davranıştır",
            "Derlenmez"},
        .acceptedAnswers = {"c"},
        .explanation =
            "operator* denetim yapmaz. Denetimli erişim için value() ya da önce has_value() "
            "kullanılır.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3108, .topicId = 107,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Hard,
        .prompt =
            "std::optional<std::vector<int>> o;\n"
            "o.emplace(3, 7);\n"
            "std::cout << o->size() << (*o)[0];\n"
            "\n"
            "emplace burada ne yapar?",
        .options = {
            "3 ve 7'yi iki eleman olarak ekler",
            "Yeni bir optional döndürür",
            "Derlenmez",
            "Vector'ü 3 tane 7 ile optional'ın içinde kurar"},
        .acceptedAnswers = {"d"},
        .explanation = "emplace argümanları doğrudan T'nin kurucusuna iletir: vector(3, 7).",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3109, .topicId = 107,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Hard,
        .prompt = "sizeof(std::optional<int>) neden genellikle 8'dir?",
        .options = {
            "int'in yanında doluluk bilgisi ve hizalama boşluğu vardır",
            "İki int saklar",
            "Bir pointer tutar",
            "Sanal fonksiyon tablosu vardır"},
        .acceptedAnswers = {"a"},
        .explanation = "Değer nesnenin içinde durur; ek bir bool ve hizalama 4 byte daha ekler.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3110, .topicId = 107,
        .type = QuestionType::Scenario, .difficulty = Difficulty::Hard,
        .prompt =
            "Bir işlem başarısız olduğunda çağıranın nedenini de bilmesi gerekiyor (ağ mı, yetki "
            "mi?). std::optional yeterli mi?",
        .options = {
            "Evet, nullopt içinde hata kodu vardır",
            "Hayır, yalnızca yokluğu bildirir; hata bilgisi taşıyan tür veya istisna gerekir",
            "Evet, value() nedeni yazdırır",
            "Hayır, optional yalnızca int tutar"},
        .acceptedAnswers = {"b"},
        .explanation =
            "optional \"var ya da yok\" der. Neden de gerekiyorsa istisna, variant veya özel bir "
            "sonuç türü uygundur.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3111, .topicId = 107,
        .type = QuestionType::TrueFalse, .difficulty = Difficulty::Hard,
        .prompt = "C++20'de std::optional<int&> geçerli bir türdür.",
        .acceptedAnswers = {"2"},
        .explanation =
            "Referans tutan optional C++20'de yoktur; pointer veya std::reference_wrapper "
            "kullanılabilir.",
        .baseXp = 30,
    });
    // Topic 108: std::variant
    questions.push_back(Question{
        .id = 3112, .topicId = 108,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Easy,
        .prompt =
            "std::variant<int, double, char> v = 'x';\n"
            "std::cout << v.index();\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"2"},
        .explanation = "char listede üçüncü sıradadır ve indeksler 0'dan başlar.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3113, .topicId = 108,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Easy,
        .prompt = "std::variant<int, std::string> aynı anda ne tutabilir?",
        .options = {
            "İkisini birden",
            "Herhangi bir türü",
            "int veya std::string'den yalnızca birini",
            "Yalnızca int'i"},
        .acceptedAnswers = {"c"},
        .explanation = "variant tek seferde bir seçenek tutar ve hangisi olduğunu bilir.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3114, .topicId = 108,
        .type = QuestionType::TrueFalse, .difficulty = Difficulty::Easy,
        .prompt = "std::variant boş bir türler listesiyle kullanılabilir.",
        .acceptedAnswers = {"2"},
        .explanation = "En az bir seçenek gerekir; boşluk durumu için std::monostate eklenir.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3115, .topicId = 108,
        .type = QuestionType::FillBlank, .difficulty = Difficulty::Easy,
        .prompt = "Etkin türün listedeki sırasını veren üye fonksiyon _____() fonksiyonudur.",
        .acceptedAnswers = {"index"},
        .explanation = "İndeksler 0'dan başlar.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3116, .topicId = 108,
        .type = QuestionType::CompleteLine, .difficulty = Difficulty::Easy,
        .prompt =
            "std::variant<int, std::string> v = std::string(\"ev\");\n"
            "std::cout << std::_____(v);\n"
            "\n"
            "Tutulan metni okumak için boşluğu doldur.",
        .acceptedAnswers = {"get<std::string>"},
        .explanation = "Tür, açılı ayraç içinde belirtilir.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3117, .topicId = 108,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Medium,
        .prompt =
            "std::variant<int, std::string> v;\n"
            "std::cout << v.index() << std::get<int>(v);\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"00"},
        .explanation = "Varsayılan kurulan variant ilk türü tutar: değeri 0 olan bir int.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3118, .topicId = 108,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Medium,
        .prompt =
            "std::variant<int, std::string> v = 5;\n"
            "if (std::get_if<std::string>(&v)) std::cout << \"metin\";\n"
            "else std::cout << \"degil\";\n"
            "v = \"abc\";\n"
            "std::cout << std::get<std::string>(v).size();\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"degil3"},
        .explanation =
            "get_if tür uyuşmazsa nullptr döner. Atamadan sonra etkin tür std::string'dir.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3119, .topicId = 108,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Medium,
        .prompt =
            "std::variant<int, std::string> v = 3;\n"
            "std::cout << std::get<double>(v);\n"
            "\n"
            "Ne olur?",
        .options = {
            "3 yazar",
            "bad_variant_access fırlatır",
            "0 yazar",
            "Derlenmez, double listede yoktur"},
        .acceptedAnswers = {"d"},
        .explanation = "İstenen tür listede hiç yoksa hata derleme zamanında yakalanır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3120, .topicId = 108,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Medium,
        .prompt =
            "std::variant<int, std::string> v = 1;\n"
            "std::cout << v;\n"
            "\n"
            "Neden derlenmez?",
        .options = {
            "variant için operator<< tanımlı değildir",
            "v boş olduğu için",
            "int yazdırılamaz",
            "iostream eksiktir"},
        .acceptedAnswers = {"a"},
        .explanation = "İçerideki değere get veya visit ile ulaşıp onu yazdırmak gerekir.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3121, .topicId = 108,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Medium,
        .prompt = "union yerine std::variant kullanmanın yararı nedir?",
        .options = {
            "Daha fazla bellek kullanmaz",
            "Etkin türü bilir ve nesneyi doğru şekilde yok eder",
            "Türlerin hepsini aynı anda tutar",
            "Sanal fonksiyon gerektirir"},
        .acceptedAnswers = {"b"},
        .explanation =
            "union'da hangi üyenin etkin olduğunu programcı izlemek zorundadır; yanlış okuma "
            "tanımsız davranıştır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3122, .topicId = 108,
        .type = QuestionType::Scenario, .difficulty = Difficulty::Medium,
        .prompt =
            "JSON benzeri bir değer sayı, metin veya bool olabilir. Tür güvenli biçimde nasıl "
            "saklarsın?",
        .options = {
            "void*",
            "Üç ayrı üye ve bir int etiket",
            "std::variant<double, std::string, bool>",
            "std::string'e çevirerek"},
        .acceptedAnswers = {"c"},
        .explanation = "variant hem etkin türü izler hem yanlış erişimi yakalar.",
        .baseXp = 25,
    });
    questions.push_back(Question{
        .id = 3123, .topicId = 108,
        .type = QuestionType::Scenario, .difficulty = Difficulty::Medium,
        .prompt =
            "Değerin int olup olmadığını bilmiyorsun ve istisna istemiyorsun. Hangi yol uygun?",
        .options = {
            "std::get<int>(v)",
            "(int)v",
            "v.index() + 1",
            "if (auto* p = std::get_if<int>(&v))"},
        .acceptedAnswers = {"d"},
        .explanation = "get_if tür uyuşmazsa nullptr döndürür.",
        .baseXp = 25,
    });
    questions.push_back(Question{
        .id = 3124, .topicId = 108,
        .type = QuestionType::TrueFalse, .difficulty = Difficulty::Medium,
        .prompt = "std::get<int>(v), v içinde double varsa onu int'e dönüştürür.",
        .acceptedAnswers = {"2"},
        .explanation = "Dönüşüm yapılmaz; std::bad_variant_access fırlatılır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3125, .topicId = 108,
        .type = QuestionType::TrueFalse, .difficulty = Difficulty::Medium,
        .prompt = "Bir variant'ın boyutu en az en büyük seçeneğinin boyutu kadardır.",
        .acceptedAnswers = {"1"},
        .explanation = "Değer nesnenin içinde durur; ayrıca etkin türün indeksi saklanır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3126, .topicId = 108,
        .type = QuestionType::FillBlank, .difficulty = Difficulty::Medium,
        .prompt = "Tutulan türe göre uygun fonksiyonu çağıran standart fonksiyon std::_____ 'tir.",
        .acceptedAnswers = {"visit", "std::visit"},
        .explanation = "visit bütün seçeneklerin ele alınmasını zorunlu kılar.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3127, .topicId = 108,
        .type = QuestionType::FillBlank, .difficulty = Difficulty::Medium,
        .prompt = "v'nin int tutup tutmadığını soran fonksiyon std::_____<int>(v) fonksiyonudur.",
        .acceptedAnswers = {"holds_alternative", "std::holds_alternative"},
        .explanation = "holds_alternative yalnızca bool döndürür, değere erişmez.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3128, .topicId = 108,
        .type = QuestionType::CompleteLine, .difficulty = Difficulty::Medium,
        .prompt =
            "std::variant<int, double> v = 2.5;\n"
            "std::_____([](auto x) { std::cout << x * 2; }, v);\n"
            "\n"
            "Etkin tür ne olursa olsun lambda'yı çağıracak fonksiyonu yaz.",
        .acceptedAnswers = {"visit"},
        .explanation = "auto parametre, her seçenek için ayrı bir gövde üretir.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3129, .topicId = 108,
        .type = QuestionType::FindError, .difficulty = Difficulty::Medium,
        .prompt =
            "1: #include <string>\n"
            "2: #include <variant>\n"
            "3: int main() {\n"
            "4:     std::variant<int, std::string> v = 1;\n"
            "5:     int a = std::get<int>(v);\n"
            "6:     v = std::string(\"x\");\n"
            "7:     char c = std::get<char>(v);\n"
            "8:     return a + c;\n"
            "9: }\n"
            "\n"
            "Hata kaçıncı satırda? (yalnızca satır numarasını yazın)",
        .acceptedAnswers = {"7"},
        .explanation = "char seçenekler arasında değildir; hata derleme zamanında yakalanır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3130, .topicId = 108,
        .type = QuestionType::FindError, .difficulty = Difficulty::Medium,
        .prompt =
            "1: #include <variant>\n"
            "2: int main() {\n"
            "3:     std::variant<int, double> v = 3;\n"
            "4:     int a = std::get<int>(v);\n"
            "5:     int b = v;\n"
            "6:     return a + b;\n"
            "7: }\n"
            "\n"
            "Hata kaçıncı satırda? (yalnızca satır numarasını yazın)",
        .acceptedAnswers = {"5"},
        .explanation = "variant kendiliğinden içindeki türe dönüşmez.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3131, .topicId = 108,
        .type = QuestionType::FixCode, .difficulty = Difficulty::Medium,
        .prompt =
            "Aşağıdaki kodu düzeltin:\n"
            "\n"
            "std::variant<int, std::string> v = 4;\n"
            "if (auto* p = std::get_if<int>(v)) std::cout << *p;\n"
            "\n"
            "get_if variant'ın kendisini değil adresini ister. Satırı düzelt. Düzeltilmiş satırı yazın.",
        .acceptedAnswers = {"if (auto* p = std::get_if<int>(&v)) std::cout << *p;"},
        .explanation = "&v ile adres verilir; tür uyuşmazsa sonuç nullptr olur.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3132, .topicId = 108,
        .type = QuestionType::OrderCode, .difficulty = Difficulty::Medium,
        .prompt = "Çıktısı 05 olacak şekilde sırala. (numaraları boşlukla ayırarak yazın)",
        .options = {
            "std::cout << v.index();",
            "v = std::string(\"a\");",
            "std::variant<int, std::string> v = 1;",
            "std::cout << v.index() + 4;"},
        .acceptedAnswers = {"3 1 2 4"},
        .explanation = "İlk yazdırmada etkin tür int (0), atamadan sonra std::string (1 + 4) olur.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3133, .topicId = 108,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Hard,
        .prompt =
            "std::variant<int, double> v = 2;\n"
            "try {\n"
            "    std::cout << std::get<double>(v);\n"
            "} catch (const std::bad_variant_access&) {\n"
            "    std::cout << \"yanlis tur\";\n"
            "}\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"yanlis tur"},
        .explanation = "v int tutmaktadır. get dönüşüm yapmaz, tür uyuşmazsa istisna fırlatır.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3134, .topicId = 108,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Hard,
        .prompt =
            "struct Kare { int k; int alan() const { return k * k; } };\n"
            "struct Dik { int a, b; int alan() const { return a * b; } };\n"
            "int main() {\n"
            "    std::vector<std::variant<Kare, Dik>> v = {Kare{3}, Dik{2, 5}};\n"
            "    int t = 0;\n"
            "    for (const auto& s : v) t += std::visit([](const auto& x) { return x.alan(); }, s);\n"
            "    std::cout << t;\n"
            "}\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"19"},
        .explanation =
            "visit her elemanda doğru alan() fonksiyonunu çağırır: 9 + 10. Sanal fonksiyon "
            "gerekmez.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3135, .topicId = 108,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Hard,
        .prompt =
            "template <class... Ts> struct Asiri : Ts... { using Ts::operator()...; };\n"
            "int main() {\n"
            "    std::variant<int, std::string> v = 8;\n"
            "    std::visit(Asiri{\n"
            "        [](int x) { std::cout << \"sayi\" << x; },\n"
            "        [](const std::string& s) { std::cout << \"metin\" << s; }}, v);\n"
            "}\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"sayi8"},
        .explanation =
            "Lambda'ları tek nesnede birleştiren bu kalıp, visit'in etkin türe uyan lambda'yı "
            "seçmesini sağlar.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3136, .topicId = 108,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Hard,
        .prompt =
            "std::variant<int, std::string> v = 3;\n"
            "std::visit([](int x) { std::cout << x; }, v);\n"
            "\n"
            "v int tutuyor ama kod derlenmiyor. Neden?",
        .options = {
            "Lambda std::string durumunu ele almıyor",
            "visit yalnızca double ile çalışır",
            "v const olmalı",
            "Lambda değer döndürmeli"},
        .acceptedAnswers = {"a"},
        .explanation =
            "visit'e verilen fonksiyon bütün olası türlerle çağrılabilir olmalıdır; unutulan tür "
            "derleme hatasıdır.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3137, .topicId = 108,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Hard,
        .prompt =
            "std::variant<std::monostate, int> v;\n"
            "std::cout << v.index();\n"
            "v = 7;\n"
            "std::cout << v.index();\n"
            "\n"
            "std::monostate burada ne işe yarar?",
        .options = {
            "int'i const yapar",
            "\"Henüz değer yok\" durumunu temsil eden boş türdür",
            "Thread güvenliği sağlar",
            "Belleği sıfırlar"},
        .acceptedAnswers = {"b"},
        .explanation =
            "Varsayılan kurulan variant ilk türü tuttuğundan monostate boş bir başlangıç durumu "
            "sağlar.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3138, .topicId = 108,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Hard,
        .prompt = "variant ile kalıtım arasında seçim yaparken hangisi variant'ı destekler?",
        .options = {
            "Türler eklentilerle sonradan eklenecektir",
            "Nesneler taban sınıf pointer'ıyla paylaşılacaktır",
            "Olası türler önceden bellidir ve az sayıdadır",
            "Taban sınıfta ortak veri çoktur"},
        .acceptedAnswers = {"c"},
        .explanation =
            "variant kapalı bir tür kümesi içindir; türler sonradan çoğalacaksa kalıtım daha "
            "uygundur.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3139, .topicId = 108,
        .type = QuestionType::Scenario, .difficulty = Difficulty::Hard,
        .prompt =
            "variant'a yeni bir tür ekleyeceksin ve onu işlemeyi unuttuğun yerleri derleyicinin "
            "göstermesini istiyorsun. Erişimi nasıl yazmalıydın?",
        .options = {
            "index() üzerinde default'lu switch ile",
            "std::get ve try-catch ile",
            "if-else zinciri ve son else ile",
            "Her tür için ayrı lambda veren std::visit ile"},
        .acceptedAnswers = {"d"},
        .explanation =
            "Ele alınmayan tür visit'te derleme hatası verir; default ve son else ise sessizce "
            "yutar.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3140, .topicId = 108,
        .type = QuestionType::TrueFalse, .difficulty = Difficulty::Hard,
        .prompt =
            "std::visit ile çağrılan generic lambda'nın bütün türler için aynı türü döndürmesi "
            "gerekir.",
        .acceptedAnswers = {"1"},
        .explanation =
            "visit'in tek bir dönüş türü vardır; dallar farklı tür döndürürse kod derlenmez.",
        .baseXp = 30,
    });
    // Topic 109: std::string_view
    questions.push_back(Question{
        .id = 3141, .topicId = 109,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Easy,
        .prompt =
            "std::string_view s = \"kalemlik\";\n"
            "std::cout << s.substr(0, 5) << s.size();\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"kalem8"},
        .explanation = "substr ilk beş karaktere bakan yeni bir görünüm verir; s değişmez.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3142, .topicId = 109,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Easy,
        .prompt = "std::string_view kabaca nelerden oluşur?",
        .options = {
            "Bir pointer ve bir uzunluk",
            "Karakterlerin kopyası",
            "Bir std::string ve sayaç",
            "Yalnızca bir char"},
        .acceptedAnswers = {"a"},
        .explanation = "Bu yüzden kopyalanması çok ucuzdur ve değerle geçirilir.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3143, .topicId = 109,
        .type = QuestionType::TrueFalse, .difficulty = Difficulty::Easy,
        .prompt = "std::string_view baktığı metnin belleğine sahiptir.",
        .acceptedAnswers = {"2"},
        .explanation = "Sahip değildir; yalnızca bakar. Metnin yaşamasından çağıran sorumludur.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3144, .topicId = 109,
        .type = QuestionType::FillBlank, .difficulty = Difficulty::Easy,
        .prompt = "string_view kullanmak için <_____> başlığı eklenir.",
        .acceptedAnswers = {"string_view"},
        .explanation = "Başlık adı türle aynıdır ve C++17 ile gelmiştir.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3145, .topicId = 109,
        .type = QuestionType::CompleteLine, .difficulty = Difficulty::Easy,
        .prompt =
            "std::size_t uzunluk(_____ s) { return s.size(); }\n"
            "int main() {\n"
            "    std::string a = \"dort\";\n"
            "    std::cout << uzunluk(a) << uzunluk(\"iki\");\n"
            "}\n"
            "\n"
            "Metni kopyalamadan yalnızca okuyan parametre türünü yaz.",
        .acceptedAnswers = {"std::string_view"},
        .explanation = "Hem std::string hem sabit metin string_view'a dönüşür.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3146, .topicId = 109,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Medium,
        .prompt =
            "std::string_view s = \"  ab\";\n"
            "s.remove_prefix(2);\n"
            "std::cout << s << s.size();\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"ab2"},
        .explanation = "remove_prefix metni değiştirmez; görünümün başlangıcını ileri kaydırır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3147, .topicId = 109,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Medium,
        .prompt =
            "std::string m = \"kitap\";\n"
            "std::string_view g = m;\n"
            "m[0] = 'K';\n"
            "std::cout << g;\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"Kitap"},
        .explanation = "Görünüm kopya tutmaz, aynı belleğe bakar; değişiklik görünür.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3148, .topicId = 109,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Medium,
        .prompt =
            "std::string_view a = \"elma\";\n"
            "std::string b = \"elma\";\n"
            "std::cout << (a == b) << a.starts_with(\"el\") << a.ends_with(\"x\");\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"110"},
        .explanation = "== içeriği karşılaştırır. starts_with ve ends_with C++20 ile gelmiştir.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3149, .topicId = 109,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Medium,
        .prompt =
            "std::string_view v = \"abc\";\n"
            "v[0] = 'x';\n"
            "\n"
            "Neden derlenmez?",
        .options = {
            "v boş olduğu için",
            "string_view salt okunurdur",
            "'x' yerine \"x\" yazılmalıdır",
            "operator[] tanımlı değildir"},
        .acceptedAnswers = {"b"},
        .explanation = "string_view'ın operator[] fonksiyonu const char& döndürür.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3150, .topicId = 109,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Medium,
        .prompt =
            "std::string_view v = \"abc\";\n"
            "std::string s = v;\n"
            "\n"
            "Hatanın nedeni ve çözümü nedir?",
        .options = {
            "string_view string'e hiç dönüşemez",
            "v const olmalı",
            "Dönüşüm açık yapılmalı: std::string s(v);",
            "abc çok kısa"},
        .acceptedAnswers = {"c"},
        .explanation = "Kopya maliyeti gizli kalmasın diye bu kurucu explicit'tir.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3151, .topicId = 109,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Medium,
        .prompt =
            "Yalnızca okunan bir metin parametresi için string_view, const std::string&'e göre "
            "ne kazandırır?",
        .options = {
            "Metni değiştirme izni",
            "Sonunda \\0 garantisi",
            "Metnin ömrünü uzatma",
            "\"...\" sabitleri geçici std::string oluşturmadan geçirilir"},
        .acceptedAnswers = {"d"},
        .explanation =
            "const std::string& parametresine sabit metin verilince geçici bir std::string "
            "kurulması gerekir.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3152, .topicId = 109,
        .type = QuestionType::Scenario, .difficulty = Difficulty::Medium,
        .prompt =
            "Büyük bir log satırını parçalara ayırıp her parçayı yalnızca karşılaştıracaksın; "
            "satır işlem boyunca bellekte. En verimli seçim?",
        .options = {
            "Parçaları std::string_view ile almak",
            "Her parça için std::string oluşturmak",
            "Satırı her seferinde dosyadan okumak",
            "char dizisine strcpy ile kopyalamak"},
        .acceptedAnswers = {"a"},
        .explanation = "Kaynak metin yaşadığı sürece görünümler kopyasız ve güvenlidir.",
        .baseXp = 25,
    });
    questions.push_back(Question{
        .id = 3153, .topicId = 109,
        .type = QuestionType::Scenario, .difficulty = Difficulty::Medium,
        .prompt =
            "Fonksiyonun hem std::string hem \"sabit\" hem de başka bir metnin parçasını "
            "kopyasız kabul etmeli. Parametre?",
        .options = {
            "std::string metin",
            "std::string_view metin",
            "char* metin",
            "std::string& metin"},
        .acceptedAnswers = {"b"},
        .explanation = "string_view üçünü de kopyasız karşılar.",
        .baseXp = 25,
    });
    questions.push_back(Question{
        .id = 3154, .topicId = 109,
        .type = QuestionType::TrueFalse, .difficulty = Difficulty::Medium,
        .prompt = "string_view::substr() karakterleri kopyalamaz.",
        .acceptedAnswers = {"1"},
        .explanation =
            "Yalnızca başlangıç ve uzunluk değişir; std::string::substr ise yeni bir metin "
            "oluşturur.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3155, .topicId = 109,
        .type = QuestionType::TrueFalse, .difficulty = Difficulty::Medium,
        .prompt = "std::string_view değerle (by value) geçirilmelidir.",
        .acceptedAnswers = {"1"},
        .explanation = "İki makine kelimesi boyutundadır; referansla geçirmek yarar sağlamaz.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3156, .topicId = 109,
        .type = QuestionType::FillBlank, .difficulty = Difficulty::Medium,
        .prompt = "Görünümün başından n karakteri atan üye fonksiyon _____(n) fonksiyonudur.",
        .acceptedAnswers = {"remove_prefix"},
        .explanation = "Sondan atmak için remove_suffix kullanılır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3157, .topicId = 109,
        .type = QuestionType::CompleteLine, .difficulty = Difficulty::Medium,
        .prompt =
            "std::string_view v = \"merhaba\";\n"
            "std::string s = _____;\n"
            "std::cout << s + \"!\";\n"
            "\n"
            "v'den açık dönüşümle bir std::string oluştur.",
        .acceptedAnswers = {"std::string(v)", "std::string{v}"},
        .explanation = "Kopya oluşturan dönüşüm açıkça yazılır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3158, .topicId = 109,
        .type = QuestionType::FindError, .difficulty = Difficulty::Medium,
        .prompt =
            "1: #include <string>\n"
            "2: #include <string_view>\n"
            "3: int main() {\n"
            "4:     std::string s = \"abc\";\n"
            "5:     std::string_view v = s;\n"
            "6:     v = \"xyz\";\n"
            "7:     v[1] = 'q';\n"
            "8:     return 0;\n"
            "9: }\n"
            "\n"
            "Hata kaçıncı satırda? (yalnızca satır numarasını yazın)",
        .acceptedAnswers = {"7"},
        .explanation =
            "Görünümün neye baktığı değiştirilebilir (6. satır) ama karakterleri değiştirilemez.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3159, .topicId = 109,
        .type = QuestionType::FindError, .difficulty = Difficulty::Medium,
        .prompt =
            "1: #include <string>\n"
            "2: #include <string_view>\n"
            "3: void yaz(const std::string& s) {}\n"
            "4: int main() {\n"
            "5:     std::string_view v = \"abc\";\n"
            "6:     yaz(\"abc\");\n"
            "7:     yaz(v);\n"
            "8: }\n"
            "\n"
            "Hata kaçıncı satırda? (yalnızca satır numarasını yazın)",
        .acceptedAnswers = {"7"},
        .explanation =
            "string_view'dan std::string'e örtük dönüşüm yoktur; yaz(std::string(v)) gerekir.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3160, .topicId = 109,
        .type = QuestionType::OrderCode, .difficulty = Difficulty::Medium,
        .prompt = "İkinci kelimeyi yazdıran kodu sırala. (numaraları boşlukla ayırarak yazın)",
        .options = {
            "std::cout << g;",
            "g = g.substr(g.find(' ') + 1);",
            "std::string metin = \"ali veli\";",
            "std::string_view g = metin;"},
        .acceptedAnswers = {"3 4 2 1"},
        .explanation = "Önce kaynak metin, sonra ona bakan görünüm, sonra daraltma gelir.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3161, .topicId = 109,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Hard,
        .prompt =
            "void f(const std::string&) { std::cout << \"S\"; }\n"
            "void f(std::string_view) { std::cout << \"V\"; }\n"
            "int main() {\n"
            "    std::string s = \"a\";\n"
            "    std::string_view v = s;\n"
            "    f(s);\n"
            "    f(v);\n"
            "}\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"SV"},
        .explanation =
            "s tam olarak const std::string&'e uyar; v ise std::string'e kendiliğinden dönüşmez, "
            "görünüm sürümü seçilir.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3162, .topicId = 109,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Hard,
        .prompt =
            "std::string_view s = \"ad=Ada\";\n"
            "auto esit = s.find('=');\n"
            "std::cout << s.substr(esit + 1) << s.substr(0, esit).size();\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"Ada2"},
        .explanation = "= işaretinin sağı değer, solu anahtardır. Hiçbir metin kopyalanmaz.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3163, .topicId = 109,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Hard,
        .prompt =
            "std::string_view selam() {\n"
            "    std::string s = \"merhaba dunya, nasilsin\";\n"
            "    return s;\n"
            "}\n"
            "\n"
            "Bu fonksiyondaki sorun nedir?",
        .options = {
            "string'den string_view'a dönüşüm yoktur",
            "Metin çok uzundur",
            "Yok olan yerel metne bakan bir görünüm döner",
            "return için std::move gerekir"},
        .acceptedAnswers = {"c"},
        .explanation = "s fonksiyon bitince yok olur. Dönüş türü std::string olmalıdır.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3164, .topicId = 109,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Hard,
        .prompt =
            "std::string a = \"uzunca bir metin parcasi\";\n"
            "std::string_view v = a + \"!\";\n"
            "std::cout << v.size();\n"
            "\n"
            "v için hangisi doğrudur?",
        .options = {
            "a ile aynı belleğe bakar",
            "! işaretinin kopyasını tutar",
            "Derlenmez",
            "Satır bitince yok olan geçici string'e bakar"},
        .acceptedAnswers = {"d"},
        .explanation =
            "a + \"!\" geçici bir std::string'dir ve satır sonunda yok olur; v dangling kalır.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3165, .topicId = 109,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Hard,
        .prompt = "string_view::data() sonucunu bir C fonksiyonuna vermek neden riskli olabilir?",
        .options = {
            "Sonunda '\\0' olmayabilir",
            "Her zaman nullptr'dir",
            "Yalnızca okunamaz",
            "Belleği serbest bırakır"},
        .acceptedAnswers = {"a"},
        .explanation =
            "Görünüm metnin ortasına bakıyor olabilir; C fonksiyonu '\\0' bulana kadar taşar.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3166, .topicId = 109,
        .type = QuestionType::Scenario, .difficulty = Difficulty::Hard,
        .prompt =
            "Kullanici sınıfı, kurucusuna gelen ismi yıllarca saklayacak. Üye türü ne olmalı?",
        .options = {
            "std::string_view, çünkü daha hızlıdır",
            "std::string, çünkü sahip olması gerekir",
            "const char*, çünkü küçüktür",
            "std::string_view&"},
        .acceptedAnswers = {"b"},
        .explanation =
            "Saklanan veri sahiplik ister. string_view'ın baktığı metin kurucu bitince yok "
            "olabilir.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3167, .topicId = 109,
        .type = QuestionType::TrueFalse, .difficulty = Difficulty::Hard,
        .prompt =
            "string_view, baktığı std::string'e push_back yapıldıktan sonra güvenle "
            "kullanılabilir.",
        .acceptedAnswers = {"2"},
        .explanation =
            "Ekleme belleğin yeniden ayrılmasına yol açabilir; görünüm eski adrese bakar.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3168, .topicId = 109,
        .type = QuestionType::FillBlank, .difficulty = Difficulty::Hard,
        .prompt = "Baktığı nesne yok olmuş görünüm, referans veya pointer'a İngilizce _____ denir.",
        .acceptedAnswers = {"dangling"},
        .explanation = "Dangling görünümü okumak tanımsız davranıştır.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3169, .topicId = 109,
        .type = QuestionType::FixCode, .difficulty = Difficulty::Hard,
        .prompt =
            "Aşağıdaki kodu düzeltin:\n"
            "\n"
            "std::string_view ad = \"Ada\";\n"
            "std::string tam = \"Sayin \" + ad;\n"
            "std::cout << tam;\n"
            "\n"
            "C++20'de metin sabiti ile string_view toplanamaz. ad'ı std::string'e çevirerek düzelt. Düzeltilmiş satırı yazın.",
        .acceptedAnswers = {"std::string tam = \"Sayin \" + std::string(ad);"},
        .explanation =
            "Toplama için işlenenlerden en az biri std::string olmalı ve string_view açıkça "
            "çevrilmelidir.",
        .baseXp = 30,
    });
    // Topic 110: std::chrono
    questions.push_back(Question{
        .id = 3170, .topicId = 110,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Easy,
        .prompt =
            "using namespace std::chrono_literals;\n"
            "auto s = 2min;\n"
            "std::cout << std::chrono::seconds(s).count();\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"120"},
        .explanation = "Dakikadan saniyeye dönüşüm kayıpsızdır: 2 × 60.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3171, .topicId = 110,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Easy,
        .prompt = "İki zaman noktasının farkı hangi kavramı verir?",
        .options = {
            "Saat (clock)",
            "Zaman noktası (time_point)",
            "Süre (duration)",
            "Takvim günü"},
        .acceptedAnswers = {"c"},
        .explanation = "t1 - t0 bir duration'dır; birimi saate bağlıdır.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3172, .topicId = 110,
        .type = QuestionType::TrueFalse, .difficulty = Difficulty::Easy,
        .prompt = "std::chrono ile 1s ve 1000ms eşit kabul edilir.",
        .acceptedAnswers = {"1"},
        .explanation = "Karşılaştırma ortak birimde yapılır.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3173, .topicId = 110,
        .type = QuestionType::FillBlank, .difficulty = Difficulty::Easy,
        .prompt = "Bir sürenin ham sayısal değerini veren üye fonksiyon _____() fonksiyonudur.",
        .acceptedAnswers = {"count"},
        .explanation = "count() birimsiz sayıyı döndürür.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3174, .topicId = 110,
        .type = QuestionType::CompleteLine, .difficulty = Difficulty::Easy,
        .prompt =
            "using namespace std::chrono_literals;\n"
            "std::chrono::milliseconds m = _____;\n"
            "std::cout << m.count();\n"
            "\n"
            "Çıktının 3000 olması için boşluğa saniye literali yaz.",
        .acceptedAnswers = {"3s"},
        .explanation = "3 saniye, 3000 milisaniyeye kendiliğinden dönüşür.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3175, .topicId = 110,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Medium,
        .prompt =
            "using namespace std::chrono_literals;\n"
            "auto t = 1s + 250ms;\n"
            "std::cout << t.count();\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"1250"},
        .explanation =
            "Farklı birimlerin toplamı ince birimde, yani milisaniye olarak ifade edilir.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3176, .topicId = 110,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Medium,
        .prompt =
            "using namespace std::chrono;\n"
            "auto d = duration_cast<seconds>(milliseconds(2900));\n"
            "std::cout << d.count();\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"2"},
        .explanation = "duration_cast yuvarlamaz, ondalığı atar.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3177, .topicId = 110,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Medium,
        .prompt =
            "using namespace std::chrono_literals;\n"
            "std::cout << (60s == 1min) << (999ms < 1s) << (1h > 3601s);\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"110"},
        .explanation = "Süreler ortak birime çevrilip karşılaştırılır; bir saat 3600 saniyedir.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3178, .topicId = 110,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Medium,
        .prompt =
            "using namespace std::chrono;\n"
            "seconds s = milliseconds(1500);\n"
            "\n"
            "Neden derlenmez?",
        .options = {
            "milliseconds türü yoktur",
            "1500 çok büyüktür",
            "seconds yalnızca literal kabul eder",
            "Milisaniyeden saniyeye dönüşüm bilgi kaybeder; duration_cast gerekir"},
        .acceptedAnswers = {"d"},
        .explanation = "Kayıplı dönüşümler açıkça istenmelidir; ters yön kendiliğinden çalışır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3179, .topicId = 110,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Medium,
        .prompt =
            "using namespace std::chrono;\n"
            "seconds s = 5;\n"
            "\n"
            "Hatanın nedeni nedir?",
        .options = {
            "Birimsiz sayı süreye kendiliğinden dönüşmez",
            "5 bir int değildir",
            "seconds bir fonksiyondur",
            "s adı kullanılamaz"},
        .acceptedAnswers = {"a"},
        .explanation = "seconds{5} veya 5s yazılmalıdır; böylece birim her zaman görünür.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3180, .topicId = 110,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Medium,
        .prompt =
            "using namespace std::chrono;\n"
            "auto t0 = steady_clock::now();\n"
            "auto t1 = steady_clock::now();\n"
            "std::cout << (t1 >= t0);\n"
            "\n"
            "Çıktı neden her zaman 1'dir?",
        .options = {
            "İki çağrı aynı değeri döndürür",
            "steady_clock hiçbir zaman geriye gitmez",
            "Karşılaştırma her zaman true'dur",
            "now() yalnızca bir kez çalışır"},
        .acceptedAnswers = {"b"},
        .explanation = "steady_clock'un is_steady özelliği vardır; saat ayarlarından etkilenmez.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3181, .topicId = 110,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Medium,
        .prompt = "Bir fonksiyonun ne kadar sürdüğünü ölçmek için hangi saat uygundur?",
        .options = {
            "std::chrono::system_clock",
            "std::time(nullptr)",
            "std::chrono::steady_clock",
            "std::rand()"},
        .acceptedAnswers = {"c"},
        .explanation =
            "system_clock dışarıdan ayarlanabilir; steady_clock ölçüm için tasarlanmıştır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3182, .topicId = 110,
        .type = QuestionType::Scenario, .difficulty = Difficulty::Medium,
        .prompt =
            "void bekle(int sure) fonksiyonunu biri saniye, biri milisaniye sanarak çağırmış ve "
            "hata çıkmış. Kalıcı çözüm?",
        .options = {
            "Parametre adını sure2 yapmak",
            "Yorum eklemek",
            "int yerine long kullanmak",
            "Parametreyi std::chrono::milliseconds yapmak"},
        .acceptedAnswers = {"d"},
        .explanation =
            "Birim türün parçası olur; bekle(2s) da bekle(500ms) de doğru çalışır, bekle(5) "
            "derlenmez.",
        .baseXp = 25,
    });
    questions.push_back(Question{
        .id = 3183, .topicId = 110,
        .type = QuestionType::Scenario, .difficulty = Difficulty::Medium,
        .prompt = "Kullanıcıya bugünün tarihini göstereceksin. Hangi saat uygun?",
        .options = {
            "std::chrono::system_clock",
            "std::chrono::steady_clock",
            "İkisi de aynı",
            "Hiçbiri, yalnızca sayaç kullanılır"},
        .acceptedAnswers = {"a"},
        .explanation = "steady_clock'un başlangıç noktası takvimle ilişkili değildir.",
        .baseXp = 25,
    });
    questions.push_back(Question{
        .id = 3184, .topicId = 110,
        .type = QuestionType::TrueFalse, .difficulty = Difficulty::Medium,
        .prompt = "duration_cast en yakın değere yuvarlar.",
        .acceptedAnswers = {"2"},
        .explanation = "Sıfıra doğru kırpar; yuvarlama için std::chrono::round vardır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3185, .topicId = 110,
        .type = QuestionType::TrueFalse, .difficulty = Difficulty::Medium,
        .prompt = "Saatten dakikaya dönüşüm duration_cast gerektirir.",
        .acceptedAnswers = {"2"},
        .explanation = "Kayıpsız dönüşüm olduğu için kendiliğinden yapılır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3186, .topicId = 110,
        .type = QuestionType::FillBlank, .difficulty = Difficulty::Medium,
        .prompt = "Kayıplı süre dönüşümünü açıkça yapan fonksiyon std::chrono::_____ 'tir.",
        .acceptedAnswers = {"duration_cast", "std::chrono::duration_cast"},
        .explanation = "duration_cast<hedef>(sure) biçiminde kullanılır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3187, .topicId = 110,
        .type = QuestionType::FillBlank, .difficulty = Difficulty::Medium,
        .prompt = "5s, 200ms gibi yazımlar için using namespace std::_____; gerekir.",
        .acceptedAnswers = {"chrono_literals", "literals", "literals::chrono_literals", "chrono"},
        .explanation = "chrono_literals, süre soneklerini tanımlar.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3188, .topicId = 110,
        .type = QuestionType::CompleteLine, .difficulty = Difficulty::Medium,
        .prompt =
            "using namespace std::chrono;\n"
            "auto t0 = steady_clock::_____;\n"
            "auto gecen = steady_clock::now() - t0;\n"
            "std::cout << (gecen.count() >= 0);\n"
            "\n"
            "Şu anki zaman noktasını alan çağrıyı yaz.",
        .acceptedAnswers = {"now()"},
        .explanation = "now() saatin o anki time_point değerini döndürür.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3189, .topicId = 110,
        .type = QuestionType::FindError, .difficulty = Difficulty::Medium,
        .prompt =
            "1: #include <chrono>\n"
            "2: using namespace std::chrono;\n"
            "3: int main() {\n"
            "4:     minutes m = hours(2);\n"
            "5:     seconds s = m;\n"
            "6:     hours h = s;\n"
            "7:     return static_cast<int>(h.count());\n"
            "8: }\n"
            "\n"
            "Hata kaçıncı satırda? (yalnızca satır numarasını yazın)",
        .acceptedAnswers = {"6"},
        .explanation =
            "Saniyeden saate dönüşüm kayıplıdır. 4 ve 5. satırlar büyükten küçüğe birime geçtiği "
            "için geçerlidir.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3190, .topicId = 110,
        .type = QuestionType::FixCode, .difficulty = Difficulty::Medium,
        .prompt =
            "Aşağıdaki kodu düzeltin:\n"
            "\n"
            "using namespace std::chrono;\n"
            "milliseconds gecen(4200);\n"
            "seconds s = gecen;\n"
            "std::cout << s.count();\n"
            "\n"
            "Kayıplı dönüşüm açıkça istenmelidir. Satırı duration_cast ile düzelt. Düzeltilmiş satırı yazın.",
        .acceptedAnswers = {"seconds s = duration_cast<seconds>(gecen);", "auto s = duration_cast<seconds>(gecen);", "seconds s = std::chrono::duration_cast<seconds>(gecen);"},
        .explanation = "4200 ms, 4 saniyeye kırpılır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3191, .topicId = 110,
        .type = QuestionType::OrderCode, .difficulty = Difficulty::Medium,
        .prompt = "Döngünün süresini ölçen kodu sırala. (numaraları boşlukla ayırarak yazın)",
        .options = {
            "auto t0 = steady_clock::now();",
            "std::cout << toplam << ((t1 - t0).count() >= 0);",
            "using namespace std::chrono;",
            "auto t1 = steady_clock::now();",
            "long toplam = 0;\n"
            "for (int i = 0; i < 10; ++i) toplam += i;"},
        .acceptedAnswers = {"3 1 5 4 2"},
        .explanation = "Başlangıç işten önce, bitiş işten sonra alınmalıdır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3192, .topicId = 110,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Hard,
        .prompt =
            "using namespace std::chrono;\n"
            "auto d = seconds(7384);\n"
            "auto h = duration_cast<hours>(d);\n"
            "d -= h;\n"
            "auto m = duration_cast<minutes>(d);\n"
            "d -= m;\n"
            "std::cout << h.count() << \":\" << m.count() << \":\" << d.count();\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"2:3:4"},
        .explanation = "7384 = 2×3600 + 3×60 + 4. Her adımda büyük birim çıkarılır.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3193, .topicId = 110,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Hard,
        .prompt =
            "using namespace std::chrono;\n"
            "constexpr year_month_day g{year{2024}, month{2}, day{30}};\n"
            "std::cout << g.ok() << year{2024}.is_leap();\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"01"},
        .explanation = "30 Şubat geçersiz bir tarihtir, ok() false döner. 2024 ise artık yıldır.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3194, .topicId = 110,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Hard,
        .prompt =
            "using namespace std::chrono;\n"
            "duration<double> s = milliseconds(1500);\n"
            "std::cout << s.count();\n"
            "\n"
            "Bu dönüşüm neden duration_cast olmadan çalışır?",
        .options = {
            "double her zaman yuvarlar",
            "Ondalıklı süre kesirli değeri tutabildiği için kayıp yoktur",
            "1500 tam bölünür",
            "Uyarı kapatılmıştır"},
        .acceptedAnswers = {"b"},
        .explanation =
            "Kayan noktalı süre türlerine dönüşüm örtük olarak yapılabilir; duration<double> "
            "saniye cinsindendir.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3195, .topicId = 110,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Hard,
        .prompt = "auto d = 500ms; d.count() ne tür bir bilgi verir?",
        .options = {
            "Saniye cinsinden 0.5'i",
            "\"500ms\" metnini",
            "Birimi olmayan ham sayıyı (500)",
            "Bir time_point"},
        .acceptedAnswers = {"c"},
        .explanation =
            "count() birim bilgisini atar; bu yüzden yalnızca yazdırırken ya da dış API'ye "
            "verirken kullanılmalıdır.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3196, .topicId = 110,
        .type = QuestionType::Scenario, .difficulty = Difficulty::Hard,
        .prompt = "Ölçtüğün işlem 0 ms görünüyor ama hızlı olduğunu biliyorsun. İlk ne yaparsın?",
        .options = {
            "system_clock'a geçerim",
            "Araya sleep eklerim",
            "Sonucu 1 ile toplarım",
            "Mikrosaniye veya nanosaniyeye çevirir, işi çok kez tekrarlayıp ölçerim"},
        .acceptedAnswers = {"d"},
        .explanation =
            "duration_cast<milliseconds> 1 ms altını 0'a kırpar. Daha ince birim ve tekrar, "
            "anlamlı sonuç verir.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3197, .topicId = 110,
        .type = QuestionType::TrueFalse, .difficulty = Difficulty::Hard,
        .prompt = "İki time_point toplanabilir.",
        .acceptedAnswers = {"2"},
        .explanation =
            "Zaman noktaları yalnızca çıkarılabilir; bir noktaya ancak süre eklenebilir.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3198, .topicId = 110,
        .type = QuestionType::FindError, .difficulty = Difficulty::Hard,
        .prompt =
            "1: #include <chrono>\n"
            "2: using namespace std::chrono;\n"
            "3: int main() {\n"
            "4:     auto a = steady_clock::now();\n"
            "5:     auto b = a + seconds(1);\n"
            "6:     auto fark = b - a;\n"
            "7:     auto toplam = a + b;\n"
            "8:     return fark.count() > 0;\n"
            "9: }\n"
            "\n"
            "Hata kaçıncı satırda? (yalnızca satır numarasını yazın)",
        .acceptedAnswers = {"7"},
        .explanation = "İki zaman noktası toplanamaz; yalnızca süre eklenebilir.",
        .baseXp = 30,
    });
}
