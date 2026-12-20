#include <iostream>
#include <queue>
#include <string>

using namespace std;

struct Sernisin {
    string ad;
    int yas;
};

class Dayanacaq {
private:
    queue<Sernisin> qocalar; // 65-den yuxari olanlar
    queue<Sernisin> normal;  // digerleri

public:
    // yasha gore uygun novbeye elave edirik
    void elaveEt(string ad, int yas) {
        Sernisin s;
        s.ad = ad;
        s.yas = yas;

        if (yas > 65) {
            qocalar.push(s);
            cout << ad << " (" << yas << ") prioritet novbeye yazildi." << endl;
        } else {
            normal.push(s);
            cout << ad << " (" << yas << ") normal novbeye yazildi." << endl;
        }
    }

    // birinci qocalari mindiririk, eger yoxdursa normallari
    void cixar() {
        if (!qocalar.empty()) {
            Sernisin s = qocalar.front();
            qocalar.pop();
            cout << s.ad << " (" << s.yas << ") avtobusa mindi (Prioritet)." << endl;
        } else if (!normal.empty()) {
            Sernisin s = normal.front();
            normal.pop();
            cout << s.ad << " (" << s.yas << ") avtobusa mindi." << endl;
        } else {
            cout << "Dayanacaq boshdur!" << endl;
        }
    }

    // her iki novbeni ekrana cixarmaq ucun
    void goster() {
        cout << "\n--- Prioritet novbe ---" << endl;
        if (qocalar.empty()) {
            cout << "(boshdur)" << endl;
        } else {
            queue<Sernisin> tempQ = qocalar;
            while (!tempQ.empty()) {
                cout << "- " << tempQ.front().ad << " (" << tempQ.front().yas << ")" << endl;
                tempQ.pop();
            }
        }

        cout << "\n--- Normal novbe ---" << endl;
        if (normal.empty()) {
            cout << "(boshdur)" << endl;
        } else {
            queue<Sernisin> tempN = normal;
            while (!tempN.empty()) {
                cout << "- " << tempN.front().ad << " (" << tempN.front().yas << ")" << endl;
                tempN.pop();
            }
        }
        cout << "-----------------------\n" << endl;
    }
};

int main() {
    Dayanacaq d;

    // test ucun bir nece nefer elave edek
    d.elaveEt("Kamran", 30);
    d.elaveEt("Sebine", 72);
    d.elaveEt("Nicat", 22);
    d.elaveEt("Rehim", 80);
    d.elaveEt("Leyla", 45);

    d.goster();

    // haminin sirayla mindiyini yoxlamaq ucun for yazdim
    // gozlenilen sira: Sebine, Rehim, Kamran, Nicat, Leyla
    for (int i = 0; i < 5; i++) {
        d.cixar();
    }

    return 0;
}