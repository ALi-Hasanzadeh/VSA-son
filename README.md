# Verilənlər strukturları və alqoritmlər portfoliosu

Bu repozitoriyada C++ dilində hazırlanmış praktiki nümunələr və təcili yardım müraciətlərinin idarə olunması üzrə mini-case layihəsi toplanıb.

## I hissə — Praktik kodlaşdırma portfoliosu

| Mövzu | Qovluq | Nümunə |
| --- | --- | --- |
| Xətti struktur | [VSA-LAB1](VSA-LAB1/) | Biristiqamətli əlaqəli siyahıda əlavəetmə, silmə və axtarış. |
| Rekursiya və çeşidləmə | [Merge Sort](Merge-Sort/) | Massivi rekursiv olaraq hissələrə ayıran və sabit qaydada birləşdirən çeşidləmə alqoritmi. |
| Axtarış və heş | [İkili axtarış](Binary-Search/) və [VSA-LAB4](VSA-LAB4/) | Sıralanmış massivdə ilk indeksin tapılması və ISBN üzrə həş cədvəli. |
| Qeyri-xətti struktur | [BST](BST/) | İkili axtarış ağacında əlavəetmə, axtarış və açarların artan sıra ilə çıxarılması. |

### Xətti strukturlar üzrə laboratoriya işləri

#### 1. [VSA-LAB1](VSA-LAB1/)

[LAB 1 mənbə kodu](VSA-LAB1/LAB1_VSA.cpp) biristiqamətli əlaqəli siyahını təqdim edir. Kodda element siyahının əvvəlinə, sonuna və ya verilmiş elementdən sonra əlavə olunur. Həmçinin elementin silinməsi, axtarış, uzunluğun hesablanması, minimum və maksimum qiymətlərin tapılması və siyahının tərsinə çevrilməsi göstərilir. [Laboratoriya sənədi](VSA-LAB1/VSA1_LAB1.docx) və ekran görüntüləri VSA-LAB1 qovluğundadır.

#### 2. [VSA-LAB2](VSA-LAB2/)

- [Mahnı siyahısı](VSA-LAB2/task1_playlist.cpp) əlaqəli siyahıda mahnı əlavə etməyi, axtarmağı, silməyi və növbəti mahnıya keçməyi göstərir.
- [Əməliyyatların geri qaytarılması](VSA-LAB2/task2_undostack.cpp) stek vasitəsilə son əməliyyatı birinci geri qaytarır.
- [Çap növbəsi](VSA-LAB2/task3_printqueue.cpp) çap tapşırıqlarını daxilolma ardıcıllığı ilə emal edir.

Bu üç nümunə VSA repozitoriyasının `include` budağından götürülüb.

#### 3. [VSA-LAB3](VSA-LAB3/)

- [Aptek nümunəsi](VSA-LAB3/VSA%20LAB3%20aptek) müştəriləri və sifariş etdikləri dərmanları növbəyə əlavə edir. İlk gələn müştəriyə ilk xidmət göstərilir.
- [Avtobus nümunəsi](VSA-LAB3/VSA%20LAB3%20avtobus.cpp) iki növbədən istifadə edir. Yaşı 65-dən yuxarı olan sərnişinlər əvvəl minirlər. Hər növbə daxilində gəliş sırası qorunur.

Hər iki nümunə C++ dilində `std::queue` ilə yazılıb. Aptekdə vahid gəliş sırası tətbiq edilir, avtobus dayanacağında isə sərnişinlər əvvəlcə yaşa görə qruplaşdırılır.

### [VSA-LAB4 — Kitabxana kataloqu](VSA-LAB4/)

Birinci tapşırığın Python həlli ISBN üzrə kitab axtarışını, zəncirləmə ilə toqquşmaların həllini və bölmə ilə MAD sıxışdırma üsullarını göstərir.

## II hissə — Mini-case layihəsi

### Variant A — Şəhər təcili yardım və prioritet idarəetmə sistemi

[Variant A qovluğu](Variant-A/) təcili müraciətlərin növbələnməsi və FİN üzrə tarixçə axtarışı üçün iki yanaşmanı müqayisə edir. Birinci yanaşmada sıralanmış massiv və xətti axtarış, ikinci yanaşmada maksimum heap və heş cədvəli istifadə olunur.

[Layihənin README-si](Variant-A/README.md) yeddi test ssenarisini, mürəkkəblik analizini və 1 000, 10 000 və 100 000 müraciət üçün ölçmələrin cədvəlini və qrafikini təqdim edir.
