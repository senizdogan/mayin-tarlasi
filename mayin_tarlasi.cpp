#include <iostream>
#include <windows.h> 
#include <cstdlib>   
#include <ctime>     
#include <iomanip>   
#include <string>    

using namespace std;

char arkaPlan[9][9];
char gorunenAlan[9][9];


void TahtayiHazirla(int boyut);
void MayinlariYerlestir(int boyut, int mayinSayisi);
void MayinlariSay(int boyut);
void TahtayiCiz(int boyut);
void HucreAc(int satir, int sutun, int boyut);
bool OyunKazandimi(int boyut, int mayinSayisi);

int main() {
    srand(time(0));

    int secim;
    int boyut = 0;
    int mayinSayisi = 0;

    do {
        system("cls");
        cout << "=== MAYIN TARLASI ===" << endl;
        cout << "1. Kolay (5x5 alan, 4 mayin)" << endl;
        cout << "2. Orta  (7x7 alan, 8 mayin)" << endl;
        cout << "3. Zor   (9x9 alan, 15 mayin)" << endl;
        cout << "Zorluk seciniz (1-3): ";
        cin >> secim;

        switch (secim) {
        case 1: boyut = 5; mayinSayisi = 4; break;
        case 2: boyut = 7; mayinSayisi = 8; break;
        case 3: boyut = 9; mayinSayisi = 15; break;
        default:
            cout << " Lutfen 1, 2 veya 3 giriniz.\n\n";
            Beep(200, 300);
        }
    } while (secim < 1 || secim > 3);

    cout << boyut << "x" << boyut << " boyutunda oyun basliyor..." << endl;
    Beep(700, 150);
    Beep(900, 200);

    TahtayiHazirla(boyut);
    MayinlariYerlestir(boyut, mayinSayisi);
    MayinlariSay(boyut);

    bool oyunBitti = false;
    int satir, sutun;
    char islem;

    while (!oyunBitti) {
        TahtayiCiz(boyut);
        cout << "Satir girin (0 - " << boyut - 1 << "): ";
        cin >> satir;
        cout << "Sutun girin (0 - " << boyut - 1 << "): ";
        cin >> sutun;

        if (satir < 0 || satir >= boyut || sutun < 0 || sutun >= boyut) {
            cout << "Hata! Yanlis bir koordinat girdiniz.\n";
            Beep(200, 300);
            continue;
        }

        cout << "Islem secin - Ac (A) / Bayrak (B): ";
        cin >> islem;
        islem = toupper(islem);

        if (islem == 'B') {
            if (gorunenAlan[satir][sutun] == (char)254) {
                gorunenAlan[satir][sutun] = 'F';
                Beep(500, 100);
            }
            else if (gorunenAlan[satir][sutun] == 'F') {
                gorunenAlan[satir][sutun] = (char)254;
                Beep(400, 100);
            }
        }
        else if (islem == 'A') {
            if (gorunenAlan[satir][sutun] == 'F') {
                cout << "Burada bayrak var! Once bayragi kaldirmalisiniz.\n";
                Beep(200, 300);
                continue;
            }

            if (arkaPlan[satir][sutun] == 'M') {
                oyunBitti = true;
                for (int i = 0; i < boyut; i++)
                    for (int j = 0; j < boyut; j++)
                        if (arkaPlan[i][j] == 'M') gorunenAlan[i][j] = 'M';

                TahtayiCiz(boyut);
                Beep(200, 500);
                cout << "\n Mayina bastiniz. Oyun Bitti!\n";
            }
            else {
                HucreAc(satir, sutun, boyut);
                Beep(700, 100);

                if (OyunKazandimi(boyut, mayinSayisi)) {
                    TahtayiCiz(boyut);
                    cout << "\n TEBRIKLER KAZANDINIZ!\n";
                    Beep(1000, 500);
                    oyunBitti = true;
                }
            }
        }
    }

    return 0;
}

void TahtayiHazirla(int boyut) {
    for (int i = 0; i < boyut; i++) {
        for (int j = 0; j < boyut; j++) {
            arkaPlan[i][j] = '0';
            gorunenAlan[i][j] = (char)254;
        }
    }
}

void MayinlariYerlestir(int boyut, int mayinSayisi) {
    int yerlestirilen = 0;
    while (yerlestirilen < mayinSayisi) {
        int rastgeleSatir = rand() % boyut;
        int rastgeleSutun = rand() % boyut;

        if (arkaPlan[rastgeleSatir][rastgeleSutun] != 'M') {
            arkaPlan[rastgeleSatir][rastgeleSutun] = 'M';
            yerlestirilen++;
        }
    }
}

void MayinlariSay(int boyut) {
    for (int i = 0; i < boyut; i++) {
        for (int j = 0; j < boyut; j++) {
            if (arkaPlan[i][j] == 'M') continue;

            int etraftakiMayin = 0;
            for (int satirFarki = -1; satirFarki <= 1; satirFarki++) {
                for (int sutunFarki = -1; sutunFarki <= 1; sutunFarki++) {
                    int komsuSatir = i + satirFarki;
                    int komsuSutun = j + sutunFarki;

                    if (komsuSatir >= 0 && komsuSatir < boyut && komsuSutun >= 0 && komsuSutun < boyut) {
                        if (arkaPlan[komsuSatir][komsuSutun] == 'M') {
                            etraftakiMayin++;
                        }
                    }
                }
            }
            arkaPlan[i][j] = '0' + etraftakiMayin;
        }
    }
}

void TahtayiCiz(int boyut) {
    system("cls");
    cout << "\n    ";
    for (int j = 0; j < boyut; j++) {
        cout << j << " ";
    }
    cout << "\n    ";
    for (int j = 0; j < boyut; j++) {
        cout << "--";
    }
    cout << "\n";

    for (int i = 0; i < boyut; i++) {
        cout << i << " | ";
        for (int j = 0; j < boyut; j++) {
            cout << gorunenAlan[i][j] << " ";
        }
        cout << endl;
    }
    cout << endl;
}

void HucreAc(int satir, int sutun, int boyut) {
    if (satir < 0 || satir >= boyut || sutun < 0 || sutun >= boyut) return;
    if (gorunenAlan[satir][sutun] != (char)254) return;

    gorunenAlan[satir][sutun] = arkaPlan[satir][sutun];

    if (arkaPlan[satir][sutun] == '0') {
        for (int satirFarki = -1; satirFarki <= 1; satirFarki++) {
            for (int sutunFarki = -1; sutunFarki <= 1; sutunFarki++) {
                if (satirFarki != 0 || sutunFarki != 0) {
                    HucreAc(satir + satirFarki, sutun + sutunFarki, boyut);
                }
            }
        }
    }
}


bool OyunKazandimi(int boyut, int mayinSayisi) {
    int kapaliHucreSayisi = 0;
    for (int i = 0; i < boyut; i++) {
        for (int j = 0; j < boyut; j++) {
            if (gorunenAlan[i][j] == (char)254 || gorunenAlan[i][j] == 'F') {
                kapaliHucreSayisi++;
            }
        }
    }
    return (kapaliHucreSayisi == mayinSayisi);
}