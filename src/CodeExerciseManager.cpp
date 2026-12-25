#include "CodeExerciseManager.h"

namespace {
constexpr const char* kBaslangic = "Başlangıç";
constexpr const char* kOrta = "Orta";
constexpr const char* kIleri = "İleri";
constexpr int kBaslangicXp = 40;
constexpr int kOrtaXp = 60;
constexpr int kIleriXp = 100;
}  // namespace

CodeExerciseManager::CodeExerciseManager() {
    exercises_.reserve(50);
    addBeginnerExercises();
    addIntermediateExercises();
    addAdvancedExercises();
}

std::vector<CodeExercise> CodeExerciseManager::exercisesForTier(const std::string& tier) const {
    std::vector<CodeExercise> result;
    for (const CodeExercise& exercise : exercises_) {
        if (exercise.tier == tier) {
            result.push_back(exercise);
        }
    }
    return result;
}

std::optional<CodeExercise> CodeExerciseManager::findById(int id) const {
    for (const CodeExercise& exercise : exercises_) {
        if (exercise.id == id) {
            return exercise;
        }
    }
    return std::nullopt;
}

const std::vector<CodeExercise>& CodeExerciseManager::allExercises() const {
    return exercises_;
}

void CodeExerciseManager::addBeginnerExercises() {
    exercises_.push_back(CodeExercise{
        .id = 1,
        .tier = kBaslangic,
        .title = "Ekrana yazı yazdırma",
        .description = "Ekrana 'Merhaba, C++!' yazan bir program yaz.",
        .expectedBehavior =
            "Program çalıştığında ekrana tam olarak 'Merhaba, C++!' yazmalı.",
        .sampleInput = "(giriş yok)",
        .sampleOutput = "Merhaba, C++!",
        .hints = {"cout kullanmayı hatırla.", "Metni çift tırnak içine al."},
        .requiredKeywords = {"cout", "Merhaba"},
        .sampleSolution =
            "#include <iostream>\n\n"
            "int main() {\n"
            "    std::cout << \"Merhaba, C++!\";\n"
            "    return 0;\n"
            "}",
        .alternativeSolutionNote =
            "std::endl veya '\\n' ile satır sonu eklemek de kabul edilir; önemli olan "
            "cout ile doğru metni yazdırmaktır.",
        .baseXp = kBaslangicXp,
        .tests = {
            {.input = "", .expectedOutput = "Merhaba, C++!"},
        },
    });
    exercises_.push_back(CodeExercise{
        .id = 2,
        .tier = kBaslangic,
        .title = "Kullanıcıdan sayı alma",
        .description = "Kullanıcıdan bir tam sayı okuyup ekrana yazdıran bir program yaz.",
        .expectedBehavior =
            "Program cin ile bir sayı okumalı ve aynı sayıyı cout ile ekrana yazdırmalı.",
        .sampleInput = "7",
        .sampleOutput = "7",
        .hints = {"cin >> ile okuma yapılır.", "Okunan değişkeni cout ile yazdır."},
        .requiredKeywords = {"cin", ">>", "cout"},
        .sampleSolution =
            "#include <iostream>\n\n"
            "int main() {\n"
            "    int sayi;\n"
            "    std::cin >> sayi;\n"
            "    std::cout << sayi;\n"
            "    return 0;\n"
            "}",
        .alternativeSolutionNote =
            "Değişken adı ve tipi (int/double) farklı olabilir; önemli olan cin ile "
            "okuyup cout ile aynı değeri yazdırmaktır.",
        .baseXp = kBaslangicXp,
        .tests = {
            {.input = "7", .expectedOutput = "7"},
            {.input = "-15", .expectedOutput = "-15"},
            {.input = "0", .expectedOutput = "0"},
        },
    });
    exercises_.push_back(CodeExercise{
        .id = 3,
        .tier = kBaslangic,
        .title = "İki sayıyı toplama",
        .description =
            "Kullanıcıdan iki tam sayı alıp toplamlarını ekrana yazdıran bir program yaz.",
        .expectedBehavior =
            "İki sayı okunmalı, toplamları hesaplanmalı ve cout ile yazdırılmalı.",
        .sampleInput = "3 5",
        .sampleOutput = "8",
        .hints = {
            "İki değişken tanımla.",
            "cin >> a >> b; şeklinde art arda okuyabilirsin.",
            "Toplamı ayrı bir değişkende tutabilir ya da doğrudan yazdırabilirsin.",
        },
        .requiredKeywords = {"cin", "cout", "+"},
        .sampleSolution =
            "#include <iostream>\n\n"
            "int main() {\n"
            "    int a, b;\n"
            "    std::cin >> a >> b;\n"
            "    std::cout << a + b;\n"
            "    return 0;\n"
            "}",
        .alternativeSolutionNote =
            "Toplamı önce bir değişkene atayıp sonra yazdırmak (int toplam = a + b; "
            "cout << toplam;) da eşit derecede doğrudur.",
        .baseXp = kBaslangicXp,
        .tests = {
            {.input = "3 5", .expectedOutput = "8"},
            {.input = "-4 10", .expectedOutput = "6"},
            {.input = "0 0", .expectedOutput = "0"},
        },
    });
    exercises_.push_back(CodeExercise{
        .id = 4,
        .tier = kBaslangic,
        .title = "Sayının pozitif veya negatif olması",
        .description =
            "Kullanıcıdan bir tam sayı alıp duruma göre ekrana 'Pozitif', 'Negatif' ya da "
            "'Sıfır' yazan bir program yaz.",
        .expectedBehavior =
            "if-else if-else yapısıyla sayının durumu belirlenmeli ve uygun mesaj "
            "yazdırılmalı.",
        .sampleInput = "-4",
        .sampleOutput = "Negatif",
        .hints = {"if, else if ve else kullan.", "Karşılaştırma operatörlerini (> , <) hatırla."},
        .requiredKeywords = {"cin", "if", "else"},
        .sampleSolution =
            "#include <iostream>\n\n"
            "int main() {\n"
            "    int sayi;\n"
            "    std::cin >> sayi;\n"
            "    if (sayi > 0) {\n"
            "        std::cout << \"Pozitif\";\n"
            "    } else if (sayi < 0) {\n"
            "        std::cout << \"Negatif\";\n"
            "    } else {\n"
            "        std::cout << \"Sıfır\";\n"
            "    }\n"
            "    return 0;\n"
            "}",
        .alternativeSolutionNote =
            "Üçlü koşul operatörü (?:) ile iç içe yazmak da mümkündür, ancak if-else "
            "yapısı daha okunaklıdır.",
        .baseXp = kBaslangicXp,
        .tests = {
            {.input = "-4", .expectedOutput = "Negatif"},
            {.input = "12", .expectedOutput = "Pozitif"},
            {.input = "0", .expectedOutput = "Sıfır"},
        },
    });
    exercises_.push_back(CodeExercise{
        .id = 5,
        .tier = kBaslangic,
        .title = "Çift veya tek sayı",
        .description =
            "Kullanıcıdan bir tam sayı alıp sayı çiftse 'Çift', tekse 'Tek' yazan bir program "
            "yaz.",
        .expectedBehavior =
            "% (mod) operatörü ile sayının 2'ye bölümünden kalan bulunmalı ve sonuca "
            "göre 'Çift' ya da 'Tek' yazdırılmalı.",
        .sampleInput = "6",
        .sampleOutput = "Çift",
        .hints = {"% operatörü kalanı verir.", "sayi % 2 == 0 ise çift demektir."},
        .requiredKeywords = {"cin", "%", "if"},
        .sampleSolution =
            "#include <iostream>\n\n"
            "int main() {\n"
            "    int sayi;\n"
            "    std::cin >> sayi;\n"
            "    if (sayi % 2 == 0) {\n"
            "        std::cout << \"Çift\";\n"
            "    } else {\n"
            "        std::cout << \"Tek\";\n"
            "    }\n"
            "    return 0;\n"
            "}",
        .alternativeSolutionNote =
            "Negatif sayılarda da % operatörü C++'ta işaretin sayının işaretini takip "
            "etmesi dışında aynı mantıkla çalışır; bu görev için ekstra bir kontrol "
            "gerekmez.",
        .baseXp = kBaslangicXp,
        .tests = {
            {.input = "6", .expectedOutput = "Çift"},
            {.input = "7", .expectedOutput = "Tek"},
            {.input = "0", .expectedOutput = "Çift"},
            {.input = "-3", .expectedOutput = "Tek"},
        },
    });
    exercises_.push_back(CodeExercise{
        .id = 6,
        .tier = kBaslangic,
        .title = "Yaş kontrolü",
        .description =
            "Kullanıcıdan yaşını alıp 18 ve üzeri ise 'Reşitsiniz', değilse 'Reşit "
            "değilsiniz' yazdıran bir program yaz.",
        .expectedBehavior = "if-else ile yaş karşılaştırılmalı ve uygun mesaj yazdırılmalı.",
        .sampleInput = "20",
        .sampleOutput = "Reşitsiniz",
        .hints = {">= operatörünü kullan.", "18 sınır değerinin dahil olduğunu unutma."},
        .requiredKeywords = {"cin", "if", ">="},
        .sampleSolution =
            "#include <iostream>\n\n"
            "int main() {\n"
            "    int yas;\n"
            "    std::cin >> yas;\n"
            "    if (yas >= 18) {\n"
            "        std::cout << \"Reşitsiniz\";\n"
            "    } else {\n"
            "        std::cout << \"Reşit değilsiniz\";\n"
            "    }\n"
            "    return 0;\n"
            "}",
        .alternativeSolutionNote =
            "!(yas < 18) şeklinde ters bir koşul yazmak da mantıksal olarak eşdeğerdir.",
        .baseXp = kBaslangicXp,
        .tests = {
            {.input = "20", .expectedOutput = "Reşitsiniz"},
            {.input = "18", .expectedOutput = "Reşitsiniz"},
            {.input = "17", .expectedOutput = "Reşit değilsiniz"},
        },
    });
    exercises_.push_back(CodeExercise{
        .id = 7,
        .tier = kBaslangic,
        .title = "Basit hesap makinesi",
        .description =
            "Kullanıcıdan sırasıyla iki sayı ve bir işlem karakteri (+, -, *, /) alıp sonucu "
            "ekrana yazdıran bir program yaz. Bölme ondalıklı yapılmalı.",
        .expectedBehavior =
            "switch-case veya if-else ile işlem karakterine göre doğru işlem yapılmalı "
            "ve sonuç yazdırılmalı.",
        .sampleInput = "6 3 +",
        .sampleOutput = "9",
        .hints = {
            "char tipiyle işlemi oku.",
            "switch-case ile her işlemi ayrı ele alabilirsin.",
            "Sıfıra bölme durumunu düşünmene gerek yok, sadece temel işlemi yap.",
        },
        .requiredKeywords = {"cin", "switch", "cout"},
        .sampleSolution =
            "#include <iostream>\n\n"
            "int main() {\n"
            "    double a, b;\n"
            "    char islem;\n"
            "    std::cin >> a >> b >> islem;\n"
            "    double sonuc = 0;\n"
            "    switch (islem) {\n"
            "        case '+':\n"
            "            sonuc = a + b;\n"
            "            break;\n"
            "        case '-':\n"
            "            sonuc = a - b;\n"
            "            break;\n"
            "        case '*':\n"
            "            sonuc = a * b;\n"
            "            break;\n"
            "        case '/':\n"
            "            sonuc = a / b;\n"
            "            break;\n"
            "    }\n"
            "    std::cout << sonuc;\n"
            "    return 0;\n"
            "}",
        .alternativeSolutionNote =
            "switch yerine if-else if zinciriyle de aynı sonuç elde edilebilir.",
        .baseXp = kBaslangicXp,
        .tests = {
            {.input = "6 3 +", .expectedOutput = "9"},
            {.input = "6 3 -", .expectedOutput = "3"},
            {.input = "6 3 *", .expectedOutput = "18"},
            {.input = "7 2 /", .expectedOutput = "3.5"},
        },
    });
    exercises_.push_back(CodeExercise{
        .id = 26,
        .tier = kBaslangic,
        .title = "Dikdörtgenin alanı ve çevresi",
        .description =
            "Dikdörtgenin iki kenarını (tam sayı) okuyup önce alanını, sonra çevresini "
            "aralarında boşlukla yazdıran bir program yaz.",
        .expectedBehavior = "Alan a * b, çevre 2 * (a + b) olarak hesaplanmalı.",
        .sampleInput = "4 5",
        .sampleOutput = "20 18",
        .hints = {
            "İki int değişken yeterli.",
            "Çevre için parantez kullanmayı unutma: 2 * (a + b)."},
        .requiredKeywords = {"cin", "cout", "*"},
        .sampleSolution =
            "#include <iostream>\n"
            "\n"
            "int main() {\n"
            "    int a, b;\n"
            "    std::cin >> a >> b;\n"
            "    std::cout << a * b << \" \" << 2 * (a + b);\n"
            "    return 0;\n"
            "}",
        .alternativeSolutionNote =
            "Alan ve çevreyi ayrı değişkenlerde tutmak da doğrudan cout içinde hesaplamak da "
            "kabul edilir.",
        .baseXp = kBaslangicXp,
        .tests = {
            {.input = "4 5", .expectedOutput = "20 18"},
            {.input = "1 1", .expectedOutput = "1 4"},
            {.input = "10 3", .expectedOutput = "30 26"},
        },
    });
    exercises_.push_back(CodeExercise{
        .id = 27,
        .tier = kBaslangic,
        .title = "Celsius'tan Fahrenheit'a",
        .description =
            "Celsius cinsinden bir sıcaklık okuyup Fahrenheit karşılığını yazdıran bir program "
            "yaz. Formül: F = C * 9 / 5 + 32.",
        .expectedBehavior = "Hesap ondalıklı yapılmalı; 36.6 için 97.88 yazmalı.",
        .sampleInput = "100",
        .sampleOutput = "212",
        .hints = {
            "Değişkeni double tanımla.",
            "9 / 5 iki tam sayı olduğundan 1 eder; 9.0 / 5 ya da C * 9 / 5 kullan."},
        .requiredKeywords = {"double", "cin", "cout"},
        .sampleSolution =
            "#include <iostream>\n"
            "\n"
            "int main() {\n"
            "    double celsius;\n"
            "    std::cin >> celsius;\n"
            "    std::cout << celsius * 9 / 5 + 32;\n"
            "    return 0;\n"
            "}",
        .alternativeSolutionNote = "C * 1.8 + 32 yazmak da aynı sonucu verir.",
        .baseXp = kBaslangicXp,
        .tests = {
            {.input = "100", .expectedOutput = "212"},
            {.input = "0", .expectedOutput = "32"},
            {.input = "36.6", .expectedOutput = "97.88"},
            {.input = "-40", .expectedOutput = "-40"},
        },
    });
    exercises_.push_back(CodeExercise{
        .id = 28,
        .tier = kBaslangic,
        .title = "Saniyeyi saate çevirme",
        .description =
            "Toplam saniyeyi okuyup saat:dakika:saniye biçiminde yazdıran bir program yaz. Başa "
            "sıfır ekleme: 3661 için 1:1:1.",
        .expectedBehavior = "Bölme (/) ve kalan (%) ile saat, dakika ve saniye ayrılmalı.",
        .sampleInput = "3661",
        .sampleOutput = "1:1:1",
        .hints = {
            "Saat: toplam / 3600.",
            "Dakika: toplam % 3600 / 60, saniye: toplam % 60."},
        .requiredKeywords = {"%", "/", "cout"},
        .sampleSolution =
            "#include <iostream>\n"
            "\n"
            "int main() {\n"
            "    int toplam;\n"
            "    std::cin >> toplam;\n"
            "    std::cout << toplam / 3600 << \":\" << toplam % 3600 / 60 << \":\" << toplam % 60;\n"
            "    return 0;\n"
            "}",
        .alternativeSolutionNote =
            "Her adımda toplamı azaltarak (toplam -= saat * 3600) ilerlemek de geçerlidir.",
        .baseXp = kBaslangicXp,
        .tests = {
            {.input = "3661", .expectedOutput = "1:1:1"},
            {.input = "59", .expectedOutput = "0:0:59"},
            {.input = "7200", .expectedOutput = "2:0:0"},
            {.input = "86399", .expectedOutput = "23:59:59"},
        },
    });
    exercises_.push_back(CodeExercise{
        .id = 29,
        .tier = kBaslangic,
        .title = "İki değişkeni takas etme",
        .description =
            "İki tam sayı okuyup değişkenlerin değerlerini takas eden ve yeni hâllerini sırayla "
            "yazdıran bir program yaz.",
        .expectedBehavior =
            "Yalnızca ters sırada yazdırmak yerine değerler gerçekten yer değiştirmeli.",
        .sampleInput = "3 5",
        .sampleOutput = "5 3",
        .hints = {
            "Geçici bir değişken işini görür.",
            "std::swap(a, b) de kullanılabilir; <utility> başlığındadır."},
        .requiredKeywords = {"cin", "cout"},
        .sampleSolution =
            "#include <iostream>\n"
            "\n"
            "int main() {\n"
            "    int a, b;\n"
            "    std::cin >> a >> b;\n"
            "    int gecici = a;\n"
            "    a = b;\n"
            "    b = gecici;\n"
            "    std::cout << a << \" \" << b;\n"
            "    return 0;\n"
            "}",
        .alternativeSolutionNote =
            "std::swap ve geçici değişken aynı işi yapar; std::swap niyeti daha açık anlatır.",
        .baseXp = kBaslangicXp,
        .tests = {
            {.input = "3 5", .expectedOutput = "5 3"},
            {.input = "-1 1", .expectedOutput = "1 -1"},
            {.input = "4 4", .expectedOutput = "4 4"},
        },
    });
    exercises_.push_back(CodeExercise{
        .id = 30,
        .tier = kBaslangic,
        .title = "Mutlak fark",
        .description =
            "İki tam sayı okuyup aralarındaki farkı her zaman pozitif (veya 0) olarak yazdıran "
            "bir program yaz.",
        .expectedBehavior = "Hangi sayı büyük olursa olsun sonuç negatif çıkmamalı.",
        .sampleInput = "3 10",
        .sampleOutput = "7",
        .hints = {
            "Büyük olandan küçük olanı çıkar.",
            "if-else veya koşullu operatör (?:) kullanabilirsin."},
        .requiredKeywords = {"cin", "cout"},
        .sampleSolution =
            "#include <iostream>\n"
            "\n"
            "int main() {\n"
            "    int a, b;\n"
            "    std::cin >> a >> b;\n"
            "    if (a > b) {\n"
            "        std::cout << a - b;\n"
            "    } else {\n"
            "        std::cout << b - a;\n"
            "    }\n"
            "    return 0;\n"
            "}",
        .alternativeSolutionNote = "<cstdlib> içindeki std::abs(a - b) de aynı sonucu verir.",
        .baseXp = kBaslangicXp,
        .tests = {
            {.input = "3 10", .expectedOutput = "7"},
            {.input = "10 3", .expectedOutput = "7"},
            {.input = "-5 5", .expectedOutput = "10"},
            {.input = "4 4", .expectedOutput = "0"},
        },
    });
    exercises_.push_back(CodeExercise{
        .id = 31,
        .tier = kBaslangic,
        .title = "Harf notu",
        .description =
            "0-100 arası bir puan okuyup harf notunu yazdıran bir program yaz: 90 ve üstü A, 80 "
            "ve üstü B, 70 ve üstü C, 60 ve üstü D, altı F.",
        .expectedBehavior = "Sınır değerleri (90, 80, 70, 60) üst harfe dahil olmalı.",
        .sampleInput = "95",
        .sampleOutput = "A",
        .hints = {
            "else if zinciri kullan.",
            "En yüksek sınırdan başlarsan her koşulda tek karşılaştırma yeter."},
        .requiredKeywords = {"if", "else", "cout"},
        .sampleSolution =
            "#include <iostream>\n"
            "\n"
            "int main() {\n"
            "    int puan;\n"
            "    std::cin >> puan;\n"
            "    if (puan >= 90) {\n"
            "        std::cout << \"A\";\n"
            "    } else if (puan >= 80) {\n"
            "        std::cout << \"B\";\n"
            "    } else if (puan >= 70) {\n"
            "        std::cout << \"C\";\n"
            "    } else if (puan >= 60) {\n"
            "        std::cout << \"D\";\n"
            "    } else {\n"
            "        std::cout << \"F\";\n"
            "    }\n"
            "    return 0;\n"
            "}",
        .alternativeSolutionNote =
            "Koşulları en yüksekten başlatmak, her dalda alt ve üst sınırı ayrı ayrı yazmaktan "
            "kurtarır.",
        .baseXp = kBaslangicXp,
        .tests = {
            {.input = "95", .expectedOutput = "A"},
            {.input = "90", .expectedOutput = "A"},
            {.input = "89", .expectedOutput = "B"},
            {.input = "70", .expectedOutput = "C"},
            {.input = "60", .expectedOutput = "D"},
            {.input = "59", .expectedOutput = "F"},
        },
    });
    exercises_.push_back(CodeExercise{
        .id = 32,
        .tier = kBaslangic,
        .title = "Artık yıl",
        .description =
            "Bir yıl okuyup artık yılsa 'Artık yıl', değilse 'Artık yıl değil' yazan bir program "
            "yaz.",
        .expectedBehavior =
            "4'e bölünen yıllar artıktır; 100'e bölünenler değildir, ama 400'e bölünenler yine "
            "artıktır.",
        .sampleInput = "2024",
        .sampleOutput = "Artık yıl",
        .hints = {
            "Üç kuralı && ve || ile birleştir.",
            "1900 artık yıl değildir, 2000 artık yıldır."},
        .requiredKeywords = {"%", "&&", "cout"},
        .sampleSolution =
            "#include <iostream>\n"
            "\n"
            "int main() {\n"
            "    int yil;\n"
            "    std::cin >> yil;\n"
            "    if ((yil % 4 == 0 && yil % 100 != 0) || yil % 400 == 0) {\n"
            "        std::cout << \"Artık yıl\";\n"
            "    } else {\n"
            "        std::cout << \"Artık yıl değil\";\n"
            "    }\n"
            "    return 0;\n"
            "}",
        .alternativeSolutionNote =
            "Kuralları iç içe if ile yazmak da olur; tek koşulda birleştirirken parantez "
            "kullanmak okunurluğu artırır.",
        .baseXp = kBaslangicXp,
        .tests = {
            {.input = "2024", .expectedOutput = "Artık yıl"},
            {.input = "2023", .expectedOutput = "Artık yıl değil"},
            {.input = "1900", .expectedOutput = "Artık yıl değil"},
            {.input = "2000", .expectedOutput = "Artık yıl"},
        },
    });
    exercises_.push_back(CodeExercise{
        .id = 33,
        .tier = kBaslangic,
        .title = "Üç basamaklı sayının basamak toplamı",
        .description =
            "Üç basamaklı pozitif bir tam sayı okuyup basamaklarının toplamını yazdıran bir "
            "program yaz.",
        .expectedBehavior = "Döngü kullanmadan / ve % ile her basamak ayrılmalı.",
        .sampleInput = "345",
        .sampleOutput = "12",
        .hints = {
            "Birler basamağı: sayi % 10.",
            "Onlar basamağı: sayi / 10 % 10, yüzler basamağı: sayi / 100."},
        .requiredKeywords = {"%", "/", "cout"},
        .sampleSolution =
            "#include <iostream>\n"
            "\n"
            "int main() {\n"
            "    int sayi;\n"
            "    std::cin >> sayi;\n"
            "    std::cout << sayi / 100 + sayi / 10 % 10 + sayi % 10;\n"
            "    return 0;\n"
            "}",
        .alternativeSolutionNote =
            "Aynı iş bir while döngüsüyle her uzunluktaki sayı için yapılabilir.",
        .baseXp = kBaslangicXp,
        .tests = {
            {.input = "345", .expectedOutput = "12"},
            {.input = "100", .expectedOutput = "1"},
            {.input = "999", .expectedOutput = "27"},
        },
    });
}

void CodeExerciseManager::addIntermediateExercises() {
    exercises_.push_back(CodeExercise{
        .id = 8,
        .tier = kOrta,
        .title = "Not ortalaması",
        .description =
            "Kullanıcıdan 3 not alıp ortalamasını ondalıklı olarak ekrana yazdıran bir program "
            "yaz.",
        .expectedBehavior =
            "3 not okunmalı, toplamı 3'e bölünerek ortalama hesaplanmalı ve yazdırılmalı.",
        .sampleInput = "70 80 90",
        .sampleOutput = "80",
        .hints = {"Ortalama = toplam / adet.", "Ondalıklı sonuç için double kullanmayı düşün."},
        .requiredKeywords = {"cin", "cout", "/"},
        .sampleSolution =
            "#include <iostream>\n\n"
            "int main() {\n"
            "    double n1, n2, n3;\n"
            "    std::cin >> n1 >> n2 >> n3;\n"
            "    double ortalama = (n1 + n2 + n3) / 3;\n"
            "    std::cout << ortalama;\n"
            "    return 0;\n"
            "}",
        .alternativeSolutionNote =
            "Notları bir dizide/vector'de tutup döngüyle toplamak da geçerli bir "
            "yaklaşımdır.",
        .baseXp = kOrtaXp,
        .tests = {
            {.input = "70 80 90", .expectedOutput = "80"},
            {.input = "50 50 51", .expectedOutput = "50.3333"},
            {.input = "0 0 0", .expectedOutput = "0"},
        },
    });
    exercises_.push_back(CodeExercise{
        .id = 9,
        .tier = kOrta,
        .title = "En büyük sayıyı bulma",
        .description = "Kullanıcıdan 3 sayı alıp en büyüğünü ekrana yazdıran bir program yaz.",
        .expectedBehavior =
            "if-else karşılaştırmalarıyla üç sayı arasından en büyüğü bulunmalı ve "
            "yazdırılmalı.",
        .sampleInput = "4 9 2",
        .sampleOutput = "9",
        .hints = {
            "İlk sayıyı 'en büyük' kabul edip diğerleriyle karşılaştırabilirsin.",
            "if-else if zinciri kullanabilirsin.",
        },
        .requiredKeywords = {"cin", "if", "cout"},
        .sampleSolution =
            "#include <iostream>\n\n"
            "int main() {\n"
            "    int a, b, c;\n"
            "    std::cin >> a >> b >> c;\n"
            "    int enBuyuk = a;\n"
            "    if (b > enBuyuk) {\n"
            "        enBuyuk = b;\n"
            "    }\n"
            "    if (c > enBuyuk) {\n"
            "        enBuyuk = c;\n"
            "    }\n"
            "    std::cout << enBuyuk;\n"
            "    return 0;\n"
            "}",
        .alternativeSolutionNote =
            "std::max(a, std::max(b, c)) kullanmak da geçerlidir ancak <algorithm> "
            "eklenmesi gerekir.",
        .baseXp = kOrtaXp,
        .tests = {
            {.input = "4 9 2", .expectedOutput = "9"},
            {.input = "-5 -2 -8", .expectedOutput = "-2"},
            {.input = "7 7 1", .expectedOutput = "7"},
            {.input = "1 2 3", .expectedOutput = "3"},
        },
    });
    exercises_.push_back(CodeExercise{
        .id = 10,
        .tier = kOrta,
        .title = "Faktöriyel",
        .description =
            "Kullanıcıdan bir sayı alıp faktöriyelini hesaplayıp ekrana yazdıran bir "
            "program yaz.",
        .expectedBehavior =
            "for veya while döngüsüyle 1'den sayıya kadar çarpılarak faktöriyel "
            "hesaplanmalı.",
        .sampleInput = "5",
        .sampleOutput = "120",
        .hints = {
            "Sonuç değişkenini 1 ile başlat.",
            "for (int i = 1; i <= sayi; i++) döngüsüyle çarpabilirsin.",
        },
        .requiredKeywords = {"cin", "for", "*="},
        .sampleSolution =
            "#include <iostream>\n\n"
            "int main() {\n"
            "    int sayi;\n"
            "    std::cin >> sayi;\n"
            "    long long sonuc = 1;\n"
            "    for (int i = 1; i <= sayi; i++) {\n"
            "        sonuc *= i;\n"
            "    }\n"
            "    std::cout << sonuc;\n"
            "    return 0;\n"
            "}",
        .alternativeSolutionNote =
            "while döngüsüyle de aynı işlem yapılabilir; büyük sayılar için long long "
            "kullanmak taşmayı önler.",
        .baseXp = kOrtaXp,
        .tests = {
            {.input = "5", .expectedOutput = "120"},
            {.input = "0", .expectedOutput = "1"},
            {.input = "1", .expectedOutput = "1"},
            {.input = "10", .expectedOutput = "3628800"},
        },
    });
    exercises_.push_back(CodeExercise{
        .id = 11,
        .tier = kOrta,
        .title = "Asal sayı kontrolü",
        .description =
            "Kullanıcıdan bir sayı alıp sayı asalsa 'Asal', değilse 'Asal değil' yazan bir "
            "program yaz.",
        .expectedBehavior =
            "2'den sayının kareköküne (veya sayı-1'e) kadar bölünüp bölünmediği "
            "kontrol edilerek asallık belirlenmeli.",
        .sampleInput = "7",
        .sampleOutput = "Asal",
        .hints = {
            "Bir sayı sadece 1'e ve kendisine bölünüyorsa asaldır.",
            "for döngüsüyle 2'den sayı-1'e kadar bölünebilirliği kontrol et.",
            "% operatörüyle kalan sıfırsa bölünüyor demektir.",
        },
        .requiredKeywords = {"cin", "for", "%"},
        .sampleSolution =
            "#include <iostream>\n\n"
            "int main() {\n"
            "    int sayi;\n"
            "    std::cin >> sayi;\n"
            "    bool asalMi = sayi > 1;\n"
            "    for (int i = 2; i < sayi; i++) {\n"
            "        if (sayi % i == 0) {\n"
            "            asalMi = false;\n"
            "            break;\n"
            "        }\n"
            "    }\n"
            "    std::cout << (asalMi ? \"Asal\" : \"Asal değil\");\n"
            "    return 0;\n"
            "}",
        .alternativeSolutionNote =
            "Döngüyü sayının kareköküne kadar sınırlamak (i * i <= sayi) daha "
            "verimlidir ama bu görev için gerekli değildir.",
        .baseXp = kOrtaXp,
        .tests = {
            {.input = "7", .expectedOutput = "Asal"},
            {.input = "9", .expectedOutput = "Asal değil"},
            {.input = "1", .expectedOutput = "Asal değil"},
            {.input = "2", .expectedOutput = "Asal"},
        },
    });
    exercises_.push_back(CodeExercise{
        .id = 12,
        .tier = kOrta,
        .title = "Dizi toplamı",
        .description =
            "Kullanıcıdan 5 elemanlı bir tam sayı dizisi alıp elemanların toplamını "
            "ekrana yazdıran bir program yaz.",
        .expectedBehavior =
            "Dizi bir döngüyle okunmalı, toplam yine bir döngüyle hesaplanıp "
            "yazdırılmalı.",
        .sampleInput = "1 2 3 4 5",
        .sampleOutput = "15",
        .hints = {
            "int dizi[5]; şeklinde bir dizi tanımlayabilirsin.",
            "for döngüsüyle her elemanı okuyup toplamına ekleyebilirsin.",
        },
        .requiredKeywords = {"cin", "for", "+="},
        .sampleSolution =
            "#include <iostream>\n\n"
            "int main() {\n"
            "    int dizi[5];\n"
            "    int toplam = 0;\n"
            "    for (int i = 0; i < 5; i++) {\n"
            "        std::cin >> dizi[i];\n"
            "        toplam += dizi[i];\n"
            "    }\n"
            "    std::cout << toplam;\n"
            "    return 0;\n"
            "}",
        .alternativeSolutionNote =
            "std::array veya std::vector kullanmak da geçerlidir; önemli olan "
            "döngüyle toplama mantığıdır.",
        .baseXp = kOrtaXp,
        .tests = {
            {.input = "1 2 3 4 5", .expectedOutput = "15"},
            {.input = "-1 1 -2 2 0", .expectedOutput = "0"},
            {.input = "10 20 30 40 50", .expectedOutput = "150"},
        },
    });
    exercises_.push_back(CodeExercise{
        .id = 13,
        .tier = kOrta,
        .title = "Dizi ortalaması",
        .description =
            "Kullanıcıdan 5 elemanlı bir dizi alıp elemanların ortalamasını ondalıklı olarak "
            "ekrana yazdıran bir program yaz.",
        .expectedBehavior =
            "Dizi okunmalı, toplam bulunup 5'e bölünerek ortalama hesaplanmalı ve "
            "yazdırılmalı.",
        .sampleInput = "2 4 6 8 10",
        .sampleOutput = "6",
        .hints = {"Önce toplamı bul, sonra eleman sayısına böl.", "Ondalıklı sonuç istiyorsan double kullan."},
        .requiredKeywords = {"cin", "for", "/"},
        .sampleSolution =
            "#include <iostream>\n\n"
            "int main() {\n"
            "    double dizi[5];\n"
            "    double toplam = 0;\n"
            "    for (int i = 0; i < 5; i++) {\n"
            "        std::cin >> dizi[i];\n"
            "        toplam += dizi[i];\n"
            "    }\n"
            "    std::cout << toplam / 5;\n"
            "    return 0;\n"
            "}",
        .alternativeSolutionNote =
            "int dizi kullanılıp sonuç hesaplanırken (double) dönüşümü yapılması da "
            "geçerlidir.",
        .baseXp = kOrtaXp,
        .tests = {
            {.input = "2 4 6 8 10", .expectedOutput = "6"},
            {.input = "1 2 3 4 6", .expectedOutput = "3.2"},
        },
    });
    exercises_.push_back(CodeExercise{
        .id = 14,
        .tier = kOrta,
        .title = "String içinde karakter arama",
        .description =
            "Kullanıcıdan bir kelime alıp içinde 'a' harfi geçiyorsa 'Bulundu', geçmiyorsa "
            "'Bulunamadı' yazan bir program yaz.",
        .expectedBehavior =
            "std::string'in find() fonksiyonuyla karakterin varlığı kontrol edilmeli "
            "ve sonuca göre mesaj yazdırılmalı.",
        .sampleInput = "kalem",
        .sampleOutput = "Bulundu",
        .hints = {"find() bulunamazsa std::string::npos döner.", "cin >> ile kelimeyi okuyabilirsin."},
        .requiredKeywords = {"cin", "find", "cout"},
        .sampleSolution =
            "#include <iostream>\n"
            "#include <string>\n\n"
            "int main() {\n"
            "    std::string kelime;\n"
            "    std::cin >> kelime;\n"
            "    if (kelime.find('a') != std::string::npos) {\n"
            "        std::cout << \"Bulundu\";\n"
            "    } else {\n"
            "        std::cout << \"Bulunamadı\";\n"
            "    }\n"
            "    return 0;\n"
            "}",
        .alternativeSolutionNote =
            "Harfi bir döngüyle tek tek kontrol etmek de (find() kullanmadan) geçerli "
            "bir alternatiftir.",
        .baseXp = kOrtaXp,
        .tests = {
            {.input = "kalem", .expectedOutput = "Bulundu"},
            {.input = "defter", .expectedOutput = "Bulunamadı"},
            {.input = "a", .expectedOutput = "Bulundu"},
        },
    });
    exercises_.push_back(CodeExercise{
        .id = 15,
        .tier = kOrta,
        .title = "Menü uygulaması",
        .description =
            "1) Topla 2) Çıkar 3) Çık menüsü olan bir program yaz: önce menü seçimini, sonra iki "
            "sayıyı oku ve seçilen işlemin sonucunu yazdır.",
        .expectedBehavior =
            "switch veya if-else ile menü seçimine göre doğru işlem yapılmalı ve "
            "sonuç yazdırılmalı.",
        .sampleInput = "1 10 4",
        .sampleOutput = "14",
        .hints = {
            "Önce menü seçimini, sonra iki sayıyı oku.",
            "switch-case ile her seçeneği ayrı ele alabilirsin.",
        },
        .requiredKeywords = {"cin", "switch", "cout"},
        .sampleSolution =
            "#include <iostream>\n\n"
            "int main() {\n"
            "    int secim, a, b;\n"
            "    std::cin >> secim >> a >> b;\n"
            "    switch (secim) {\n"
            "        case 1:\n"
            "            std::cout << a + b;\n"
            "            break;\n"
            "        case 2:\n"
            "            std::cout << a - b;\n"
            "            break;\n"
            "        default:\n"
            "            break;\n"
            "    }\n"
            "    return 0;\n"
            "}",
        .alternativeSolutionNote =
            "Menü metnini ayrıca ekrana yazdırmak isteğe bağlıdır; bu görevde asıl "
            "aranan doğru işlemi seçip sonucu yazdırmaktır.",
        .baseXp = kOrtaXp,
        .tests = {
            {.input = "1 10 4", .expectedOutput = "14"},
            {.input = "2 10 4", .expectedOutput = "6"},
            {.input = "2 3 8", .expectedOutput = "-5"},
        },
    });
    exercises_.push_back(CodeExercise{
        .id = 16,
        .tier = kOrta,
        .title = "Fonksiyon kullanarak hesap makinesi",
        .description =
            "İki sayıyı ve bir işlem karakterini parametre olarak alan bir fonksiyonla hesap "
            "makinesi yaz. Girdi sırası: iki sayı, sonra işlem.",
        .expectedBehavior =
            "İşlemi yapan ayrı bir fonksiyon tanımlanmalı; main içinde bu fonksiyon "
            "çağrılıp sonucu yazdırılmalı.",
        .sampleInput = "8 2 /",
        .sampleOutput = "4",
        .hints = {
            "double hesapla(double a, double b, char islem) gibi bir fonksiyon imzası "
            "düşünebilirsin.",
            "Fonksiyonun içinde switch-case veya if-else kullanabilirsin.",
        },
        .requiredKeywords = {"cin", "cout", "double"},
        .sampleSolution =
            "#include <iostream>\n\n"
            "double hesapla(double a, double b, char islem) {\n"
            "    if (islem == '+') return a + b;\n"
            "    if (islem == '-') return a - b;\n"
            "    if (islem == '*') return a * b;\n"
            "    return a / b;\n"
            "}\n\n"
            "int main() {\n"
            "    double a, b;\n"
            "    char islem;\n"
            "    std::cin >> a >> b >> islem;\n"
            "    std::cout << hesapla(a, b, islem);\n"
            "    return 0;\n"
            "}",
        .alternativeSolutionNote =
            "Fonksiyonun void olup sonucu referansla döndürmesi de geçerli bir "
            "tasarımdır; önemli olan işlemin ayrı bir fonksiyonda yapılmasıdır.",
        .baseXp = kOrtaXp,
        .tests = {
            {.input = "8 2 /", .expectedOutput = "4"},
            {.input = "8 2 +", .expectedOutput = "10"},
            {.input = "8 2 -", .expectedOutput = "6"},
            {.input = "8 2 *", .expectedOutput = "16"},
        },
    });
    exercises_.push_back(CodeExercise{
        .id = 34,
        .tier = kOrta,
        .title = "Fibonacci dizisi",
        .description =
            "Bir n sayısı okuyup Fibonacci dizisinin ilk n terimini aralarında boşlukla yazdıran "
            "bir program yaz. Dizi 0 1 1 2 3 ... diye başlar.",
        .expectedBehavior =
            "Her terim önceki iki terimin toplamı olmalı; n = 1 için yalnızca 0 yazılmalı.",
        .sampleInput = "7",
        .sampleOutput = "0 1 1 2 3 5 8",
        .hints = {
            "Son iki terimi iki değişkende tut.",
            "Her turda yeni terimi hesaplayıp değişkenleri kaydır."},
        .requiredKeywords = {"for", "cin", "cout"},
        .sampleSolution =
            "#include <iostream>\n"
            "\n"
            "int main() {\n"
            "    int n;\n"
            "    std::cin >> n;\n"
            "    int a = 0;\n"
            "    int b = 1;\n"
            "    for (int i = 0; i < n; i++) {\n"
            "        std::cout << a << \" \";\n"
            "        int yeni = a + b;\n"
            "        a = b;\n"
            "        b = yeni;\n"
            "    }\n"
            "    return 0;\n"
            "}",
        .alternativeSolutionNote =
            "Özyinelemeli çözüm de doğrudur ama aynı terimleri defalarca hesapladığı için büyük "
            "n'de çok yavaşlar.",
        .baseXp = kOrtaXp,
        .tests = {
            {.input = "7", .expectedOutput = "0 1 1 2 3 5 8"},
            {.input = "1", .expectedOutput = "0"},
            {.input = "2", .expectedOutput = "0 1"},
        },
    });
    exercises_.push_back(CodeExercise{
        .id = 35,
        .tier = kOrta,
        .title = "En büyük ortak bölen",
        .description =
            "İki pozitif tam sayının en büyük ortak bölenini hesaplayan bir fonksiyon yaz ve "
            "sonucu yazdır.",
        .expectedBehavior = "Fonksiyon int döndürmeli; sayılar aralarında asalsa sonuç 1 olmalı.",
        .sampleInput = "48 18",
        .sampleOutput = "6",
        .hints = {
            "Öklid algoritması: b sıfır olana kadar (a, b) yerine (b, a % b) koy.",
            "Döngü bitince cevap a'dadır."},
        .requiredKeywords = {"int", "%", "cout"},
        .sampleSolution =
            "#include <iostream>\n"
            "\n"
            "int ebob(int a, int b) {\n"
            "    while (b != 0) {\n"
            "        int kalan = a % b;\n"
            "        a = b;\n"
            "        b = kalan;\n"
            "    }\n"
            "    return a;\n"
            "}\n"
            "\n"
            "int main() {\n"
            "    int a, b;\n"
            "    std::cin >> a >> b;\n"
            "    std::cout << ebob(a, b);\n"
            "    return 0;\n"
            "}",
        .alternativeSolutionNote =
            "C++17'den beri <numeric> içinde std::gcd hazır olarak bulunur; burada amaç "
            "algoritmayı yazmaktır.",
        .baseXp = kOrtaXp,
        .tests = {
            {.input = "48 18", .expectedOutput = "6"},
            {.input = "7 5", .expectedOutput = "1"},
            {.input = "10 10", .expectedOutput = "10"},
            {.input = "17 51", .expectedOutput = "17"},
        },
    });
    exercises_.push_back(CodeExercise{
        .id = 36,
        .tier = kOrta,
        .title = "Palindrom kontrolü",
        .description =
            "Küçük harflerden oluşan bir kelime okuyup tersten de aynı okunuyorsa 'Palindrom', "
            "değilse 'Palindrom değil' yazan bir program yaz.",
        .expectedBehavior = "Kelimenin başı ile sonu karşılaştırılarak ortaya doğru ilerlenmeli.",
        .sampleInput = "kabak",
        .sampleOutput = "Palindrom",
        .hints = {
            "i. karakteri, sondan i. karakterle karşılaştır.",
            "Yarıya kadar bakmak yeterli."},
        .requiredKeywords = {"string", "for", "cout"},
        .sampleSolution =
            "#include <iostream>\n"
            "#include <string>\n"
            "\n"
            "int main() {\n"
            "    std::string kelime;\n"
            "    std::cin >> kelime;\n"
            "    bool palindrom = true;\n"
            "    for (std::size_t i = 0; i < kelime.size() / 2; i++) {\n"
            "        if (kelime[i] != kelime[kelime.size() - 1 - i]) {\n"
            "            palindrom = false;\n"
            "            break;\n"
            "        }\n"
            "    }\n"
            "    std::cout << (palindrom ? \"Palindrom\" : \"Palindrom değil\");\n"
            "    return 0;\n"
            "}",
        .alternativeSolutionNote =
            "std::string(s.rbegin(), s.rend()) ile ters kopya oluşturup karşılaştırmak da kısa "
            "bir çözümdür.",
        .baseXp = kOrtaXp,
        .tests = {
            {.input = "kabak", .expectedOutput = "Palindrom"},
            {.input = "kitap", .expectedOutput = "Palindrom değil"},
            {.input = "a", .expectedOutput = "Palindrom"},
            {.input = "abba", .expectedOutput = "Palindrom"},
        },
    });
    exercises_.push_back(CodeExercise{
        .id = 37,
        .tier = kOrta,
        .title = "Sesli harf sayma",
        .description =
            "Küçük harfli ve Türkçe karakter içermeyen bir kelimedeki sesli harflerin (a, e, i, "
            "o, u) sayısını yazdıran bir program yaz.",
        .expectedBehavior = "Kelimenin her karakteri bir kez incelenmeli.",
        .sampleInput = "programlama",
        .sampleOutput = "4",
        .hints = {
            "Sesli harfleri bir std::string içinde tutabilirsin.",
            "sesliler.find(harf) != std::string::npos ise harf seslidir."},
        .requiredKeywords = {"string", "for", "cout"},
        .sampleSolution =
            "#include <iostream>\n"
            "#include <string>\n"
            "\n"
            "int main() {\n"
            "    std::string kelime;\n"
            "    std::cin >> kelime;\n"
            "    const std::string sesliler = \"aeiou\";\n"
            "    int adet = 0;\n"
            "    for (char harf : kelime) {\n"
            "        if (sesliler.find(harf) != std::string::npos) {\n"
            "            adet++;\n"
            "        }\n"
            "    }\n"
            "    std::cout << adet;\n"
            "    return 0;\n"
            "}",
        .alternativeSolutionNote =
            "<algorithm> içindeki std::count_if ile bir lambda kullanmak da geçerlidir.",
        .baseXp = kOrtaXp,
        .tests = {
            {.input = "programlama", .expectedOutput = "4"},
            {.input = "krk", .expectedOutput = "0"},
            {.input = "aeiou", .expectedOutput = "5"},
        },
    });
    exercises_.push_back(CodeExercise{
        .id = 38,
        .tier = kOrta,
        .title = "Cümledeki kelime sayısı",
        .description =
            "Bir satır metin okuyup içindeki kelime sayısını yazdıran bir program yaz. Kelimeler "
            "arasında birden fazla boşluk olabilir.",
        .expectedBehavior = "Fazla boşluklar kelime sayısını artırmamalı.",
        .sampleInput = "bugün hava çok güzel",
        .sampleOutput = "4",
        .hints = {
            "Satırı std::getline ile oku.",
            "std::istringstream ile satırı kelime kelime okuyabilirsin."},
        .requiredKeywords = {"getline", "string", "cout"},
        .sampleSolution =
            "#include <iostream>\n"
            "#include <sstream>\n"
            "#include <string>\n"
            "\n"
            "int main() {\n"
            "    std::string satir;\n"
            "    std::getline(std::cin, satir);\n"
            "    std::istringstream akis(satir);\n"
            "    std::string kelime;\n"
            "    int adet = 0;\n"
            "    while (akis >> kelime) {\n"
            "        adet++;\n"
            "    }\n"
            "    std::cout << adet;\n"
            "    return 0;\n"
            "}",
        .alternativeSolutionNote =
            "Boşluktan harfe geçişleri saymak da doğru sonuç verir; yalnızca boşluk saymak art "
            "arda boşluklarda yanlış çıkar.",
        .baseXp = kOrtaXp,
        .tests = {
            {.input = "bugün hava çok güzel", .expectedOutput = "4"},
            {.input = "tek", .expectedOutput = "1"},
            {.input = "  iki   kelime  ", .expectedOutput = "2"},
        },
    });
    exercises_.push_back(CodeExercise{
        .id = 39,
        .tier = kOrta,
        .title = "Yıldız üçgeni",
        .description =
            "Bir n sayısı okuyup 1. satırda 1, n. satırda n yıldız olacak şekilde bir dik üçgen "
            "yazdıran bir program yaz.",
        .expectedBehavior = "İç içe iki döngü kullanılmalı, her satır alt satıra geçmeli.",
        .sampleInput = "3",
        .sampleOutput = "*\n**\n***",
        .hints = {
            "Dış döngü satırları, iç döngü yıldızları saysın.",
            "İç döngü bitince '\\n' yazdır."},
        .requiredKeywords = {"for", "*", "cout"},
        .sampleSolution =
            "#include <iostream>\n"
            "\n"
            "int main() {\n"
            "    int n;\n"
            "    std::cin >> n;\n"
            "    for (int i = 1; i <= n; i++) {\n"
            "        for (int j = 0; j < i; j++) {\n"
            "            std::cout << \"*\";\n"
            "        }\n"
            "        std::cout << \"\\n\";\n"
            "    }\n"
            "    return 0;\n"
            "}",
        .alternativeSolutionNote = "std::string(i, '*') iç döngü yerine kullanılabilir.",
        .baseXp = kOrtaXp,
        .tests = {
            {.input = "3", .expectedOutput = "*\n**\n***"},
            {.input = "1", .expectedOutput = "*"},
            {.input = "4", .expectedOutput = "*\n**\n***\n****"},
        },
    });
    exercises_.push_back(CodeExercise{
        .id = 40,
        .tier = kOrta,
        .title = "Diziyi ters çevirme",
        .description =
            "Önce eleman sayısını, sonra o kadar tam sayıyı okuyup elemanları ters sırada, "
            "aralarında boşlukla yazdıran bir program yaz.",
        .expectedBehavior = "Eleman sayısı önceden bilinmediği için std::vector kullanılmalı.",
        .sampleInput = "4\n1 2 3 4",
        .sampleOutput = "4 3 2 1",
        .hints = {
            "Elemanları push_back ile ekle.",
            "Yazdırırken son indeksten başla; size() işaretsiz olduğu için i >= 0 koşuluna "
            "dikkat et."},
        .requiredKeywords = {"vector", "cin", "cout"},
        .sampleSolution =
            "#include <iostream>\n"
            "#include <vector>\n"
            "\n"
            "int main() {\n"
            "    int n;\n"
            "    std::cin >> n;\n"
            "    std::vector<int> sayilar;\n"
            "    for (int i = 0; i < n; i++) {\n"
            "        int sayi;\n"
            "        std::cin >> sayi;\n"
            "        sayilar.push_back(sayi);\n"
            "    }\n"
            "    for (int i = n - 1; i >= 0; i--) {\n"
            "        std::cout << sayilar[i] << \" \";\n"
            "    }\n"
            "    return 0;\n"
            "}",
        .alternativeSolutionNote =
            "std::reverse ile vector'ü ters çevirip baştan yazdırmak da kabul edilir.",
        .baseXp = kOrtaXp,
        .tests = {
            {.input = "4\n1 2 3 4", .expectedOutput = "4 3 2 1"},
            {.input = "1\n9", .expectedOutput = "9"},
            {.input = "3\n-1 0 5", .expectedOutput = "5 0 -1"},
        },
    });
    exercises_.push_back(CodeExercise{
        .id = 41,
        .tier = kOrta,
        .title = "İkinci en büyük sayı",
        .description =
            "Önce eleman sayısını, sonra sayıları oku ve en büyükten küçük olan en büyük sayıyı "
            "yazdır. Böyle bir sayı yoksa 'Yok' yaz.",
        .expectedBehavior =
            "Tekrar eden en büyük değerler ikinci sayılmamalı: 5 5 3 için cevap 3'tür.",
        .sampleInput = "5\n4 9 2 7 1",
        .sampleOutput = "7",
        .hints = {
            "Sıralayıp en büyükten farklı ilk değeri arayabilirsin.",
            "Tek geçişte hem en büyüğü hem ikinciyi tutmak da mümkün."},
        .requiredKeywords = {"vector", "cin", "cout"},
        .sampleSolution =
            "#include <algorithm>\n"
            "#include <functional>\n"
            "#include <iostream>\n"
            "#include <vector>\n"
            "\n"
            "int main() {\n"
            "    int n;\n"
            "    std::cin >> n;\n"
            "    std::vector<int> sayilar(n);\n"
            "    for (int& sayi : sayilar) {\n"
            "        std::cin >> sayi;\n"
            "    }\n"
            "    std::sort(sayilar.begin(), sayilar.end(), std::greater<int>());\n"
            "    for (int sayi : sayilar) {\n"
            "        if (sayi != sayilar.front()) {\n"
            "            std::cout << sayi;\n"
            "            return 0;\n"
            "        }\n"
            "    }\n"
            "    std::cout << \"Yok\";\n"
            "    return 0;\n"
            "}",
        .alternativeSolutionNote =
            "std::set ile tekrarları eleyip sondan ikinci elemana bakmak kısa bir alternatiftir.",
        .baseXp = kOrtaXp,
        .tests = {
            {.input = "5\n4 9 2 7 1", .expectedOutput = "7"},
            {.input = "3\n5 5 3", .expectedOutput = "3"},
            {.input = "2\n6 6", .expectedOutput = "Yok"},
            {.input = "3\n-3 -1 -2", .expectedOutput = "-2"},
        },
    });
    exercises_.push_back(CodeExercise{
        .id = 42,
        .tier = kOrta,
        .title = "İkilik tabana çevirme",
        .description =
            "0 veya pozitif bir tam sayıyı okuyup ikilik (binary) karşılığını yazdıran bir "
            "program yaz.",
        .expectedBehavior = "Sonuç başta gereksiz sıfır içermemeli; 0 için yalnızca 0 yazılmalı.",
        .sampleInput = "10",
        .sampleOutput = "1010",
        .hints = {
            "Sayıyı 2'ye bölüp kalanları topla.",
            "Kalanlar tersten çıkar; metnin başına eklemek sırayı düzeltir."},
        .requiredKeywords = {"%", "/", "cout"},
        .sampleSolution =
            "#include <iostream>\n"
            "#include <string>\n"
            "\n"
            "int main() {\n"
            "    int sayi;\n"
            "    std::cin >> sayi;\n"
            "    std::string ikilik;\n"
            "    do {\n"
            "        ikilik = std::to_string(sayi % 2) + ikilik;\n"
            "        sayi /= 2;\n"
            "    } while (sayi > 0);\n"
            "    std::cout << ikilik;\n"
            "    return 0;\n"
            "}",
        .alternativeSolutionNote =
            "std::bitset sabit genişlikte çıktı verdiğinden baştaki sıfırları ayrıca temizlemek "
            "gerekir.",
        .baseXp = kOrtaXp,
        .tests = {
            {.input = "10", .expectedOutput = "1010"},
            {.input = "0", .expectedOutput = "0"},
            {.input = "1", .expectedOutput = "1"},
            {.input = "255", .expectedOutput = "11111111"},
        },
    });
}

void CodeExerciseManager::addAdvancedExercises() {
    exercises_.push_back(CodeExercise{
        .id = 17,
        .tier = kIleri,
        .title = "Öğrenci kayıt sistemi",
        .description =
            "Öğrencinin adını ve notunu tutan bir struct tanımlayıp bilgileri kullanıcıdan "
            "okuyan ve 'Ad: not' biçiminde yazdıran bir program yaz.",
        .expectedBehavior =
            "Öğrenci bilgilerini tutan bir struct olmalı; kullanıcıdan ad ve not "
            "okunup ekrana yazdırılmalı.",
        .sampleInput = "Ayşe 85",
        .sampleOutput = "Ayşe: 85",
        .hints = {
            "struct Ogrenci { std::string ad; int notu; }; gibi bir yapı "
            "tanımlayabilirsin.",
            "cin >> ile ad ve notu oku, sonra cout ile birlikte yazdır.",
        },
        .requiredKeywords = {"struct", "cin", "cout"},
        .sampleSolution =
            "#include <iostream>\n"
            "#include <string>\n\n"
            "struct Ogrenci {\n"
            "    std::string ad;\n"
            "    int notu;\n"
            "};\n\n"
            "int main() {\n"
            "    Ogrenci ogrenci;\n"
            "    std::cin >> ogrenci.ad >> ogrenci.notu;\n"
            "    std::cout << ogrenci.ad << \": \" << ogrenci.notu;\n"
            "    return 0;\n"
            "}",
        .alternativeSolutionNote = "struct yerine class kullanıp alanları public yapmak da eşdeğerdir.",
        .baseXp = kIleriXp,
        .tests = {
            {.input = "Ayşe 85", .expectedOutput = "Ayşe: 85"},
            {.input = "Can 0", .expectedOutput = "Can: 0"},
        },
    });
    exercises_.push_back(CodeExercise{
        .id = 18,
        .tier = kIleri,
        .title = "Banka hesabı sınıfı",
        .description =
            "Bakiyeyi tutan, para yatırma ve çekme işlemlerini yapan bir BankaHesabi sınıfı yaz. "
            "Sırasıyla başlangıç bakiyesini, yatırılan ve çekilen tutarı oku; son bakiyeyi "
            "yazdır.",
        .expectedBehavior =
            "class içinde bakiye private olmalı; yatir() ve cek() gibi public "
            "metotlarla bakiye değiştirilip ekrana yazdırılmalı.",
        .sampleInput = "100 50 30",
        .sampleOutput = "120",
        .hints = {
            "Bakiyeyi private yap, dışarıdan sadece metotlarla değiştirilsin.",
            "yatir(miktar) bakiyeyi artırsın, cek(miktar) azaltsın.",
        },
        .requiredKeywords = {"class", "private", "cout"},
        .sampleSolution =
            "#include <iostream>\n\n"
            "class BankaHesabi {\n"
            "public:\n"
            "    BankaHesabi(double baslangic) : bakiye(baslangic) {}\n"
            "    void yatir(double miktar) { bakiye += miktar; }\n"
            "    void cek(double miktar) { bakiye -= miktar; }\n"
            "    double bakiyeGetir() const { return bakiye; }\n\n"
            "private:\n"
            "    double bakiye;\n"
            "};\n\n"
            "int main() {\n"
            "    double baslangic, yatirilan, cekilen;\n"
            "    std::cin >> baslangic >> yatirilan >> cekilen;\n"
            "    BankaHesabi hesap(baslangic);\n"
            "    hesap.yatir(yatirilan);\n"
            "    hesap.cek(cekilen);\n"
            "    std::cout << hesap.bakiyeGetir();\n"
            "    return 0;\n"
            "}",
        .alternativeSolutionNote =
            "Yetersiz bakiyede çekim yapılmasını engelleyen bir kontrol eklemek "
            "isteğe bağlı bir geliştirmedir.",
        .baseXp = kIleriXp,
        .tests = {
            {.input = "100 50 30", .expectedOutput = "120"},
            {.input = "0 25 25", .expectedOutput = "0"},
        },
    });
    exercises_.push_back(CodeExercise{
        .id = 19,
        .tier = kIleri,
        .title = "Kalıtım kullanan çalışan sistemi",
        .description =
            "Temel bir Calisan sınıfından türeyen ve ek olarak ekip büyüklüğünü tutan bir "
            "Yonetici sınıfı yaz. Ad, maaş ve ekip büyüklüğünü okuyup 'Ad, Maaş: x, Ekip: y' "
            "biçiminde yazdır.",
        .expectedBehavior =
            "Calisan sınıfı ad ve maaş tutmalı; Yonetici bundan public kalıtımla "
            "türemeli ve ekip büyüklüğünü de yazdırabilmeli.",
        .sampleInput = "Mehmet 15000 5",
        .sampleOutput = "Mehmet, Maaş: 15000, Ekip: 5",
        .hints = {
            "class Yonetici : public Calisan { ... }; şeklinde kalıtım kurulur.",
            "Temel sınıfın alanlarına türeyen sınıftan erişebilmek için protected "
            "kullanabilirsin.",
        },
        .requiredKeywords = {"class", ":", "public"},
        .sampleSolution =
            "#include <iostream>\n"
            "#include <string>\n\n"
            "class Calisan {\n"
            "protected:\n"
            "    std::string ad;\n"
            "    double maas;\n\n"
            "public:\n"
            "    Calisan(std::string adGiris, double maasGiris) : ad(adGiris), maas(maasGiris) {}\n"
            "};\n\n"
            "class Yonetici : public Calisan {\n"
            "public:\n"
            "    Yonetici(std::string adGiris, double maasGiris, int ekipGiris)\n"
            "        : Calisan(adGiris, maasGiris), ekipBuyuklugu(ekipGiris) {}\n\n"
            "    void yazdir() const {\n"
            "        std::cout << ad << \", Maaş: \" << maas << \", Ekip: \" << ekipBuyuklugu;\n"
            "    }\n\n"
            "private:\n"
            "    int ekipBuyuklugu;\n"
            "};\n\n"
            "int main() {\n"
            "    std::string ad;\n"
            "    double maas;\n"
            "    int ekip;\n"
            "    std::cin >> ad >> maas >> ekip;\n"
            "    Yonetici yonetici(ad, maas, ekip);\n"
            "    yonetici.yazdir();\n"
            "    return 0;\n"
            "}",
        .alternativeSolutionNote =
            "Temel sınıfın alanlarını private yapıp getter metotlarıyla erişmek de "
            "kabul edilebilir bir tasarımdır.",
        .baseXp = kIleriXp,
        .tests = {
            {.input = "Mehmet 15000 5", .expectedOutput = "Mehmet, Maaş: 15000, Ekip: 5"},
            {.input = "Ada 20500 12", .expectedOutput = "Ada, Maaş: 20500, Ekip: 12"},
        },
    });
    exercises_.push_back(CodeExercise{
        .id = 20,
        .tier = kIleri,
        .title = "Polimorfik hayvan sınıfları",
        .description =
            "Ortak bir Hayvan taban sınıfından türeyen Kedi ve Kopek sınıfları yaz; her biri "
            "sanal ses() metodunu kendine göre uygulasın. 'kedi' okununca 'Miyav', 'kopek' "
            "okununca 'Hav' yazdır.",
        .expectedBehavior =
            "Hayvan sınıfında virtual bir ses() metodu olmalı; Kedi ve Kopek bunu "
            "override etmeli; taban sınıf pointer'ı üzerinden çağrıldığında doğru ses "
            "yazdırılmalı (polimorfizm).",
        .sampleInput = "kedi",
        .sampleOutput = "Miyav",
        .hints = {
            "virtual void ses() const; taban sınıfta tanımlanır.",
            "Türeyen sınıflarda override ile ses() yeniden yazılır.",
            "Hayvan* pointer'ı ile hangi nesneye işaret ettiğine bakılmaksızın doğru "
            "ses() çağrılır.",
        },
        .requiredKeywords = {"virtual", "override", "cout"},
        .sampleSolution =
            "#include <iostream>\n"
            "#include <string>\n\n"
            "class Hayvan {\n"
            "public:\n"
            "    virtual void ses() const { std::cout << \"...\"; }\n"
            "    virtual ~Hayvan() = default;\n"
            "};\n\n"
            "class Kedi : public Hayvan {\n"
            "public:\n"
            "    void ses() const override { std::cout << \"Miyav\"; }\n"
            "};\n\n"
            "class Kopek : public Hayvan {\n"
            "public:\n"
            "    void ses() const override { std::cout << \"Hav\"; }\n"
            "};\n\n"
            "int main() {\n"
            "    std::string tur;\n"
            "    std::cin >> tur;\n"
            "    Kedi kedi;\n"
            "    Kopek kopek;\n"
            "    Hayvan* hayvan = (tur == \"kedi\") ? static_cast<Hayvan*>(&kedi)\n"
            "                                       : static_cast<Hayvan*>(&kopek);\n"
            "    hayvan->ses();\n"
            "    return 0;\n"
            "}",
        .alternativeSolutionNote =
            "Nesneleri std::unique_ptr<Hayvan> ile dinamik oluşturmak da geçerli bir "
            "alternatiftir.",
        .baseXp = kIleriXp,
        .tests = {
            {.input = "kedi", .expectedOutput = "Miyav"},
            {.input = "kopek", .expectedOutput = "Hav"},
        },
    });
    exercises_.push_back(CodeExercise{
        .id = 21,
        .tier = kIleri,
        .title = "map kullanan telefon rehberi",
        .description =
            "Bir std::map<std::string, std::string> içinde Ali (0555 111 22 33) ve Ayşe (0555 "
            "444 55 66) kayıtlarını tut. Okunan isme ait numarayı, isim yoksa 'Kayıt bulunamadı' "
            "yazdır.",
        .expectedBehavior =
            "map'e birkaç kayıt eklenmeli; kullanıcıdan okunan isme karşılık gelen "
            "numara ekrana yazdırılmalı.",
        .sampleInput = "Ali",
        .sampleOutput = "0555 111 22 33",
        .hints = {
            "std::map<std::string, std::string> rehber; ile tanımlarsın.",
            "rehber[\"Ali\"] = \"...\"; şeklinde ekleme yapılır.",
            "map'te olmayan bir isim için de bir kontrol düşünebilirsin.",
        },
        .requiredKeywords = {"map", "cin", "cout"},
        .sampleSolution =
            "#include <iostream>\n"
            "#include <map>\n"
            "#include <string>\n\n"
            "int main() {\n"
            "    std::map<std::string, std::string> rehber;\n"
            "    rehber[\"Ali\"] = \"0555 111 22 33\";\n"
            "    rehber[\"Ayşe\"] = \"0555 444 55 66\";\n\n"
            "    std::string isim;\n"
            "    std::cin >> isim;\n\n"
            "    if (rehber.find(isim) != rehber.end()) {\n"
            "        std::cout << rehber[isim];\n"
            "    } else {\n"
            "        std::cout << \"Kayıt bulunamadı\";\n"
            "    }\n"
            "    return 0;\n"
            "}",
        .alternativeSolutionNote =
            "unordered_map kullanmak da işlevsel olarak eşdeğerdir; sadece sıralama "
            "garantisi olmaz.",
        .baseXp = kIleriXp,
        .tests = {
            {.input = "Ali", .expectedOutput = "0555 111 22 33"},
            {.input = "Ayşe", .expectedOutput = "0555 444 55 66"},
            {.input = "Veli", .expectedOutput = "Kayıt bulunamadı"},
        },
    });
    exercises_.push_back(CodeExercise{
        .id = 22,
        .tier = kIleri,
        .title = "vector kullanan görev listesi",
        .description =
            "Kullanıcıdan önce görev sayısını, sonra o kadar görevi satır satır okuyup bir "
            "std::vector<std::string> içinde tut ve hepsini '1. görev' biçiminde "
            "numaralandırarak yazdır.",
        .expectedBehavior =
            "Önce görev sayısı okunmalı; sonra o kadar görev bir döngüyle vector'e "
            "eklenmeli (push_back); son olarak başka bir döngüyle numaralandırılarak "
            "yazdırılmalı.",
        .sampleInput = "2\nDers çalış\nSpor yap",
        .sampleOutput = "1. Ders çalış\n2. Spor yap",
        .hints = {
            "Önce görev sayısını oku.",
            "std::vector<std::string> gorevler; ile başlarsın.",
            "getline ile okuduğun her görevi gorevler.push_back(gorev); ile ekleyip "
            "for döngüsüyle index'i kullanarak numaralandırabilirsin.",
        },
        .requiredKeywords = {"vector", "push_back", "for"},
        .sampleSolution =
            "#include <iostream>\n"
            "#include <string>\n"
            "#include <vector>\n\n"
            "int main() {\n"
            "    int sayi;\n"
            "    std::cin >> sayi;\n"
            "    std::cin.ignore();\n\n"
            "    std::vector<std::string> gorevler;\n"
            "    for (int i = 0; i < sayi; i++) {\n"
            "        std::string gorev;\n"
            "        std::getline(std::cin, gorev);\n"
            "        gorevler.push_back(gorev);\n"
            "    }\n\n"
            "    for (std::size_t i = 0; i < gorevler.size(); i++) {\n"
            "        std::cout << (i + 1) << \". \" << gorevler[i] << \"\\n\";\n"
            "    }\n"
            "    return 0;\n"
            "}",
        .alternativeSolutionNote =
            "Görev sayısını sormak yerine kullanıcı boş satır girene kadar okumak da "
            "(while (std::getline(std::cin, gorev) && !gorev.empty())) geçerli bir "
            "alternatiftir.",
        .baseXp = kIleriXp,
        .tests = {
            {.input = "2\nDers çalış\nSpor yap", .expectedOutput = "1. Ders çalış\n2. Spor yap"},
            {.input = "1\nAlışveriş", .expectedOutput = "1. Alışveriş"},
        },
    });
    exercises_.push_back(CodeExercise{
        .id = 23,
        .tier = kIleri,
        .title = "Dosyaya kayıt yapan not uygulaması",
        .description =
            "Kullanıcıdan bir satır not alıp bunu not.txt dosyasına yazan ve ardından ekrana "
            "'Kaydedildi.' yazdıran bir program yaz.",
        .expectedBehavior =
            "std::ofstream ile bir dosya açılmalı, kullanıcıdan okunan metin dosyaya "
            "yazılmalı ve dosya kapatılmalı.",
        .sampleInput = "Yarın toplantı var",
        .sampleOutput = "Kaydedildi.",
        .hints = {
            "std::ofstream dosya(\"not.txt\"); ile dosya açılır.",
            "dosya << metin; ile içerik yazılır.",
            "İşin bitince dosya.close(); çağırmayı unutma.",
        },
        .requiredKeywords = {"ofstream", "cin", "<<"},
        .sampleSolution =
            "#include <iostream>\n"
            "#include <fstream>\n"
            "#include <string>\n\n"
            "int main() {\n"
            "    std::string metin;\n"
            "    std::getline(std::cin, metin);\n\n"
            "    std::ofstream dosya(\"not.txt\");\n"
            "    dosya << metin;\n"
            "    dosya.close();\n\n"
            "    std::cout << \"Kaydedildi.\";\n"
            "    return 0;\n"
            "}",
        .alternativeSolutionNote =
            "dosya.close() çağrılmasa da ofstream nesnesi kapsam dışına çıktığında "
            "dosya otomatik olarak kapanır; açıkça kapatmak sadece iyi bir "
            "alışkanlıktır.",
        .baseXp = kIleriXp,
        .tests = {
            {.input = "Yarın toplantı var", .expectedOutput = "Kaydedildi."},
        },
    });
    exercises_.push_back(CodeExercise{
        .id = 24,
        .tier = kIleri,
        .title = "try-catch kullanan güvenli giriş sistemi",
        .description =
            "Kullanıcıdan bir tam sayı oku. Sayı sıfırsa 'sıfır olamaz' iletili bir istisna "
            "fırlatıp yakala ve 'Hata: sıfır olamaz' yazdır; değilse 100 / sayi sonucunu yazdır.",
        .expectedBehavior =
            "Sıfır durumunda throw ile bir istisna fırlatılmalı; main içinde try-catch "
            "ile yakalanıp uygun mesaj yazdırılmalı.",
        .sampleInput = "0",
        .sampleOutput = "Hata: sıfır olamaz",
        .hints = {
            "throw std::invalid_argument(\"...\"); ile istisna fırlatabilirsin.",
            "try { ... } catch (const std::exception& e) { ... } ile yakalarsın.",
        },
        .requiredKeywords = {"try", "catch", "throw"},
        .sampleSolution =
            "#include <iostream>\n"
            "#include <stdexcept>\n\n"
            "int main() {\n"
            "    int sayi;\n"
            "    std::cin >> sayi;\n"
            "    try {\n"
            "        if (sayi == 0) {\n"
            "            throw std::invalid_argument(\"sıfır olamaz\");\n"
            "        }\n"
            "        std::cout << 100 / sayi;\n"
            "    } catch (const std::exception& hata) {\n"
            "        std::cout << \"Hata: \" << hata.what();\n"
            "    }\n"
            "    return 0;\n"
            "}",
        .alternativeSolutionNote =
            "throw ile kendi tanımladığın bir sınıf fırlatmak da geçerlidir; önemli "
            "olan try-catch ile hatanın yakalanmasıdır.",
        .baseXp = kIleriXp,
        .tests = {
            {.input = "0", .expectedOutput = "Hata: sıfır olamaz"},
            {.input = "5", .expectedOutput = "20"},
            {.input = "-4", .expectedOutput = "-25"},
        },
    });
    exercises_.push_back(CodeExercise{
        .id = 25,
        .tier = kIleri,
        .title = "unique_ptr kullanan nesne yönetimi",
        .description =
            "Bir sınıfın nesnesini std::unique_ptr ile dinamik olarak oluştur ve metodu "
            "aracılığıyla ekrana 'Merhaba, unique_ptr!' yazdır.",
        .expectedBehavior =
            "new/delete yerine std::make_unique ile bir nesne oluşturulmalı, nesnenin "
            "bir metodu çağrılmalı; unique_ptr kapsam dışına çıktığında bellek "
            "otomatik serbest bırakılmalı.",
        .sampleInput = "(giriş yok)",
        .sampleOutput = "Merhaba, unique_ptr!",
        .hints = {
            "std::unique_ptr<Sinif> ptr = std::make_unique<Sinif>(...); ile "
            "oluşturursun.",
            "ptr->metot(); ile nesnenin metodunu çağırabilirsin.",
            "delete çağırmana gerek yok; unique_ptr kapsam dışına çıkınca otomatik "
            "serbest bırakır.",
        },
        .requiredKeywords = {"unique_ptr", "make_unique", "->"},
        .sampleSolution =
            "#include <iostream>\n"
            "#include <memory>\n\n"
            "class Mesaj {\n"
            "public:\n"
            "    void goster() const { std::cout << \"Merhaba, unique_ptr!\"; }\n"
            "};\n\n"
            "int main() {\n"
            "    std::unique_ptr<Mesaj> ptr = std::make_unique<Mesaj>();\n"
            "    ptr->goster();\n"
            "    return 0;\n"
            "}",
        .alternativeSolutionNote =
            "auto ptr = std::make_unique<Mesaj>(); ile tip çıkarımı kullanmak da "
            "geçerlidir.",
        .baseXp = kIleriXp,
        .tests = {
            {.input = "", .expectedOutput = "Merhaba, unique_ptr!"},
        },
    });
    exercises_.push_back(CodeExercise{
        .id = 43,
        .tier = kIleri,
        .title = "Kelime frekansı",
        .description =
            "Bir satır metin okuyup her kelimenin kaç kez geçtiğini alfabetik sırayla, her "
            "satırda 'kelime: adet' olacak şekilde yazdıran bir program yaz.",
        .expectedBehavior = "Sayım std::map ile yapılmalı; map anahtarları zaten sıralı tutar.",
        .sampleInput = "elma armut elma",
        .sampleOutput = "armut: 1\nelma: 2",
        .hints = {
            "std::getline ve std::istringstream ile kelimelere ayır.",
            "++sayac[kelime]; olmayan kelimeyi 0'dan başlatır."},
        .requiredKeywords = {"map", "string", "cout"},
        .sampleSolution =
            "#include <iostream>\n"
            "#include <map>\n"
            "#include <sstream>\n"
            "#include <string>\n"
            "\n"
            "int main() {\n"
            "    std::string satir;\n"
            "    std::getline(std::cin, satir);\n"
            "    std::istringstream akis(satir);\n"
            "    std::map<std::string, int> sayac;\n"
            "    std::string kelime;\n"
            "    while (akis >> kelime) {\n"
            "        ++sayac[kelime];\n"
            "    }\n"
            "    for (const auto& [anahtar, adet] : sayac) {\n"
            "        std::cout << anahtar << \": \" << adet << \"\\n\";\n"
            "    }\n"
            "    return 0;\n"
            "}",
        .alternativeSolutionNote =
            "unordered_map da sayabilir ama çıktıyı sıralamak için ayrıca vector'e aktarıp "
            "sıralamak gerekir.",
        .baseXp = kIleriXp,
        .tests = {
            {.input = "elma armut elma", .expectedOutput = "armut: 1\nelma: 2"},
            {.input = "bir", .expectedOutput = "bir: 1"},
            {.input = "c b a b c c", .expectedOutput = "a: 1\nb: 2\nc: 3"},
        },
    });
    exercises_.push_back(CodeExercise{
        .id = 44,
        .tier = kIleri,
        .title = "Parantez dengesi",
        .description =
            "(), [] ve {} karakterlerinden oluşan bir metin okuyup parantezler doğru eşleşiyorsa "
            "'Dengeli', eşleşmiyorsa 'Dengesiz' yazan bir program yaz.",
        .expectedBehavior = "Her kapanan parantez, en son açılan parantezle aynı türde olmalı.",
        .sampleInput = "([]{})",
        .sampleOutput = "Dengeli",
        .hints = {
            "std::stack kullan: açılanı ekle, kapanışta üsttekiyle karşılaştır.",
            "Kapanışta yığın boşsa ya da sonda eleman kaldıysa metin dengesizdir."},
        .requiredKeywords = {"stack", "push", "pop"},
        .sampleSolution =
            "#include <iostream>\n"
            "#include <stack>\n"
            "#include <string>\n"
            "\n"
            "bool dengeliMi(const std::string& metin) {\n"
            "    std::stack<char> acilanlar;\n"
            "    for (char karakter : metin) {\n"
            "        if (karakter == '(' || karakter == '[' || karakter == '{') {\n"
            "            acilanlar.push(karakter);\n"
            "            continue;\n"
            "        }\n"
            "        if (acilanlar.empty()) {\n"
            "            return false;\n"
            "        }\n"
            "        const char acilan = acilanlar.top();\n"
            "        acilanlar.pop();\n"
            "        if ((karakter == ')' && acilan != '(') || (karakter == ']' && acilan != '[') ||\n"
            "            (karakter == '}' && acilan != '{')) {\n"
            "            return false;\n"
            "        }\n"
            "    }\n"
            "    return acilanlar.empty();\n"
            "}\n"
            "\n"
            "int main() {\n"
            "    std::string metin;\n"
            "    std::cin >> metin;\n"
            "    std::cout << (dengeliMi(metin) ? \"Dengeli\" : \"Dengesiz\");\n"
            "    return 0;\n"
            "}",
        .alternativeSolutionNote =
            "Yalnızca açılan ve kapanan sayısını karşılaştırmak yetmez: ([)] eşit sayıdadır ama "
            "dengesizdir.",
        .baseXp = kIleriXp,
        .tests = {
            {.input = "([]{})", .expectedOutput = "Dengeli"},
            {.input = "([)]", .expectedOutput = "Dengesiz"},
            {.input = "((", .expectedOutput = "Dengesiz"},
            {.input = "}{", .expectedOutput = "Dengesiz"},
        },
    });
    exercises_.push_back(CodeExercise{
        .id = 45,
        .tier = kIleri,
        .title = "Şablon yığın sınıfı",
        .description =
            "Her türle çalışan bir Yigin<T> sınıf şablonu yaz (ekle, cikar, bosMu). Önce eleman "
            "sayısını, sonra kelimeleri oku; yığına ekleyip çıkardığın sırayla, aralarında "
            "boşlukla yazdır.",
        .expectedBehavior =
            "cikar() en son ekleneni döndürüp silmeli. Eleman saklamak için std::vector<T> "
            "kullanabilirsin.",
        .sampleInput = "3\nbir iki uc",
        .sampleOutput = "uc iki bir",
        .hints = {
            "template <typename T> class Yigin { ... };",
            "Son eleman için veri_.back(), silmek için veri_.pop_back()."},
        .requiredKeywords = {"template", "class", "vector"},
        .sampleSolution =
            "#include <iostream>\n"
            "#include <stdexcept>\n"
            "#include <string>\n"
            "#include <utility>\n"
            "#include <vector>\n"
            "\n"
            "template <typename T>\n"
            "class Yigin {\n"
            "public:\n"
            "    void ekle(T deger) { veri_.push_back(std::move(deger)); }\n"
            "\n"
            "    T cikar() {\n"
            "        if (bosMu()) {\n"
            "            throw std::out_of_range(\"yığın boş\");\n"
            "        }\n"
            "        T son = std::move(veri_.back());\n"
            "        veri_.pop_back();\n"
            "        return son;\n"
            "    }\n"
            "\n"
            "    bool bosMu() const { return veri_.empty(); }\n"
            "\n"
            "private:\n"
            "    std::vector<T> veri_;\n"
            "};\n"
            "\n"
            "int main() {\n"
            "    int n;\n"
            "    std::cin >> n;\n"
            "    Yigin<std::string> yigin;\n"
            "    for (int i = 0; i < n; i++) {\n"
            "        std::string kelime;\n"
            "        std::cin >> kelime;\n"
            "        yigin.ekle(kelime);\n"
            "    }\n"
            "    while (!yigin.bosMu()) {\n"
            "        std::cout << yigin.cikar() << \" \";\n"
            "    }\n"
            "    return 0;\n"
            "}",
        .alternativeSolutionNote =
            "std::stack hazır bir çözümdür; burada amaç şablon sınıfını kendin yazmaktır. Boş "
            "yığından çıkarma için istisna fırlatmak iyi bir ektir.",
        .baseXp = kIleriXp,
        .tests = {
            {.input = "3\nbir iki uc", .expectedOutput = "uc iki bir"},
            {.input = "1\ntek", .expectedOutput = "tek"},
        },
    });
    exercises_.push_back(CodeExercise{
        .id = 46,
        .tier = kIleri,
        .title = "optional ile güvenli bölme",
        .description =
            "std::optional<double> döndüren bir bol(a, b) fonksiyonu yaz. İki sayı oku; bölen "
            "sıfırsa 'Tanımsız', değilse sonucu yazdır.",
        .expectedBehavior =
            "Fonksiyon b sıfırken std::nullopt döndürmeli, main sonucu denetleyerek kullanmalı.",
        .sampleInput = "10 4",
        .sampleOutput = "2.5",
        .hints = {
            "<optional> başlığını ekle.",
            "if (auto sonuc = bol(a, b)) ile hem al hem denetle."},
        .requiredKeywords = {"optional", "nullopt", "cout"},
        .sampleSolution =
            "#include <iostream>\n"
            "#include <optional>\n"
            "\n"
            "std::optional<double> bol(double a, double b) {\n"
            "    if (b == 0) {\n"
            "        return std::nullopt;\n"
            "    }\n"
            "    return a / b;\n"
            "}\n"
            "\n"
            "int main() {\n"
            "    double a, b;\n"
            "    std::cin >> a >> b;\n"
            "    if (auto sonuc = bol(a, b)) {\n"
            "        std::cout << *sonuc;\n"
            "    } else {\n"
            "        std::cout << \"Tanımsız\";\n"
            "    }\n"
            "    return 0;\n"
            "}",
        .alternativeSolutionNote =
            "İstisna fırlatmak da mümkündür; sonucun olmaması beklenen bir durumsa optional daha "
            "uygundur.",
        .baseXp = kIleriXp,
        .tests = {
            {.input = "10 4", .expectedOutput = "2.5"},
            {.input = "1 0", .expectedOutput = "Tanımsız"},
            {.input = "0 5", .expectedOutput = "0"},
        },
    });
    exercises_.push_back(CodeExercise{
        .id = 47,
        .tier = kIleri,
        .title = "Öğrencileri nota göre sıralama",
        .description =
            "Önce öğrenci sayısını, sonra her satırda ad ve notu oku. Öğrencileri notu yüksekten "
            "düşüğe, notlar eşitse ada göre alfabetik sıralayıp 'ad not' biçiminde satır satır "
            "yazdır.",
        .expectedBehavior = "Sıralama std::sort ve bir karşılaştırma lambda'sıyla yapılmalı.",
        .sampleInput = "3\nAda 80\nCan 95\nEce 80",
        .sampleOutput = "Can 95\nAda 80\nEce 80",
        .hints = {
            "Ad ve notu bir struct'ta tut.",
            "Lambda: notlar farklıysa a.notu > b.notu, eşitse a.ad < b.ad."},
        .requiredKeywords = {"struct", "sort", "vector"},
        .sampleSolution =
            "#include <algorithm>\n"
            "#include <iostream>\n"
            "#include <string>\n"
            "#include <vector>\n"
            "\n"
            "struct Ogrenci {\n"
            "    std::string ad;\n"
            "    int notu = 0;\n"
            "};\n"
            "\n"
            "int main() {\n"
            "    int n;\n"
            "    std::cin >> n;\n"
            "    std::vector<Ogrenci> liste(n);\n"
            "    for (Ogrenci& ogrenci : liste) {\n"
            "        std::cin >> ogrenci.ad >> ogrenci.notu;\n"
            "    }\n"
            "    std::sort(liste.begin(), liste.end(), [](const Ogrenci& a, const Ogrenci& b) {\n"
            "        if (a.notu != b.notu) {\n"
            "            return a.notu > b.notu;\n"
            "        }\n"
            "        return a.ad < b.ad;\n"
            "    });\n"
            "    for (const Ogrenci& ogrenci : liste) {\n"
            "        std::cout << ogrenci.ad << \" \" << ogrenci.notu << \"\\n\";\n"
            "    }\n"
            "    return 0;\n"
            "}",
        .alternativeSolutionNote =
            "std::tie(b.notu, a.ad) < std::tie(a.notu, b.ad) aynı kuralı tek ifadede yazar.",
        .baseXp = kIleriXp,
        .tests = {
            {.input = "3\nAda 80\nCan 95\nEce 80", .expectedOutput = "Can 95\nAda 80\nEce 80"},
            {.input = "1\nEfe 50", .expectedOutput = "Efe 50"},
            {.input = "2\nZeki 70\nAli 70", .expectedOutput = "Ali 70\nZeki 70"},
        },
    });
    exercises_.push_back(CodeExercise{
        .id = 48,
        .tier = kIleri,
        .title = "Asal sayı eleği",
        .description =
            "Bir n sayısı (n >= 2) okuyup 2'den n'ye kadar (n dahil) bütün asal sayıları "
            "Eratosthenes eleğiyle bulan ve aralarında boşlukla yazdıran bir program yaz.",
        .expectedBehavior =
            "Her asalın katları işaretlenmeli; sayıların tek tek bölünmesi gerekmemeli.",
        .sampleInput = "10",
        .sampleOutput = "2 3 5 7",
        .hints = {
            "std::vector<bool> asal(n + 1, true) ile başla.",
            "p asalsa p * p'den başlayarak katlarını false yap."},
        .requiredKeywords = {"vector", "for", "cout"},
        .sampleSolution =
            "#include <cstddef>\n"
            "#include <iostream>\n"
            "#include <vector>\n"
            "\n"
            "int main() {\n"
            "    std::size_t n;\n"
            "    std::cin >> n;\n"
            "    std::vector<bool> asal(n + 1, true);\n"
            "    for (std::size_t p = 2; p <= n; p++) {\n"
            "        if (!asal[p]) {\n"
            "            continue;\n"
            "        }\n"
            "        std::cout << p << \" \";\n"
            "        for (std::size_t kat = p * p; kat <= n; kat += p) {\n"
            "            asal[kat] = false;\n"
            "        }\n"
            "    }\n"
            "    return 0;\n"
            "}",
        .alternativeSolutionNote =
            "Her sayıyı ayrı ayrı sınamak da doğru sonuç verir ama büyük n için çok daha fazla "
            "işlem yapar.",
        .baseXp = kIleriXp,
        .tests = {
            {.input = "10", .expectedOutput = "2 3 5 7"},
            {.input = "2", .expectedOutput = "2"},
            {.input = "30", .expectedOutput = "2 3 5 7 11 13 17 19 23 29"},
        },
    });
    exercises_.push_back(CodeExercise{
        .id = 49,
        .tier = kIleri,
        .title = "İki thread ile toplama",
        .description =
            "Bir n sayısı okuyup 1'den n'ye kadar olan sayıların toplamını iki thread'e bölerek "
            "hesaplayan bir program yaz. n = 100000 için sonuç int'e sığmaz, long long kullan.",
        .expectedBehavior =
            "Her thread kendi yarısını ayrı bir değişkende toplamalı; sonuçlar join'den sonra "
            "birleştirilmeli.",
        .sampleInput = "10",
        .sampleOutput = "55",
        .hints = {
            "Paylaşılan tek bir toplam kullanırsan data race oluşur.",
            "std::thread t([&] { ... }); ve ardından t.join();"},
        .requiredKeywords = {"thread", "join", "cout"},
        .sampleSolution =
            "#include <iostream>\n"
            "#include <thread>\n"
            "\n"
            "long long aralikToplami(long long ilk, long long son) {\n"
            "    long long toplam = 0;\n"
            "    for (long long i = ilk; i <= son; i++) {\n"
            "        toplam += i;\n"
            "    }\n"
            "    return toplam;\n"
            "}\n"
            "\n"
            "int main() {\n"
            "    long long n;\n"
            "    std::cin >> n;\n"
            "    const long long orta = n / 2;\n"
            "    long long birinci = 0;\n"
            "    long long ikinci = 0;\n"
            "    std::thread t1([&] { birinci = aralikToplami(1, orta); });\n"
            "    std::thread t2([&] { ikinci = aralikToplami(orta + 1, n); });\n"
            "    t1.join();\n"
            "    t2.join();\n"
            "    std::cout << birinci + ikinci;\n"
            "    return 0;\n"
            "}",
        .alternativeSolutionNote =
            "std::async ve future::get() ile de yazılabilir; o zaman sonuç için ayrı değişken "
            "gerekmez.",
        .baseXp = kIleriXp,
        .tests = {
            {.input = "10", .expectedOutput = "55"},
            {.input = "1", .expectedOutput = "1"},
            {.input = "100000", .expectedOutput = "5000050000"},
        },
    });
    exercises_.push_back(CodeExercise{
        .id = 50,
        .tier = kIleri,
        .title = "Metin sıkıştırma",
        .description =
            "Bir kelime okuyup art arda tekrar eden her karakteri 'karakter + adet' biçiminde "
            "kısaltan bir program yaz: aaabbc için a3b2c1.",
        .expectedBehavior =
            "Yalnızca yan yana duran aynı karakterler birleştirilmeli: aba için a1b1a1.",
        .sampleInput = "aaabbc",
        .sampleOutput = "a3b2c1",
        .hints = {
            "Aynı karakter sürdüğü sürece bir sayaç artır.",
            "Karakter değişince ve metin bitince grubu sonuca ekle."},
        .requiredKeywords = {"string", "for", "cout"},
        .sampleSolution =
            "#include <cstddef>\n"
            "#include <iostream>\n"
            "#include <string>\n"
            "\n"
            "std::string sikistir(const std::string& metin) {\n"
            "    std::string sonuc;\n"
            "    for (std::size_t i = 0; i < metin.size();) {\n"
            "        std::size_t son = i;\n"
            "        while (son < metin.size() && metin[son] == metin[i]) {\n"
            "            son++;\n"
            "        }\n"
            "        sonuc += metin[i] + std::to_string(son - i);\n"
            "        i = son;\n"
            "    }\n"
            "    return sonuc;\n"
            "}\n"
            "\n"
            "int main() {\n"
            "    std::string metin;\n"
            "    std::cin >> metin;\n"
            "    std::cout << sikistir(metin);\n"
            "    return 0;\n"
            "}",
        .alternativeSolutionNote =
            "İç içe while ile grubun sonuna kadar ilerlemek, son grubu unutma hatasını önler.",
        .baseXp = kIleriXp,
        .tests = {
            {.input = "aaabbc", .expectedOutput = "a3b2c1"},
            {.input = "aba", .expectedOutput = "a1b1a1"},
            {.input = "zzzzzzzzzzzz", .expectedOutput = "z12"},
        },
    });
}
