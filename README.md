# VSA laboratoriya işlərinin xülasəsi

Bu toplu C++ dilində əlaqəli siyahı və növbə üzrə laboratoriya materiallarını bir yerə yığır.

## 1. VSA-LAB1

[LAB 1 mənbə kodu](VSA-LAB1/LAB1_VSA.cpp) biristiqamətli əlaqəli siyahını təqdim edir. Kodda element siyahının əvvəlinə, sonuna və ya verilmiş elementdən sonra əlavə olunur. Həmçinin elementin silinməsi, axtarış, uzunluğun hesablanması, minimum və maksimum qiymətlərin tapılması və siyahının tərsinə çevrilməsi göstərilir. [Laboratoriya sənədi](VSA-LAB1/VSA1_LAB1.docx) və ekran görüntüləri VSA-LAB1 qovluğundadır.

## 2. VSA-LAB2

- [Mahnı siyahısı](VSA-LAB2/task1_playlist.cpp) əlaqəli siyahıda mahnı əlavə etməyi, axtarmağı, silməyi və növbəti mahnıya keçməyi göstərir.
- [Əməliyyatların geri qaytarılması](VSA-LAB2/task2_undostack.cpp) stek vasitəsilə son əməliyyatı birinci geri qaytarır.
- [Çap növbəsi](VSA-LAB2/task3_printqueue.cpp) çap tapşırıqlarını daxilolma ardıcıllığı ilə emal edir.

Bu üç nümunə VSA repozitoriyasının `include` budağından götürülüb.

## 3. VSA-LAB3

- [Aptek nümunəsi](VSA-LAB3/VSA%20LAB3%20aptek) müştəriləri və sifariş etdikləri dərmanları növbəyə əlavə edir. İlk gələn müştəriyə ilk xidmət göstərilir.
- [Avtobus nümunəsi](VSA-LAB3/VSA%20LAB3%20avtobus.cpp) iki növbədən istifadə edir. Yaşı 65-dən yuxarı olan sərnişinlər əvvəl minirlər. Hər növbə daxilində gəliş sırası qorunur.

Hər iki nümunə C++ dilində `std::queue` ilə yazılıb. Aptekdə vahid gəliş sırası tətbiq edilir, avtobus dayanacağında isə sərnişinlər əvvəlcə yaşa görə qruplaşdırılır.
