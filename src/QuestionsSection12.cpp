#include "QuestionContent.h"

#include "Question.h"

void appendSection12Questions(std::vector<Question>& questions) {
    // Topic 111: Concepts
    questions.push_back(Question{
        .id = 3199, .topicId = 111,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Easy,
        .prompt =
            "std::cout << std::integral<int> << std::integral<double> << std::floating_point<float>;\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"101"},
        .explanation =
            "Concept'ler derleme zamanında bool değer üretir. double tam sayı türü değildir.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3200, .topicId = 111,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Easy,
        .prompt = "Concept'lerin temel amacı nedir?",
        .options = {
            "Şablon parametrelerinin koşullarını açıkça belirtmek",
            "Çalışma zamanında tür dönüştürmek",
            "Sınıfları kalıtımla bağlamak",
            "Belleği otomatik temizlemek"},
        .acceptedAnswers = {"a"},
        .explanation = "Koşul imzada görünür ve hata mesajları kısalır.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3201, .topicId = 111,
        .type = QuestionType::TrueFalse, .difficulty = Difficulty::Easy,
        .prompt = "Concept'ler C++20 ile gelmiştir.",
        .acceptedAnswers = {"1"},
        .explanation =
            "Önceki sürümlerde benzer iş std::enable_if ile daha karmaşık biçimde yapılıyordu.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3202, .topicId = 111,
        .type = QuestionType::FillBlank, .difficulty = Difficulty::Easy,
        .prompt = "Concept'ler <_____> başlığında tanımlıdır.",
        .acceptedAnswers = {"concepts"},
        .explanation = "std::integral, std::same_as gibi hazır concept'ler bu başlıktadır.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3203, .topicId = 111,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Medium,
        .prompt =
            "template <typename T>\n"
            "concept Boyutlu = requires(T t) { t.size(); };\n"
            "int main() {\n"
            "    std::cout << Boyutlu<std::string> << Boyutlu<int> << Boyutlu<std::vector<int>>;\n"
            "}\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"101"},
        .explanation = "string ve vector'ün size() fonksiyonu vardır, int'in yoktur.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3204, .topicId = 111,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Medium,
        .prompt =
            "template <typename T>\n"
            "    requires std::same_as<T, int>\n"
            "int ikiKat(T x) { return 2 * x; }\n"
            "int main() {\n"
            "    std::cout << ikiKat(21);\n"
            "}\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"42"},
        .explanation = "requires koşulu T'nin tam olarak int olmasını ister; 21 int'tir.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3205, .topicId = 111,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Medium,
        .prompt =
            "template <std::integral T>\n"
            "T yari(T x) { return x / 2; }\n"
            "int main() {\n"
            "    std::cout << yari(5.0);\n"
            "}\n"
            "\n"
            "Ne olur?",
        .options = {
            "2.5 yazar",
            "Derlenmez, double std::integral koşulunu sağlamaz",
            "2 yazar",
            "5.0 int'e çevrilir ve 2 yazar"},
        .acceptedAnswers = {"b"},
        .explanation =
            "Koşul sağlanmadığında aday fonksiyon elenir ve çağrı satırında hata verilir.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3206, .topicId = 111,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Medium,
        .prompt =
            "auto kare(std::floating_point auto x) { return x * x; }\n"
            "int main() { std::cout << kare(1.5); }\n"
            "\n"
            "Parametredeki yazımın anlamı nedir?",
        .options = {
            "x'i float'a dönüştürür",
            "Yalnızca double kabul eder",
            "Kayan noktalı her türü kabul eden kısa şablon yazımıdır",
            "Çalışma zamanında tür denetler"},
        .acceptedAnswers = {"c"},
        .explanation = "Concept auto, template başlığı yazmadan kısıtlı şablon tanımlamayı sağlar.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3207, .topicId = 111,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Medium,
        .prompt = "Concept denetimi ne zaman yapılır?",
        .options = {
            "Fonksiyon her çağrıldığında",
            "Bağlama sırasında",
            "Program başlarken",
            "Derleme zamanında"},
        .acceptedAnswers = {"d"},
        .explanation = "Çalışan programa hiçbir ek maliyet getirmez.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3208, .topicId = 111,
        .type = QuestionType::Scenario, .difficulty = Difficulty::Medium,
        .prompt =
            "Şablon fonksiyonunu yanlış türle çağırınca yüzlerce satır hata çıkıyor. Kullanana "
            "anlaşılır hata vermek için?",
        .options = {
            "Parametreyi uygun bir concept ile kısıtlarım",
            "Fonksiyonu inline yaparım",
            "Tüm uyarıları kapatırım",
            "Parametreyi void* yaparım"},
        .acceptedAnswers = {"a"},
        .explanation = "Kısıt ihlali çağrı satırında, karşılanmayan koşulun adıyla bildirilir.",
        .baseXp = 25,
    });
    questions.push_back(Question{
        .id = 3209, .topicId = 111,
        .type = QuestionType::Scenario, .difficulty = Difficulty::Medium,
        .prompt =
            "Fonksiyonun parametre olarak int alıp çağrılabilen her şeyi (lambda, fonksiyon) "
            "kabul etmeli. Kısıt?",
        .options = {
            "std::integral auto f",
            "std::invocable<int> auto f",
            "std::same_as<int> auto f",
            "std::copyable auto f"},
        .acceptedAnswers = {"b"},
        .explanation = "invocable<F, int>, F'nin int ile çağrılabildiğini denetler.",
        .baseXp = 25,
    });
    questions.push_back(Question{
        .id = 3210, .topicId = 111,
        .type = QuestionType::TrueFalse, .difficulty = Difficulty::Medium,
        .prompt = "requires ifadesi içindeki kod çalışma zamanında çalıştırılır.",
        .acceptedAnswers = {"2"},
        .explanation = "Yalnızca derlenebilir olup olmadığına bakılır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3211, .topicId = 111,
        .type = QuestionType::TrueFalse, .difficulty = Difficulty::Medium,
        .prompt = "std::integral<bool> true'dur.",
        .acceptedAnswers = {"1"},
        .explanation = "bool, dil kurallarına göre tam sayı türleri arasındadır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3212, .topicId = 111,
        .type = QuestionType::FillBlank, .difficulty = Difficulty::Medium,
        .prompt = "Bir türün hangi ifadeleri desteklediğini sınayan anahtar kelime _____ 'dir.",
        .acceptedAnswers = {"requires"},
        .explanation = "requires hem ifade hem de koşul cümlesi olarak kullanılır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3213, .topicId = 111,
        .type = QuestionType::FillBlank, .difficulty = Difficulty::Medium,
        .prompt = "Yalnızca tam sayı türlerini kabul eden standart concept std::_____ 'dir.",
        .acceptedAnswers = {"integral", "std::integral"},
        .explanation = "Kayan noktalı türler için std::floating_point vardır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3214, .topicId = 111,
        .type = QuestionType::CompleteLine, .difficulty = Difficulty::Medium,
        .prompt =
            "template <typename T>\n"
            "_____ Artirilabilir = requires(T t) { ++t; };\n"
            "int main() { std::cout << Artirilabilir<int> << Artirilabilir<std::string>; }\n"
            "\n"
            "Koşula isim veren anahtar kelimeyi yaz.",
        .acceptedAnswers = {"concept"},
        .explanation = "concept tanımı her zaman bir bool sabit ifadeye eşitlenir.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3215, .topicId = 111,
        .type = QuestionType::CompleteLine, .difficulty = Difficulty::Medium,
        .prompt =
            "template <_____ T>\n"
            "T mod2(T x) { return x % 2; }\n"
            "int main() { std::cout << mod2(7); }\n"
            "\n"
            "Yalnızca tam sayı türlerini kabul eden concept'i yaz.",
        .acceptedAnswers = {"std::integral"},
        .explanation = "% operatörü kayan noktalı türlerde yoktur; kısıt bunu imzada gösterir.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3216, .topicId = 111,
        .type = QuestionType::FindError, .difficulty = Difficulty::Medium,
        .prompt =
            "1: #include <concepts>\n"
            "2: template <std::integral T>\n"
            "3: T iki(T x) { return x * 2; }\n"
            "4: int main() {\n"
            "5:     int a = iki(4);\n"
            "6:     auto b = iki('a');\n"
            "7:     auto c = iki(1.5f);\n"
            "8:     return a;\n"
            "9: }\n"
            "\n"
            "Hata kaçıncı satırda? (yalnızca satır numarasını yazın)",
        .acceptedAnswers = {"7"},
        .explanation = "float, std::integral koşulunu sağlamaz. char ise tam sayı türüdür.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3217, .topicId = 111,
        .type = QuestionType::FixCode, .difficulty = Difficulty::Medium,
        .prompt =
            "Aşağıdaki kodu düzeltin:\n"
            "\n"
            "template <std::integral T>\n"
            "T kare(T x) { return x * x; }\n"
            "int main() { std::cout << kare(2.5); }\n"
            "\n"
            "Fonksiyon kayan noktalı sayılarla çalışmalı. Uygun concept'i kullanarak ilk satırı düzelt. Düzeltilmiş satırı yazın.",
        .acceptedAnswers = {"template <std::floating_point T>", "template <typename T>"},
        .explanation = "std::floating_point float, double ve long double'ı kabul eder.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3218, .topicId = 111,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Hard,
        .prompt =
            "void f(auto) { std::cout << \"genel\"; }\n"
            "void f(std::integral auto) { std::cout << \"tam\"; }\n"
            "int main() {\n"
            "    f(5);\n"
            "    f(2.5);\n"
            "}\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"tamgenel"},
        .explanation =
            "İki sürüm de int'e uyar; koşulu daha dar olan seçilir. double yalnızca genel sürüme "
            "uyar.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3219, .topicId = 111,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Hard,
        .prompt =
            "template <typename T>\n"
            "concept Kucuk = sizeof(T) <= 4;\n"
            "template <typename T>\n"
            "int f(T) { return 1; }\n"
            "template <Kucuk T>\n"
            "int f(T) { return 2; }\n"
            "int main() {\n"
            "    std::cout << f('a') << f(1LL);\n"
            "}\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"21"},
        .explanation =
            "char 1 byte'tır ve koşullu sürümü seçer; long long 8 byte olduğundan genel sürüm "
            "kalır.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3220, .topicId = 111,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Hard,
        .prompt =
            "template <typename T>\n"
            "concept Pozitif = requires(T t) { t > 0; };\n"
            "int main() {\n"
            "    std::cout << Pozitif<int> << Pozitif<std::string>;\n"
            "}\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"10"},
        .explanation =
            "requires değerin pozitifliğini değil, t > 0 ifadesinin derlenebilirliğini sınar. "
            "string ile 0 karşılaştırılamaz.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3221, .topicId = 111,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Hard,
        .prompt =
            "template <typename T>\n"
            "concept Yazilabilir = requires(std::ostream& os, T t) { os << t; };\n"
            "struct Kutu {};\n"
            "template <Yazilabilir T>\n"
            "void yaz(const T& t) { std::cout << t; }\n"
            "int main() { yaz(Kutu{}); }\n"
            "\n"
            "Hata nasıl giderilir?",
        .options = {
            "yaz fonksiyonunu virtual yaparak",
            "Kutu'ya size() ekleyerek",
            "Kutu için operator<< tanımlayarak",
            "concept'i constexpr yaparak"},
        .acceptedAnswers = {"c"},
        .explanation = "Concept, os << t ifadesinin geçerli olmasını ister.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3222, .topicId = 111,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Hard,
        .prompt =
            "template <typename T>\n"
            "concept Sayi = std::integral<T> || std::floating_point<T>;\n"
            "int main() {\n"
            "    std::cout << Sayi<char> << Sayi<double> << Sayi<char*>;\n"
            "}\n"
            "\n"
            "Çıktı ve nedeni?",
        .options = {
            "010; char karakterdir, sayı değildir",
            "111; hepsi sayıdır",
            "Derlenmez; concept'ler || ile birleşmez",
            "110; char tam sayı türüdür, pointer sayı değildir"},
        .acceptedAnswers = {"d"},
        .explanation =
            "Concept'ler && ve || ile birleştirilebilir. char ve bool da integral sayılır.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3223, .topicId = 111,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Hard,
        .prompt = "{ a.size() } -> std::same_as<std::size_t>; satırı neyi ister?",
        .options = {
            "İfadenin geçerli olmasını ve türünün tam olarak size_t olmasını",
            "size() sonucunun 0'dan büyük olmasını",
            "a'nın size_t türünde olmasını",
            "size() fonksiyonunun const olmasını"},
        .acceptedAnswers = {"a"},
        .explanation = "Ok işaretinden sonraki concept, ifadenin türüne uygulanır.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3224, .topicId = 111,
        .type = QuestionType::Scenario, .difficulty = Difficulty::Hard,
        .prompt =
            "enBuyuk fonksiyonun yalnızca < ile karşılaştırılabilen türlerle çalışmalı. Standart "
            "kütüphanede hangisi uygun?",
        .options = {
            "std::integral",
            "std::totally_ordered",
            "std::destructible",
            "std::invocable"},
        .acceptedAnswers = {"b"},
        .explanation = "totally_ordered; <, >, <=, >=, == ve != işlemlerinin bulunmasını ister.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3225, .topicId = 111,
        .type = QuestionType::TrueFalse, .difficulty = Difficulty::Hard,
        .prompt = "Aynı isimli iki şablondan kısıtı olmayan, kısıtlı olana tercih edilir.",
        .acceptedAnswers = {"2"},
        .explanation = "İkisi de uyuyorsa daha dar kısıtlı olan seçilir.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3226, .topicId = 111,
        .type = QuestionType::FindError, .difficulty = Difficulty::Hard,
        .prompt =
            "1: #include <concepts>\n"
            "2: #include <string>\n"
            "3: template <typename T>\n"
            "4: concept Boyutlu = requires(T t) { t.size(); };\n"
            "5: int say(const Boyutlu auto& k) { return static_cast<int>(k.size()); }\n"
            "6: int main() {\n"
            "7:     int dizi[3] = {1, 2, 3};\n"
            "8:     int a = say(std::string(\"abc\"));\n"
            "9:     return a + say(dizi);\n"
            "10: }\n"
            "\n"
            "Hata kaçıncı satırda? (yalnızca satır numarasını yazın)",
        .acceptedAnswers = {"9"},
        .explanation = "C dizilerinin size() üye fonksiyonu yoktur; std::array kullanılabilir.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3227, .topicId = 111,
        .type = QuestionType::OrderCode, .difficulty = Difficulty::Hard,
        .prompt =
            "Concept'i tanımlayıp kullanan programı sırala. (numaraları boşlukla ayırarak yazın)",
        .options = {
            "std::size_t say(const T& t) { return t.size(); }",
            "concept Boyutlu = requires(T t) { t.size(); };",
            "template <typename T>",
            "int main() { std::cout << say(std::string(\"dort\")); }",
            "template <Boyutlu T>"},
        .acceptedAnswers = {"3 2 5 1 4"},
        .explanation = "Concept, onu kullanan şablondan önce tanımlanmalıdır.",
        .baseXp = 30,
    });
    // Topic 112: Ranges
    questions.push_back(Question{
        .id = 3228, .topicId = 112,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Easy,
        .prompt =
            "std::vector<int> v = {3, 1, 2};\n"
            "std::ranges::sort(v);\n"
            "for (int x : v) std::cout << x;\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"123"},
        .explanation = "std::ranges::sort konteyneri doğrudan alır ve artan sıralar.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3229, .topicId = 112,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Easy,
        .prompt =
            "std::ranges::sort(v) ile std::sort(v.begin(), v.end()) arasındaki en görünür fark "
            "nedir?",
        .options = {
            "İlki azalan sıralar",
            "İlki v'yi kopyalar",
            "İlki konteyneri doğrudan alır",
            "İlki yalnızca C++11'de çalışır"},
        .acceptedAnswers = {"c"},
        .explanation = "Yanlış iterator çifti verme hatası da böylece ortadan kalkar.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3230, .topicId = 112,
        .type = QuestionType::TrueFalse, .difficulty = Difficulty::Easy,
        .prompt = "views::filter yeni bir vector oluşturur.",
        .acceptedAnswers = {"2"},
        .explanation = "Yalnızca veriye bakan hafif bir nesne oluşturur.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3231, .topicId = 112,
        .type = QuestionType::FillBlank, .difficulty = Difficulty::Easy,
        .prompt = "View'ları zincirlemek için kullanılan operatör _____ işaretidir.",
        .acceptedAnswers = {"|"},
        .explanation = "Soldaki aralık, sağdaki view'a verilir.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3232, .topicId = 112,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Medium,
        .prompt =
            "std::vector<int> v = {1, 2, 3, 4, 5};\n"
            "for (int x : v | std::views::drop(1) | std::views::take(3)) std::cout << x;\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"234"},
        .explanation = "Önce ilk eleman atlanır, sonra kalanlardan üçü alınır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3233, .topicId = 112,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Medium,
        .prompt =
            "for (int x : std::views::iota(1, 5)) std::cout << x;\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"1234"},
        .explanation = "iota(1, 5) üst sınırı içermez.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3234, .topicId = 112,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Medium,
        .prompt =
            "std::vector<int> v = {1, 2, 3};\n"
            "for (int x : v | std::views::reverse) std::cout << x;\n"
            "std::cout << v[0];\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"3211"},
        .explanation = "reverse yalnızca bakış sırasını değiştirir; v'nin kendisi aynı kalır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3235, .topicId = 112,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Medium,
        .prompt =
            "std::list<int> l = {3, 1, 2};\n"
            "std::ranges::sort(l);\n"
            "\n"
            "Neden derlenmez?",
        .options = {
            "list sıralanamaz",
            "list kopyalanamaz",
            "<ranges> başlığı eksiktir",
            "sort rastgele erişim ister, list bunu sağlamaz"},
        .acceptedAnswers = {"d"},
        .explanation =
            "Concept'ler sayesinde hata açıkça bildirilir. Liste için l.sort() kullanılır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3236, .topicId = 112,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Medium,
        .prompt =
            "std::vector<int> v = {4, 8, 15};\n"
            "std::cout << std::ranges::any_of(v, [](int x) { return x > 10; })\n"
            "          << std::ranges::count(v, 8);\n"
            "\n"
            "Çıktı nedir?",
        .options = {
            "11",
            "01",
            "13",
            "10"},
        .acceptedAnswers = {"a"},
        .explanation =
            "15 koşulu sağladığı için any_of true (1), 8 bir kez geçtiği için count 1 döner.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3237, .topicId = 112,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Medium,
        .prompt = "View'lar için \"lazy\" ne demektir?",
        .options = {
            "Hesaplama ayrı bir thread'de yapılır",
            "Sonuç, üzerinde gezildikçe hesaplanır",
            "Sonuç diske yazılır",
            "Yavaş ama güvenli çalışır"},
        .acceptedAnswers = {"b"},
        .explanation = "Kullanılmayan elemanlar için hiç hesaplama yapılmaz.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3238, .topicId = 112,
        .type = QuestionType::Scenario, .difficulty = Difficulty::Medium,
        .prompt =
            "Yüz bin kayıttan koşula uyan ilk beşini yazdıracaksın. Hangisi gereksiz iş yapmaz?",
        .options = {
            "Hepsini yeni vector'e süzüp ilk beşi almak",
            "Önce tüm kayıtları sıralamak",
            "v | views::filter(k) | views::take(5)",
            "Kayıtları iki kez kopyalamak"},
        .acceptedAnswers = {"c"},
        .explanation = "Beş eleman bulununca gezinme durur; ara konteyner oluşmaz.",
        .baseXp = 25,
    });
    questions.push_back(Question{
        .id = 3239, .topicId = 112,
        .type = QuestionType::Scenario, .difficulty = Difficulty::Medium,
        .prompt =
            "Öğrencileri nota göre sıralamak istiyorsun, karşılaştırma lambda'sı yazmadan. Nasıl?",
        .options = {
            "std::ranges::sort(ogrenciler.notu);",
            "ogrenciler.sort();",
            "std::sort(ogrenciler);",
            "std::ranges::sort(ogrenciler, {}, &Ogrenci::notu);"},
        .acceptedAnswers = {"d"},
        .explanation =
            "Projeksiyon, elemandan karşılaştırılacak değeri seçer; {} varsayılan "
            "karşılaştırmadır.",
        .baseXp = 25,
    });
    questions.push_back(Question{
        .id = 3240, .topicId = 112,
        .type = QuestionType::TrueFalse, .difficulty = Difficulty::Medium,
        .prompt = "std::views::iota(1) sonsuz bir aralık üretebilir.",
        .acceptedAnswers = {"1"},
        .explanation =
            "Üst sınır verilmezse aralık sonsuzdur; genellikle take ile birlikte kullanılır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3241, .topicId = 112,
        .type = QuestionType::TrueFalse, .difficulty = Difficulty::Medium,
        .prompt = "std::ranges algoritmaları iterator çiftiyle de çağrılabilir.",
        .acceptedAnswers = {"1"},
        .explanation = "Hem aralık hem begin/end alan sürümleri vardır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3242, .topicId = 112,
        .type = QuestionType::FillBlank, .difficulty = Difficulty::Medium,
        .prompt = "Her elemana bir fonksiyon uygulayan view std::views::_____ 'dur.",
        .acceptedAnswers = {"transform", "std::views::transform"},
        .explanation = "transform, okunan her elemanı dönüştürür.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3243, .topicId = 112,
        .type = QuestionType::FillBlank, .difficulty = Difficulty::Medium,
        .prompt = "İlk n elemanı veren view std::views::_____(n) 'dir.",
        .acceptedAnswers = {"take"},
        .explanation = "İlk n elemanı atlayan view ise drop'tur.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3244, .topicId = 112,
        .type = QuestionType::CompleteLine, .difficulty = Difficulty::Medium,
        .prompt =
            "std::vector<int> v = {1, 2, 3, 4};\n"
            "for (int x : v | std::views::_____([](int x) { return x > 2; })) std::cout << x;\n"
            "\n"
            "Yalnızca koşulu sağlayanları geçiren view'ı yaz.",
        .acceptedAnswers = {"filter"},
        .explanation = "filter'a verilen fonksiyon bool döndürmelidir.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3245, .topicId = 112,
        .type = QuestionType::CompleteLine, .difficulty = Difficulty::Medium,
        .prompt =
            "std::vector<int> v = {4, 9, 2};\n"
            "auto it = std::ranges::_____(v);\n"
            "std::cout << *it;\n"
            "\n"
            "En büyük elemanı gösteren iterator'ı döndüren algoritmayı yaz.",
        .acceptedAnswers = {"max_element"},
        .explanation = "ranges::max doğrudan değeri, max_element ise iterator'ı döndürür.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3246, .topicId = 112,
        .type = QuestionType::FindError, .difficulty = Difficulty::Medium,
        .prompt =
            "1: #include <algorithm>\n"
            "2: #include <list>\n"
            "3: #include <vector>\n"
            "4: int main() {\n"
            "5:     std::vector<int> v = {2, 1};\n"
            "6:     std::list<int> l = {2, 1};\n"
            "7:     std::ranges::sort(v);\n"
            "8:     l.sort();\n"
            "9:     std::ranges::sort(l);\n"
            "10:     return v[0];\n"
            "11: }\n"
            "\n"
            "Hata kaçıncı satırda? (yalnızca satır numarasını yazın)",
        .acceptedAnswers = {"9"},
        .explanation =
            "std::ranges::sort rastgele erişimli aralık ister; list'in kendi sort() fonksiyonu "
            "kullanılmalıdır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3247, .topicId = 112,
        .type = QuestionType::FindError, .difficulty = Difficulty::Medium,
        .prompt =
            "1: #include <ranges>\n"
            "2: #include <vector>\n"
            "3: int main() {\n"
            "4:     std::vector<int> v = {1, 2, 3};\n"
            "5:     auto g = v | std::views::take(2);\n"
            "6:     std::vector<int> w = g;\n"
            "7:     return static_cast<int>(w.size());\n"
            "8: }\n"
            "\n"
            "Hata kaçıncı satırda? (yalnızca satır numarasını yazın)",
        .acceptedAnswers = {"6"},
        .explanation =
            "View kendiliğinden vector'e dönüşmez; std::vector<int> w(g.begin(), g.end()); "
            "yazılabilir.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3248, .topicId = 112,
        .type = QuestionType::FixCode, .difficulty = Difficulty::Medium,
        .prompt =
            "Aşağıdaki kodu düzeltin:\n"
            "\n"
            "std::list<int> l = {3, 1, 2};\n"
            "std::ranges::sort(l);\n"
            "std::cout << l.front();\n"
            "\n"
            "list rastgele erişim sağlamaz. Satırı listenin kendi üye fonksiyonuyla düzelt. Düzeltilmiş satırı yazın.",
        .acceptedAnswers = {"l.sort();"},
        .explanation = "std::list::sort düğümleri yeniden bağlayarak sıralar.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3249, .topicId = 112,
        .type = QuestionType::OrderCode, .difficulty = Difficulty::Medium,
        .prompt =
            "En küçük iki sayıyı yazdıran kodu, view gezilmeden hemen önce oluşturulacak biçimde "
            "sırala. (numaraları boşlukla ayırarak yazın)",
        .options = {
            "for (int x : g) std::cout << x;",
            "std::vector<int> v = {4, 1, 3};",
            "auto g = v | std::views::take(2);",
            "std::ranges::sort(v);"},
        .acceptedAnswers = {"2 4 3 1"},
        .explanation = "Önce sıralanır, sonra ilk ikiye bakan view kurulur ve gezilir.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3250, .topicId = 112,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Hard,
        .prompt =
            "std::vector<int> v = {1, 2, 3};\n"
            "auto g = v | std::views::transform([](int x) { std::cout << \"t\"; return x; });\n"
            "std::cout << \"a\";\n"
            "for (int x : g) std::cout << x;\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"at1t2t3"},
        .explanation =
            "View tembeldir: lambda tanımda değil, döngüde her eleman okunurken çalışır.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3251, .topicId = 112,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Hard,
        .prompt =
            "struct Kisi { std::string ad; int yas; };\n"
            "int main() {\n"
            "    std::vector<Kisi> k = {{\"Can\", 30}, {\"Ada\", 20}, {\"Efe\", 25}};\n"
            "    std::ranges::sort(k, {}, &Kisi::yas);\n"
            "    for (const auto& x : k) std::cout << x.ad[0];\n"
            "}\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"AEC"},
        .explanation = "Üçüncü argüman projeksiyondur: karşılaştırma yas üyesi üzerinden yapılır.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3252, .topicId = 112,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Hard,
        .prompt =
            "std::vector<int> v = {1, 2, 3, 4};\n"
            "auto cift = v | std::views::filter([](int x) { return x % 2 == 0; });\n"
            "v.at(0) = 10;\n"
            "for (int x : cift) std::cout << x;\n"
            "\n"
            "Çıktı ve nedeni?",
        .options = {
            "1024; view ancak döngüde hesaplanır ve güncel veriyi görür",
            "24; view tanımlandığı andaki veriyi saklar",
            "Derlenmez; v değiştirilemez",
            "10234"},
        .acceptedAnswers = {"a"},
        .explanation = "View bir kopya değil, veriye bakan tembel bir tariftir.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3253, .topicId = 112,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Hard,
        .prompt =
            "std::string s = \"a,bb,c\";\n"
            "for (auto p : s | std::views::split(','))\n"
            "    std::cout << std::ranges::distance(p);\n"
            "\n"
            "split ne üretir?",
        .options = {
            "std::string'lerden oluşan bir vector; çıktı 121",
            "Virgüller arasındaki parçalara bakan alt aralıklar; çıktı 121",
            "Yalnızca ilk parça; çıktı 1",
            "Karakter sayısı; çıktı 6"},
        .acceptedAnswers = {"b"},
        .explanation = "Parçalar kopyalanmaz; her biri asıl metne bakan bir aralıktır.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3254, .topicId = 112,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Hard,
        .prompt = "v | filter(a) | transform(b) zincirinde her eleman nasıl işlenir?",
        .options = {
            "Önce tüm v filtrelenip kopyalanır, sonra dönüştürülür",
            "Önce b, sonra a uygulanır",
            "Eleman önce a'dan geçer, geçerse b uygulanır; ara vector oluşmaz",
            "Sıra tanımsızdır"},
        .acceptedAnswers = {"c"},
        .explanation = "Elemanlar zincirden teker teker akar.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3255, .topicId = 112,
        .type = QuestionType::Scenario, .difficulty = Difficulty::Hard,
        .prompt =
            "Bir fonksiyon, yerel vector üzerinde kurduğu view'ı döndürüyor ve program bazen "
            "saçma değerler basıyor. Neden?",
        .options = {
            "filter elemanları karıştırıyor",
            "View'lar döndürülemez",
            "transform rastgele çalışır",
            "View, yok olmuş yerel vector'e bakıyor"},
        .acceptedAnswers = {"d"},
        .explanation = "View veriye sahip değildir. Çözüm, sonucu vector'e toplayıp döndürmektir.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3256, .topicId = 112,
        .type = QuestionType::TrueFalse, .difficulty = Difficulty::Hard,
        .prompt = "Bir view'ı ikinci kez gezmek, transform içindeki fonksiyonu yeniden çalıştırır.",
        .acceptedAnswers = {"1"},
        .explanation = "Sonuçlar saklanmaz; her gezinmede yeniden hesaplanır.",
        .baseXp = 30,
    });
    // Topic 113: std::thread
    questions.push_back(Question{
        .id = 3257, .topicId = 113,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Easy,
        .prompt =
            "int x = 1;\n"
            "std::thread t([&x] { x = 5; });\n"
            "t.join();\n"
            "std::cout << x;\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"5"},
        .explanation = "join sonrası thread'in yaptığı değişiklik görünür ve güvenlidir.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3258, .topicId = 113,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Easy,
        .prompt = "t.join() ne yapar?",
        .options = {
            "t bitene kadar çağıran thread'i bekletir",
            "t'yi hemen durdurur",
            "İki thread'i birleştirip hızlandırır",
            "t'yi yeniden başlatır"},
        .acceptedAnswers = {"a"},
        .explanation = "join sonrasında thread'in sonuçları güvenle okunabilir.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3259, .topicId = 113,
        .type = QuestionType::TrueFalse, .difficulty = Difficulty::Easy,
        .prompt = "İki thread'in ekrana yazma sırası her çalıştırmada aynıdır.",
        .acceptedAnswers = {"2"},
        .explanation = "Sıralamayı işletim sistemi belirler ve her çalıştırmada değişebilir.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3260, .topicId = 113,
        .type = QuestionType::FillBlank, .difficulty = Difficulty::Easy,
        .prompt = "Thread'in bitmesini bekleyen üye fonksiyon _____() fonksiyonudur.",
        .acceptedAnswers = {"join"},
        .explanation = "Beklemeden bağımsız bırakmak için detach() vardır.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3261, .topicId = 113,
        .type = QuestionType::CompleteLine, .difficulty = Difficulty::Easy,
        .prompt =
            "int x = 0;\n"
            "std::thread t([&] { x = 4; });\n"
            "t._____;\n"
            "std::cout << x;\n"
            "\n"
            "x'i güvenle okumadan önce yapılması gereken çağrıyı yaz.",
        .acceptedAnswers = {"join()"},
        .explanation = "join, thread'in yazdığı değerin görünmesini garanti eder.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3262, .topicId = 113,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Medium,
        .prompt =
            "std::thread t([] {});\n"
            "std::cout << t.joinable();\n"
            "t.join();\n"
            "std::cout << t.joinable();\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"10"},
        .explanation = "join'den sonra nesne artık bir thread'i temsil etmez.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3263, .topicId = 113,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Medium,
        .prompt =
            "void artir(int n) { ++n; }\n"
            "int main() {\n"
            "    int x = 3;\n"
            "    std::thread t(artir, x);\n"
            "    t.join();\n"
            "    std::cout << x;\n"
            "}\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"3"},
        .explanation = "Argüman kopyalanır; ayrıca n değerle alındığından asıl x değişmez.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3264, .topicId = 113,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Medium,
        .prompt =
            "int main() {\n"
            "    std::thread t([] { std::cout << \"is\"; });\n"
            "}\n"
            "\n"
            "Bu programda ne olur?",
        .options = {
            "Her zaman \"is\" yazıp düzgün biter",
            "join/detach olmadığı için std::terminate çağrılır",
            "Derlenmez",
            "Thread hiç başlamaz"},
        .acceptedAnswers = {"b"},
        .explanation = "joinable bir thread nesnesi yok edilirse program sonlandırılır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3265, .topicId = 113,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Medium,
        .prompt =
            "void yaz(int& n) { n = 1; }\n"
            "int main() {\n"
            "    int x = 0;\n"
            "    std::thread t(yaz, x);\n"
            "    t.join();\n"
            "}\n"
            "\n"
            "Neden derlenmez?",
        .options = {
            "thread int kabul etmez",
            "yaz static olmalı",
            "Argüman kopyalanır; referans için std::ref(x) gerekir",
            "x const olmalı"},
        .acceptedAnswers = {"c"},
        .explanation = "thread kopyayı rvalue olarak geçirir, int& ise rvalue'ya bağlanamaz.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3266, .topicId = 113,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Medium,
        .prompt = "std::jthread'in std::thread'e göre farkı nedir?",
        .options = {
            "Daha çok çekirdek kullanır",
            "Yalnızca bir kez çalışır",
            "Kilit gerektirmez",
            "Destructor'ında kendiliğinden join yapar ve durdurma isteğini destekler"},
        .acceptedAnswers = {"d"},
        .explanation = "join'i unutma ve istisna sırasında kaçırma sorununu çözer.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3267, .topicId = 113,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Medium,
        .prompt = "std::thread::hardware_concurrency() ne döndürür?",
        .options = {
            "Aynı anda çalışabilecek thread sayısı için bir ipucu",
            "O an çalışan thread sayısı",
            "İşlemcinin hızını",
            "Bellek miktarını"},
        .acceptedAnswers = {"a"},
        .explanation = "Bilgi bulunamazsa 0 dönebilir; bu durum ele alınmalıdır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3268, .topicId = 113,
        .type = QuestionType::Scenario, .difficulty = Difficulty::Medium,
        .prompt = "Uzun süren bir hesap sırasında arayüz donuyor. Doğru yaklaşım?",
        .options = {
            "Hesabın içine sleep koymak",
            "Hesabı ayrı thread'de yapıp sonucu güvenle ana thread'e aktarmak",
            "Arayüzü main'den çıkarmak",
            "Hesabı iki kez yapmak"},
        .acceptedAnswers = {"b"},
        .explanation =
            "Arayüz thread'i serbest kalır; sonuç paylaşımı kilitle veya future ile korunur.",
        .baseXp = 25,
    });
    questions.push_back(Question{
        .id = 3269, .topicId = 113,
        .type = QuestionType::TrueFalse, .difficulty = Difficulty::Medium,
        .prompt = "Bir thread nesnesinde join() iki kez çağrılabilir.",
        .acceptedAnswers = {"2"},
        .explanation = "İkinci çağrıda std::system_error fırlatılır; önce joinable() denetlenir.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3270, .topicId = 113,
        .type = QuestionType::TrueFalse, .difficulty = Difficulty::Medium,
        .prompt = "std::thread'e geçirilen argümanlar varsayılan olarak kopyalanır.",
        .acceptedAnswers = {"1"},
        .explanation = "Referans geçirmek için std::ref kullanılır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3271, .topicId = 113,
        .type = QuestionType::FillBlank, .difficulty = Difficulty::Medium,
        .prompt = "Thread'e bir değişkeni referansla geçirmek için std::_____(x) kullanılır.",
        .acceptedAnswers = {"ref", "std::ref"},
        .explanation = "const referans için std::cref vardır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3272, .topicId = 113,
        .type = QuestionType::FillBlank, .difficulty = Difficulty::Medium,
        .prompt = "Yok olurken kendiliğinden join yapan C++20 sınıfı std::_____ 'dir.",
        .acceptedAnswers = {"jthread", "std::jthread"},
        .explanation = "j harfi joining kelimesinden gelir.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3273, .topicId = 113,
        .type = QuestionType::FindError, .difficulty = Difficulty::Medium,
        .prompt =
            "1: #include <thread>\n"
            "2: void is() {}\n"
            "3: int main() {\n"
            "4:     std::thread a(is);\n"
            "5:     std::thread b = std::move(a);\n"
            "6:     b.join();\n"
            "7:     std::thread c(is);\n"
            "8:     std::thread d(c);\n"
            "9:     d.join();\n"
            "10: }\n"
            "\n"
            "Hata kaçıncı satırda? (yalnızca satır numarasını yazın)",
        .acceptedAnswers = {"8"},
        .explanation = "Thread kopyalanamaz; std::thread d(std::move(c)); yazılmalıdır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3274, .topicId = 113,
        .type = QuestionType::FindError, .difficulty = Difficulty::Medium,
        .prompt =
            "1: #include <thread>\n"
            "2: void is(int n) {}\n"
            "3: int main() {\n"
            "4:     std::thread a(is, 1);\n"
            "5:     a.join();\n"
            "6:     std::thread b(is, 2);\n"
            "7:     b.wait();\n"
            "8: }\n"
            "\n"
            "Hata kaçıncı satırda? (yalnızca satır numarasını yazın)",
        .acceptedAnswers = {"7"},
        .explanation =
            "std::thread'in wait() fonksiyonu yoktur; bitmesini beklemek için join() çağrılır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3275, .topicId = 113,
        .type = QuestionType::FixCode, .difficulty = Difficulty::Medium,
        .prompt =
            "Aşağıdaki kodu düzeltin:\n"
            "\n"
            "void yaz(int& n) { n = 9; }\n"
            "int main() {\n"
            "    int x = 0;\n"
            "    std::thread t(yaz, x);\n"
            "    t.join();\n"
            "    std::cout << x;\n"
            "}\n"
            "\n"
            "Fonksiyon referans bekliyor ama argüman kopyalanıyor. Satırı düzelt. Düzeltilmiş satırı yazın.",
        .acceptedAnswers = {"std::thread t(yaz, std::ref(x));"},
        .explanation = "std::ref asıl x'e erişim sağlar.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3276, .topicId = 113,
        .type = QuestionType::OrderCode, .difficulty = Difficulty::Medium,
        .prompt = "Sonucu güvenle okuyan kodu sırala. (numaraları boşlukla ayırarak yazın)",
        .options = {
            "t.join();",
            "std::thread t([&s] { s = 21; });",
            "std::cout << s * 2;",
            "int s = 0;"},
        .acceptedAnswers = {"4 2 1 3"},
        .explanation = "join'den önce s'yi okumak data race olurdu.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3277, .topicId = 113,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Hard,
        .prompt =
            "std::vector<int> s(3);\n"
            "std::vector<std::thread> t;\n"
            "for (int i = 0; i < 3; ++i) t.emplace_back([&s, i] { s[i] = i * i; });\n"
            "for (auto& x : t) x.join();\n"
            "for (int v : s) std::cout << v;\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"014"},
        .explanation =
            "Her thread farklı bir elemana yazar, bu yüzden yarış yoktur. Thread'ler hangi "
            "sırayla çalışırsa çalışsın sonuç aynıdır.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3278, .topicId = 113,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Hard,
        .prompt =
            "std::thread a([] {});\n"
            "std::thread b = std::move(a);\n"
            "std::cout << a.joinable() << b.joinable();\n"
            "b.join();\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"01"},
        .explanation = "thread kopyalanamaz, taşınabilir. Taşımadan sonra iş b'ye aittir.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3279, .topicId = 113,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Hard,
        .prompt =
            "int adim = 0;\n"
            "{\n"
            "    std::jthread t([&adim](std::stop_token s) {\n"
            "        while (!s.stop_requested()) std::this_thread::yield();\n"
            "        adim = 7;\n"
            "    });\n"
            "}\n"
            "std::cout << adim;\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"7"},
        .explanation =
            "jthread'in destructor'ı önce durdurma ister, sonra join yapar; bu yüzden adim "
            "yazıldıktan sonra okunur.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3280, .topicId = 113,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Hard,
        .prompt =
            "int sayac = 0;\n"
            "auto is = [&] { for (int i = 0; i < 100000; ++i) ++sayac; };\n"
            "std::thread a(is), b(is);\n"
            "a.join();\n"
            "b.join();\n"
            "std::cout << sayac;\n"
            "\n"
            "Sonuç için hangisi doğrudur?",
        .options = {
            "Kesinlikle 200000'dir",
            "Kesinlikle 100000'dir",
            "Data race vardır, davranış tanımsızdır",
            "Derlenmez"},
        .acceptedAnswers = {"c"},
        .explanation = "++sayac oku-artır-yaz adımlarından oluşur. std::atomic veya mutex gerekir.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3281, .topicId = 113,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Hard,
        .prompt =
            "std::thread a([] {});\n"
            "std::thread b = a;\n"
            "\n"
            "Neden derlenmez?",
        .options = {
            "a henüz bitmemiştir",
            "Lambda boştur",
            "b jthread olmalıdır",
            "Bir thread'in tek sahibi olabilir, kopya kurucusu silinmiştir"},
        .acceptedAnswers = {"d"},
        .explanation = "Sahiplik ancak std::move ile devredilir.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3282, .topicId = 113,
        .type = QuestionType::Scenario, .difficulty = Difficulty::Hard,
        .prompt =
            "100 küçük iş için 100 thread açtın ama tek thread'den daha yavaş oldu. En olası "
            "neden?",
        .options = {
            "Thread oluşturma ve geçiş maliyeti işin kendisinden büyük",
            "Thread'ler yalnızca Linux'ta hızlanır",
            "join programı yavaşlatır",
            "Lambda'lar yavaştır"},
        .acceptedAnswers = {"a"},
        .explanation =
            "Küçük işler gruplanmalı ya da thread havuzu kullanılmalıdır. Karar ölçümle "
            "verilmelidir.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3283, .topicId = 113,
        .type = QuestionType::Scenario, .difficulty = Difficulty::Hard,
        .prompt =
            "detach ettiğin thread, main'deki yerel bir vector'e referansla yazıyor ve program "
            "arada çöküyor. Neden?",
        .options = {
            "vector thread'lerle kullanılamaz",
            "main'in değişkeni, thread bitmeden yok olabiliyor",
            "detach thread'i durdurur",
            "Referanslar yavaştır"},
        .acceptedAnswers = {"b"},
        .explanation =
            "detach ömür denetimini bırakır; join kullanmak veya veriyi thread'e taşımak gerekir.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3284, .topicId = 113,
        .type = QuestionType::TrueFalse, .difficulty = Difficulty::Hard,
        .prompt = "Farklı thread'lerin aynı değişkeni yalnızca okuması data race oluşturur.",
        .acceptedAnswers = {"2"},
        .explanation = "Yarış için en az birinin yazması gerekir.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3285, .topicId = 113,
        .type = QuestionType::CompleteLine, .difficulty = Difficulty::Hard,
        .prompt =
            "void kare(int n, int& s) { s = n * n; }\n"
            "int main() {\n"
            "    int s = 0;\n"
            "    std::thread t(kare, 6, _____);\n"
            "    t.join();\n"
            "    std::cout << s;\n"
            "}\n"
            "\n"
            "Sonucun s'ye yazılması için boşluğu doldur.",
        .acceptedAnswers = {"std::ref(s)"},
        .explanation = "std::ref, kopyalanabilen bir referans sarmalayıcısı üretir.",
        .baseXp = 30,
    });
    // Topic 114: std::mutex
    questions.push_back(Question{
        .id = 3286, .topicId = 114,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Easy,
        .prompt =
            "std::mutex m;\n"
            "{\n"
            "    std::lock_guard<std::mutex> k(m);\n"
            "    std::cout << \"a\";\n"
            "}\n"
            "std::cout << m.try_lock();\n"
            "m.unlock();\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"a1"},
        .explanation = "Blok bitince lock_guard kilidi bıraktığından try_lock başarılı olur.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3287, .topicId = 114,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Easy,
        .prompt = "std::lock_guard'ın yararı nedir?",
        .options = {
            "Kilidi daha hızlı alır",
            "Birden çok thread'i aynı anda içeri alır",
            "Kapsam bitince kilidi kendiliğinden bırakır",
            "Deadlock'ı her zaman önler"},
        .acceptedAnswers = {"c"},
        .explanation = "RAII sayesinde return veya istisna durumunda kilit açık kalmaz.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3288, .topicId = 114,
        .type = QuestionType::TrueFalse, .difficulty = Difficulty::Easy,
        .prompt = "Aynı veriye yazan thread'lerin farklı mutex'ler kullanması veriyi korur.",
        .acceptedAnswers = {"2"},
        .explanation = "Dışlama ancak herkes aynı mutex'i kullanırsa sağlanır.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3289, .topicId = 114,
        .type = QuestionType::FillBlank, .difficulty = Difficulty::Easy,
        .prompt = "Aynı anda tek thread'in girebildiği kod bölümüne kritik _____ denir.",
        .acceptedAnswers = {"bölge"},
        .explanation = "Kritik bölge mümkün olduğunca kısa tutulmalıdır.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3290, .topicId = 114,
        .type = QuestionType::CompleteLine, .difficulty = Difficulty::Easy,
        .prompt =
            "std::mutex m;\n"
            "int x = 0;\n"
            "{\n"
            "    std::_____<std::mutex> k(m);\n"
            "    ++x;\n"
            "}\n"
            "std::cout << x;\n"
            "\n"
            "Kapsam boyunca kilidi tutan en sade RAII sınıfını yaz.",
        .acceptedAnswers = {"lock_guard", "scoped_lock", "unique_lock"},
        .explanation = "lock_guard kurulurken kilitler, yok olurken bırakır.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3291, .topicId = 114,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Medium,
        .prompt =
            "std::atomic<int> s = 0;\n"
            "std::vector<std::thread> t;\n"
            "for (int i = 0; i < 4; ++i) t.emplace_back([&s] { for (int j = 0; j < 500; ++j) ++s; });\n"
            "for (auto& x : t) x.join();\n"
            "std::cout << s;\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"2000"},
        .explanation =
            "atomic üzerinde ++ bölünmez bir işlemdir; mutex olmadan da 4 × 500 kayıpsız sayılır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3292, .topicId = 114,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Medium,
        .prompt =
            "std::atomic<int> a = 5;\n"
            "int eski = a.fetch_add(3);\n"
            "std::cout << eski << a;\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"58"},
        .explanation = "fetch_add toplamadan önceki değeri döndürür.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3293, .topicId = 114,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Medium,
        .prompt =
            "std::mutex m;\n"
            "void yaz(bool hata) {\n"
            "    m.lock();\n"
            "    if (hata) return;\n"
            "    std::cout << \"x\";\n"
            "    m.unlock();\n"
            "}\n"
            "int main() {\n"
            "    yaz(true);\n"
            "    std::cout << m.try_lock();\n"
            "}\n"
            "\n"
            "Çıktı 0. Sorun nedir?",
        .options = {
            "mutex global olamaz",
            "bool parametre kilitlenemez",
            "try_lock her zaman 0 döner",
            "Erken return kilidi açık bırakmadan çıkıyor; lock_guard kullanılmalı"},
        .acceptedAnswers = {"d"},
        .explanation = "lock_guard her çıkış yolunda kilidi bırakır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3294, .topicId = 114,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Medium,
        .prompt =
            "std::mutex a;\n"
            "std::mutex b = a;\n"
            "\n"
            "Neden derlenmez?",
        .options = {
            "mutex kopyalanamaz ve taşınamaz",
            "İki mutex aynı kapsamda olamaz",
            "a kilitli değildir",
            "mutex static olmalıdır"},
        .acceptedAnswers = {"a"},
        .explanation = "Bir kilidin kopyası anlamsızdır; paylaşmak için referans geçirilir.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3295, .topicId = 114,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Medium,
        .prompt = "std::condition_variable ne için kullanılır?",
        .options = {
            "Kilitsiz sayaç tutmak",
            "Bir koşul gerçekleşene kadar thread'i bekletmek",
            "Thread oluşturmak",
            "Koşullu derleme yapmak"},
        .acceptedAnswers = {"b"},
        .explanation =
            "Üretici-tüketici kuyruğunda \"veri geldi\" haberini vermek için kullanılır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3296, .topicId = 114,
        .type = QuestionType::Scenario, .difficulty = Difficulty::Medium,
        .prompt = "Birden çok thread yalnızca bir istek sayacını artırıyor. En sade doğru çözüm?",
        .options = {
            "Sıradan int",
            "volatile int",
            "std::atomic<int>",
            "Her thread'e sleep eklemek"},
        .acceptedAnswers = {"c"},
        .explanation = "volatile thread güvenliği sağlamaz. Tek değişken için atomic yeterlidir.",
        .baseXp = 25,
    });
    questions.push_back(Question{
        .id = 3297, .topicId = 114,
        .type = QuestionType::TrueFalse, .difficulty = Difficulty::Medium,
        .prompt = "volatile int, thread'ler arasında güvenli bir sayaçtır.",
        .acceptedAnswers = {"2"},
        .explanation = "volatile atomiklik ve sıralama garantisi vermez; std::atomic gerekir.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3298, .topicId = 114,
        .type = QuestionType::TrueFalse, .difficulty = Difficulty::Medium,
        .prompt = "std::scoped_lock birden fazla mutex'i deadlock olmadan alabilir.",
        .acceptedAnswers = {"1"},
        .explanation = "Kilitleri alırken deadlock önleyen bir algoritma kullanır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3299, .topicId = 114,
        .type = QuestionType::FillBlank, .difficulty = Difficulty::Medium,
        .prompt =
            "İki thread'in birbirinin kilidini sonsuza dek beklemesine _____ denir (İngilizce "
            "tek kelime).",
        .acceptedAnswers = {"deadlock"},
        .explanation = "Kilitleri hep aynı sırayla veya scoped_lock ile almak bunu önler.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3300, .topicId = 114,
        .type = QuestionType::FillBlank, .difficulty = Difficulty::Medium,
        .prompt = "Mutex olmadan bölünmez işlem sunan şablon std::_____<T> 'dir.",
        .acceptedAnswers = {"atomic", "std::atomic"},
        .explanation = "Tek değişkenlik sayaç ve bayraklar için uygundur.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3301, .topicId = 114,
        .type = QuestionType::FindError, .difficulty = Difficulty::Medium,
        .prompt =
            "1: #include <mutex>\n"
            "2: int main() {\n"
            "3:     std::mutex m;\n"
            "4:     std::unique_lock<std::mutex> a(m);\n"
            "5:     a.unlock();\n"
            "6:     std::lock_guard<std::mutex> b(m);\n"
            "7:     b.unlock();\n"
            "8:     return 0;\n"
            "9: }\n"
            "\n"
            "Hata kaçıncı satırda? (yalnızca satır numarasını yazın)",
        .acceptedAnswers = {"7"},
        .explanation =
            "lock_guard'ın unlock() fonksiyonu yoktur; elle bırakmak gerekiyorsa unique_lock "
            "kullanılır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3302, .topicId = 114,
        .type = QuestionType::FindError, .difficulty = Difficulty::Medium,
        .prompt =
            "1: #include <mutex>\n"
            "2: struct Hesap {\n"
            "3:     mutable std::mutex m;\n"
            "4:     int bakiye = 0;\n"
            "5: };\n"
            "6: int main() {\n"
            "7:     Hesap a;\n"
            "8:     a.bakiye = 5;\n"
            "9:     Hesap b = a;\n"
            "10:     return b.bakiye;\n"
            "11: }\n"
            "\n"
            "Hata kaçıncı satırda? (yalnızca satır numarasını yazın)",
        .acceptedAnswers = {"9"},
        .explanation = "mutex üyesi kopyalanamadığı için Hesap da kopyalanamaz.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3303, .topicId = 114,
        .type = QuestionType::OrderCode, .difficulty = Difficulty::Medium,
        .prompt =
            "x'i thread içinde, kilit altındayken artırıp sonucu en son yazdıran kodu sırala. "
            "(numaraları boşlukla ayırarak yazın)",
        .options = {
            "std::cout << x;",
            "});\n"
            "t.join();",
            "std::mutex m; int x = 0;",
            "x += 5;",
            "std::thread t([&] {\n"
            "    std::lock_guard<std::mutex> k(m);"},
        .acceptedAnswers = {"3 5 4 2 1"},
        .explanation =
            "Kilit veriyi değiştirmeden önce alınmalıdır; çalışsa bile ters sıra korumasızdır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3304, .topicId = 114,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Hard,
        .prompt =
            "std::mutex m;\n"
            "std::unique_lock<std::mutex> k(m);\n"
            "std::cout << k.owns_lock();\n"
            "k.unlock();\n"
            "std::cout << k.owns_lock();\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"10"},
        .explanation =
            "unique_lock, lock_guard'dan farklı olarak elle bırakılıp yeniden alınabilir.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3305, .topicId = 114,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Hard,
        .prompt =
            "std::mutex m;\n"
            "try {\n"
            "    std::lock_guard<std::mutex> k(m);\n"
            "    throw 1;\n"
            "} catch (int) {\n"
            "    std::cout << (m.try_lock() ? \"serbest\" : \"kilitli\");\n"
            "    m.unlock();\n"
            "}\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"serbest"},
        .explanation = "İstisna yayılırken lock_guard yok edilir ve kilidi bırakır (RAII).",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3306, .topicId = 114,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Hard,
        .prompt =
            "std::once_flag b;\n"
            "int n = 0;\n"
            "std::vector<std::thread> t;\n"
            "for (int i = 0; i < 5; ++i) t.emplace_back([&] { std::call_once(b, [&] { ++n; }); });\n"
            "for (auto& x : t) x.join();\n"
            "std::cout << n;\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"1"},
        .explanation =
            "call_once, kaç thread çağırırsa çağırsın verilen işi yalnızca bir kez yapar.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3307, .topicId = 114,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Hard,
        .prompt =
            "void a() { m1.lock(); m2.lock(); /* iş */ m2.unlock(); m1.unlock(); }\n"
            "void b() { m2.lock(); m1.lock(); /* iş */ m1.unlock(); m2.unlock(); }\n"
            "\n"
            "a ve b farklı thread'lerde çalışırsa ne olabilir?",
        .options = {
            "Data race",
            "Derleme hatası",
            "Kilitler birbirini hızlandırır",
            "Deadlock: ikisi de diğerinin kilidini bekler"},
        .acceptedAnswers = {"d"},
        .explanation = "Çözüm, std::scoped_lock kilit(m1, m2); ile ikisini birlikte almaktır.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3308, .topicId = 114,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Hard,
        .prompt =
            "void f() {\n"
            "    std::lock_guard<std::mutex>(m);\n"
            "    ++paylasilan;\n"
            "}\n"
            "\n"
            "Bu satır neden veriyi korumaz?",
        .options = {
            "İsim verilmediği için kilit satır sonunda bırakılır",
            "lock_guard int'i koruyamaz",
            "m kopyalanır",
            "++ zaten atomiktir"},
        .acceptedAnswers = {"a"},
        .explanation =
            "Guard'ın bir adı olmalıdır; adsız ifade kapsam boyunca yaşayan bir kilit oluşturmaz.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3309, .topicId = 114,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Hard,
        .prompt = "cv.wait(kilit, kosul) çağrısında koşul neden verilir?",
        .options = {
            "Bekleme süresini sınırlamak için",
            "Sahte uyanmalara (spurious wakeup) karşı koşul yeniden denetlensin diye",
            "Kilidi hiç bırakmamak için",
            "notify_one'a gerek kalmasın diye"},
        .acceptedAnswers = {"b"},
        .explanation =
            "Thread haber gelmeden de uyanabilir; koşul sağlanana kadar beklemeye devam eder.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3310, .topicId = 114,
        .type = QuestionType::Scenario, .difficulty = Difficulty::Hard,
        .prompt =
            "Veri çoğunlukla okunuyor, nadiren yazılıyor ve mutex okuyucuları bekletiyor. Ne "
            "kullanabilirsin?",
        .options = {
            "Kilidi tamamen kaldırmak",
            "Her okuyucuya ayrı mutex",
            "std::shared_mutex: okuyanlar shared_lock, yazan unique_lock",
            "volatile"},
        .acceptedAnswers = {"c"},
        .explanation =
            "shared_mutex, birden çok okuyucuya aynı anda izin verir. Kazancı ölçümle "
            "doğrulanmalıdır.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3311, .topicId = 114,
        .type = QuestionType::Scenario, .difficulty = Difficulty::Hard,
        .prompt =
            "Kilit altındayken dosyaya yazıyorsun ve bütün thread'ler yavaşladı. İlk iyileştirme?",
        .options = {
            "Thread sayısını iki katına çıkarmak",
            "lock_guard yerine lock() kullanmak",
            "mutex'i global yapmak",
            "Kilit altında yalnızca veriyi kopyalamak, dosyaya kilit dışında yazmak"},
        .acceptedAnswers = {"d"},
        .explanation = "Kritik bölge kısa tutulmalı; I/O gibi yavaş işler dışarıda yapılmalıdır.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3312, .topicId = 114,
        .type = QuestionType::TrueFalse, .difficulty = Difficulty::Hard,
        .prompt = "Aynı thread'in sahip olduğu std::mutex'i yeniden kilitlemesi güvenlidir.",
        .acceptedAnswers = {"2"},
        .explanation =
            "Tanımsız davranıştır, genellikle kilitlenir. Gerekiyorsa std::recursive_mutex "
            "vardır.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3313, .topicId = 114,
        .type = QuestionType::CompleteLine, .difficulty = Difficulty::Hard,
        .prompt =
            "std::mutex a, b;\n"
            "{\n"
            "    std::_____ k(a, b);\n"
            "    std::cout << \"iki\";\n"
            "}\n"
            "\n"
            "İki mutex'i deadlock riski olmadan birlikte alan sınıfı yaz.",
        .acceptedAnswers = {"scoped_lock"},
        .explanation = "scoped_lock istenen sayıda mutex alabilir.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3314, .topicId = 114,
        .type = QuestionType::FixCode, .difficulty = Difficulty::Hard,
        .prompt =
            "Aşağıdaki kodu düzeltin:\n"
            "\n"
            "struct Sayac {\n"
            "    std::mutex m;\n"
            "    int n = 0;\n"
            "    int oku() const { std::lock_guard<std::mutex> k(m); return n; }\n"
            "};\n"
            "int main() { Sayac s; std::cout << s.oku(); }\n"
            "\n"
            "const fonksiyon mutex'i kilitleyemiyor. Üyenin bildirimini tek kelimeyle düzelt. Düzeltilmiş satırı yazın.",
        .acceptedAnswers = {"mutable std::mutex m;"},
        .explanation =
            "mutable üye, const fonksiyon içinde de değiştirilebilir; mutex bunun klasik "
            "örneğidir.",
        .baseXp = 30,
    });
    // Topic 115: std::async ve future
    questions.push_back(Question{
        .id = 3315, .topicId = 115,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Easy,
        .prompt =
            "auto f = std::async([] { return 6 * 7; });\n"
            "std::cout << f.get();\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"42"},
        .explanation = "get() işin bitmesini bekler ve dönen değeri verir.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3316, .topicId = 115,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Easy,
        .prompt = "std::future::get() iş henüz bitmemişse ne yapar?",
        .options = {
            "Bitene kadar bekler",
            "0 döndürür",
            "İstisna fırlatır",
            "İşi iptal eder"},
        .acceptedAnswers = {"a"},
        .explanation = "get() hem bekleme hem sonuç alma işlemidir.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3317, .topicId = 115,
        .type = QuestionType::TrueFalse, .difficulty = Difficulty::Easy,
        .prompt = "std::async'in döndürdüğü nesne std::future türündedir.",
        .acceptedAnswers = {"1"},
        .explanation = "Şablon parametresi, işin dönüş türüdür.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3318, .topicId = 115,
        .type = QuestionType::FillBlank, .difficulty = Difficulty::Easy,
        .prompt = "std::async sonucunu alan üye fonksiyon _____() fonksiyonudur.",
        .acceptedAnswers = {"get"},
        .explanation = "get() bekler ve değeri döndürür.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3319, .topicId = 115,
        .type = QuestionType::CompleteLine, .difficulty = Difficulty::Easy,
        .prompt =
            "int iki(int x) { return x * 2; }\n"
            "int main() {\n"
            "    std::future<int> f = std::_____(iki, 9);\n"
            "    std::cout << f.get();\n"
            "}\n"
            "\n"
            "İşi başlatıp future döndüren fonksiyonu yaz.",
        .acceptedAnswers = {"async"},
        .explanation = "Argümanlar fonksiyon adından sonra verilir.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3320, .topicId = 115,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Medium,
        .prompt =
            "auto f = std::async(std::launch::deferred, [] { std::cout << \"is\"; return 1; });\n"
            "std::cout << \"once \";\n"
            "std::cout << f.get();\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"once is1"},
        .explanation = "deferred iş ancak get() çağrılınca, aynı thread'de çalışır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3321, .topicId = 115,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Medium,
        .prompt =
            "std::promise<int> p;\n"
            "std::future<int> f = p.get_future();\n"
            "std::thread t([&p] { p.set_value(8); });\n"
            "std::cout << f.get();\n"
            "t.join();\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"8"},
        .explanation = "promise değeri gönderir, future alır; get() değer gelene kadar bekler.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3322, .topicId = 115,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Medium,
        .prompt =
            "auto f = std::async([] { return 1; });\n"
            "std::cout << f.valid();\n"
            "f.get();\n"
            "std::cout << f.valid();\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"10"},
        .explanation = "get() sonucu teslim edip future'ı boşaltır; ikinci get() geçersizdir.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3323, .topicId = 115,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Medium,
        .prompt =
            "std::future<int> a = std::async([] { return 1; });\n"
            "std::future<int> b = a;\n"
            "\n"
            "Neden derlenmez?",
        .options = {
            "Lambda int döndüremez",
            "future kopyalanamaz, yalnızca taşınabilir",
            "b için promise gerekir",
            "async void döndürür"},
        .acceptedAnswers = {"b"},
        .explanation =
            "Sonucun tek alıcısı vardır. Birden çok alıcı için std::shared_future kullanılır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3324, .topicId = 115,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Medium,
        .prompt =
            "auto f = std::async(std::launch::async, [] {\n"
            "    std::this_thread::sleep_for(std::chrono::milliseconds(300));\n"
            "    return 1;\n"
            "});\n"
            "auto d = f.wait_for(std::chrono::milliseconds(1));\n"
            "std::cout << (d == std::future_status::timeout);\n"
            "\n"
            "wait_for burada ne işe yarar?",
        .options = {
            "İşi 1 ms sonra iptal eder",
            "İşi hızlandırır",
            "Sonucu belirli süre bekleyip hazır olup olmadığını söyler",
            "get() ile aynıdır"},
        .acceptedAnswers = {"c"},
        .explanation = "İş iptal edilmez; yalnızca bekleme sınırlanır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3325, .topicId = 115,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Medium,
        .prompt = "std::thread yerine std::async'i seçmenin başlıca yararı nedir?",
        .options = {
            "Her zaman daha az bellek kullanır",
            "Kilitleri gereksiz kılar",
            "Sırayı garanti eder",
            "Dönüş değeri ve istisnalar future ile kendiliğinden taşınır"},
        .acceptedAnswers = {"d"},
        .explanation =
            "thread ile sonuç almak için paylaşılan değişken, istisna için ek kod gerekir.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3326, .topicId = 115,
        .type = QuestionType::Scenario, .difficulty = Difficulty::Medium,
        .prompt =
            "Üç web servisinden veri alıp birleştireceksin; istekler birbirinden bağımsız. "
            "Yaklaşım?",
        .options = {
            "Üçünü std::async ile başlatıp sonra üçünün get()'ini çağırmak",
            "Sırayla biri bitince diğerini çağırmak",
            "Her async'ten hemen sonra get() çağırmak",
            "Üç ayrı program yazmak"},
        .acceptedAnswers = {"a"},
        .explanation = "Hemen get() çağırmak işleri yine sıraya sokar; önce hepsi başlatılmalıdır.",
        .baseXp = 25,
    });
    questions.push_back(Question{
        .id = 3327, .topicId = 115,
        .type = QuestionType::TrueFalse, .difficulty = Difficulty::Medium,
        .prompt = "Bir std::future üzerinde get() istenildiği kadar çağrılabilir.",
        .acceptedAnswers = {"2"},
        .explanation = "Yalnızca bir kez; yinelenen okuma için shared_future gerekir.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3328, .topicId = 115,
        .type = QuestionType::TrueFalse, .difficulty = Difficulty::Medium,
        .prompt =
            "std::launch::deferred ile verilen iş, get() veya wait() çağrılmazsa hiç çalışmaz.",
        .acceptedAnswers = {"1"},
        .explanation = "Çalıştırma, sonuç istenene kadar ertelenir.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3329, .topicId = 115,
        .type = QuestionType::FillBlank, .difficulty = Difficulty::Medium,
        .prompt = "future ve async <_____> başlığındadır.",
        .acceptedAnswers = {"future"},
        .explanation = "promise, packaged_task ve shared_future da aynı başlıktadır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3330, .topicId = 115,
        .type = QuestionType::FillBlank, .difficulty = Difficulty::Medium,
        .prompt = "future'a değeri elle gönderen nesne std::_____ 'dir.",
        .acceptedAnswers = {"promise", "std::promise"},
        .explanation = "promise yazan uç, future okuyan uçtur.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3331, .topicId = 115,
        .type = QuestionType::CompleteLine, .difficulty = Difficulty::Medium,
        .prompt =
            "auto f = std::async(std::launch::_____, [] { return std::this_thread::get_id(); });\n"
            "std::cout << (f.get() != std::this_thread::get_id());\n"
            "\n"
            "İşin mutlaka ayrı bir thread'de çalışması için boşluğu doldur.",
        .acceptedAnswers = {"async"},
        .explanation =
            "launch::async yeni bir thread garantisi verir; kimlikler bu yüzden farklıdır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3332, .topicId = 115,
        .type = QuestionType::FindError, .difficulty = Difficulty::Medium,
        .prompt =
            "1: #include <future>\n"
            "2: int main() {\n"
            "3:     std::future<int> f = std::async([] { return 1; });\n"
            "4:     std::future<int> g = std::move(f);\n"
            "5:     std::future<int> h = g;\n"
            "6:     return h.get();\n"
            "7: }\n"
            "\n"
            "Hata kaçıncı satırda? (yalnızca satır numarasını yazın)",
        .acceptedAnswers = {"5"},
        .explanation = "future kopyalanamaz; std::move(g) gerekir.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3333, .topicId = 115,
        .type = QuestionType::FindError, .difficulty = Difficulty::Medium,
        .prompt =
            "1: #include <future>\n"
            "2: #include <string>\n"
            "3: int main() {\n"
            "4:     auto f = std::async([] { return std::string(\"a\"); });\n"
            "5:     std::string s = f.get();\n"
            "6:     auto g = std::async([] { return std::string(\"b\"); });\n"
            "7:     int n = g.get();\n"
            "8:     return n;\n"
            "9: }\n"
            "\n"
            "Hata kaçıncı satırda? (yalnızca satır numarasını yazın)",
        .acceptedAnswers = {"7"},
        .explanation = "g.get() std::string döndürür; int'e atanamaz.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3334, .topicId = 115,
        .type = QuestionType::FixCode, .difficulty = Difficulty::Medium,
        .prompt =
            "Aşağıdaki kodu düzeltin:\n"
            "\n"
            "std::future<int> f = std::async([] { return 5; });\n"
            "int x = f;\n"
            "std::cout << x;\n"
            "\n"
            "Sonuç future'dan açıkça istenmelidir. Satırı düzelt. Düzeltilmiş satırı yazın.",
        .acceptedAnswers = {"int x = f.get();", "auto x = f.get();"},
        .explanation = "get() bekleyip int değeri döndürür.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3335, .topicId = 115,
        .type = QuestionType::OrderCode, .difficulty = Difficulty::Medium,
        .prompt =
            "promise ile değer gönderen kodu sırala: future thread başlamadan alınsın, sonuç "
            "join'den önce okunsun. (numaraları boşlukla ayırarak yazın)",
        .options = {
            "std::cout << f.get();",
            "t.join();",
            "std::thread t([&p] { p.set_value(3); });",
            "std::promise<int> p;",
            "auto f = p.get_future();"},
        .acceptedAnswers = {"4 5 3 1 2"},
        .explanation = "Future, promise başka thread'e verilmeden önce alınır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3336, .topicId = 115,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Hard,
        .prompt =
            "auto f = std::async(std::launch::async, []() -> int { throw std::runtime_error(\"hata\"); });\n"
            "try {\n"
            "    f.get();\n"
            "} catch (const std::exception& e) {\n"
            "    std::cout << e.what();\n"
            "}\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"hata"},
        .explanation = "Görevdeki istisna saklanır ve get() çağrısında yeniden fırlatılır.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3337, .topicId = 115,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Hard,
        .prompt =
            "std::vector<std::future<int>> v;\n"
            "for (int i = 1; i <= 3; ++i) v.push_back(std::async(std::launch::async, [i] { return i * 10; }));\n"
            "int t = 0;\n"
            "for (auto& f : v) t += f.get();\n"
            "std::cout << t;\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"60"},
        .explanation = "Bütün işler başlatıldıktan sonra sonuçlar toplanır: 10 + 20 + 30.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3338, .topicId = 115,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Hard,
        .prompt =
            "std::async(std::launch::async, uzunIs);\n"
            "std::async(std::launch::async, uzunIs);\n"
            "\n"
            "İki iş neden art arda çalışır?",
        .options = {
            "async aynı anda tek iş yapabilir",
            "Saklanmayan future'ın destructor'ı işin bitmesini bekler",
            "uzunIs aynı fonksiyondur",
            "launch::async deferred demektir"},
        .acceptedAnswers = {"b"},
        .explanation = "Future'lar değişkende saklanırsa işler birlikte ilerler.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3339, .topicId = 115,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Hard,
        .prompt =
            "std::shared_future<int> f = std::async([] { return 4; }).share();\n"
            "std::cout << f.get() + f.get();\n"
            "\n"
            "Bu kod için hangisi doğrudur?",
        .options = {
            "İkinci get() istisna fırlatır",
            "Derlenmez",
            "Geçerlidir, 8 yazar; shared_future'da get() yinelenebilir",
            "İş iki kez çalışır"},
        .acceptedAnswers = {"c"},
        .explanation =
            "share() sonucu birden çok kez okunabilir yapar; görev yine bir kez çalışır.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3340, .topicId = 115,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Hard,
        .prompt = "std::launch belirtilmeden çağrılan std::async için hangisi doğrudur?",
        .options = {
            "Her zaman yeni thread açılır",
            "Her zaman hemen aynı thread'de çalışır",
            "Derlenmez",
            "Kütüphane async veya deferred seçebilir"},
        .acceptedAnswers = {"d"},
        .explanation = "Paralel çalışması şartsa std::launch::async açıkça yazılmalıdır.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3341, .topicId = 115,
        .type = QuestionType::Scenario, .difficulty = Difficulty::Hard,
        .prompt =
            "Arka plandaki görev bazen istisna fırlatıyor ama hiç göremiyorsun. Future'ı "
            "saklıyorsun fakat get() çağırmıyorsun. Neden?",
        .options = {
            "İstisna yalnızca get() çağrılınca yeniden fırlatılır",
            "async istisnaları siler",
            "İstisnalar thread'lerde çalışmaz",
            "noexcept eksik"},
        .acceptedAnswers = {"a"},
        .explanation = "Sonucu gerekmese bile get() çağırıp hatayı ele almak gerekir.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3342, .topicId = 115,
        .type = QuestionType::Scenario, .difficulty = Difficulty::Hard,
        .prompt = "Bir hesaplamanın sonucunu üç ayrı thread'in okuması gerekiyor. Hangisi uygun?",
        .options = {
            "std::future<int>'i kopyalamak",
            "std::shared_future<int>",
            "get()'i üç kez çağırmak",
            "std::promise'i üç kez set etmek"},
        .acceptedAnswers = {"b"},
        .explanation = "shared_future kopyalanabilir ve her kopyada get() çağrılabilir.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3343, .topicId = 115,
        .type = QuestionType::TrueFalse, .difficulty = Difficulty::Hard,
        .prompt = "std::promise::set_value iki kez çağrılabilir.",
        .acceptedAnswers = {"2"},
        .explanation =
            "İkinci çağrı std::future_error fırlatır; değer yalnızca bir kez gönderilir.",
        .baseXp = 30,
    });
    // Topic 116: Header ve source ayrımı
    questions.push_back(Question{
        .id = 3344, .topicId = 116,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Easy,
        .prompt =
            "int f();\n"
            "int main() { std::cout << f(); }\n"
            "int f() { return 4; }\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"4"},
        .explanation = "Bildirim main'den önce olduğu için tanımın sonra gelmesi sorun değildir.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3345, .topicId = 116,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Easy,
        .prompt = "#pragma once ne işe yarar?",
        .options = {
            "Fonksiyonun bir kez çağrılmasını sağlar",
            "Programı bir kez derler",
            "Header'ın aynı derleme biriminde bir kez işlenmesini sağlar",
            "Değişkeni sabit yapar"},
        .acceptedAnswers = {"c"},
        .explanation = "#ifndef / #define / #endif üçlüsünün kısa karşılığıdır.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3346, .topicId = 116,
        .type = QuestionType::TrueFalse, .difficulty = Difficulty::Easy,
        .prompt = "Bir fonksiyon birden fazla kez bildirilebilir.",
        .acceptedAnswers = {"1"},
        .explanation = "Bildirimler tutarlı olduğu sürece yinelenebilir; tanım ise tektir.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3347, .topicId = 116,
        .type = QuestionType::FillBlank, .difficulty = Difficulty::Easy,
        .prompt = "Derlenen parçaları tek programda birleştiren araca _____ denir (İngilizce).",
        .acceptedAnswers = {"linker"},
        .explanation = "\"Undefined reference\" ve LNK ile başlayan hatalar linker'dan gelir.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3348, .topicId = 116,
        .type = QuestionType::CompleteLine, .difficulty = Difficulty::Easy,
        .prompt =
            "_____\n"
            "int main() { std::cout << topla(4, 5); }\n"
            "int topla(int a, int b) { return a + b; }\n"
            "\n"
            "main'in topla'yı görebilmesi için gereken bildirimi yaz.",
        .acceptedAnswers = {"int topla(int a, int b);", "int topla(int, int);"},
        .explanation = "Bildirimde parametre isimleri isteğe bağlıdır.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3349, .topicId = 116,
        .type = QuestionType::FindError, .difficulty = Difficulty::Easy,
        .prompt =
            "1: int iki();\n"
            "2: int main() {\n"
            "3:     int a = iki();\n"
            "4:     int b = uc();\n"
            "5:     return a + b;\n"
            "6: }\n"
            "7: int iki() { return 2; }\n"
            "8: int uc() { return 3; }\n"
            "\n"
            "Hata kaçıncı satırda? (yalnızca satır numarasını yazın)",
        .acceptedAnswers = {"4"},
        .explanation = "uc kullanılmadan önce bildirilmemiştir; tanımın aşağıda olması yetmez.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3350, .topicId = 116,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Medium,
        .prompt =
            "#define TOPLA_H\n"
            "#ifndef TOPLA_H\n"
            "int deger() { return 1; }\n"
            "#else\n"
            "int deger() { return 2; }\n"
            "#endif\n"
            "int main() { std::cout << deger(); }\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"2"},
        .explanation =
            "TOPLA_H tanımlı olduğundan #ifndef bölümü atlanır. Include guard aynı mantıkla "
            "ikinci dahil etmeyi boş bırakır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3351, .topicId = 116,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Medium,
        .prompt =
            "#define KARE(x) x * x\n"
            "int main() { std::cout << KARE(1 + 2); }\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"5"},
        .explanation =
            "Makro metin olarak yerleştirilir: 1 + 2 * 1 + 2 = 5. constexpr fonksiyon bu tuzağa "
            "düşmez.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3352, .topicId = 116,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Medium,
        .prompt =
            "struct Sayac {\n"
            "    int artir();\n"
            "    int n = 0;\n"
            "};\n"
            "int Sayac::artir() { return ++n; }\n"
            "int main() {\n"
            "    Sayac s;\n"
            "    s.artir();\n"
            "    std::cout << s.artir();\n"
            "}\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"2"},
        .explanation =
            "Metot gövdesi sınıf dışında Sayac:: önekiyle tanımlanır; genellikle .cpp "
            "dosyasındadır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3353, .topicId = 116,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Medium,
        .prompt =
            "class Motor;\n"
            "struct Araba { Motor m; };\n"
            "\n"
            "Neden derlenmez?",
        .options = {
            "class ile struct karışamaz",
            "m private'tır",
            "Motor'un adı büyük harfle başlar",
            "Üye nesne için Motor'un tam tanımı gerekir"},
        .acceptedAnswers = {"d"},
        .explanation =
            "Derleyici Araba'nın boyutunu hesaplamak için Motor'un boyutunu bilmelidir. Pointer "
            "için ön bildirim yeterdi.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3354, .topicId = 116,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Medium,
        .prompt =
            "// matematik.h\n"
            "#pragma once\n"
            "int kare(int x) { return x * x; }\n"
            "\n"
            "Bu header iki ayrı .cpp dosyasına dahil edilirse ne olur?",
        .options = {
            "Bağlayıcı \"multiple definition\" hatası verir",
            "#pragma once bunu önler",
            "Uyarı verip birini seçer",
            "Sorun çıkmaz"},
        .acceptedAnswers = {"a"},
        .explanation =
            "#pragma once yalnızca aynı .cpp içindeki tekrarı önler. inline yazmak veya gövdeyi "
            ".cpp'ye taşımak gerekir.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3355, .topicId = 116,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Medium,
        .prompt =
            "int hesapla(int x);\n"
            "int main() { return hesapla(3); }\n"
            "\n"
            "hesapla hiçbir .cpp dosyasında tanımlanmamış. Hata hangi aşamada çıkar?",
        .options = {
            "Ön işleme",
            "Bağlama (linker)",
            "Derleme",
            "Çalışma zamanı"},
        .acceptedAnswers = {"b"},
        .explanation =
            "Bildirim yeterli olduğu için derleme geçer; bağlayıcı gövdeyi bulamayınca "
            "\"undefined reference\" veya LNK2019 verir.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3356, .topicId = 116,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Medium,
        .prompt = "#include \"dosya.h\" ile #include <dosya.h> arasındaki yaygın fark nedir?",
        .options = {
            "Tırnaklı biçim daha hızlı derlenir",
            "Açılı biçim yalnızca C içindir",
            "Tırnaklı biçim önce mevcut dosyanın klasörüne bakar",
            "Fark yoktur"},
        .acceptedAnswers = {"c"},
        .explanation =
            "Proje dosyaları için tırnak, sistem ve kütüphane dosyaları için açılı ayraç "
            "kullanılır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3357, .topicId = 116,
        .type = QuestionType::Scenario, .difficulty = Difficulty::Medium,
        .prompt =
            "main.cpp derleniyor ama \"undefined reference to topla\" alıyorsun. topla.cpp "
            "projede var. En olası neden?",
        .options = {
            "topla.h eksiktir",
            "main fonksiyonu yanlıştır",
            "iostream eksiktir",
            "topla.cpp derleme listesine (ör. CMakeLists.txt) eklenmemiştir"},
        .acceptedAnswers = {"d"},
        .explanation = "Bağlayıcı yalnızca kendisine verilen nesne dosyalarına bakar.",
        .baseXp = 25,
    });
    questions.push_back(Question{
        .id = 3358, .topicId = 116,
        .type = QuestionType::Scenario, .difficulty = Difficulty::Medium,
        .prompt =
            "Bir yardımcı fonksiyon yalnızca tek bir .cpp içinde kullanılacak. Nereye yazarsın?",
        .options = {
            "O .cpp dosyasındaki adsız namespace'e",
            "Bir header'a",
            "Global olarak main.cpp'ye",
            "Her .cpp'ye kopyalarım"},
        .acceptedAnswers = {"a"},
        .explanation =
            "Adsız namespace ismi o derleme birimine özel yapar ve başka dosyalarla çakışmayı "
            "önler.",
        .baseXp = 25,
    });
    questions.push_back(Question{
        .id = 3359, .topicId = 116,
        .type = QuestionType::TrueFalse, .difficulty = Difficulty::Medium,
        .prompt = "Sınıf tanımının içinde gövdesi yazılan metotlar kendiliğinden inline sayılır.",
        .acceptedAnswers = {"1"},
        .explanation = "Bu yüzden header'da olmaları \"multiple definition\" hatası vermez.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3360, .topicId = 116,
        .type = QuestionType::TrueFalse, .difficulty = Difficulty::Medium,
        .prompt = "Varsayılan parametre değeri hem bildirimde hem tanımda yazılmalıdır.",
        .acceptedAnswers = {"2"},
        .explanation =
            "Yalnızca bir kez, genellikle header'daki bildirimde yazılır; ikisinde de yazmak "
            "hatadır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3361, .topicId = 116,
        .type = QuestionType::FillBlank, .difficulty = Difficulty::Medium,
        .prompt = "Bir ismin gövdesini vermeden varlığını duyuran satıra _____ denir (Türkçe).",
        .acceptedAnswers = {"bildirim"},
        .explanation = "Gövdeyi veren satır ise tanımdır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3362, .topicId = 116,
        .type = QuestionType::FillBlank, .difficulty = Difficulty::Medium,
        .prompt =
            "Header'ın içinde tanımlanan normal bir fonksiyonun birden çok .cpp'de sorun "
            "çıkarmaması için başına _____ yazılır.",
        .acceptedAnswers = {"inline"},
        .explanation =
            "inline, özdeş tanımların birden çok derleme biriminde bulunmasına izin verir.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3363, .topicId = 116,
        .type = QuestionType::CompleteLine, .difficulty = Difficulty::Medium,
        .prompt =
            "struct Kutu { int hacim() const; int k = 3; };\n"
            "int _____hacim() const { return k * k * k; }\n"
            "int main() { std::cout << Kutu().hacim(); }\n"
            "\n"
            "Metodu sınıf dışında tanımlamak için gereken öneki yaz.",
        .acceptedAnswers = {"Kutu::"},
        .explanation = "Önek, fonksiyonun hangi sınıfa ait olduğunu belirtir.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3364, .topicId = 116,
        .type = QuestionType::FixCode, .difficulty = Difficulty::Medium,
        .prompt =
            "Aşağıdaki kodu düzeltin:\n"
            "\n"
            "struct Sayac {\n"
            "    int n = 0;\n"
            "    int artir();\n"
            "};\n"
            "int artir() { return ++n; }\n"
            "int main() { Sayac s; std::cout << s.artir(); }\n"
            "\n"
            "Gövde sınıfa ait değil. Satırı düzelt. Düzeltilmiş satırı yazın.",
        .acceptedAnswers = {"int Sayac::artir() { return ++n; }"},
        .explanation = "Sayac:: öneki olmadan bağımsız bir fonksiyon tanımlanır ve n bulunamaz.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3365, .topicId = 116,
        .type = QuestionType::OrderCode, .difficulty = Difficulty::Medium,
        .prompt =
            "Include guard'lı bildirimi ve onu kullanan kodu sırala. (numaraları boşlukla "
            "ayırarak yazın)",
        .options = {
            "#endif",
            "#ifndef KARE_H",
            "int kare(int x);",
            "int main() { std::cout << kare(3); }\n"
            "int kare(int x) { return x * x; }",
            "#define KARE_H"},
        .acceptedAnswers = {"2 5 3 1 4"},
        .explanation = "Guard önce makronun tanımsız olduğunu denetler, sonra tanımlar.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3366, .topicId = 116,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Hard,
        .prompt =
            "inline int sayac = 0;\n"
            "inline int artir() { return ++sayac; }\n"
            "int main() {\n"
            "    artir();\n"
            "    std::cout << artir() << sayac;\n"
            "}\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"22"},
        .explanation =
            "inline değişken ve fonksiyonlar header'da tanımlanabilir; bütün program tek bir "
            "kopyayı paylaşır.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3367, .topicId = 116,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Hard,
        .prompt =
            "class Motor;\n"
            "struct Araba { Motor* m = nullptr; };\n"
            "int main() {\n"
            "    Araba a;\n"
            "    std::cout << (a.m == nullptr);\n"
            "}\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"1"},
        .explanation =
            "Ön bildirim (forward declaration) pointer üyesi için yeterlidir; Motor'un tanımı "
            "gerekmez.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3368, .topicId = 116,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Hard,
        .prompt =
            "// a.h\n"
            "#pragma once\n"
            "#include \"b.h\"\n"
            "struct A { B* b; };\n"
            "// b.h\n"
            "#pragma once\n"
            "#include \"a.h\"\n"
            "struct B { A* a; };\n"
            "\n"
            "Döngüsel include'un doğru çözümü nedir?",
        .options = {
            "#pragma once'ları silmek",
            "Birinde include yerine struct B; gibi ön bildirim kullanmak",
            "İki dosyayı da iki kez dahil etmek",
            "Pointer yerine nesne kullanmak"},
        .acceptedAnswers = {"b"},
        .explanation =
            "Yalnızca pointer gerektiğinden tam tanıma ihtiyaç yoktur; ön bildirim döngüyü kırar.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3369, .topicId = 116,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Hard,
        .prompt = "One Definition Rule neyi söyler?",
        .options = {
            "Her dosyada tek fonksiyon olabilir",
            "Her sınıfın tek nesnesi olabilir",
            "Bir varlık programda en fazla bir kez tanımlanabilir; inline ve şablonlar özdeş "
            "tanımla istisnadır",
            "Her header tek kez dahil edilebilir"},
        .acceptedAnswers = {"c"},
        .explanation =
            "Kuralı bozmak bağlama hatası veya fark edilmeyen tanımsız davranış doğurur.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3370, .topicId = 116,
        .type = QuestionType::Scenario, .difficulty = Difficulty::Hard,
        .prompt =
            "Küçük bir header'ı değiştirince bütün proje yeniden derleniyor. Etkili ilk adım?",
        .options = {
            "Bütün kodu tek dosyada toplamak",
            "Tüm fonksiyonları header'a taşımak",
            "Derleyici uyarılarını kapatmak",
            "Header'daki gereksiz include'ları kaldırıp yerine ön bildirim kullanmak"},
        .acceptedAnswers = {"d"},
        .explanation =
            "Header ne kadar az şey dahil ederse değişiklikler o kadar az dosyayı etkiler.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3371, .topicId = 116,
        .type = QuestionType::TrueFalse, .difficulty = Difficulty::Hard,
        .prompt = "#include, dahil edilen dosyayı ayrı bir birim olarak derler.",
        .acceptedAnswers = {"2"},
        .explanation = "Ön işlemci dosyanın metnini satırın yerine koyar; ayrıca derlenmez.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3372, .topicId = 116,
        .type = QuestionType::FindError, .difficulty = Difficulty::Hard,
        .prompt =
            "1: int topla(int a, int b = 1);\n"
            "2: int carp(int a, int b);\n"
            "3: int carp(int a, int b) { return a * b; }\n"
            "4: int topla(int a, int b = 1) {\n"
            "5:     return a + b;\n"
            "6: }\n"
            "7: int main() { return topla(1) + carp(2, 3); }\n"
            "\n"
            "Hata kaçıncı satırda? (yalnızca satır numarasını yazın)",
        .acceptedAnswers = {"4"},
        .explanation = "Varsayılan değer bildirimde verilmiştir; tanımda yinelenemez.",
        .baseXp = 30,
    });
    // Topic 117: CMake temelleri
    questions.push_back(Question{
        .id = 3373, .topicId = 117,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Easy,
        .prompt =
            "set(AD \"Ada\")\n"
            "message(\"Merhaba ${AD}\")\n"
            "Yukarıdaki CMake betiği ne yazdırır?",
        .acceptedAnswers = {"Merhaba Ada"},
        .explanation = "set değişken oluşturur, ${AD} değerini yerine koyar.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3374, .topicId = 117,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Easy,
        .prompt = "CMake'in görevi nedir?",
        .options = {
            "Derleme sistemi dosyalarını üretmek",
            "C++ kodunu makine koduna çevirmek",
            "Kodu biçimlendirmek",
            "Programı hata ayıklamak"},
        .acceptedAnswers = {"a"},
        .explanation = "Asıl derlemeyi Ninja, Make veya MSBuild üzerinden derleyici yapar.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3375, .topicId = 117,
        .type = QuestionType::TrueFalse, .difficulty = Difficulty::Easy,
        .prompt = "CMakeLists.txt dosyası C++ koduyla yazılır.",
        .acceptedAnswers = {"2"},
        .explanation = "CMake'in kendi betik dili vardır.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3376, .topicId = 117,
        .type = QuestionType::FillBlank, .difficulty = Difficulty::Easy,
        .prompt = "Kütüphane hedefi oluşturan komut _____ 'dir.",
        .acceptedAnswers = {"add_library"},
        .explanation = "STATIC, SHARED veya INTERFACE türü belirtilebilir.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3377, .topicId = 117,
        .type = QuestionType::CompleteLine, .difficulty = Difficulty::Easy,
        .prompt =
            "cmake_minimum_required(VERSION 3.20)\n"
            "project(Oyun LANGUAGES CXX)\n"
            "_____(oyun main.cpp)\n"
            "\n"
            "main.cpp'den çalıştırılabilir hedef üreten komutu yaz.",
        .acceptedAnswers = {"add_executable"},
        .explanation = "Hedefin adı oyun, kaynağı main.cpp olur.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3378, .topicId = 117,
        .type = QuestionType::FindError, .difficulty = Difficulty::Easy,
        .prompt =
            "1: cmake_minimum_required(VERSION 3.20)\n"
            "2: set(SAYI 4)\n"
            "3: math(EXPR KARE \"${SAYI} * ${SAYI}\")\n"
            "4: mesage(\"${KARE}\")\n"
            "\n"
            "Hata kaçıncı satırda? (yalnızca satır numarasını yazın)",
        .acceptedAnswers = {"4"},
        .explanation = "Komutun adı message'dır; bilinmeyen komut yapılandırmayı durdurur.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3379, .topicId = 117,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Medium,
        .prompt =
            "set(X 5)\n"
            "math(EXPR Y \"${X} * 2 + 1\")\n"
            "message(\"${Y}\")\n"
            "Yukarıdaki CMake betiği ne yazdırır?",
        .acceptedAnswers = {"11"},
        .explanation = "math(EXPR ...) tam sayı ifadesini hesaplayıp değişkene yazar.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3380, .topicId = 117,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Medium,
        .prompt =
            "set(DOSYALAR a.cpp b.cpp c.cpp)\n"
            "list(LENGTH DOSYALAR N)\n"
            "message(\"${N}\")\n"
            "Yukarıdaki CMake betiği ne yazdırır?",
        .acceptedAnswers = {"3"},
        .explanation =
            "Birden çok değer verilen set, noktalı virgülle ayrılmış bir liste oluşturur.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3381, .topicId = 117,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Medium,
        .prompt =
            "foreach(S IN ITEMS 1 2 3)\n"
            "    string(APPEND SONUC \"${S}-\")\n"
            "endforeach()\n"
            "message(\"${SONUC}\")\n"
            "Yukarıdaki CMake betiği ne yazdırır?",
        .acceptedAnswers = {"1-2-3-"},
        .explanation =
            "foreach her elemanı sırayla S'ye koyar; string(APPEND) metnin sonuna ekler.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3382, .topicId = 117,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Medium,
        .prompt =
            "add_executable(uygulama main.cpp)\n"
            "add_library(matematik topla.cpp)\n"
            "\n"
            "main.cpp topla() fonksiyonunu çağırıyor ama bağlama hatası var. Ne eksik?",
        .options = {
            "add_executable(matematik main.cpp)",
            "target_link_libraries(uygulama PRIVATE matematik)",
            "project(matematik)",
            "set(CMAKE_CXX_STANDARD 20)"},
        .acceptedAnswers = {"b"},
        .explanation = "Hedefler kendiliğinden birbirine bağlanmaz; bağımlılık açıkça yazılır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3383, .topicId = 117,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Medium,
        .prompt =
            "cmake -S . -B build\n"
            "cmake --build build\n"
            "\n"
            "Bu iki komut sırasıyla ne yapar?",
        .options = {
            "Derler, ardından çalıştırır",
            "Projeyi indirir, ardından kurar",
            "Derleme dosyalarını üretir, ardından projeyi derler",
            "Test eder, ardından siler"},
        .acceptedAnswers = {"c"},
        .explanation = "-S kaynak klasörünü, -B üretilen dosyaların klasörünü gösterir.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3384, .topicId = 117,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Medium,
        .prompt = "Çalıştırılabilir dosya oluşturan komut hangisidir?",
        .options = {
            "add_library",
            "add_test",
            "project",
            "add_executable"},
        .acceptedAnswers = {"d"},
        .explanation = "İlk argüman hedefin adı, sonrakiler kaynak dosyalarıdır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3385, .topicId = 117,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Medium,
        .prompt = "Ayrı bir build klasörü kullanmanın nedeni nedir?",
        .options = {
            "Üretilen dosyaları kaynaktan ayırmak ve kolayca silebilmek",
            "Derlemeyi iki kat hızlandırmak",
            "CMake'in başka yolu olmaması",
            "Kaynakları yedeklemek"},
        .acceptedAnswers = {"a"},
        .explanation = "build klasörü silinip yeniden üretilebilir ve Git'e eklenmez.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3386, .topicId = 117,
        .type = QuestionType::Scenario, .difficulty = Difficulty::Medium,
        .prompt =
            "Projeye yardimci.cpp ekledin ama fonksiyonları için \"undefined reference\" "
            "alıyorsun. İlk nereye bakarsın?",
        .options = {
            "main.cpp'deki return değerine",
            "CMakeLists.txt'teki kaynak listesine",
            ".gitignore dosyasına",
            "Derleyici sürümüne"},
        .acceptedAnswers = {"b"},
        .explanation = "Listede olmayan dosya derlenmez, bağlayıcı da fonksiyonu bulamaz.",
        .baseXp = 25,
    });
    questions.push_back(Question{
        .id = 3387, .topicId = 117,
        .type = QuestionType::Scenario, .difficulty = Difficulty::Medium,
        .prompt =
            "Release derlemesinde programı ölçmek istiyorsun ve Ninja kullanıyorsun. "
            "Yapılandırma nasıl olmalı?",
        .options = {
            "cmake --release",
            "cmake -S . -B build ve sonra dosyayı yeniden adlandırmak",
            "cmake -S . -B build -DCMAKE_BUILD_TYPE=Release",
            "cmake --build build --fast"},
        .acceptedAnswers = {"c"},
        .explanation =
            "Tek yapılandırmalı üreticilerde (Ninja, Make) derleme türü yapılandırma adımında "
            "seçilir.",
        .baseXp = 25,
    });
    questions.push_back(Question{
        .id = 3388, .topicId = 117,
        .type = QuestionType::TrueFalse, .difficulty = Difficulty::Medium,
        .prompt =
            "PUBLIC olarak verilen include klasörü, hedefi bağlayan diğer hedeflere de geçer.",
        .acceptedAnswers = {"1"},
        .explanation = "PUBLIC, hem hedefin kendisi hem kullananlar için geçerlidir.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3389, .topicId = 117,
        .type = QuestionType::TrueFalse, .difficulty = Difficulty::Medium,
        .prompt = "CMAKE_CXX_STANDARD ayarı, onu izleyen satırlarda oluşturulan hedefleri etkiler.",
        .acceptedAnswers = {"1"},
        .explanation =
            "Değişken, hedef oluşturulurken okunur; bu yüzden add_executable'dan önce "
            "yazılmalıdır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3390, .topicId = 117,
        .type = QuestionType::FillBlank, .difficulty = Difficulty::Medium,
        .prompt = "Kaydedilmiş testleri çalıştıran komut satırı aracı _____ 'tir.",
        .acceptedAnswers = {"ctest"},
        .explanation = "Testler add_test ile kaydedilir, enable_testing() ile açılır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3391, .topicId = 117,
        .type = QuestionType::FillBlank, .difficulty = Difficulty::Medium,
        .prompt =
            "Yalnızca hedefin kendisi için geçerli gereksinimler _____ anahtar kelimesiyle "
            "belirtilir.",
        .acceptedAnswers = {"PRIVATE"},
        .explanation = "PUBLIC ve INTERFACE ise kullananları da etkiler.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3392, .topicId = 117,
        .type = QuestionType::CompleteLine, .difficulty = Difficulty::Medium,
        .prompt =
            "set(RENKLER kirmizi mavi)\n"
            "foreach(R IN LISTS _____)\n"
            "    message(\"${R}\")\n"
            "endforeach()\n"
            "\n"
            "İki rengin de yazılması için boşluğa liste değişkeninin adını yaz.",
        .acceptedAnswers = {"RENKLER"},
        .explanation = "IN LISTS, ${} olmadan değişken adını ister.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3393, .topicId = 117,
        .type = QuestionType::FindError, .difficulty = Difficulty::Medium,
        .prompt =
            "1: cmake_minimum_required(VERSION 3.20)\n"
            "2: set(AD \"oyun\")\n"
            "3: if(AD STREQUAL \"oyun\")\n"
            "4:     message(\"${AD}\")\n"
            "5: endforeach()\n"
            "\n"
            "Hata kaçıncı satırda? (yalnızca satır numarasını yazın)",
        .acceptedAnswers = {"5"},
        .explanation = "if bloğu endif() ile kapanır; endforeach() yalnızca foreach içindir.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3394, .topicId = 117,
        .type = QuestionType::FixCode, .difficulty = Difficulty::Medium,
        .prompt =
            "Aşağıdaki kodu düzeltin:\n"
            "\n"
            "set(TOPLAM 0)\n"
            "math(EXPR TOPLAM \"TOPLAM + 5\")\n"
            "message(\"${TOPLAM}\")\n"
            "\n"
            "Değişkenin adı değil değeri kullanılmalı. Satırı düzelt. Düzeltilmiş satırı yazın.",
        .acceptedAnswers = {"math(EXPR TOPLAM \"${TOPLAM} + 5\")"},
        .explanation = "math metni olduğu gibi okur; değişken değeri ${} ile yerleştirilmelidir.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3395, .topicId = 117,
        .type = QuestionType::OrderCode, .difficulty = Difficulty::Medium,
        .prompt =
            "Standart ayarı hedeften önce gelecek biçimde geçerli bir CMakeLists.txt oluştur. "
            "(numaraları boşlukla ayırarak yazın)",
        .options = {
            "set(CMAKE_CXX_STANDARD 20)",
            "add_executable(hesap main.cpp)",
            "target_compile_options(hesap PRIVATE -Wall)",
            "cmake_minimum_required(VERSION 3.20)",
            "project(Hesap LANGUAGES CXX)"},
        .acceptedAnswers = {"4 5 1 2 3"},
        .explanation = "Sürüm, proje, ayar, hedef, hedefe özel seçenek sırası izlenir.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3396, .topicId = 117,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Hard,
        .prompt =
            "function(degistir)\n"
            "    set(X \"ic\")\n"
            "endfunction()\n"
            "set(X \"dis\")\n"
            "degistir()\n"
            "message(\"${X}\")\n"
            "Yukarıdaki CMake betiği ne yazdırır?",
        .acceptedAnswers = {"dis"},
        .explanation =
            "function kendi kapsamını açar. Dışarıyı değiştirmek için PARENT_SCOPE gerekir.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3397, .topicId = 117,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Hard,
        .prompt =
            "set(D OFF)\n"
            "if(D)\n"
            "    message(\"acik\")\n"
            "elseif(\"abc\" MATCHES \"^a\")\n"
            "    message(\"eslesti\")\n"
            "else()\n"
            "    message(\"yok\")\n"
            "endif()\n"
            "Yukarıdaki CMake betiği ne yazdırır?",
        .acceptedAnswers = {"eslesti"},
        .explanation = "OFF yanlış sayılır; ^a düzenli ifadesi \"abc\" ile eşleşir.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3398, .topicId = 117,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Hard,
        .prompt =
            "add_library(cekirdek cekirdek.cpp)\n"
            "target_include_directories(cekirdek PRIVATE include)\n"
            "add_executable(uyg main.cpp)\n"
            "target_link_libraries(uyg PRIVATE cekirdek)\n"
            "\n"
            "main.cpp, include/cekirdek.h dosyasını bulamıyor. Neden?",
        .options = {
            "add_library yanlış sıradadır",
            "main.cpp kütüphaneye eklenmelidir",
            "include adı yasaktır",
            "include klasörü PRIVATE verildiği için uyg'ye aktarılmaz"},
        .acceptedAnswers = {"d"},
        .explanation = "Kullananların da görmesi gereken klasör PUBLIC olmalıdır.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3399, .topicId = 117,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Hard,
        .prompt =
            "target_compile_definitions(uyg PRIVATE HATA_AYIKLA=1)\n"
            "\n"
            "Bu satırın C++ koduna etkisi nedir?",
        .options = {
            "Kod HATA_AYIKLA adlı makroyu 1 olarak görür",
            "HATA_AYIKLA adlı değişken oluşur",
            "Debug modu açılır",
            "Etkisi yoktur"},
        .acceptedAnswers = {"a"},
        .explanation = "Derleyiciye -DHATA_AYIKLA=1 verilmiş gibi olur; #if ile denetlenebilir.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3400, .topicId = 117,
        .type = QuestionType::Scenario, .difficulty = Difficulty::Hard,
        .prompt =
            "Uyarıları yalnızca kendi hedefinde açmak, bağladığın kütüphaneleri etkilememek "
            "istiyorsun. Hangisi?",
        .options = {
            "add_compile_options(-Wall) en üstte",
            "target_compile_options(uyg PRIVATE -Wall -Wextra)",
            "set(CMAKE_CXX_FLAGS -Wall) en üstte",
            "Uyarıları koda yazmak"},
        .acceptedAnswers = {"b"},
        .explanation =
            "target_ komutları etkiyi tek hedefle sınırlar; PRIVATE kullananlara da yaymaz.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3401, .topicId = 117,
        .type = QuestionType::TrueFalse, .difficulty = Difficulty::Hard,
        .prompt =
            "file(GLOB ...) ile toplanan kaynaklara yeni dosya eklenince derleme her zaman "
            "kendiliğinden onu görür.",
        .acceptedAnswers = {"2"},
        .explanation =
            "Liste yapılandırma sırasında oluşur; cmake yeniden çalışmadan yeni dosya görülmez.",
        .baseXp = 30,
    });
    // Topic 118: Hata ayıklama
    questions.push_back(Question{
        .id = 3402, .topicId = 118,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Easy,
        .prompt =
            "int t = 0;\n"
            "for (int i = 0; i <= 3; ++i) t += i;\n"
            "std::cout << t;\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"6"},
        .explanation =
            "<= yüzünden döngü 4 kez döner: 0+1+2+3. Sınır hataları en yaygın mantık "
            "hatalarındandır.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3403, .topicId = 118,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Easy,
        .prompt = "Breakpoint ne işe yarar?",
        .options = {
            "Satırı siler",
            "Programı hızlandırır",
            "Programı seçilen satırda durdurur",
            "Hatalı satırı düzeltir"},
        .acceptedAnswers = {"c"},
        .explanation = "Durunca değişkenler ve call stack incelenebilir.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3404, .topicId = 118,
        .type = QuestionType::TrueFalse, .difficulty = Difficulty::Easy,
        .prompt = "Derleyici uyarıları yalnızca biçimle ilgilidir, yok sayılabilir.",
        .acceptedAnswers = {"2"},
        .explanation = "-Wall ve /W4 birçok gerçek hatayı çalıştırmadan gösterir.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3405, .topicId = 118,
        .type = QuestionType::FillBlank, .difficulty = Difficulty::Easy,
        .prompt = "Koşul yanlışsa programı durduran makro _____ 'tir (başlığı <cassert>).",
        .acceptedAnswers = {"assert"},
        .explanation = "assert, programcının varsayımlarını belgeler ve sınar.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3406, .topicId = 118,
        .type = QuestionType::CompleteLine, .difficulty = Difficulty::Easy,
        .prompt =
            "int a = 7, b = 2;\n"
            "std::cout << static_cast<_____>(a) / b;\n"
            "\n"
            "Çıktının 3.5 olması için boşluğa tür yaz.",
        .acceptedAnswers = {"double", "float"},
        .explanation = "İşlenenlerden biri kayan noktalı olunca bölme de öyle yapılır.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3407, .topicId = 118,
        .type = QuestionType::FindError, .difficulty = Difficulty::Easy,
        .prompt =
            "1: #include <iostream>\n"
            "2: int main() {\n"
            "3:     int sayac = 0;\n"
            "4:     ++sayac;\n"
            "5:     std::cout << sayaç;\n"
            "6:     return 0;\n"
            "7: }\n"
            "\n"
            "Hata kaçıncı satırda? (yalnızca satır numarasını yazın)",
        .acceptedAnswers = {"5"},
        .explanation = "Değişken sayac adıyla tanımlanmış, sayaç adıyla kullanılmıştır.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3408, .topicId = 118,
        .type = QuestionType::OrderCode, .difficulty = Difficulty::Easy,
        .prompt =
            "Hata ayıklama adımlarını önerilen sırayla diz. (numaraları boşlukla ayırarak yazın)",
        .options = {
            "Nedene dair bir varsayım kurup sına",
            "Hatayı yeniden üreten girdiyi bul",
            "Hatayı yakalayan testi kalıcı olarak ekle",
            "Kök nedeni düzelt",
            "Kodu en küçük hatalı örneğe indir"},
        .acceptedAnswers = {"2 5 1 4 3"},
        .explanation =
            "Yeniden üretme ve daraltma olmadan yapılan düzeltmeler yalnızca belirtiyi "
            "gizleyebilir.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3409, .topicId = 118,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Medium,
        .prompt =
            "int a = 7, b = 2;\n"
            "double s = a / b;\n"
            "std::cout << s;\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"3"},
        .explanation =
            "Bölme int olarak yapılır, sonuç sonra double'a çevrilir. Debugger'da a / b'yi "
            "izlemek bunu hemen gösterir.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3410, .topicId = 118,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Medium,
        .prompt =
            "int x = 5;\n"
            "if (x = 0) std::cout << \"sifir\";\n"
            "else std::cout << \"degil\" << x;\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"degil0"},
        .explanation =
            "= atamadır: x 0 olur ve koşul false sayılır. -Wall bu satır için uyarı verir.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3411, .topicId = 118,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Medium,
        .prompt =
            "std::vector<int> v = {1, 2, 3};\n"
            "try {\n"
            "    std::cout << v.at(3);\n"
            "} catch (const std::out_of_range&) {\n"
            "    std::cout << \"sinir\";\n"
            "}\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"sinir"},
        .explanation =
            "at() sınırı denetler. v[3] ise sessiz tanımsız davranış olurdu; hata ararken at() "
            "yararlıdır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3412, .topicId = 118,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Medium,
        .prompt =
            "for (std::size_t i = v.size() - 1; i >= 0; --i) {\n"
            "    std::cout << v[i];\n"
            "}\n"
            "\n"
            "Bu döngünün hatası nedir?",
        .options = {
            "v[i] yazdırılamaz",
            "--i yerine i-- gerekir",
            "size() negatif olabilir",
            "size_t işaretsizdir; i >= 0 hep doğrudur ve taşar"},
        .acceptedAnswers = {"d"},
        .explanation = "0'dan sonra en büyük değere dönülür ve sınır dışı okunur.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3413, .topicId = 118,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Medium,
        .prompt =
            "int* p = nullptr;\n"
            "if (p != nullptr && *p > 0) std::cout << \"a\";\n"
            "else std::cout << \"b\";\n"
            "\n"
            "Bu kod neden çökmez?",
        .options = {
            "&& soldaki yanlışsa sağdakini değerlendirmez",
            "nullptr okunabilir",
            "p otomatik olarak 0 olur",
            "else önce çalışır"},
        .acceptedAnswers = {"a"},
        .explanation =
            "Kısa devre değerlendirme null denetimini güvenli kılar; sıra ters olsaydı çökerdi.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3414, .topicId = 118,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Medium,
        .prompt = "Step into ile step over arasındaki fark nedir?",
        .options = {
            "Step over programı bitirir",
            "Step into çağrılan fonksiyonun içine girer",
            "Step into satırı atlar",
            "Fark yoktur"},
        .acceptedAnswers = {"b"},
        .explanation = "Doğru çalıştığından emin olduğun fonksiyonlar step over ile geçilir.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3415, .topicId = 118,
        .type = QuestionType::Scenario, .difficulty = Difficulty::Medium,
        .prompt = "Bir kullanıcı \"bazen çöküyor\" diyor. İlk adımın ne olmalı?",
        .options = {
            "Şüpheli fonksiyonu baştan yazmak",
            "Bütün kodu try-catch ile sarmak",
            "Hatayı güvenilir biçimde yeniden üreten girdiyi bulmak",
            "Optimizasyonu kapatıp yayınlamak"},
        .acceptedAnswers = {"c"},
        .explanation = "Yeniden üretilemeyen hatanın düzeldiği de doğrulanamaz.",
        .baseXp = 25,
    });
    questions.push_back(Question{
        .id = 3416, .topicId = 118,
        .type = QuestionType::Scenario, .difficulty = Difficulty::Medium,
        .prompt = "Nedenini bulduğun bir hatayı düzelttin. Geri gelmemesi için?",
        .options = {
            "Koda \"dokunma\" yorumu yazarım",
            "assert'leri silerim",
            "Uyarıları kapatırım",
            "Hatayı yeniden üreten bir test eklerim"},
        .acceptedAnswers = {"d"},
        .explanation = "Düzeltme olmadan başarısız olan test, hatanın geri dönüşünü hemen yakalar.",
        .baseXp = 25,
    });
    questions.push_back(Question{
        .id = 3417, .topicId = 118,
        .type = QuestionType::TrueFalse, .difficulty = Difficulty::Medium,
        .prompt = "Release derlemesinde assert denetimleri genellikle çalışmaz.",
        .acceptedAnswers = {"1"},
        .explanation = "NDEBUG tanımlandığında assert hiçbir kod üretmez.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3418, .topicId = 118,
        .type = QuestionType::TrueFalse, .difficulty = Difficulty::Medium,
        .prompt = "Çökme satırı her zaman hatanın yapıldığı satırdır.",
        .acceptedAnswers = {"2"},
        .explanation =
            "Bellek başka yerde bozulmuş olabilir; çökme yalnızca belirtinin göründüğü yerdir.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3419, .topicId = 118,
        .type = QuestionType::FillBlank, .difficulty = Difficulty::Medium,
        .prompt =
            "Programın bulunduğu noktaya hangi çağrılarla geldiğini gösteren debugger "
            "penceresine call _____ denir.",
        .acceptedAnswers = {"stack"},
        .explanation = "En üstte o an çalışan fonksiyon, altında onu çağıranlar bulunur.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3420, .topicId = 118,
        .type = QuestionType::FillBlank, .difficulty = Difficulty::Medium,
        .prompt = "assert'leri devre dışı bırakan makronun adı _____ 'dur.",
        .acceptedAnswers = {"NDEBUG"},
        .explanation = "CMake'in Release türü bu makroyu kendiliğinden tanımlar.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3421, .topicId = 118,
        .type = QuestionType::CompleteLine, .difficulty = Difficulty::Medium,
        .prompt =
            "std::vector<int> v = {5, 6};\n"
            "try {\n"
            "    int x = v._____;\n"
            "    std::cout << x;\n"
            "} catch (const std::out_of_range&) {\n"
            "    std::cout << \"yakalandi\";\n"
            "}\n"
            "\n"
            "İndeks 2'yi sınır denetimiyle okuyan çağrıyı yaz.",
        .acceptedAnswers = {"at(2)"},
        .explanation = "at() geçersiz indekste std::out_of_range fırlatır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3422, .topicId = 118,
        .type = QuestionType::FindError, .difficulty = Difficulty::Medium,
        .prompt =
            "1: #include <iostream>\n"
            "2: int main() {\n"
            "3:     int toplam = 0;\n"
            "4:     for (int i = 1; i <= 3; ++i);\n"
            "5:         toplam += 10;\n"
            "6:     std::cout << toplam;\n"
            "7: }\n"
            "\n"
            "Hata kaçıncı satırda? (yalnızca satır numarasını yazın)",
        .acceptedAnswers = {"4"},
        .explanation =
            "Satır sonundaki ; döngünün gövdesini boş bırakır; toplama yalnızca bir kez yapılır "
            "ve 30 yerine 10 yazılır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3423, .topicId = 118,
        .type = QuestionType::FixCode, .difficulty = Difficulty::Medium,
        .prompt =
            "Aşağıdaki kodu düzeltin:\n"
            "\n"
            "int x = 5;\n"
            "if (x = 5) std::cout << \"bes\";\n"
            "\n"
            "Koşulda karşılaştırma yerine atama yapılmış. Satırı düzelt. Düzeltilmiş satırı yazın.",
        .acceptedAnswers = {"if (x == 5) std::cout << \"bes\";", "if (5 == x) std::cout << \"bes\";"},
        .explanation =
            "== karşılaştırır, = atar. Kod derlendiği için bu hatayı ancak uyarılar veya test "
            "gösterir.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3424, .topicId = 118,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Hard,
        .prompt =
            "int f(int n) {\n"
            "    if (n == 0) return 0;\n"
            "    std::cout << n;\n"
            "    return f(n - 1);\n"
            "}\n"
            "int main() { f(3); std::cout << \".\"; }\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"321."},
        .explanation =
            "Call stack derinleştikçe n azalır; iz satırı özyinelemeden önce olduğu için "
            "büyükten küçüğe yazar.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3425, .topicId = 118,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Hard,
        .prompt =
            "#define NDEBUG\n"
            "#include <cassert>\n"
            "int main() {\n"
            "    int n = 1;\n"
            "    assert(++n == 2);\n"
            "    std::cout << n;\n"
            "}\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"1"},
        .explanation =
            "NDEBUG tanımlıyken assert ve içindeki ++n tamamen kaldırılır. Yan etki assert içine "
            "yazılmamalıdır.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3426, .topicId = 118,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Hard,
        .prompt =
            "int bul(const std::vector<int>& v, int x) {\n"
            "    for (int i = 0; i < static_cast<int>(v.size()); ++i)\n"
            "        if (v[i] == x) return i;\n"
            "}\n"
            "\n"
            "Bulunmayan değer için fonksiyon rastgele sonuç veriyor. Neden?",
        .options = {
            "Bazı yollarda return yok; bu tanımsız davranıştır",
            "v const olduğu için",
            "i int olduğu için",
            "== yanlış operatördür"},
        .acceptedAnswers = {"a"},
        .explanation =
            "-Wall, \"control reaches end of non-void function\" uyarısıyla bunu gösterir.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3427, .topicId = 118,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Hard,
        .prompt =
            "==1234==ERROR: AddressSanitizer: heap-use-after-free\n"
            "READ of size 4 ... main.cpp:12\n"
            "freed by thread T0 here: ... main.cpp:10\n"
            "\n"
            "Bu rapor ne söylüyor?",
        .options = {
            "12. satırda bellek ayrılmış",
            "10. satırda silinen bellek 12. satırda okunmuş",
            "10. satırda bellek yetmemiş",
            "Bellek hiç silinmemiş"},
        .acceptedAnswers = {"b"},
        .explanation = "Rapor hem hatalı erişimi hem belleğin silindiği yeri gösterir.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3428, .topicId = 118,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Hard,
        .prompt = "Hata yalnızca Release derlemesinde çıkıyor. İlk şüphe ne olmalı?",
        .options = {
            "Debugger'ın bozuk olması",
            "Release'in C++ desteklememesi",
            "İlklendirilmemiş değişken gibi tanımsız davranış",
            "İşletim sistemi sürümü"},
        .acceptedAnswers = {"c"},
        .explanation =
            "Eniyileyici, tanımsız davranışın olmadığını varsayar; Debug'da gizli kalan hata "
            "ortaya çıkar.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3429, .topicId = 118,
        .type = QuestionType::Scenario, .difficulty = Difficulty::Hard,
        .prompt =
            "Geçen hafta çalışan özellik bugün bozuk ve arada 60 commit var. En hızlı daraltma "
            "yolu?",
        .options = {
            "Commit'leri tek tek okumak",
            "Bütün commit'leri geri almak",
            "Kodu yeniden yazmak",
            "git bisect ile ikili arama"},
        .acceptedAnswers = {"d"},
        .explanation = "İkili arama 60 commit'i yaklaşık 6 denemede suçlu commit'e indirir.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3430, .topicId = 118,
        .type = QuestionType::TrueFalse, .difficulty = Difficulty::Hard,
        .prompt = "AddressSanitizer programı yavaşlatmadan çalışır.",
        .acceptedAnswers = {"2"},
        .explanation =
            "Bellek erişimlerini denetlediği için programı yavaşlatır; geliştirme ve testte "
            "kullanılır.",
        .baseXp = 30,
    });
    // Topic 119: Birim testi
    questions.push_back(Question{
        .id = 3431, .topicId = 119,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Easy,
        .prompt =
            "int topla(int a, int b) { return a - b; }\n"
            "int main() {\n"
            "    std::cout << (topla(5, 0) == 5) << (topla(2, 2) == 4);\n"
            "}\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"10"},
        .explanation =
            "Hatalı kod ilk testten geçer, çünkü 5 - 0 da 5'tir. İyi seçilmiş ikinci örnek "
            "hatayı yakalar.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3432, .topicId = 119,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Easy,
        .prompt = "Birim testi neyi sınar?",
        .options = {
            "Kodun küçük, bağımsız bir parçasını",
            "Bütün sistemi kullanıcı gözüyle",
            "Yalnızca arayüzü",
            "Derleyicinin hızını"},
        .acceptedAnswers = {"a"},
        .explanation = "Bütünün birlikte çalışması entegrasyon ve uçtan uca testlerle sınanır.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3433, .topicId = 119,
        .type = QuestionType::TrueFalse, .difficulty = Difficulty::Easy,
        .prompt = "%100 satır kapsamı, kodda hata olmadığını kanıtlar.",
        .acceptedAnswers = {"2"},
        .explanation = "Satırın çalıştırılması, sonucunun doğru denetlendiği anlamına gelmez.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3434, .topicId = 119,
        .type = QuestionType::FillBlank, .difficulty = Difficulty::Easy,
        .prompt = "Test düzeninin üç adımı: hazırla, çalıştır ve _____ (Türkçe).",
        .acceptedAnswers = {"doğrula", "dogrula"},
        .explanation = "İngilizcesi arrange, act, assert'tür.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3435, .topicId = 119,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Medium,
        .prompt =
            "#define METIN(x) #x\n"
            "int main() { std::cout << METIN(a + b == 3); }\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"a + b == 3"},
        .explanation =
            "# operatörü makro argümanını metne çevirir; test makroları başarısız koşulu böyle "
            "yazar.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3436, .topicId = 119,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Medium,
        .prompt =
            "int hata = 0;\n"
            "void check(bool k) { if (!k) ++hata; }\n"
            "int main() {\n"
            "    check(std::string(\"abc\").size() == 3);\n"
            "    check(std::string(\"\").empty());\n"
            "    check(std::stoi(\"12\") == 21);\n"
            "    std::cout << hata;\n"
            "}\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"1"},
        .explanation =
            "İlk iki denetim geçer; stoi(\"12\") 12 döndürdüğü için üçüncüsü başarısızdır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3437, .topicId = 119,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Medium,
        .prompt =
            "struct SahteSaat { int simdi() const { return 9; } };\n"
            "template <typename Saat>\n"
            "std::string selam(const Saat& s) { return s.simdi() < 12 ? \"gunaydin\" : \"iyi gunler\"; }\n"
            "int main() { std::cout << selam(SahteSaat{}); }\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"gunaydin"},
        .explanation =
            "Saat dışarıdan verildiği için test, günün hangi saatinde çalışırsa çalışsın aynı "
            "sonucu alır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3438, .topicId = 119,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Medium,
        .prompt =
            "TEST(Siralama, Calisir) {\n"
            "    std::vector<int> v = {1, 2, 3};\n"
            "    sirala(v);\n"
            "    EXPECT_EQ(v, (std::vector<int>{1, 2, 3}));\n"
            "}\n"
            "\n"
            "Bu testin zayıflığı nedir?",
        .options = {
            "EXPECT_EQ vector'le çalışmaz",
            "Girdi zaten sıralı; hiçbir şey yapmayan sirala da geçer",
            "Üç eleman çok fazladır",
            "Test adı uzundur"},
        .acceptedAnswers = {"b"},
        .explanation =
            "Test, hatalı bir uygulamayı ayırt edebilmelidir; karışık ve tekrarlı girdiler "
            "eklenmelidir.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3439, .topicId = 119,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Medium,
        .prompt =
            "int indirim(int yas) { return yas > 65 ? 50 : 0; }\n"
            "int main() {\n"
            "    std::cout << indirim(64) << \" \" << indirim(65) << \" \" << indirim(66);\n"
            "}\n"
            "\n"
            "Kural \"65 yaş ve üstü\" ise hangi çağrı hatayı gösterir?",
        .options = {
            "indirim(64)",
            "indirim(66)",
            "indirim(65)",
            "Hiçbiri"},
        .acceptedAnswers = {"c"},
        .explanation =
            "65'in 50 olması gerekirken 0 döner. Sınır değerin kendisi mutlaka sınanmalıdır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3440, .topicId = 119,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Medium,
        .prompt = "GoogleTest'te EXPECT_EQ ile ASSERT_EQ arasındaki fark nedir?",
        .options = {
            "EXPECT_EQ yalnızca int karşılaştırır",
            "ASSERT_EQ daha yavaştır",
            "Fark yoktur",
            "ASSERT_EQ başarısız olunca testi hemen bitirir"},
        .acceptedAnswers = {"d"},
        .explanation = "Devam etmenin anlamsız ya da tehlikeli olduğu yerde ASSERT kullanılır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3441, .topicId = 119,
        .type = QuestionType::Scenario, .difficulty = Difficulty::Medium,
        .prompt = "Bir hata raporu geldi: boş isimle kayıt çöküyor. Düzeltmeden önce ne yaparsın?",
        .options = {
            "Boş isimle çöken bir test yazıp başarısız olduğunu görürüm",
            "Hemen if ekleyip yayınlarım",
            "Test paketini silerim",
            "Boş ismi veritabanına elle eklerim"},
        .acceptedAnswers = {"a"},
        .explanation =
            "Önce başarısız olan test, hem hatayı doğru yakaladığını hem düzeltmenin işe "
            "yaradığını kanıtlar.",
        .baseXp = 25,
    });
    questions.push_back(Question{
        .id = 3442, .topicId = 119,
        .type = QuestionType::TrueFalse, .difficulty = Difficulty::Medium,
        .prompt = "Testlerin çalışma sırasına bağlı olmaması gerekir.",
        .acceptedAnswers = {"1"},
        .explanation = "Bağımsız testler tek tek ve paralel çalıştırılabilir.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3443, .topicId = 119,
        .type = QuestionType::TrueFalse, .difficulty = Difficulty::Medium,
        .prompt = "ctest, test programının 0 dışında bir kodla çıkmasını başarısızlık sayar.",
        .acceptedAnswers = {"1"},
        .explanation = "Bu yüzden test programı hata sayısını veya 1'i döndürmelidir.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3444, .topicId = 119,
        .type = QuestionType::FillBlank, .difficulty = Difficulty::Medium,
        .prompt =
            "Gerçek bağımlılığın yerine geçen, denetlenebilir sahte nesneye İngilizce _____ "
            "object denir.",
        .acceptedAnswers = {"mock"},
        .explanation = "Mock, ağ veya veritabanı olmadan test yazmayı sağlar.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3445, .topicId = 119,
        .type = QuestionType::FillBlank, .difficulty = Difficulty::Medium,
        .prompt =
            "Eskiden çalışan bir özelliğin yeni değişiklikle bozulmasına _____ denir (Türkçe "
            "yazımıyla tek kelime).",
        .acceptedAnswers = {"regresyon", "regression"},
        .explanation = "Kalıcı testler regresyonu erken yakalar.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3446, .topicId = 119,
        .type = QuestionType::CompleteLine, .difficulty = Difficulty::Medium,
        .prompt =
            "int hata = 0;\n"
            "#define CHECK(k) if (!(k)) { ++hata; std::cout << _____; }\n"
            "int main() { CHECK(1 == 2) std::cout << hata; }\n"
            "\n"
            "Başarısız koşulun metnini yazdırmak için boşluğu doldur.",
        .acceptedAnswers = {"#k"},
        .explanation = "#k, argümanı tırnak içinde metne dönüştürür.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3447, .topicId = 119,
        .type = QuestionType::CompleteLine, .difficulty = Difficulty::Medium,
        .prompt =
            "double a = 0.1 * 3;\n"
            "bool esit = std::_____(a - 0.3) < 1e-9;\n"
            "std::cout << esit;\n"
            "\n"
            "Hata payıyla karşılaştırma için mutlak değer fonksiyonunu yaz.",
        .acceptedAnswers = {"abs", "fabs"},
        .explanation = "Farkın işareti önemsizdir; büyüklüğü hata payından küçük olmalıdır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3448, .topicId = 119,
        .type = QuestionType::FindError, .difficulty = Difficulty::Medium,
        .prompt =
            "1: #include <iostream>\n"
            "2: #include <vector>\n"
            "3: int enBuyuk(const std::vector<int>& v) {\n"
            "4:     int s = 0;\n"
            "5:     for (int x : v) if (x > s) s = x;\n"
            "6:     return s;\n"
            "7: }\n"
            "8: int main() { std::cout << (enBuyuk({-3, -1}) == -1); }\n"
            "\n"
            "Hata kaçıncı satırda? (yalnızca satır numarasını yazın)",
        .acceptedAnswers = {"4"},
        .explanation =
            "Başlangıç 0 olduğu için tamamı negatif listelerde 0 döner; s = v.front() olmalıdır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3449, .topicId = 119,
        .type = QuestionType::FindError, .difficulty = Difficulty::Medium,
        .prompt =
            "1: #include <cassert>\n"
            "2: #include <string>\n"
            "3: std::string tekrar(const std::string& s, int n);\n"
            "4: int main() {\n"
            "5:     assert(tekrar(\"a\", 2) == \"aa\");\n"
            "6:     assert(tekrar(\"a\", 0) == \"\");\n"
            "7:     assert(tekrar(\"a\") == \"a\");\n"
            "8: }\n"
            "\n"
            "Hata kaçıncı satırda? (yalnızca satır numarasını yazın)",
        .acceptedAnswers = {"7"},
        .explanation = "tekrar iki argüman ister ve varsayılan değeri yoktur.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3450, .topicId = 119,
        .type = QuestionType::OrderCode, .difficulty = Difficulty::Medium,
        .prompt =
            "Makro en üstte olacak biçimde küçük test programını sırala. (numaraları boşlukla "
            "ayırarak yazın)",
        .options = {
            "int main() {",
            "CHECK(kare(-3) == 9);",
            "}",
            "int kare(int x) { return x * x; }",
            "#define CHECK(k) std::cout << ((k) ? \"gecti\" : \"kaldi\")"},
        .acceptedAnswers = {"5 4 1 2 3"},
        .explanation = "Makro ve sınanan fonksiyon, kullanıldıkları yerden önce gelmelidir.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3451, .topicId = 119,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Hard,
        .prompt =
            "bool firlatir(int b) {\n"
            "    try {\n"
            "        if (b == 0) throw std::invalid_argument(\"b\");\n"
            "        return false;\n"
            "    } catch (const std::invalid_argument&) {\n"
            "        return true;\n"
            "    }\n"
            "}\n"
            "int main() { std::cout << firlatir(0) << firlatir(2); }\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"10"},
        .explanation = "Hata yolu da sınanmalıdır: 0 için beklenen istisna gelir, 2 için gelmez.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3452, .topicId = 119,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Hard,
        .prompt =
            "double a = 0.1 + 0.2;\n"
            "std::cout << (a == 0.3) << (std::abs(a - 0.3) < 1e-9);\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"01"},
        .explanation =
            "Kayan noktalı sayılar tam eşitlikle karşılaştırılmaz; küçük bir hata payı "
            "kullanılır.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3453, .topicId = 119,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Hard,
        .prompt =
            "TEST(Zar, Aralikta) {\n"
            "    int z = std::rand() % 6 + 1;\n"
            "    EXPECT_EQ(z, 4);\n"
            "}\n"
            "\n"
            "Bu test için hangisi doğrudur?",
        .options = {
            "Her zaman geçer",
            "Rastgeleliğe bağlıdır ve kararsızdır; tohum verilmeli ya da aralık sınanmalı",
            "Derlenmez",
            "Zar 0 gelebilir"},
        .acceptedAnswers = {"b"},
        .explanation = "Testin sonucu şansa bağlı olmamalıdır.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3454, .topicId = 119,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Hard,
        .prompt =
            "int bolum(int a, int b);\n"
            "// bolum(10, 2) == 5\n"
            "// bolum(9, 2) == 4\n"
            "// bolum(-9, 2) == -4\n"
            "\n"
            "Bu test listesinde eksik olan en önemli durum hangisidir?",
        .options = {
            "a == 10 durumu",
            "Daha fazla pozitif sayı",
            "b == 0 durumu",
            "a ve b'nin eşit olmadığı durum"},
        .acceptedAnswers = {"c"},
        .explanation = "Hata yolu davranışı (istisna, optional) belirlenmeli ve sınanmalıdır.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3455, .topicId = 119,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Hard,
        .prompt = "Test güdümlü geliştirmede (TDD) sıra nasıldır?",
        .options = {
            "Kod, düzenleme, test",
            "Test, yayın, kod",
            "Düzenleme, kod, belge",
            "Başarısız test, geçiren en az kod, düzenleme"},
        .acceptedAnswers = {"d"},
        .explanation = "Kırmızı-yeşil-refactor döngüsü olarak bilinir.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3456, .topicId = 119,
        .type = QuestionType::Scenario, .difficulty = Difficulty::Hard,
        .prompt =
            "Testlerin tek tek geçiyor ama birlikte çalışınca biri bozuluyor. En olası neden?",
        .options = {
            "Testler global durum veya dosya gibi bir şeyi paylaşıyor",
            "Bilgisayar yavaş",
            "Test sayısı çok az",
            "Derleyici uyarıları açık"},
        .acceptedAnswers = {"a"},
        .explanation = "Her test kendi durumunu hazırlamalı ve temizlemelidir.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3457, .topicId = 119,
        .type = QuestionType::Scenario, .difficulty = Difficulty::Hard,
        .prompt =
            "faturaYaz() fonksiyonu tarihi sistem saatinden alıyor ve testi her gün bozuluyor. "
            "En iyi çözüm?",
        .options = {
            "Testi her gün güncellemek",
            "Tarihi parametre olarak almak",
            "Testi yalnızca pazartesi çalıştırmak",
            "Testi silmek"},
        .acceptedAnswers = {"b"},
        .explanation = "Dış etkeni dışarıdan vermek hem testi kararlı hem kodu esnek yapar.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3458, .topicId = 119,
        .type = QuestionType::TrueFalse, .difficulty = Difficulty::Hard,
        .prompt = "private fonksiyonları sınamak için genellikle onları public yapmak gerekir.",
        .acceptedAnswers = {"2"},
        .explanation =
            "Çoğunlukla public arayüz üzerinden sınanırlar; bu zor geliyorsa sınıf bölünmek "
            "istiyor olabilir.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3459, .topicId = 119,
        .type = QuestionType::FixCode, .difficulty = Difficulty::Hard,
        .prompt =
            "Aşağıdaki kodu düzeltin:\n"
            "\n"
            "double ortalama(int a, int b) { return (a + b) / 2; }\n"
            "int main() { std::cout << (ortalama(1, 2) == 1.5); }\n"
            "\n"
            "Test başarısız: 1.5 yerine 1 dönüyor. Bölmenin sağındaki sayıyı değiştirerek düzelt. Düzeltilmiş satırı yazın.",
        .acceptedAnswers = {"double ortalama(int a, int b) { return (a + b) / 2.0; }"},
        .explanation = "2.0 double olduğu için bölme kayan noktalı yapılır.",
        .baseXp = 30,
    });
    // Topic 120: Undefined behavior
    questions.push_back(Question{
        .id = 3460, .topicId = 120,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Easy,
        .prompt =
            "unsigned int x = 0;\n"
            "--x;\n"
            "std::cout << (x == std::numeric_limits<unsigned int>::max());\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"1"},
        .explanation =
            "İşaretsiz türlerde taşma tanımlıdır ve başa sarar. İşaretli int'te ise UB'dir.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3461, .topicId = 120,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Easy,
        .prompt = "Tanımsız davranış oluşunca program ne yapar?",
        .options = {
            "Kesinlikle çöker",
            "İstisna fırlatır",
            "Hiçbir garanti yoktur; her sonuç mümkündür",
            "0 döndürür"},
        .acceptedAnswers = {"c"},
        .explanation = "En kötüsü, doğru çalışıyor gibi görünmesidir.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3462, .topicId = 120,
        .type = QuestionType::TrueFalse, .difficulty = Difficulty::Easy,
        .prompt = "Yerel bir int değişken, değer verilmezse 0 ile başlar.",
        .acceptedAnswers = {"2"},
        .explanation = "Değeri belirsizdir. Yalnızca statik ve global değişkenler sıfırlanır.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3463, .topicId = 120,
        .type = QuestionType::FillBlank, .difficulty = Difficulty::Easy,
        .prompt = "Undefined behavior'ın yaygın iki harfli kısaltması _____ 'dir.",
        .acceptedAnswers = {"UB"},
        .explanation = "Belgelerde ve hata raporlarında bu kısaltma kullanılır.",
        .baseXp = 10,
    });
    questions.push_back(Question{
        .id = 3464, .topicId = 120,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Medium,
        .prompt =
            "int x{};\n"
            "int* p = new int();\n"
            "std::cout << x << *p;\n"
            "delete p;\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"00"},
        .explanation =
            "{} ve () değer ilklendirmesi yapar, sonuç 0'dır. int x; yazıp okumak UB olurdu.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3465, .topicId = 120,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Medium,
        .prompt =
            "std::vector<int> v = {1, 2, 3};\n"
            "std::size_t i = 5;\n"
            "if (i < v.size()) std::cout << v[i];\n"
            "else std::cout << \"gecersiz\";\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"gecersiz"},
        .explanation = "Erişimden önceki denetim, v[5] ile oluşacak tanımsız davranışı önler.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3466, .topicId = 120,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Medium,
        .prompt =
            "int* p = new int(3);\n"
            "delete p;\n"
            "p = nullptr;\n"
            "delete p;\n"
            "std::cout << \"tamam\";\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"tamam"},
        .explanation =
            "delete nullptr; tanımlıdır ve hiçbir şey yapmaz. Aynı adresi iki kez silmek ise "
            "UB'dir.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3467, .topicId = 120,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Medium,
        .prompt =
            "int& f() {\n"
            "    int x = 5;\n"
            "    return x;\n"
            "}\n"
            "\n"
            "Bu fonksiyonun sorunu nedir?",
        .options = {
            "int& döndürülemez",
            "x const olmalı",
            "Yalnızca yavaştır",
            "Yok olan yerel değişkene referans döner; kullanmak UB'dir"},
        .acceptedAnswers = {"d"},
        .explanation = "Değer döndürmek (int f()) hem güvenli hem yeterince hızlıdır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3468, .topicId = 120,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Medium,
        .prompt = "Hangisi tanımsız davranıştır?",
        .options = {
            "int değerinin en büyüğünü aşan toplama",
            "unsigned int'in taşıp başa sarması",
            "delete nullptr;",
            "v.at(100) çağrısı (3 elemanlı v)"},
        .acceptedAnswers = {"a"},
        .explanation =
            "unsigned taşma tanımlıdır, delete nullptr zararsızdır, at() istisna fırlatır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3469, .topicId = 120,
        .type = QuestionType::Scenario, .difficulty = Difficulty::Medium,
        .prompt = "Program Debug'da doğru, Release'te rastgele sonuç veriyor. En verimli ilk adım?",
        .options = {
            "Release'i kullanmamak",
            "-fsanitize=address,undefined ile derleyip çalıştırmak",
            "Değişken adlarını değiştirmek",
            "Daha çok cout eklemek"},
        .acceptedAnswers = {"b"},
        .explanation = "Sanitizer'lar UB'yi oluştuğu satırda bildirir.",
        .baseXp = 25,
    });
    questions.push_back(Question{
        .id = 3470, .topicId = 120,
        .type = QuestionType::Scenario, .difficulty = Difficulty::Medium,
        .prompt =
            "Kod incelemesinde int sonuc; if (kosul) sonuc = 1; return sonuc; gördün. Ne dersin?",
        .options = {
            "Sorun yok, int kendiliğinden 0 olur",
            "return gereksizdir",
            "kosul yanlışsa ilklendirilmemiş değer okunur; int sonuc = 0; yazılmalı",
            "sonuc static olmalıdır"},
        .acceptedAnswers = {"c"},
        .explanation = "Yerel int'ler kendiliğinden sıfırlanmaz; okumak tanımsız davranıştır.",
        .baseXp = 25,
    });
    questions.push_back(Question{
        .id = 3471, .topicId = 120,
        .type = QuestionType::TrueFalse, .difficulty = Difficulty::Medium,
        .prompt = "İşaretli tam sayı taşması C++20'de de tanımsız davranıştır.",
        .acceptedAnswers = {"1"},
        .explanation =
            "C++20 ikiye tümleyen gösterimi zorunlu kılsa da aritmetik taşma hâlâ UB'dir.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3472, .topicId = 120,
        .type = QuestionType::TrueFalse, .difficulty = Difficulty::Medium,
        .prompt = "Derleyici, tanımsız davranış içeren her kodu hata vererek reddeder.",
        .acceptedAnswers = {"2"},
        .explanation = "Çoğu UB yalnızca çalışırken oluşur; derleyici en fazla uyarır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3473, .topicId = 120,
        .type = QuestionType::FillBlank, .difficulty = Difficulty::Medium,
        .prompt = "vector'de sınır denetimi yapan erişim fonksiyonu _____() fonksiyonudur.",
        .acceptedAnswers = {"at"},
        .explanation = "operator[] denetim yapmaz, geçersiz indekste UB oluşur.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3474, .topicId = 120,
        .type = QuestionType::FillBlank, .difficulty = Difficulty::Medium,
        .prompt =
            "Silinmiş belleği göstermeye devam eden pointer'a _____ pointer denir (İngilizce).",
        .acceptedAnswers = {"dangling"},
        .explanation = "Okumak veya yeniden silmek tanımsız davranıştır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3475, .topicId = 120,
        .type = QuestionType::CompleteLine, .difficulty = Difficulty::Medium,
        .prompt =
            "int x = std::numeric_limits<int>::_____();\n"
            "std::cout << (x == INT_MAX);\n"
            "\n"
            "int'in en büyük değerini veren fonksiyonu yaz.",
        .acceptedAnswers = {"max"},
        .explanation = "Taşma denetimleri bu değere göre yazılır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3476, .topicId = 120,
        .type = QuestionType::CompleteLine, .difficulty = Difficulty::Medium,
        .prompt =
            "std::vector<int> v = {1, 2, 3, 4};\n"
            "std::_____(v, [](int x) { return x % 2 == 0; });\n"
            "for (int x : v) std::cout << x;\n"
            "\n"
            "Koşula uyanları iterator hatası olmadan silen C++20 fonksiyonunu yaz.",
        .acceptedAnswers = {"erase_if"},
        .explanation = "std::erase_if, elle yazılan silme döngüsünün hatalarını ortadan kaldırır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3477, .topicId = 120,
        .type = QuestionType::FindError, .difficulty = Difficulty::Medium,
        .prompt =
            "1: #include <iostream>\n"
            "2: int main() {\n"
            "3:     int d[3] = {1, 2, 3};\n"
            "4:     int t = 0;\n"
            "5:     for (int i = 0; i <= 3; ++i)\n"
            "6:         t += d[i];\n"
            "7:     std::cout << t;\n"
            "8: }\n"
            "\n"
            "Hata kaçıncı satırda? (yalnızca satır numarasını yazın)",
        .acceptedAnswers = {"5"},
        .explanation =
            "i <= 3 yüzünden d[3] okunur; geçerli indeksler 0-2'dir. Koşul i < 3 olmalıdır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3478, .topicId = 120,
        .type = QuestionType::FixCode, .difficulty = Difficulty::Medium,
        .prompt =
            "Aşağıdaki kodu düzeltin:\n"
            "\n"
            "int toplam;\n"
            "for (int i = 1; i <= 3; ++i) toplam += i;\n"
            "std::cout << toplam;\n"
            "\n"
            "İlklendirilmemiş değişken okunuyor. İlk satırı düzelt. Düzeltilmiş satırı yazın.",
        .acceptedAnswers = {"int toplam = 0;", "int toplam{};", "int toplam{0};"},
        .explanation = "Toplama işlemi etkisiz eleman olan 0'dan başlamalıdır.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3479, .topicId = 120,
        .type = QuestionType::OrderCode, .difficulty = Difficulty::Medium,
        .prompt =
            "Belleği güvenle kullanıp bırakan ve çıktısı 51 olan kodu sırala. (numaraları "
            "boşlukla ayırarak yazın)",
        .options = {
            "delete p;",
            "p = nullptr;",
            "std::cout << (p == nullptr);",
            "int* p = new int(5);",
            "std::cout << *p;"},
        .acceptedAnswers = {"4 5 1 2 3"},
        .explanation =
            "delete'ten sonra *p okumak use-after-free olurdu; nullptr atamak yanlış kullanımı "
            "önler.",
        .baseXp = 20,
    });
    questions.push_back(Question{
        .id = 3480, .topicId = 120,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Hard,
        .prompt =
            "constexpr int kMax = std::numeric_limits<int>::max();\n"
            "bool tasar(int a, int b) { return b > 0 && a > kMax - b; }\n"
            "int main() { std::cout << tasar(kMax, 1) << tasar(kMax - 1, 1); }\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"10"},
        .explanation =
            "Denetim taşma oluşturmadan yapılır: kMax > kMax - 1 doğru, kMax - 1 > kMax - 1 "
            "yanlıştır.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3481, .topicId = 120,
        .type = QuestionType::PredictOutput, .difficulty = Difficulty::Hard,
        .prompt =
            "int i = 1;\n"
            "int a = i++;\n"
            "int b = i++;\n"
            "std::cout << a << b << i;\n"
            "Yukarıdaki kodun ekran çıktısı nedir?",
        .acceptedAnswers = {"123"},
        .explanation =
            "Her artırma ayrı ifadede olduğu için sıra bellidir. Bunları tek ifadede i = i++ + "
            "i++; biçiminde birleştirmek riskli ve okunaksızdır.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3482, .topicId = 120,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Hard,
        .prompt =
            "bool tasti(int a) { return a + 1 < a; }\n"
            "\n"
            "Derleyici optimizasyonla bu fonksiyonu neden her zaman false yapabilir?",
        .options = {
            "bool yalnızca false olabilir",
            "a her zaman pozitiftir",
            "Karşılaştırma pahalıdır",
            "İşaretli taşma UB olduğundan hiç olmayacağını varsayar"},
        .acceptedAnswers = {"d"},
        .explanation = "Doğru denetim: a == std::numeric_limits<int>::max().",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3483, .topicId = 120,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Hard,
        .prompt =
            "std::vector<int> v = {1, 2, 3};\n"
            "int& ilk = v[0];\n"
            "for (int i = 0; i < 100; ++i) v.push_back(i);\n"
            "std::cout << ilk;\n"
            "\n"
            "Neden tanımsız davranış?",
        .options = {
            "vector yeniden yer ayırınca ilk, serbest bırakılmış belleğe bakar",
            "push_back döngüde kullanılamaz",
            "ilk const değildir",
            "v[0] silinir"},
        .acceptedAnswers = {"a"},
        .explanation =
            "Yeniden yer ayırma bütün referans ve iterator'ları geçersiz kılar. İndeks kullanmak "
            "güvenlidir.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3484, .topicId = 120,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Hard,
        .prompt =
            "int f(int* p) {\n"
            "    int x = *p;\n"
            "    if (p == nullptr) return 0;\n"
            "    return x;\n"
            "}\n"
            "\n"
            "Optimizasyon açıkken null denetimi neden silinebilir?",
        .options = {
            "if hiçbir zaman derlenmez",
            "*p önce yapıldığı için derleyici p'nin null olamayacağını varsayar",
            "nullptr 0'dan farklıdır",
            "x kullanılmadığı için"},
        .acceptedAnswers = {"b"},
        .explanation = "Denetim erişimden önce olmalıdır.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3485, .topicId = 120,
        .type = QuestionType::MultipleChoice, .difficulty = Difficulty::Hard,
        .prompt = "Fonksiyon argümanlarının hesaplanma sırası f(a(), b()) için nasıldır?",
        .options = {
            "Her zaman soldan sağa",
            "Her zaman sağdan sola",
            "Belirtilmemiştir (unspecified); derleyici seçer",
            "Tanımsız davranıştır"},
        .acceptedAnswers = {"c"},
        .explanation =
            "Olasılıklardan biri gerçekleşir; bu UB değildir ama sıraya güvenilmemelidir.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3486, .topicId = 120,
        .type = QuestionType::Scenario, .difficulty = Difficulty::Hard,
        .prompt =
            "Döngü içinde bazı elemanları v.erase(it) ile siliyorsun ve program bazen çöküyor. "
            "Doğru düzeltme?",
        .options = {
            "erase'i iki kez çağırmak",
            "Döngüyü tersine çevirip aynı iterator'la sürdürmek",
            "v'yi const yapmak",
            "it = v.erase(it); kullanıp silinmediğinde ++it yapmak veya std::erase_if kullanmak"},
        .acceptedAnswers = {"d"},
        .explanation =
            "erase, silinen yerden sonraki iterator'ları geçersiz kılar ve sıradaki geçerli "
            "olanı döndürür.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3487, .topicId = 120,
        .type = QuestionType::TrueFalse, .difficulty = Difficulty::Hard,
        .prompt = "constexpr bir hesaplamada oluşan UB derleme hatasına yol açar.",
        .acceptedAnswers = {"1"},
        .explanation =
            "Sabit ifadelerde UB'ye izin verilmez; örneğin constexpr int x = INT_MAX + 1; "
            "derlenmez.",
        .baseXp = 30,
    });
    questions.push_back(Question{
        .id = 3488, .topicId = 120,
        .type = QuestionType::FindError, .difficulty = Difficulty::Hard,
        .prompt =
            "1: #include <climits>\n"
            "2: int main() {\n"
            "3:     constexpr unsigned a = UINT_MAX + 1u;\n"
            "4:     constexpr int b = INT_MAX - 1;\n"
            "5:     constexpr int c = b + 2;\n"
            "6:     return static_cast<int>(a) + c;\n"
            "7: }\n"
            "\n"
            "Hata kaçıncı satırda? (yalnızca satır numarasını yazın)",
        .acceptedAnswers = {"5"},
        .explanation =
            "b + 2, int sınırını aşar; sabit ifadede UB derleme hatasıdır. İşaretsiz taşma (3. "
            "satır) tanımlıdır.",
        .baseXp = 30,
    });
}
