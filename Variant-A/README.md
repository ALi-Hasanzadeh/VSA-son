# Variant A — Şəhər təcili yardım və prioritet idarəetmə sistemi

## 1. Problem və struktur seçimi

Sistem hər müraciət üçün sintetik FİN, 1–10 arası təcililik və qeydiyyat vaxtı saxlayır. Təcililik balı yüksək olan müraciət əvvəl qəbul edilir. Bal bərabərdirsə, daha erkən qeydiyyat, o da eynidirsə, giriş sırası üstünlük qazanır. Xəstə qəbul edildikdən sonra müraciəti tarixçədə qalır.

- **Sıralanmış massiv və xətti axtarış.** İkili axtarış əlavəetmə mövqeyini tapır, amma yer açmaq üçün elementlər sürüşdürülə bilər. Ən təcili müraciət massivin sonundadır. Tarixçə sorğusu bütün qeydləri nəzərdən keçirir.
- **Maksimum heap və heş cədvəli.** Heap ən təcili müraciəti kökdə saxlayır. Açıq ünvanlamalı heş cədvəli FİN üzrə ən yeni qeydi tapır. Həmin qeyddən əvvəlki qeydlərə indekslər vasitəsilə keçilir. Bu yanaşma əlavə yaddaş hesabına tarixçə axtarışını sürətləndirir. Cədvəldə `2N + 1` xana və tarixçə əlaqələri üçün `N` indeks ayrılır.

## 2. Mənbə kodu və icra

[Mənbə kodu](variant_a.cpp) bir fayldadır. Heap əməliyyatları, ikili axtarış və heş cədvəlində toqquşmaların idarə edilməsi əl ilə yazılıb.

```sh
g++ -std=c++17 -O2 -Wall -Wextra -Wpedantic variant_a.cpp -o variant_a
./variant_a
```

Proqram testləri yerinə yetirir və ölçmələri CSV formatında standart çıxışa yazır.

## 3. Test ssenariləri

Yeddi ssenari hər iki sistem üçün icra olunur.

| Ssenari | Gözlənilən nəticə |
| --- | --- |
| Boş struktur | Növbə boşdur, tarixçə nəticə qaytarmır. |
| Tək müraciət | Müraciət qəbul edilir və tarixçədə qalır. |
| Təkrarlanan FİN | Hər iki müraciət tarixçədə ən yenidən başlayaraq görünür. |
| Mənfi və sıfır vaxtlar, bərabərlik | Mənfi simulyasiya vaxtı müsbət vaxtdan əvvəldir. Eyni bal və vaxt olduqda giriş sırası qorunur. Sıfır vaxt digər ssenarilərdə də işlədilir. |
| Artan təcililik | Müraciətlər ən yüksək baldan başlayaraq qəbul edilir. |
| Azalan təcililik | Qəbul sırası yüksək baldan aşağı bala doğru qalır. |
| Heş toqquşması | Eyni başlanğıc xanaya düşən iki fərqli FİN bir-biri ilə qarışmır. |

## 4. Mürəkkəblik və ölçmələr

`n` əməliyyat anındakı müvafiq qeyd sayıdır, `k` isə sorğuda tapılan müraciətlərin sayıdır. FİN sabit uzunluqlu açar kimi götürülür. Aşağıdakı sərhədlər əvvəlcədən ayrılmış tutum üçündür.

| Əməliyyat | Sıralanmış massiv və xətti axtarış | Heap və heş cədvəli |
| --- | --- | --- |
| Müraciət əlavə etmək | Aşağı sərhəd Ω(log n), yuxarı sərhəd O(n). Sürüşdürmə lazım gəlmədikdə Θ(log n), ən pis halda Θ(n). | Aşağı sərhəd Ω(1), gözlənilən yuxarı sərhəd O(log n). Uzun toqquşma zəncirində ən pis hal Θ(n). |
| Ən təcili müraciəti çıxarmaq | Θ(1) | Aşağı sərhəd Ω(1), yuxarı sərhəd O(log n). Ən pis halda Θ(log n). |
| FİN üzrə bütün tarixçəni tapmaq | Θ(n), çünki bütün qeydlər yoxlanılır. | Heş yaxşı paylandıqda gözlənilən Θ(1 + k). Uzun toqquşma zəncirində ən pis hal Θ(n). |
| Saxlama | Θ(N) | Θ(N), lakin heş xanaları və əlaqə indeksləri əlavə yer tutur. |

### Ölçmə qaydası

Hər ölçü üçün eyni müraciətlər və eyni 1 000 FİN sorğusu hər iki sistemə verildi. Sorğuların 20 faizi mövcud olmayan FİN üçündür. Ölçmələr bütün müraciətlərin əlavə edilməsini, 1 000 tarixçə sorğusunu və növbənin tam boşaldılmasını əhatə edir. Məlumatın yaradılması və ilkin yaddaş ayrılması ölçmə xaricindədir. Vaxt `std::chrono::steady_clock` ilə ölçülüb. Cədvəldə Windows mühitində GCC 16.2.0 və `-O2` ilə aparılan beş ölçmənin hər sütun üzrə medianı göstərilib. Ümumi vaxtın medianı ayrıca hesablanıb.

| Müraciət sayı | Yanaşma | Əlavəetmə (ms) | 1 000 axtarış (ms) | Qəbul (ms) | Ümumi (ms) |
| ---: | --- | ---: | ---: | ---: | ---: |
| 1 000 | Sıralanmış massiv | 0,097 | 4,015 | 0,001 | 4,101 |
| 1 000 | Heap və heş cədvəli | 0,031 | 0,095 | 0,070 | 0,198 |
| 10 000 | Sıralanmış massiv | 2,581 | 31,248 | 0,011 | 34,474 |
| 10 000 | Heap və heş cədvəli | 0,582 | 0,110 | 1,104 | 1,723 |
| 100 000 | Sıralanmış massiv | 251,065 | 241,721 | 0,102 | 478,801 |
| 100 000 | Heap və heş cədvəli | 3,984 | 0,205 | 18,364 | 22,593 |

![İki sistemin ümumi icra vaxtı, loqarifmik şkala](benchmark.svg)

100 000 müraciətdə heap və heş cədvəli ümumi işi təxminən **21 dəfə daha tez** tamamladı. Massivdən ən təcili müraciəti çıxarmaq isə daha sürətli oldu, çünki həmin element həmişə son mövqedədir.

## 5. Texniki refleksiya və AI şəffaflığı

Əsas məhdudiyyət heap və heş yanaşmasının giriş tutumunu əvvəlcədən bilməsidir. Həmçinin sadə heş funksiyası müəyyən açar dəstlərində toqquşmaları artıra bilər. `N > 10^7` olduqda cədvəli doluluğa görə mərhələli böyütmək və tarixçəni diskdə indeksləmək yaddaş yükünü azaltmağa kömək edər. Təcililik dərəcəsi 1–10 aralığında sabit qalsa, vaxt ardıcıllığını qoruyan 10 ayrı növbə də ölçülə bilən alternativdir.

Kodun, izahların və ölçmə sənədlərinin hazırlanmasında Codex istifadə olunub. Testlər və vaxt ölçmələri C++ proqramını icra etməklə aparılıb.

### AI ilə iş zamanı verilmiş istəklərin xülasəsi

- Variant A-nın C++ kodunun sadə quruluşda hazırlanması və əsas addımların ətraflı şərhlərlə izah edilməsi.
- Testlərin, mürəkkəblik analizinin və ölçmə nəticələrinin Azərbaycan dilində README-də cədvəl və qrafiklə təqdim edilməsi.

### Öyrənmə üçün sonradan hazırlanmış nümunə suallar

- Bu C++17 layihəsində müraciətləri saxlamaq, sintetik test məlumatı yaratmaq və icra vaxtını ölçmək üçün hansı standart başlıqlar lazımdır? `<vector>`, `<random>` və `<chrono>` bu işlərdə hansı rolu oynayır?
- Kompilyator `std::runtime_error` ifadəsini tanımırsa, xəta mesajına əsasən hansı standart başlığı yoxlamaq lazımdır? Dəyişiklikdən sonra proqramı necə yenidən yoxlamaq olar?
- Eyni bal və qeydiyyat vaxtı olan iki müraciət səhv sırada çıxırsa, müqayisə funksiyasını təcrid edən ən kiçik test necə qurula bilər?

Bu suallar layihəni öyrənmək və oxşar xətaları araşdırmaq üçün əlavə edilib.
